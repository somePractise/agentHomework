/**
 * @file Dem.c
 * @brief Diagnostic Event Manager — Phase 5a expansion.
 *
 * Implements the header contract from Dem.h. The internal design:
 *
 *   - Per-event state: { UDS status byte, FAILED-in-cycle counter,
 *     aging counter }. Indexed directly by Event ID (array slot).
 *   - Per-cycle state: STARTED / ENDED. Cycle transitions drive the
 *     TFTOC / TNCTOC bit clears and the aging-on-end logic.
 *   - CDTC confirmation is gated by FailedCyclesForConfirm (from config).
 *     First FAIL sets PDTC; FailedCyclesForConfirm consecutive FAIL cycles
 *     escalate to CDTC. PASS at cycle-end decrements the aging counter;
 *     at zero the CDTC clears.
 *
 * Why not a big bit-field struct? uint8 bit ops are bullet-proof across
 * TriCore / HighTec / Tasking and keep MISRA Rule 6.1 clean.
 */

#include "Dem.h"

/* ---- capacity limits ----------------------------------------------------- */
#define DEM_MAX_EVENTS_DEFAULT  32u
#define DEM_MAX_CYCLES_DEFAULT  8u

/* ---- per-event runtime state ------------------------------------------- */
typedef struct {
    Dem_UdsStatusByteType uds;              /* SWS_Dem_00001 status byte    */
    uint8                 failCountCycle;   /* FAIL reports this op cycle   */
    uint8                 agingCounter;     /* cycles of healing remaining  */
} Dem_EventRuntimeType;

/* ---- module state ------------------------------------------------------- */
static boolean                 Dem_Initialized = FALSE;
static const Dem_ConfigType   *Dem_ConfigPtr   = NULL_PTR;
static Dem_EventRuntimeType    Dem_EventState[DEM_MAX_EVENTS_DEFAULT];
static Dem_OperationCycleStateType Dem_CycleState[DEM_MAX_CYCLES_DEFAULT];

/* =========================================================================
 * Internal helpers
 * ========================================================================= */

static Dem_EventIdType Dem_EventCapacity(void)
{
    /* When an integrator passes a config, cap at its EventCount OR our array
     * size, whichever is smaller. When NULL_PTR is passed (EcuM startup path),
     * fall back to the default slot count so legacy callers keep working. */
    if (Dem_ConfigPtr == NULL_PTR) {
        return (Dem_EventIdType)DEM_MAX_EVENTS_DEFAULT;
    }
    return (Dem_ConfigPtr->EventCount < (Dem_EventIdType)DEM_MAX_EVENTS_DEFAULT)
         ? Dem_ConfigPtr->EventCount
         : (Dem_EventIdType)DEM_MAX_EVENTS_DEFAULT;
}

static const Dem_EventConfigType *Dem_GetEventConfig(Dem_EventIdType eventId)
{
    if (Dem_ConfigPtr == NULL_PTR || Dem_ConfigPtr->Events == NULL_PTR) {
        return NULL_PTR;
    }
    if (eventId >= Dem_ConfigPtr->EventCount) {
        return NULL_PTR;
    }
    return &Dem_ConfigPtr->Events[eventId];
}

/* =========================================================================
 * NvM persistence hook — weak default.
 *
 * Integrators with NvM link a strong symbol that marshals the state table
 * to a dedicated NvM block. The default below is a no-op so host CI builds
 * that have no NvM still link clean.
 *
 * Portability note: __attribute__((weak)) is a GCC/Clang extension. HighTec
 * tricore-elf-gcc supports it; Tasking ctc uses #pragma weak via a shim.
 * On toolchains without weak support, drop the attribute and override via
 * link-time selection instead.
 * ========================================================================= */
#if defined(__GNUC__) || defined(__clang__)
__attribute__((weak))
#endif
void Dem_NvM_Write_Cbk(Dem_EventIdType EventId, Dem_UdsStatusByteType NewUds)
{
    (void)EventId;
    (void)NewUds;
    /* Default: no NvM attached. Integrator override commits to fault memory. */
}

/* =========================================================================
 * Dem_Init
 * ========================================================================= */
void Dem_Init(const Dem_ConfigType *ConfigPtr)
{
    /* ConfigPtr == NULL is valid — EcuM's startup sequence still passes
     * NULL_PTR. Treat that as "use default sizes, no per-event metadata". */
    Dem_ConfigPtr = ConfigPtr;

    for (Dem_EventIdType i = 0u; i < (Dem_EventIdType)DEM_MAX_EVENTS_DEFAULT; i++) {
        /* Fresh ECU: TNCSLC + TNCTOC set (never-completed-yet), rest clear. */
        Dem_EventState[i].uds            = DEM_UDS_STATUS_TNCSLC | DEM_UDS_STATUS_TNCTOC;
        Dem_EventState[i].failCountCycle = 0u;
        Dem_EventState[i].agingCounter   = 0u;
    }

    for (Dem_OperationCycleIdType c = 0u; c < (Dem_OperationCycleIdType)DEM_MAX_CYCLES_DEFAULT; c++) {
        Dem_CycleState[c] = DEM_CYCLE_STATE_END;
    }

    Dem_Initialized = TRUE;
}

/* =========================================================================
 * Dem_SetEventStatus — R24-11 canonical entry point.
 *
 * The state-transition table (SWS_Dem_00524 subset):
 *   FAILED   : set TF | TFTOC | TFSLC; clear TNCTOC | TNCSLC;
 *              increment fail count; when >= FailedCyclesForConfirm set CDTC;
 *              always set PDTC.
 *   PASSED   : clear TF | TNCTOC | TNCSLC; reset fail count.
 *              (CDTC / PDTC stay set until aging-at-cycle-end clears them.)
 *   PREFAILED / PREPASSED: advisory only; touch TNCTOC | TNCSLC but do not
 *              modify TF / CDTC / PDTC.
 * ========================================================================= */
Std_ReturnType Dem_SetEventStatus(Dem_EventIdType EventId,
                                  Dem_EventStatusType EventStatus)
{
    if (Dem_Initialized == FALSE) {
        return E_NOT_OK;
    }
    if (EventId >= Dem_EventCapacity()) {
        return E_NOT_OK;
    }

    Dem_EventRuntimeType         *state = &Dem_EventState[EventId];
    const Dem_EventConfigType    *cfg   = Dem_GetEventConfig(EventId);
    const Dem_UdsStatusByteType   before = state->uds;

    switch (EventStatus) {
        case DEM_EVENT_STATUS_FAILED:
            state->uds |= (Dem_UdsStatusByteType)(
                DEM_UDS_STATUS_TF | DEM_UDS_STATUS_TFTOC |
                DEM_UDS_STATUS_TFSLC | DEM_UDS_STATUS_PDTC);
            state->uds &= (Dem_UdsStatusByteType)~DEM_UDS_STATUS_TNCTOC;
            state->uds &= (Dem_UdsStatusByteType)~DEM_UDS_STATUS_TNCSLC;
            /* CDTC escalation: enough FAILs inside one cycle → confirm. */
            if (state->failCountCycle < 0xFFu) {
                state->failCountCycle++;
            }
            {
                const uint8 confirmLimit = (cfg != NULL_PTR && cfg->FailedCyclesForConfirm > 0u)
                                         ? cfg->FailedCyclesForConfirm
                                         : 1u;
                if (state->failCountCycle >= confirmLimit) {
                    state->uds |= DEM_UDS_STATUS_CDTC;
                }
            }
            state->agingCounter = (cfg != NULL_PTR) ? cfg->AgingCycles : 0u;
            break;

        case DEM_EVENT_STATUS_PASSED:
            state->uds &= (Dem_UdsStatusByteType)~DEM_UDS_STATUS_TF;
            state->uds &= (Dem_UdsStatusByteType)~DEM_UDS_STATUS_TNCTOC;
            state->uds &= (Dem_UdsStatusByteType)~DEM_UDS_STATUS_TNCSLC;
            state->failCountCycle = 0u;
            /* CDTC / PDTC / TFTOC / TFSLC persist until cycle-end aging. */
            break;

        case DEM_EVENT_STATUS_PREPASSED:
        case DEM_EVENT_STATUS_PREFAILED:
            /* Advisory: observe that a test ran, but neither promote nor
             * demote the test-failed bit. This mirrors SWS_Dem_00644 — the
             * "pre" states are visibility, not commitments. */
            state->uds &= (Dem_UdsStatusByteType)~DEM_UDS_STATUS_TNCTOC;
            state->uds &= (Dem_UdsStatusByteType)~DEM_UDS_STATUS_TNCSLC;
            break;

        default:
            return E_NOT_OK;
    }

    /* Persist on any status-bit transition so a mid-cycle power loss still
     * captures the CDTC/PDTC bits. The callback is a no-op by default. */
    if (state->uds != before) {
        Dem_NvM_Write_Cbk(EventId, state->uds);
    }
    return E_OK;
}

/* =========================================================================
 * Dem_ReportErrorStatus — legacy 2-arg entry point.
 * ========================================================================= */
void Dem_ReportErrorStatus(Dem_EventIdType EventId, Dem_EventStatusType EventStatus)
{
    (void)Dem_SetEventStatus(EventId, EventStatus);
}

/* =========================================================================
 * Dem_GetEventStatus — legacy PASSED/FAILED view derived from the TF bit.
 * ========================================================================= */
Dem_EventStatusType Dem_GetEventStatus(Dem_EventIdType EventId)
{
    if (Dem_Initialized == FALSE || EventId >= Dem_EventCapacity()) {
        return DEM_EVENT_STATUS_PASSED;
    }
    return ((Dem_EventState[EventId].uds & DEM_UDS_STATUS_TF) != 0u)
         ? DEM_EVENT_STATUS_FAILED
         : DEM_EVENT_STATUS_PASSED;
}

/* =========================================================================
 * Dem_GetEventUdsStatus — expose the full status byte.
 * ========================================================================= */
Std_ReturnType Dem_GetEventUdsStatus(Dem_EventIdType EventId,
                                     Dem_UdsStatusByteType *UdsStatus)
{
    if (UdsStatus == NULL_PTR) {
        return E_NOT_OK;
    }
    if (Dem_Initialized == FALSE || EventId >= Dem_EventCapacity()) {
        *UdsStatus = 0u;
        return E_NOT_OK;
    }
    *UdsStatus = Dem_EventState[EventId].uds;
    return E_OK;
}

/* =========================================================================
 * Dem_GetDTCOfEvent — look up the DTC number from the config table.
 * ========================================================================= */
Std_ReturnType Dem_GetDTCOfEvent(Dem_EventIdType EventId,
                                 Dem_DTCKindType DTCKind,
                                 Dem_DTCType *DTCOfEvent)
{
    (void)DTCKind;    /* Phase 5a does not filter by emission-related DTCs. */
    if (DTCOfEvent == NULL_PTR) {
        return E_NOT_OK;
    }
    const Dem_EventConfigType *cfg = Dem_GetEventConfig(EventId);
    if (cfg == NULL_PTR) {
        *DTCOfEvent = 0u;
        return E_NOT_OK;
    }
    *DTCOfEvent = cfg->DTC;
    return E_OK;
}

/* =========================================================================
 * Dem_SetOperationCycleState — start / end an operation cycle.
 *
 * START: clear TFTOC + TNCTOC on every event mapped to this cycle, and
 *        reset the FAIL-count so confirmation accumulation restarts.
 * END  : age events that reported PASSED during the cycle. Each cycle-end
 *        with no FAIL this cycle decrements the aging counter; when it
 *        hits zero, clear CDTC/PDTC (the DTC healed).
 * ========================================================================= */
Std_ReturnType Dem_SetOperationCycleState(Dem_OperationCycleIdType CycleId,
                                          Dem_OperationCycleStateType CycleState)
{
    if (Dem_Initialized == FALSE) {
        return E_NOT_OK;
    }
    if (CycleId >= (Dem_OperationCycleIdType)DEM_MAX_CYCLES_DEFAULT) {
        return E_NOT_OK;
    }
    if (CycleState != DEM_CYCLE_STATE_START && CycleState != DEM_CYCLE_STATE_END) {
        return E_NOT_OK;
    }

    Dem_CycleState[CycleId] = CycleState;

    /* Walk events and apply the per-cycle transition. We iterate capacity
     * rather than "events mapped to this cycle" because the matcher on
     * cfg->CycleId handles the filter, and the loop body is a few bit ops. */
    for (Dem_EventIdType i = 0u; i < Dem_EventCapacity(); i++) {
        const Dem_EventConfigType *cfg = Dem_GetEventConfig(i);
        /* Events with no config default to cycle 0 so Mcu-style ad-hoc
         * event IDs still age on the primary operation cycle. */
        const Dem_OperationCycleIdType mappedCycle = (cfg != NULL_PTR) ? cfg->CycleId : 0u;
        if (mappedCycle != CycleId) {
            continue;
        }

        Dem_EventRuntimeType       *state = &Dem_EventState[i];
        const Dem_UdsStatusByteType before = state->uds;

        if (CycleState == DEM_CYCLE_STATE_START) {
            state->uds            &= (Dem_UdsStatusByteType)~DEM_UDS_STATUS_TFTOC;
            state->uds            |=  DEM_UDS_STATUS_TNCTOC;
            state->failCountCycle  = 0u;
        } else {
            /* CYCLE_END: heal if no FAIL happened this cycle and CDTC is set. */
            if (state->failCountCycle == 0u &&
                (state->uds & DEM_UDS_STATUS_CDTC) != 0u) {
                if (state->agingCounter > 0u) {
                    state->agingCounter--;
                }
                if (state->agingCounter == 0u) {
                    state->uds &= (Dem_UdsStatusByteType)~DEM_UDS_STATUS_CDTC;
                    state->uds &= (Dem_UdsStatusByteType)~DEM_UDS_STATUS_PDTC;
                }
            }
        }

        if (state->uds != before) {
            Dem_NvM_Write_Cbk(i, state->uds);
        }
    }
    return E_OK;
}

/**
 * @file Dem.h
 * @brief Diagnostic Event Manager — AUTOSAR Classic R24-11 subset
 *
 * Phase 5a elevation of the previous 32-slot stub into a structure that
 * actually tracks the pieces ASIL B diagnostics needs:
 *
 *   - UDS status byte per event (SWS_Dem_00001 — TF / TFTOC / PDTC / CDTC /
 *     TFSLC / TNCSLC / TNCTOC / WIR).
 *   - Operation-cycle start/end hook (SWS_Dem_00389). Cycle transitions clear
 *     the "this operation cycle" bits so per-cycle reporting works.
 *   - DTC number + severity per event. Dem_GetDTCOfEvent returns the
 *     3-byte ISO-14229 DTC integrators put in their tester log.
 *   - Aging counter that decrements every cycle-end where the event reported
 *     PASSED. When the counter hits zero the confirmed-DTC bits clear.
 *   - NvM persistence hook (Dem_NvM_Write_Cbk) that integrators override
 *     with real block writes. Default is a weak no-op so unit tests link
 *     without NvM present.
 *
 * Intentionally NOT in scope (Phase 5+):
 *   - DTC snapshot / extended data records.
 *   - Fault filter chains (CombinedEvent, DepGroup).
 *   - Enable conditions (DemOperationCycleRef auto-start logic).
 *
 * Backwards compatibility: every Phase 3/4 caller (EcuM_Init, Mcu adapter)
 * uses the legacy 3-function API (Dem_Init / Dem_ReportErrorStatus /
 * Dem_GetEventStatus). All three keep their old behaviour on top of the
 * new internal state.
 */

#ifndef DEM_H
#define DEM_H

#include "Std_Types.h"

/* ---- module identification ----------------------------------------------- */
#define DEM_MODULE_ID           54u
#define DEM_VENDOR_ID           1u

/* ---- API service IDs (for DET reporting) --------------------------------- */
#define DEM_INIT_API_ID                     0x00u
#define DEM_REPORT_ERROR_STATUS_API_ID      0x0Fu
#define DEM_SET_EVENT_STATUS_API_ID         0x32u
#define DEM_GET_EVENT_STATUS_API_ID         0x17u
#define DEM_GET_EVENT_UDS_STATUS_API_ID     0x3Bu
#define DEM_GET_DTC_OF_EVENT_API_ID         0x1Bu
#define DEM_SET_OP_CYCLE_STATE_API_ID       0x18u

/* ---- DET error codes ----------------------------------------------------- */
#define DEM_E_UNINIT                        0x10u
#define DEM_E_PARAM_DATA                    0x13u
#define DEM_E_PARAM_CONFIG                  0x14u

/* =========================================================================
 * Types
 * ========================================================================= */

typedef uint16 Dem_EventIdType;
typedef uint8  Dem_EventStatusType;
typedef uint32 Dem_DTCType;             /* 24-bit DTC number encoded in uint32 */
typedef uint8  Dem_DTCSeverityType;
typedef uint8  Dem_OperationCycleIdType;
typedef uint8  Dem_OperationCycleStateType;
typedef uint8  Dem_DTCKindType;
typedef uint8  Dem_UdsStatusByteType;

/* ---- event status values (legacy + R24-11) ------------------------------ */
#define DEM_EVENT_STATUS_PASSED             0x00u
#define DEM_EVENT_STATUS_FAILED             0x01u
#define DEM_EVENT_STATUS_PREPASSED          0x02u
#define DEM_EVENT_STATUS_PREFAILED          0x03u

/* ---- UDS status byte bit masks (SWS_Dem_00001, ISO-14229-1) -------------- */
#define DEM_UDS_STATUS_TF                   0x01u  /* TestFailed */
#define DEM_UDS_STATUS_TFTOC                0x02u  /* TestFailedThisOperationCycle */
#define DEM_UDS_STATUS_PDTC                 0x04u  /* PendingDTC */
#define DEM_UDS_STATUS_CDTC                 0x08u  /* ConfirmedDTC */
#define DEM_UDS_STATUS_TNCSLC               0x10u  /* TestNotCompletedSinceLastClear */
#define DEM_UDS_STATUS_TFSLC                0x20u  /* TestFailedSinceLastClear */
#define DEM_UDS_STATUS_TNCTOC               0x40u  /* TestNotCompletedThisOperationCycle */
#define DEM_UDS_STATUS_WIR                  0x80u  /* WarningIndicatorRequested */

/* ---- operation cycle states --------------------------------------------- */
#define DEM_CYCLE_STATE_END                 0x00u
#define DEM_CYCLE_STATE_START               0x01u

/* ---- DTC kind (SWS_Dem_00946) ------------------------------------------- */
#define DEM_DTC_KIND_ALL_DTCS               0x01u
#define DEM_DTC_KIND_EMISSION_REL_DTCS      0x02u

/* ---- severity (SWS_Dem_00591) ------------------------------------------- */
#define DEM_SEVERITY_NO_SEVERITY            0x00u
#define DEM_SEVERITY_MAINTENANCE_ONLY       0x20u
#define DEM_SEVERITY_CHECK_AT_NEXT_HALT     0x40u
#define DEM_SEVERITY_CHECK_IMMEDIATELY      0x80u

/* =========================================================================
 * Config
 * ========================================================================= */

/**
 * Per-event configuration. An integrator provides a const array of these;
 * the Event ID is the array index (Dem_EventIdType).
 */
typedef struct {
    Dem_DTCType              DTC;            /* 24-bit ISO-14229 DTC number   */
    Dem_DTCSeverityType      Severity;       /* DEM_SEVERITY_*                */
    Dem_OperationCycleIdType CycleId;        /* which cycle ages this event   */
    uint8                    AgingCycles;    /* cycles of PASS to clear CDTC  */
    uint8                    FailedCyclesForConfirm; /* FAILs before CDTC */
} Dem_EventConfigType;

typedef struct {
    const Dem_EventConfigType *Events;
    Dem_EventIdType            EventCount;
    Dem_OperationCycleIdType   CycleCount;
} Dem_ConfigType;

/* =========================================================================
 * API
 * ========================================================================= */

void Dem_Init(const Dem_ConfigType *ConfigPtr);

/* Legacy (Phase 2-era) — still used by the Mcu MCAL adapter. Forwards to
 * Dem_SetEventStatus so the UDS status byte stays coherent. */
void Dem_ReportErrorStatus(Dem_EventIdType EventId, Dem_EventStatusType EventStatus);

/* R24-11 canonical (SWS_Dem_00558). */
Std_ReturnType Dem_SetEventStatus(Dem_EventIdType EventId,
                                  Dem_EventStatusType EventStatus);

Dem_EventStatusType Dem_GetEventStatus(Dem_EventIdType EventId);

Std_ReturnType Dem_GetEventUdsStatus(Dem_EventIdType EventId,
                                     Dem_UdsStatusByteType *UdsStatus);

Std_ReturnType Dem_GetDTCOfEvent(Dem_EventIdType EventId,
                                 Dem_DTCKindType DTCKind,
                                 Dem_DTCType *DTCOfEvent);

Std_ReturnType Dem_SetOperationCycleState(Dem_OperationCycleIdType CycleId,
                                          Dem_OperationCycleStateType CycleState);

/* =========================================================================
 * NvM persistence hook (weak — integrator overrides with real NvM calls)
 *
 * The default implementation is a no-op. Integrators with NvM link a strong
 * symbol that copies the event state array to a dedicated NvM block. The
 * hook fires on every UDS-status transition that changes CDTC (confirmed).
 * ========================================================================= */
void Dem_NvM_Write_Cbk(Dem_EventIdType EventId, Dem_UdsStatusByteType NewUds);

#endif /* DEM_H */

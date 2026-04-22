/**
 * @file Can_iLLD_Adapter.c
 * @brief CAN MCAL iLLD adapter for TC377 MCMCAN (Bosch M_CAN IP).
 *
 * Implements the Can_Arch.h API using Infineon iLLD V1.21.0.
 * All IfxCan_* types and handles are static to this translation unit —
 * none leak through Can_iLLD_Adapter.h or Can_Arch.h.
 *
 * Hardware target: HITEX KIT_A2G_TC377_5V_TRB_S
 *   CAN0 node 0 — TX: P20.8 (ALT1), RX: P20.7 (input)
 *   Transceiver:  TLE9251 — STB pin is board-specific; see CAN0_TLE9251_STB_* below.
 *
 * Bus-off notification chain: iLLD ISR → CanIf_ControllerBusOff (not CanSM directly).
 * CanSM is notified by CanIf after CanIf_ControllerBusOff.
 *
 * Bit timing (80 MHz fCAN) — SAFETY-RELEVANT parameter (ISO 26262 Part 6):
 *   Nominal 500 kbps : BRP=0, NTSEG1=126, NTSEG2=31, NSJW=15  (SP=80%)
 *   Data    2 Mbps   : BRP=0, DTSEG1=30,  DTSEG2=7,  DSJW=7   (SP=80%)
 *   Any change requires re-verification of CAN network timing (CAN_TS_001).
 *   Prescaler=0 in Can_Cfg.c means iLLD computes NBTP/DBTP from BaudRate kbps.
 */

/* ---- iLLD headers (external dependency, not redistributed) --------------- */
#include "IfxCan_Can.h"          /* iLLD CAN driver                           */
#include "IfxSrc.h"              /* Service Request Control (interrupt routing) */
#include "IfxCan_PinMap.h"       /* TC377 pin alternate-function definitions    */
#include "IfxPort.h"             /* GPIO control for TLE9251 STB pin            */

/* ---- AUTOSAR / project headers ------------------------------------------- */
#include "Can_iLLD_Adapter.h"
#include "Det.h"

/* CanIf callbacks — registered at runtime by CanIf_Init via Can_RegisterCallbacks().
 * Indirect dispatch avoids including CanIf.h (which pulls old Can.h → type clash).
 * Phase 3: introduce Can_Cbk.h seam + R24-11 CanIf_RxIndication signature. */
static Can_RxIndicationFuncType             Can_iLLD_RxCb     = NULL_PTR;
static Can_TxConfirmationFuncType           Can_iLLD_TxCb     = NULL_PTR;
static Can_ControllerBusOffFuncType         Can_iLLD_BusOffCb = NULL_PTR;
static Can_ControllerModeIndicationFuncType Can_iLLD_ModeCb   = NULL_PTR;

/* =========================================================================
 * Board-specific pin assignments — edit per physical schematic
 * TC377 TriBoard (HITEX KIT_A2G_TC377_5V_TRB_S):
 *   CAN0 TX  = P20.8  (alternate function 1)
 *   CAN0 RX  = P20.7  (input, pull-up)
 *   TLE9251 STB = not routed to a dedicated GPIO on the standard TriBoard
 *                 The transceiver is always active in normal mode.
 *                 If STB is brought out on your variant, define below.
 * ========================================================================= */
#define CAN0_TLE9251_STB_ENABLED    STD_OFF   /* set STD_ON + fill pin if wired */
#if (CAN0_TLE9251_STB_ENABLED == STD_ON)
#define CAN0_TLE9251_STB_PORT       (&MODULE_P20)
#define CAN0_TLE9251_STB_PIN        (6u)
#endif

/* =========================================================================
 * Module-private state
 * All IfxCan_* objects live here — none escape to the header.
 * ========================================================================= */

typedef struct {
    IfxCan_Can        module;       /* iLLD module handle (CAN0)              */
    IfxCan_Can_Node   node;         /* iLLD node handle (CAN0 node 0)         */
    Can_ControllerStateType state;  /* current AUTOSAR controller state       */
    PduIdType  txPduHandle[CAN_ILLD_TX_BUFFERS]; /* pending Tx PDU IDs       */
    boolean    txPduValid[CAN_ILLD_TX_BUFFERS];  /* TRUE = buffer occupied    */
    uint8      intDisableNest;      /* Can_DisableControllerInterrupt counter */
} Can_iLLD_ControllerType;

static Can_iLLD_ControllerType  Can_iLLD_Ctrl[CAN_ILLD_MAX_CONTROLLERS];
static const Can_ConfigType    *Can_iLLD_ConfigPtr = NULL_PTR;
static boolean                  Can_iLLD_Initialized = FALSE;

/* =========================================================================
 * Can_RegisterCallbacks
 * Called by CanIf_Init to wire the upper-layer notification functions.
 * ========================================================================= */
void Can_RegisterCallbacks(Can_RxIndicationFuncType         RxCb,
                           Can_TxConfirmationFuncType       TxCb,
                           Can_ControllerBusOffFuncType     BusOffCb,
                           Can_ControllerModeIndicationFuncType ModeCb)
{
    Can_iLLD_RxCb     = RxCb;
    Can_iLLD_TxCb     = TxCb;
    Can_iLLD_BusOffCb = BusOffCb;
    Can_iLLD_ModeCb   = ModeCb;
}

/* =========================================================================
 * Internal helpers
 * ========================================================================= */

/* DLC table: AUTOSAR length (0-64) → M_CAN DLC field (0-15) */
static uint8 Can_iLLD_LenToDlc(uint8 len)
{
    if (len <= 8u)  { return len; }
    if (len <= 12u) { return 9u; }
    if (len <= 16u) { return 10u; }
    if (len <= 20u) { return 11u; }
    if (len <= 24u) { return 12u; }
    if (len <= 32u) { return 13u; }
    if (len <= 48u) { return 14u; }
    return 15u;
}

/* DLC field → number of bytes (rounds up to FD length boundary) */
static uint8 Can_iLLD_DlcToLen(uint8 dlc)
{
    static const uint8 dlcMap[16] =
        { 0, 1, 2, 3, 4, 5, 6, 7, 8, 12, 16, 20, 24, 32, 48, 64 };
    return (dlc < 16u) ? dlcMap[dlc] : 64u;
}

/* =========================================================================
 * Can_Init
 * SWS: initialises the CAN driver and all configured controllers.
 * ========================================================================= */
void Can_Init(const Can_ConfigType *ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        Det_ReportError(CAN_MODULE_ID, 0u, CAN_INIT_API_ID, CAN_E_PARAM_POINTER);
        return;
    }
    if (ConfigPtr->ControllerCount > CAN_ILLD_MAX_CONTROLLERS) {
        Det_ReportError(CAN_MODULE_ID, 0u, CAN_INIT_API_ID, CAN_E_PARAM_CONTROLLER);
        return;
    }

    Can_iLLD_ConfigPtr = ConfigPtr;

    /* ---- initialise iLLD CAN0 module ------------------------------------ */
    IfxCan_Can_Config modCfg;
    IfxCan_Can_initModuleConfig(&modCfg, &MODULE_CAN0);
    IfxCan_Can_initModule(&Can_iLLD_Ctrl[0].module, &modCfg);

    /* ---- initialise each configured controller (currently only one) ----- */
    for (uint8 ctrl = 0u; ctrl < ConfigPtr->ControllerCount; ctrl++) {
        const Can_ControllerConfigType *cc = &ConfigPtr->ControllerConfig[ctrl];
        Can_iLLD_ControllerType        *st = &Can_iLLD_Ctrl[ctrl];

        /* Zero Tx tracking state */
        for (uint8 i = 0u; i < CAN_ILLD_TX_BUFFERS; i++) {
            st->txPduValid[i]  = FALSE;
            st->txPduHandle[i] = 0u;
        }
        st->intDisableNest = 0u;
        st->state          = CAN_CS_STOPPED;

        /* ---- iLLD node configuration ------------------------------------ */
        IfxCan_Can_NodeConfig nodeCfg;
        IfxCan_Can_initNodeConfig(&nodeCfg, &st->module);

        /* Select CAN0 node 0 */
        nodeCfg.nodeId = IfxCan_NodeId_0;

        /* ---- Nominal bit timing (e.g. 500 kbps at 80 MHz fCAN) ----------
         * NBTP fields: BRP (0-511), NTSEG1 (1-255), NTSEG2 (1-127), NSJW (1-127)
         * The iLLD node config exposes these through the rxPin/txPin + timing
         * sub-structs. Timing is set via the baudRate fields in nodeCfg.
         *
         * iLLD uses Hz values internally and computes NBTP/DBTP.
         * We pass the values from the AUTOSAR config directly so the integrator
         * controls the exact register values via the generated configuration. */
        nodeCfg.baudRate.baudrate    = (uint32)cc->Nominal.BaudRate * 1000u;
        nodeCfg.baudRate.samplePoint = 8000u; /* 80.00% in units of 0.01% */
        nodeCfg.baudRate.syncJumpWidth = (uint32)cc->Nominal.SyncJumpWidth;

        if (cc->CanFdEnabled == TRUE) {
            nodeCfg.fdConfig.baudRate    = (uint32)cc->Data.BaudRate * 1000u;
            nodeCfg.fdConfig.samplePoint = 8000u;
            nodeCfg.fdConfig.syncJumpWidth = (uint32)cc->Data.SyncJumpWidth;
        }

        /* ---- FD mode flags ---------------------------------------------- */
        nodeCfg.fdConfig.enabled          = (boolean)cc->CanFdEnabled;
        nodeCfg.fdConfig.txBitRateSwitchEnabled = (boolean)cc->CanFdBitRateSwitch;

        /* ---- Pin mux — TC377 TriBoard CAN0 ------------------------------- */
        /* P20.8 = TX alt1, P20.7 = RX (iLLD PinMap symbols) */
        static const IfxCan_Can_Pins can0Pins = {
            &IfxCan0_TXD0_P20_8_OUT,
            IfxPort_OutputMode_pushPull,
            &IfxCan0_RXD0_P20_7_IN,
            IfxPort_InputMode_pullUp,
            IfxPort_PadDriver_cmosAutomotiveSpeed1
        };
        nodeCfg.pins = (IfxCan_Can_Pins *)&can0Pins;

        /* ---- Message RAM layout ----------------------------------------- */
        /* Tx: CAN_ILLD_TX_BUFFERS (=4) dedicated buffers, no Tx FIFO/queue.
         * 4 slots chosen to match the CanIf HTH table (one HTH per PDU class).
         * Phase 3: increase to 8 if Tp segmentation adds concurrent frames. */
        nodeCfg.messageRAM.txBuffersStartAddress    = 0u;    /* offset in RAM */
        nodeCfg.messageRAM.txFifoQueueStartAddress  =
            nodeCfg.messageRAM.txBuffersStartAddress +
            (CAN_ILLD_TX_BUFFERS * (uint32)(cc->CanFdEnabled ? 72u : 16u));
        nodeCfg.messageRAM.txBuffers      = CAN_ILLD_TX_BUFFERS;
        nodeCfg.messageRAM.txFifoQueueSize = 0u;
        nodeCfg.messageRAM.txBufferDataFieldSize =
            (cc->CanFdEnabled == TRUE) ? IfxCan_DataFieldSize_64 : IfxCan_DataFieldSize_8;

        /* Rx FIFO0: starts after Tx dedicated buffers (no Tx FIFO in use). */
        nodeCfg.messageRAM.rxFifo0StartAddress =
            nodeCfg.messageRAM.txBuffersStartAddress +
            (CAN_ILLD_TX_BUFFERS * (uint32)(cc->CanFdEnabled ? 72u : 16u));
        nodeCfg.messageRAM.rxFifo0Size          = CAN_ILLD_RXF0_ELEMENTS;
        nodeCfg.messageRAM.rxFifo0DataFieldSize =
            (cc->CanFdEnabled == TRUE) ? IfxCan_DataFieldSize_64 : IfxCan_DataFieldSize_8;
        nodeCfg.messageRAM.rxFifo0OperatingMode = IfxCan_RxFifoMode_blocking;

        /* ---- Interrupt routing — CAN0 node 0 IR0 → SRC → CPU0 ---------- */
        nodeCfg.interruptConfig.rxFifo0NewMessageEnabled     = TRUE;
        nodeCfg.interruptConfig.rxFifo0WatermarkEnabled      = FALSE;
        nodeCfg.interruptConfig.transmissionCompletedEnabled  = TRUE;
        nodeCfg.interruptConfig.busOffStatusEnabled           = TRUE;

        /* Route all to interrupt line 0, priority 50 on CPU0 */
        nodeCfg.interruptConfig.rxFifo0NewMessage.priority    = 50u;
        nodeCfg.interruptConfig.rxFifo0NewMessage.provider    = IfxSrc_Tos_cpu0;
        nodeCfg.interruptConfig.rxFifo0NewMessage.typeOfService = IfxSrc_Tos_cpu0;

        nodeCfg.interruptConfig.transmissionCompleted.priority   = 50u;
        nodeCfg.interruptConfig.transmissionCompleted.provider   = IfxSrc_Tos_cpu0;
        nodeCfg.interruptConfig.transmissionCompleted.typeOfService = IfxSrc_Tos_cpu0;

        nodeCfg.interruptConfig.busOffStatus.priority            = 51u;
        nodeCfg.interruptConfig.busOffStatus.provider            = IfxSrc_Tos_cpu0;
        nodeCfg.interruptConfig.busOffStatus.typeOfService        = IfxSrc_Tos_cpu0;

        IfxCan_Can_initNode(&st->node, &nodeCfg);

        /* ---- TLE9251 transceiver — assert active (STB = LOW) ------------ */
#if (CAN0_TLE9251_STB_ENABLED == STD_ON)
        IfxPort_setPinModeOutput(CAN0_TLE9251_STB_PORT, CAN0_TLE9251_STB_PIN,
                                 IfxPort_OutputMode_pushPull,
                                 IfxPort_OutputIdx_general);
        IfxPort_setPinLow(CAN0_TLE9251_STB_PORT, CAN0_TLE9251_STB_PIN);
#endif
    }

    Can_iLLD_Initialized = TRUE;
}

/* =========================================================================
 * Can_SetControllerMode
 * SWS: state machine transitions.  Node operational only in CAN_CS_STARTED.
 * ========================================================================= */
Std_ReturnType Can_SetControllerMode(uint8 ControllerId,
                                     Can_ControllerStateType Transition)
{
    if (Can_iLLD_Initialized == FALSE) {
        Det_ReportError(CAN_MODULE_ID, ControllerId,
                        CAN_SET_CONTROLLER_MODE_API_ID, CAN_E_UNINIT);
        return E_NOT_OK;
    }
    if (ControllerId >= CAN_ILLD_MAX_CONTROLLERS) {
        Det_ReportError(CAN_MODULE_ID, ControllerId,
                        CAN_SET_CONTROLLER_MODE_API_ID, CAN_E_PARAM_CONTROLLER);
        return E_NOT_OK;
    }

    Can_iLLD_ControllerType *st = &Can_iLLD_Ctrl[ControllerId];
    Std_ReturnType ret = E_OK;

    switch (Transition) {
        case CAN_CS_STARTED:
            if (st->state != CAN_CS_STOPPED) {
                Det_ReportError(CAN_MODULE_ID, ControllerId,
                                CAN_SET_CONTROLLER_MODE_API_ID, CAN_E_TRANSITION);
                return E_NOT_OK;
            }
            /* Clear CCCR.INIT to start the node (iLLD wrapper) */
            IfxCan_Can_setNodeOperationalMode(&st->node, IfxCan_NodeOperatingMode_normal);
            st->state = CAN_CS_STARTED;
            break;

        case CAN_CS_STOPPED:
            if (st->state != CAN_CS_STARTED && st->state != CAN_CS_SLEEP) {
                Det_ReportError(CAN_MODULE_ID, ControllerId,
                                CAN_SET_CONTROLLER_MODE_API_ID, CAN_E_TRANSITION);
                return E_NOT_OK;
            }
            /* Set CCCR.INIT: put node into init mode (bus inactive) */
            IfxCan_Can_setNodeOperationalMode(&st->node, IfxCan_NodeOperatingMode_initialisation);
            st->state = CAN_CS_STOPPED;
            break;

        case CAN_CS_SLEEP:
            if (st->state != CAN_CS_STOPPED) {
                Det_ReportError(CAN_MODULE_ID, ControllerId,
                                CAN_SET_CONTROLLER_MODE_API_ID, CAN_E_TRANSITION);
                return E_NOT_OK;
            }
            /* Put node in init mode and assert TLE9251 STB (standby) */
            IfxCan_Can_setNodeOperationalMode(&st->node, IfxCan_NodeOperatingMode_initialisation);
#if (CAN0_TLE9251_STB_ENABLED == STD_ON)
            IfxPort_setPinHigh(CAN0_TLE9251_STB_PORT, CAN0_TLE9251_STB_PIN);
#endif
            st->state = CAN_CS_SLEEP;
            break;

        default:
            Det_ReportError(CAN_MODULE_ID, ControllerId,
                            CAN_SET_CONTROLLER_MODE_API_ID, CAN_E_TRANSITION);
            return E_NOT_OK;
    }

    if (ret == E_OK) {
        if (Can_iLLD_ModeCb != NULL_PTR) {
            Can_iLLD_ModeCb(ControllerId, (uint8)st->state);
        }
    }
    return ret;
}

/* =========================================================================
 * Can_GetControllerMode
 * ========================================================================= */
Std_ReturnType Can_GetControllerMode(uint8 ControllerId,
                                     Can_ControllerStateType *ControllerModePtr)
{
    if (ControllerModePtr == NULL_PTR) {
        Det_ReportError(CAN_MODULE_ID, ControllerId,
                        CAN_GET_CONTROLLER_STATE_API_ID, CAN_E_PARAM_POINTER);
        return E_NOT_OK;
    }
    if (ControllerId >= CAN_ILLD_MAX_CONTROLLERS) {
        Det_ReportError(CAN_MODULE_ID, ControllerId,
                        CAN_GET_CONTROLLER_STATE_API_ID, CAN_E_PARAM_CONTROLLER);
        return E_NOT_OK;
    }
    *ControllerModePtr = Can_iLLD_Ctrl[ControllerId].state;
    return E_OK;
}

/* =========================================================================
 * Can_GetControllerErrorState
 * Reads ECR (Error Counter Register) from the M_CAN node via iLLD.
 * ========================================================================= */
Std_ReturnType Can_GetControllerErrorState(uint8 ControllerId,
                                           Can_ErrorStateType *ErrorStatePtr)
{
    if (ErrorStatePtr == NULL_PTR) {
        Det_ReportError(CAN_MODULE_ID, ControllerId,
                        CAN_GET_CONTROLLER_ERROR_STATE_API_ID, CAN_E_PARAM_POINTER);
        return E_NOT_OK;
    }
    if (ControllerId >= CAN_ILLD_MAX_CONTROLLERS) {
        Det_ReportError(CAN_MODULE_ID, ControllerId,
                        CAN_GET_CONTROLLER_ERROR_STATE_API_ID, CAN_E_PARAM_CONTROLLER);
        return E_NOT_OK;
    }

    /* Read Protocol Status Register (PSR) — BO and EP bits */
    Ifx_CAN_N_PSR psr = IfxCan_Can_getNodeProtocolStatus(&Can_iLLD_Ctrl[ControllerId].node);

    if (psr.B.BO != 0u) {
        *ErrorStatePtr = CAN_ERRORSTATE_BUSOFF;
    } else if (psr.B.EP != 0u) {
        *ErrorStatePtr = CAN_ERRORSTATE_PASSIVE;
    } else {
        *ErrorStatePtr = CAN_ERRORSTATE_ACTIVE;
    }
    return E_OK;
}

/* =========================================================================
 * Can_GetControllerRxErrorCounter / Can_GetControllerTxErrorCounter
 * ========================================================================= */
Std_ReturnType Can_GetControllerRxErrorCounter(uint8 ControllerId,
                                               uint8 *RxErrorCounterPtr)
{
    if (RxErrorCounterPtr == NULL_PTR || ControllerId >= CAN_ILLD_MAX_CONTROLLERS) {
        return E_NOT_OK;
    }
    Ifx_CAN_N_ECR ecr = IfxCan_Can_getNodeErrorCounters(&Can_iLLD_Ctrl[ControllerId].node);
    *RxErrorCounterPtr = (uint8)ecr.B.REC;
    return E_OK;
}

Std_ReturnType Can_GetControllerTxErrorCounter(uint8 ControllerId,
                                               uint8 *TxErrorCounterPtr)
{
    if (TxErrorCounterPtr == NULL_PTR || ControllerId >= CAN_ILLD_MAX_CONTROLLERS) {
        return E_NOT_OK;
    }
    Ifx_CAN_N_ECR ecr = IfxCan_Can_getNodeErrorCounters(&Can_iLLD_Ctrl[ControllerId].node);
    *TxErrorCounterPtr = (uint8)ecr.B.TEC;
    return E_OK;
}

/* =========================================================================
 * Can_Write
 * Places one frame into a free dedicated Tx buffer and triggers transmission.
 * Hth encodes: bits[7:4] = controller id, bits[3:0] = buffer index hint (ignored).
 * ========================================================================= */
Std_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType *PduPtr)
{
    (void)Hth;

    if (PduPtr == NULL_PTR) {
        Det_ReportError(CAN_MODULE_ID, 0u, CAN_WRITE_API_ID, CAN_E_PARAM_POINTER);
        return E_NOT_OK;
    }
    if (Can_iLLD_Initialized == FALSE) {
        Det_ReportError(CAN_MODULE_ID, 0u, CAN_WRITE_API_ID, CAN_E_UNINIT);
        return E_NOT_OK;
    }
    if (PduPtr->length > 64u) {
        Det_ReportError(CAN_MODULE_ID, 0u, CAN_WRITE_API_ID, CAN_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    /* Controller 0 only in Phase 2 */
    Can_iLLD_ControllerType *st = &Can_iLLD_Ctrl[0u];

    if (st->state != CAN_CS_STARTED) {
        return E_NOT_OK;
    }

    /* Find a free Tx buffer slot */
    uint8 bufIdx = 0xFFu;
    for (uint8 i = 0u; i < CAN_ILLD_TX_BUFFERS; i++) {
        if (st->txPduValid[i] == FALSE) {
            bufIdx = i;
            break;
        }
    }
    if (bufIdx == 0xFFu) {
        return CAN_BUSY;    /* all buffers occupied */
    }

    /* Build iLLD message header */
    IfxCan_Can_Message txMsg;
    IfxCan_Can_initMessage(&txMsg);

    /* CAN id: bit 31 = extended frame indicator in AUTOSAR convention */
    if ((PduPtr->id & 0x80000000UL) != 0u) {
        txMsg.messageId       = PduPtr->id & 0x1FFFFFFFUL;
        txMsg.messageIdLength = IfxCan_MessageIdLength_extended;
    } else {
        txMsg.messageId       = PduPtr->id & 0x7FFu;
        txMsg.messageIdLength = IfxCan_MessageIdLength_standard;
    }

    txMsg.dataLengthCode = Can_iLLD_LenToDlc(PduPtr->length);
    txMsg.bufferNumber   = (uint32)bufIdx;

    /* FD mode if CanFd bit set in PduPtr->id (bit 30) */
    if ((PduPtr->id & 0x40000000UL) != 0u) {
        txMsg.frameMode = IfxCan_FrameMode_fdLong;
    } else {
        txMsg.frameMode = IfxCan_FrameMode_standard;
    }

    /* Copy payload into uint32-aligned staging buffer.
     * Zero-init: iLLD transmits the full DLC-rounded length (e.g. 12 bytes
     * for length=9 in FD), so trailing bytes must be deterministic. */
    uint32 txData[16] = {0u};
    uint8 *dst = (uint8 *)txData;
    for (uint8 i = 0u; i < PduPtr->length; i++) {
        dst[i] = PduPtr->sdu[i];
    }

    IfxCan_Status status = IfxCan_Can_sendMessage(&st->node, &txMsg, txData);
    if (status != IfxCan_Status_ok) {
        return E_NOT_OK;
    }

    /* Record pending handle — TxConfirmation fires from ISR or MainFunction_Write */
    st->txPduHandle[bufIdx] = PduPtr->swPduHandle;
    st->txPduValid[bufIdx]  = TRUE;

    return E_OK;
}

/* =========================================================================
 * Can_DisableControllerInterrupt / Can_EnableControllerInterrupt
 * SWS: nesting counter — enable re-enables only when count reaches zero.
 * ========================================================================= */
void Can_DisableControllerInterrupt(uint8 ControllerId)
{
    if (ControllerId >= CAN_ILLD_MAX_CONTROLLERS) { return; }
    Can_iLLD_ControllerType *st = &Can_iLLD_Ctrl[ControllerId];
    if (st->intDisableNest == 0u) {
        IfxCan_Can_disableNodeInterrupts(&st->node);
    }
    st->intDisableNest++;
}

void Can_EnableControllerInterrupt(uint8 ControllerId)
{
    if (ControllerId >= CAN_ILLD_MAX_CONTROLLERS) { return; }
    Can_iLLD_ControllerType *st = &Can_iLLD_Ctrl[ControllerId];
    if (st->intDisableNest > 0u) {
        st->intDisableNest--;
    }
    if (st->intDisableNest == 0u) {
        IfxCan_Can_enableNodeInterrupts(&st->node);
    }
}

/* =========================================================================
 * Can_CheckWakeup — wakeup not supported in Phase 2 (no TLE9251 WU routing)
 * ========================================================================= */
boolean Can_CheckWakeup(uint8 ControllerId)
{
    (void)ControllerId;
    return FALSE;
}

/* =========================================================================
 * Can_GetVersionInfo
 * ========================================================================= */
void Can_GetVersionInfo(Std_VersionInfoType *versioninfo)
{
    if (versioninfo != NULL_PTR) {
        versioninfo->vendorID         = CAN_VENDOR_ID;
        versioninfo->moduleID         = CAN_MODULE_ID;
        versioninfo->sw_major_version = CAN_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = CAN_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = CAN_SW_PATCH_VERSION;
    }
}

/* =========================================================================
 * Can_MainFunction_Read
 * Polls Rx FIFO0 for new messages. Called by SchM at OS task rate.
 * Also called from Can_IsrHandler in interrupt-driven mode.
 * ========================================================================= */
void Can_MainFunction_Read(void)
{
    if (Can_iLLD_Initialized == FALSE) { return; }

    Can_iLLD_ControllerType *st = &Can_iLLD_Ctrl[0u];
    if (st->state != CAN_CS_STARTED) { return; }

    IfxCan_Can_Message rxMsg;
    uint32 rxData[16];   /* 64 bytes */

    while (IfxCan_Can_isNewMessageAvailable(&st->node) == TRUE) {
        IfxCan_Can_initMessage(&rxMsg);
        IfxCan_Status rxStatus = IfxCan_Can_readMessage(&st->node, &rxMsg, rxData);

        if (rxStatus != IfxCan_Status_ok) {
            break;
        }

        /* Build AUTOSAR hardware mailbox descriptor */
        Can_HwType mailbox;
        mailbox.ControllerId = 0u;
        mailbox.Hoh          = 0u;   /* HRH 0 = FIFO0 on controller 0 */

        if (rxMsg.messageIdLength == IfxCan_MessageIdLength_extended) {
            mailbox.CanId = rxMsg.messageId | 0x80000000UL;
        } else {
            mailbox.CanId = rxMsg.messageId;
        }

        mailbox.length = Can_iLLD_DlcToLen((uint8)rxMsg.dataLengthCode);
        mailbox.sdu    = (const uint8 *)rxData;

        if (Can_iLLD_RxCb != NULL_PTR) {
            Can_iLLD_RxCb(0u /*Hth*/, &mailbox);
        }
    }
}

/* =========================================================================
 * Can_MainFunction_Write
 * Polls Tx Complete flags and fires TxConfirmation for completed buffers.
 * ========================================================================= */
void Can_MainFunction_Write(void)
{
    if (Can_iLLD_Initialized == FALSE) { return; }

    Can_iLLD_ControllerType *st = &Can_iLLD_Ctrl[0u];
    if (st->state != CAN_CS_STARTED) { return; }

    for (uint8 i = 0u; i < CAN_ILLD_TX_BUFFERS; i++) {
        if (st->txPduValid[i] == TRUE) {
            if (IfxCan_Can_isTransmissionCompleted(&st->node, (IfxCan_Can_TxBufferIndex)i) == TRUE) {
                PduIdType handle = st->txPduHandle[i];
                st->txPduValid[i] = FALSE;
                if (Can_iLLD_TxCb != NULL_PTR) {
                    Can_iLLD_TxCb(handle);
                }
            }
        }
    }
}

/* =========================================================================
 * Can_MainFunction_BusOff
 * Checks bus-off status. Called by SchM if interrupt-based notification is
 * not available. In normal operation the ISR fires faster.
 * ========================================================================= */
void Can_MainFunction_BusOff(void)
{
    if (Can_iLLD_Initialized == FALSE) { return; }

    Can_iLLD_ControllerType *st = &Can_iLLD_Ctrl[0u];
    if (st->state != CAN_CS_STARTED) { return; }

    Ifx_CAN_N_PSR psr = IfxCan_Can_getNodeProtocolStatus(&st->node);
    if (psr.B.BO != 0u) {
        st->state = CAN_CS_STOPPED;
        if (Can_iLLD_BusOffCb != NULL_PTR) {
            Can_iLLD_BusOffCb(0u);
        }
    }
}

/* =========================================================================
 * Can_MainFunction_Mode
 * Polls mode transition completion (e.g. CCCR.INIT cleared after write).
 * In iLLD-driven flows the init sequence is synchronous, so this is mostly
 * a no-op in normal operation.
 * ========================================================================= */
void Can_MainFunction_Mode(void)
{
    /* Synchronous init in iLLD: transitions complete before Can_SetControllerMode
     * returns. No deferred mode confirmation needed. */
}

/* =========================================================================
 * Can_IsrHandler
 * Entry point for MCMCAN SRC interrupt. Handles Rx, Tx, and Bus-off events
 * in a single ISR to minimise SRC table entries.
 *
 * The compiler-ISR wrapper (IFX_INTERRUPT macro) must be defined in a
 * separate file or the BSP startup table, pointing here.
 * Example:
 *   IFX_INTERRUPT(Can0_IsrRxTxBusOff, 0, 50)
 *   { Can_IsrHandler(0u); }
 * ========================================================================= */
void Can_IsrHandler(uint8 ControllerId)
{
    if (ControllerId >= CAN_ILLD_MAX_CONTROLLERS) { return; }

    Can_iLLD_ControllerType *st = &Can_iLLD_Ctrl[ControllerId];

    /* Read and clear interrupt register */
    Ifx_CAN_N_IR ir = IfxCan_Can_getAndClearNodeInterruptStatus(&st->node);

    /* Bus-off: notify upper layer, set state to STOPPED */
    if (ir.B.BO != 0u) {
        st->state = CAN_CS_STOPPED;
        if (Can_iLLD_BusOffCb != NULL_PTR) {
            Can_iLLD_BusOffCb(ControllerId);
        }
    }

    /* Rx FIFO0 message lost — overrun, silently dropped by HW */
    if (ir.B.RF0L != 0u) {
        Det_ReportError(CAN_MODULE_ID, ControllerId,
                        CAN_MAIN_FUNCTION_READ_API_ID, CAN_E_DATALOST);
    }

    /* Rx FIFO0 full — next message will be dropped (blocking mode) */
    if (ir.B.RF0F != 0u) {
        Det_ReportError(CAN_MODULE_ID, ControllerId,
                        CAN_MAIN_FUNCTION_READ_API_ID, CAN_E_DATALOST);
    }

    /* Message RAM access failure — hardware or config error */
    if (ir.B.MRAF != 0u) {
        Det_ReportError(CAN_MODULE_ID, ControllerId,
                        CAN_MAIN_FUNCTION_READ_API_ID, CAN_E_TIMEOUT);
    }

    /* Rx: drain FIFO0 on new message */
    if (ir.B.RF0N != 0u) {
        Can_MainFunction_Read();
    }

    /* Tx: scan for completed transmissions */
    if (ir.B.TC != 0u) {
        Can_MainFunction_Write();
    }
}

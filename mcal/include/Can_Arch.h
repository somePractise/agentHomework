/**
 * @file Can_Arch.h
 * @brief CAN MCAL API seam — canonical type and function contract.
 *
 * Both the iLLD adapter (mcal/TC3xx/Can/Can_iLLD_Adapter.c) and any future
 * in-house M_CAN backend implement every signature declared here.
 * BSW modules (CanIf, BswM) include THIS header only, never a backend header.
 *
 * Design rules (ADR-001):
 *  - No iLLD types cross this boundary. IfxCan_* stay inside the adapter .c.
 *  - Only Std_Types.h types at the API boundary.
 *  - The adapter holds iLLD handles as static module state, never exposed here.
 */

#ifndef CAN_ARCH_H
#define CAN_ARCH_H

#include "Std_Types.h"

/* ---- forward declarations ------------------------------------------------ */
#ifndef PDU_ID_TYPE_DEFINED
#define PDU_ID_TYPE_DEFINED
typedef uint16 PduIdType;
#endif

/* ---- module identification ----------------------------------------------- */
#define CAN_VENDOR_ID           1u
#define CAN_MODULE_ID           80u
#define CAN_SW_MAJOR_VERSION    1u
#define CAN_SW_MINOR_VERSION    0u
#define CAN_SW_PATCH_VERSION    0u

/* ---- API service IDs ----------------------------------------------------- */
#define CAN_INIT_API_ID                         0x00u
#define CAN_SET_CONTROLLER_MODE_API_ID          0x03u
#define CAN_GET_CONTROLLER_MODE_API_ID          0x17u   /* per AUTOSAR R24-11 SWS Can */
#define CAN_DISABLE_CONTROLLER_INT_API_ID       0x04u
#define CAN_ENABLE_CONTROLLER_INT_API_ID        0x05u
#define CAN_WRITE_API_ID                        0x06u
#define CAN_GET_CONTROLLER_STATE_API_ID         0x17u
#define CAN_GET_CONTROLLER_ERROR_STATE_API_ID   0x11u
#define CAN_GET_RX_ERROR_COUNTER_API_ID         0x30u
#define CAN_GET_TX_ERROR_COUNTER_API_ID         0x31u
#define CAN_MAIN_FUNCTION_READ_API_ID           0x08u
#define CAN_MAIN_FUNCTION_WRITE_API_ID          0x07u
#define CAN_MAIN_FUNCTION_BUSOFF_API_ID         0x09u
#define CAN_MAIN_FUNCTION_MODE_API_ID           0x0Cu

/* ---- DET error IDs ------------------------------------------------------- */
#define CAN_E_UNINIT            0x01u
#define CAN_E_PARAM_POINTER     0x02u
#define CAN_E_PARAM_CONTROLLER  0x03u
#define CAN_E_PARAM_HANDLE      0x04u
#define CAN_E_TRANSITION        0x05u
#define CAN_E_PARAM_BAUDRATE    0x06u
#define CAN_E_DATALOST          0x07u
#define CAN_E_TIMEOUT           0x08u

/* ---- Can_Write return codes (AUTOSAR SWS_Can_00276) ---------------------- */
/* E_OK (0) and E_NOT_OK (1) come from Std_Types.h */
#define CAN_BUSY                0x02u   /* all Tx hardware buffers occupied */

/* ---- controller state ---------------------------------------------------- */
typedef uint8 Can_ControllerStateType;
#define CAN_CS_UNINIT           0x00u
#define CAN_CS_STOPPED          0x01u
#define CAN_CS_STARTED          0x02u
#define CAN_CS_SLEEP            0x03u

/* ---- error state --------------------------------------------------------- */
typedef uint8 Can_ErrorStateType;
#define CAN_ERRORSTATE_ACTIVE   0x00u
#define CAN_ERRORSTATE_PASSIVE  0x01u
#define CAN_ERRORSTATE_BUSOFF   0x02u

/* ---- hardware object handle ---------------------------------------------- */
typedef uint8 Can_HwHandleType;

/* ---- HW mailbox descriptor (passed to CanIf_RxIndication) ---------------- */
typedef struct {
    uint32            CanId;        /* CAN identifier (11- or 29-bit) */
    Can_HwHandleType  Hoh;          /* hardware object handle */
    uint8             ControllerId; /* controller index */
    /* DEPRECATED: length and sdu are kept for ABI compat with the pre-R24-11
     * CanIf_RxIndication(uint8 Hth, const Can_HwType*) signature used by the
     * current CanIf.c. Phase 3: introduce Can_Cbk.h; update CanIf to R24-11
     * CanIf_RxIndication(const Can_HwType*, const PduInfoType*); remove these. */
    uint8             length;       /* payload length (0–64) */
    const uint8      *sdu;          /* payload pointer */
} Can_HwType;

/* ---- PDU passed to Can_Write --------------------------------------------- */
typedef struct {
    PduIdType swPduHandle; /* software PDU handle — echoed in TxConfirmation */
    uint8     length;      /* 0–8 (Classic) or 0–64 (FD) */
    uint32    id;          /* CAN identifier */
    uint8    *sdu;         /* payload pointer */
} Can_PduType;

/* ---- bit-timing for one phase (nominal or data) -------------------------- */
typedef struct {
    uint16 BaudRate;        /* kbps  (e.g. 500) */
    uint8  Prescaler;       /* BRP — value written to NBTP/DBTP BRP field */
    uint8  PropSeg;         /* propagation segment in TQ */
    uint8  PhaseSeg1;       /* phase segment 1 in TQ */
    uint8  PhaseSeg2;       /* phase segment 2 in TQ */
    uint8  SyncJumpWidth;   /* SJW in TQ */
} Can_BitTimingType;

/* ---- per-controller configuration --------------------------------------- */
typedef struct {
    uint8               ControllerId;
    Can_BitTimingType   Nominal;         /* 500 kbps classical / FD nominal */
    Can_BitTimingType   Data;            /* FD data phase (ignored if !CanFdEnabled) */
    boolean             CanFdEnabled;
    boolean             CanFdBitRateSwitch;
} Can_ControllerConfigType;

/* ---- module configuration ----------------------------------------------- */
typedef struct {
    const Can_ControllerConfigType *ControllerConfig;
    uint8                           ControllerCount;
} Can_ConfigType;

/* =========================================================================
 * API function declarations
 * ========================================================================= */

/* ---- callback registration (pre-R24-11; Phase 3: replace with Can_Cbk.h) - */
typedef void (*Can_RxIndicationFuncType)(uint8 Hth, const Can_HwType *Mailbox);
typedef void (*Can_TxConfirmationFuncType)(PduIdType CanTxPduId);
typedef void (*Can_ControllerBusOffFuncType)(uint8 ControllerId);
typedef void (*Can_ControllerModeIndicationFuncType)(uint8 ControllerId,
                                                     uint8 ControllerMode);

void Can_RegisterCallbacks(Can_RxIndicationFuncType         RxCb,
                           Can_TxConfirmationFuncType       TxCb,
                           Can_ControllerBusOffFuncType     BusOffCb,
                           Can_ControllerModeIndicationFuncType ModeCb);

/* =========================================================================
 * API function declarations
 * ========================================================================= */

void Can_Init(const Can_ConfigType *ConfigPtr);

Std_ReturnType Can_SetControllerMode(uint8 ControllerId,
                                     Can_ControllerStateType Transition);

Std_ReturnType Can_GetControllerMode(uint8 ControllerId,
                                     Can_ControllerStateType *ControllerModePtr);

Std_ReturnType Can_GetControllerErrorState(uint8 ControllerId,
                                           Can_ErrorStateType *ErrorStatePtr);

Std_ReturnType Can_GetControllerRxErrorCounter(uint8 ControllerId,
                                               uint8 *RxErrorCounterPtr);

Std_ReturnType Can_GetControllerTxErrorCounter(uint8 ControllerId,
                                               uint8 *TxErrorCounterPtr);

Std_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType *PduPtr);

void Can_DisableControllerInterrupt(uint8 ControllerId);
void Can_EnableControllerInterrupt(uint8 ControllerId);

boolean Can_CheckWakeup(uint8 ControllerId);

void Can_GetVersionInfo(Std_VersionInfoType *versioninfo);

/* ---- scheduled main functions (called by SchM / OS task) ----------------- */
void Can_MainFunction_Read(void);
void Can_MainFunction_Write(void);
void Can_MainFunction_BusOff(void);
void Can_MainFunction_Mode(void);

/* ---- ISR entry point (wired from SRC interrupt table) -------------------- */
void Can_IsrHandler(uint8 ControllerId);

#endif /* CAN_ARCH_H */

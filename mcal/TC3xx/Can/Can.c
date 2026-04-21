/**
 * @file Can.c
 * @brief CAN Driver - Implementation
 * @details AUTOSAR MCAL SWS compliant implementation for TC3xx family
 * @module Can
 * @target TC3xx (TC397, TC387, etc.)
 */

#include "Can.h"
#include "Can_Cfg.h"
#include "Can_Reg.h"
#include "Can_Utils.h"
#include "../Mcu/Mcu.h"
#include <string.h>

/* Det.h is optional - define stub if not available */
#ifndef DET_H
#define DET_MODULE_ID 15u
#define DET_INIT_API_ID 0u
static inline void Det_ReportError(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId) {
    (void)ModuleId; (void)InstanceId; (void)ApiId; (void)ErrorId;
}
#endif

/* Forward declaration for Std_VersionInfoType if not available */
#ifndef STD_TYPES_H
typedef struct {
    uint16 vendorID;
    uint16 moduleID;
    uint8 sw_major_version;
    uint8 sw_minor_version;
    uint8 sw_patch_version;
} Std_VersionInfoType;
#endif

/* Internal state */
static boolean Can_Initialized = FALSE;
static Can_ControllerStateType Can_ControllerState[CAN_MAX_CONTROLLERS];
static const Can_ConfigType* Can_ConfigPtr = NULL_PTR;
static uint8 Can_RxData[CAN_MAX_CONTROLLERS][64];
static uint8 Can_TxData[CAN_MAX_CONTROLLERS][64];
static PduIdType Can_TxPduHandle[CAN_MAX_CONTROLLERS][CAN_MAX_MO_PER_CONTROLLER];
static uint8 Can_TxPduHandleValid[CAN_MAX_CONTROLLERS][CAN_MAX_MO_PER_CONTROLLER];

/* Callback functions (set by upper layer) */
static Can_RxIndicationCallbackType Can_RxIndicationCallback = NULL_PTR;
static Can_TxConfirmationCallbackType Can_TxConfirmationCallback = NULL_PTR;
static Can_ControllerBusOffCallbackType Can_ControllerBusOffCallback = NULL_PTR;
static Can_ControllerModeIndicationCallbackType Can_ControllerModeIndicationCallback = NULL_PTR;

static const Can_ControllerConfigType* Can_GetControllerConfig(uint8 ControllerId)
{
    if (Can_ConfigPtr == NULL_PTR) {
        return NULL_PTR;
    }

    for (uint8 i = 0u; i < Can_ConfigPtr->ControllerConfigSize; i++) {
        if (Can_ConfigPtr->ControllerConfig[i].ControllerId == ControllerId) {
            return &Can_ConfigPtr->ControllerConfig[i];
        }
    }

    return NULL_PTR;
}

static uint8 Can_LengthToDlc(uint8 length)
{
    if (length <= 8u) {
        return length;
    }
    if (length <= 12u) {
        return 9u;
    }
    if (length <= 16u) {
        return 10u;
    }
    if (length <= 20u) {
        return 11u;
    }
    if (length <= 24u) {
        return 12u;
    }
    if (length <= 32u) {
        return 13u;
    }
    if (length <= 48u) {
        return 14u;
    }
    return 15u;
}

static uint8 Can_DlcToLength(uint8 dlc)
{
    if (dlc <= 8u) {
        return dlc;
    }
    switch (dlc) {
        case 9u:
            return 12u;
        case 10u:
            return 16u;
        case 11u:
            return 20u;
        case 12u:
            return 24u;
        case 13u:
            return 32u;
        case 14u:
            return 48u;
        case 15u:
        default:
            return 64u;
    }
}

static uint32 Can_PackFastBitTiming(const Can_BitTimingType* bitTiming)
{
    if (bitTiming == NULL_PTR) {
        return 0u;
    }

    /* Simplified packing for demo purposes */
    return ((uint32)(bitTiming->Prescaler - 1u) & 0x3FFu) |
           (((uint32)(bitTiming->SyncJumpWidth - 1u) & 0x3u) << 16u) |
           (((uint32)((bitTiming->PropSeg + bitTiming->PhaseSeg1) - 1u) & 0xFu) << 20u) |
           (((uint32)(bitTiming->PhaseSeg2 - 1u) & 0x7u) << 24u);
}

/**
 * @brief Calculate bit timing parameters
 * @param BaudRate Target baud rate
 * @param ClockFreq CAN clock frequency
 * @param bitTiming Pointer to bit timing structure
 * @return E_OK if successful, E_NOT_OK otherwise
 */
static Std_ReturnType Can_CalculateBitTiming(
    uint32 BaudRate,
    uint32 ClockFreq,
    uint16 SamplePoint,
    Can_BitTimingType* bitTiming
)
{
    uint32 bestError = 0xFFFFFFFFu;
    uint16 bestPrescaler = 0u;
    uint8 bestTseg1 = 0u;
    uint8 bestTseg2 = 0u;
    uint8 bestSjw = 1u;
    uint16 targetSp = (SamplePoint == 0u) ? 875u : SamplePoint;

    if (BaudRate == 0u || ClockFreq == 0u || bitTiming == NULL_PTR) {
        return E_NOT_OK;
    }

    for (uint8 tq = 8u; tq <= 25u; tq++) {
        uint32 idealPrescaler = ClockFreq / (BaudRate * tq);
        if (idealPrescaler == 0u) {
            continue;
        }

        for (uint16 prescaler = (uint16)((idealPrescaler > 1u) ? (idealPrescaler - 1u) : 1u);
             prescaler <= (uint16)(idealPrescaler + 1u);
             prescaler++) {
            uint32 calcBaud = ClockFreq / ((uint32)prescaler * (uint32)tq);
            uint32 error = (calcBaud > BaudRate) ? (calcBaud - BaudRate) : (BaudRate - calcBaud);

            if (error > (BaudRate / 100u)) {
                continue;
            }

            uint32 spTq = ((uint32)tq * (uint32)targetSp) / 1000u;
            if (spTq < 2u || spTq >= tq) {
                continue;
            }

            uint8 tseg1 = (uint8)(spTq - 1u);
            uint8 tseg2 = (uint8)(tq - tseg1 - 1u);
            if (tseg1 < 1u || tseg1 > 16u || tseg2 < 1u || tseg2 > 8u) {
                continue;
            }

            if (error < bestError) {
                bestError = error;
                bestPrescaler = prescaler;
                bestTseg1 = tseg1;
                bestTseg2 = tseg2;
                bestSjw = (tseg2 > 4u) ? 4u : tseg2;
                if (bestError == 0u) {
                    break;
                }
            }
        }

        if (bestError == 0u) {
            break;
        }
    }

    if (bestPrescaler == 0u) {
        return E_NOT_OK;
    }

    bitTiming->Prescaler = bestPrescaler;
    bitTiming->PropSeg = 1u;
    bitTiming->PhaseSeg1 = bestTseg1;
    bitTiming->PhaseSeg2 = bestTseg2;
    bitTiming->SyncJumpWidth = bestSjw;

    return E_OK;
}

/**
 * @brief Configure CAN controller
 * @param ControllerId Controller identifier
 * @param ConfigPtr Controller configuration
 * @return E_OK if successful, E_NOT_OK otherwise
 */
static Std_ReturnType Can_ConfigureController(
    uint8 ControllerId,
    const Can_ControllerConfigType* ConfigPtr
)
{
    volatile Can_NodeType* node = Can_GetNodeBase(ControllerId);
    Can_BitTimingType bitTiming;
    Can_BitTimingType dataTiming;
    uint32 clockFreq;
    uint8 fdEnabled;
    
    if (node == NULL_PTR) {
        return E_NOT_OK;
    }
    
    /* Get CAN clock frequency */
    clockFreq = Mcu_GetCanClockFrequency(ControllerId);
    
    if (ConfigPtr->Prescaler != 0u) {
        bitTiming.Prescaler = ConfigPtr->Prescaler;
        bitTiming.PropSeg = ConfigPtr->PropSeg;
        bitTiming.PhaseSeg1 = ConfigPtr->PhaseSeg1;
        bitTiming.PhaseSeg2 = ConfigPtr->PhaseSeg2;
        bitTiming.SyncJumpWidth = ConfigPtr->SyncJumpWidth;
    } else {
        if (Can_CalculateBitTiming(ConfigPtr->BaudRate, clockFreq, ConfigPtr->SamplePoint, &bitTiming) != E_OK) {
            return E_NOT_OK;
        }
    }
    
    /* Disable controller */
    node->NCR.B.CCE = 1u;  /* Enable configuration change */
    node->NCR.B.INIT = 1u; /* Enter initialization mode */

#ifdef MCAL_HOST_TEST
    /* Host tests use simulated registers; mirror INIT immediately to avoid
     * hanging in busy-wait loops that would normally be satisfied by HW. */
    node->NSR.B.INIT = 1u;
#endif
    
    /* Wait for initialization */
    while (node->NSR.B.INIT == 0u) {
        /* Wait */
    }
    
    /* Configure bit timing */
    node->NBTR.B.BRP = bitTiming.Prescaler - 1u;
    node->NBTR.B.SJW = bitTiming.SyncJumpWidth - 1u;
    node->NBTR.B.TSEG1 = (bitTiming.PropSeg + bitTiming.PhaseSeg1) - 1u;
    node->NBTR.B.TSEG2 = bitTiming.PhaseSeg2 - 1u;
    
    fdEnabled = (ConfigPtr->CanFdEnabled != 0u) ? 1u : 0u;

    if (fdEnabled != 0u) {
        if (ConfigPtr->DataPrescaler != 0u) {
            dataTiming.Prescaler = ConfigPtr->DataPrescaler;
            dataTiming.PropSeg = ConfigPtr->DataPropSeg;
            dataTiming.PhaseSeg1 = ConfigPtr->DataPhaseSeg1;
            dataTiming.PhaseSeg2 = ConfigPtr->DataPhaseSeg2;
            dataTiming.SyncJumpWidth = ConfigPtr->DataSyncJumpWidth;
        } else {
            uint32 dataBaud = (ConfigPtr->DataBaudRate != 0u) ? ConfigPtr->DataBaudRate : ConfigPtr->BaudRate;
            uint16 dataSp = (ConfigPtr->DataSamplePoint != 0u) ? ConfigPtr->DataSamplePoint : ConfigPtr->SamplePoint;
            if (Can_CalculateBitTiming(dataBaud, clockFreq, dataSp, &dataTiming) != E_OK) {
                return E_NOT_OK;
            }
        }

        node->NFCR.U = Can_PackFastBitTiming(&dataTiming);
    } else {
        node->NFCR.U = 0u;
    }

    /* Configure message objects: MO0 RX (accept all), MO1 TX */
    volatile Can_MoType* moRx = Can_GetMoBase(ControllerId, 0u);
    volatile Can_MoType* moTx = Can_GetMoBase(ControllerId, 1u);

    if (moRx != NULL_PTR) {
        moRx->MOAR.U = 0u;
        moRx->MOAMR = 0u;
        moRx->MOFCR.B.DLC = (fdEnabled != 0u) ? 15u : 8u;
        moRx->MOFCR.B.EDL = fdEnabled;
        moRx->MOFCR.B.BRS = 0u;
        moRx->MOCTR = CAN_MOCTR_SET_RXEN;
    }

    if (moTx != NULL_PTR) {
        moTx->MOAR.U = 0u;
        moTx->MOAMR = 0u;
        moTx->MOFCR.B.DLC = (fdEnabled != 0u) ? 15u : 8u;
        moTx->MOFCR.B.EDL = fdEnabled;
        moTx->MOFCR.B.BRS = (ConfigPtr->CanFdBitRateSwitch != 0u) ? 1u : 0u;
        moTx->MOCTR = CAN_MOCTR_SET_TXEN0 | CAN_MOCTR_SET_TXEN1;
    }
    
    /* Enable controller */
    node->NCR.B.CCE = 0u;  /* Disable configuration change */
    node->NCR.B.INIT = 0u; /* Exit initialization mode */

#ifdef MCAL_HOST_TEST
    /* Mirror INIT immediately for host tests */
    node->NSR.B.INIT = 0u;
#endif
    
    /* Wait for ready */
    while (node->NSR.B.INIT == 1u) {
        /* Wait */
    }
    
    return E_OK;
}

/**
 * @brief Initialize CAN driver
 * @param ConfigPtr Pointer to configuration
 * @details AUTOSAR MCAL SWS: Can_Init
 */
void Can_Init(const Can_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        Det_ReportError(CAN_MODULE_ID, 0u, CAN_INIT_API_ID, CAN_E_PARAM_POINTER);
        return;
    }
    
    Can_ConfigPtr = ConfigPtr;
    
    /* Initialize all controllers */
    for (uint8 i = 0u; i < Can_ConfigPtr->ControllerConfigSize; i++) {
        const Can_ControllerConfigType* ctrlConfig = &Can_ConfigPtr->ControllerConfig[i];
        
        /* Configure controller */
        if (Can_ConfigureController(ctrlConfig->ControllerId, ctrlConfig) == E_OK) {
            Can_ControllerState[ctrlConfig->ControllerId] = CAN_CS_STOPPED;
        } else {
            Can_ControllerState[ctrlConfig->ControllerId] = CAN_CS_UNINIT;
            Det_ReportError(CAN_MODULE_ID, ctrlConfig->ControllerId, CAN_INIT_API_ID, CAN_E_UNINIT);
        }
    }

    for (uint8 ctrl = 0u; ctrl < CAN_MAX_CONTROLLERS; ctrl++) {
        for (uint8 mo = 0u; mo < CAN_MAX_MO_PER_CONTROLLER; mo++) {
            Can_TxPduHandle[ctrl][mo] = 0u;
            Can_TxPduHandleValid[ctrl][mo] = 0u;
        }
    }
    
    Can_Initialized = TRUE;
}

/**
 * @brief Set controller mode
 * @param ControllerId Controller identifier
 * @param Transition Requested state transition
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details AUTOSAR MCAL SWS: Can_SetControllerMode
 */
Std_ReturnType Can_SetControllerMode(
    uint8 ControllerId,
    Can_ControllerStateType Transition
)
{
    Std_ReturnType ret = E_NOT_OK;
    volatile Can_NodeType* node;
    Can_ControllerStateType currentState;
    
    if (ControllerId >= CAN_MAX_CONTROLLERS) {
        Det_ReportError(CAN_MODULE_ID, ControllerId, CAN_SET_CONTROLLER_MODE_API_ID, CAN_E_PARAM_CONTROLLER);
        return E_NOT_OK;
    }
    
    if (Can_Initialized == FALSE) {
        Det_ReportError(CAN_MODULE_ID, ControllerId, CAN_SET_CONTROLLER_MODE_API_ID, CAN_E_UNINIT);
        return E_NOT_OK;
    }
    
    node = Can_GetNodeBase(ControllerId);
    if (node == NULL_PTR) {
        return E_NOT_OK;
    }
    
    currentState = Can_ControllerState[ControllerId];
    
    /* Validate state transition */
    switch (Transition) {
        case CAN_CS_STOPPED:
            if (currentState == CAN_CS_STARTED || currentState == CAN_CS_SLEEP) {
                node->NCR.B.INIT = 1u;  /* Enter initialization mode */
                node->NCR.B.CALM = 0u;
                Can_ControllerState[ControllerId] = CAN_CS_STOPPED;
                ret = E_OK;
            }
            break;
            
        case CAN_CS_STARTED:
            if (currentState == CAN_CS_STOPPED) {
                node->NCR.B.CALM = 0u;
                node->NCR.B.INIT = 0u;  /* Exit initialization mode */
                Can_ControllerState[ControllerId] = CAN_CS_STARTED;
                ret = E_OK;
            }
            break;
            
        case CAN_CS_SLEEP:
            if (currentState == CAN_CS_STOPPED) {
                node->NCR.B.INIT = 1u;
                node->NCR.B.CALM = 1u;
                Can_ControllerState[ControllerId] = CAN_CS_SLEEP;
                ret = E_OK;
            }
            break;
            
        default:
            Det_ReportError(CAN_MODULE_ID, ControllerId, CAN_SET_CONTROLLER_MODE_API_ID, CAN_E_TRANSITION);
            break;
    }
    
    /* Notify upper layer of mode change */
    if (ret == E_OK && Can_ControllerModeIndicationCallback != NULL_PTR) {
        Can_ControllerModeIndicationCallback(ControllerId, Transition);
    }
    
    return ret;
}

/**
 * @brief Get controller state
 * @param ControllerId Controller identifier
 * @return Current controller state
 * @details AUTOSAR MCAL SWS: Can_GetControllerState
 */
Can_ControllerStateType Can_GetControllerState(uint8 ControllerId)
{
    if (ControllerId >= CAN_MAX_CONTROLLERS) {
        return CAN_CS_UNINIT;
    }
    
    if (Can_Initialized == FALSE) {
        return CAN_CS_UNINIT;
    }
    
    return Can_ControllerState[ControllerId];
}

Std_ReturnType Can_SetBaudrate(uint8 ControllerId, uint16 BaudRateConfigID)
{
    const Can_ControllerConfigType* ctrlConfig;

    if (ControllerId >= CAN_MAX_CONTROLLERS) {
        Det_ReportError(CAN_MODULE_ID, ControllerId, CAN_SET_BAUDRATE_API_ID, CAN_E_PARAM_CONTROLLER);
        return E_NOT_OK;
    }

    if (Can_Initialized == FALSE) {
        Det_ReportError(CAN_MODULE_ID, ControllerId, CAN_SET_BAUDRATE_API_ID, CAN_E_UNINIT);
        return E_NOT_OK;
    }

    if (BaudRateConfigID != 0u) {
        return E_NOT_OK;
    }

    if (Can_ControllerState[ControllerId] != CAN_CS_STOPPED) {
        return E_NOT_OK;
    }

    ctrlConfig = Can_GetControllerConfig(ControllerId);
    if (ctrlConfig == NULL_PTR) {
        return E_NOT_OK;
    }

    return Can_ConfigureController(ControllerId, ctrlConfig);
}

Std_ReturnType Can_GetControllerErrorState(uint8 ControllerId, Can_ErrorStateType* ErrorStatePtr)
{
    volatile Can_NodeType* node;
    uint32 ecr;

    if (ErrorStatePtr == NULL_PTR) {
        Det_ReportError(CAN_MODULE_ID, ControllerId, CAN_GET_ERROR_STATE_API_ID, CAN_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (ControllerId >= CAN_MAX_CONTROLLERS) {
        Det_ReportError(CAN_MODULE_ID, ControllerId, CAN_GET_ERROR_STATE_API_ID, CAN_E_PARAM_CONTROLLER);
        return E_NOT_OK;
    }

    if (Can_Initialized == FALSE) {
        Det_ReportError(CAN_MODULE_ID, ControllerId, CAN_GET_ERROR_STATE_API_ID, CAN_E_UNINIT);
        return E_NOT_OK;
    }

    node = Can_GetNodeBase(ControllerId);
    if (node == NULL_PTR) {
        return E_NOT_OK;
    }

    if (node->NSR.B.BOFF != 0u) {
        *ErrorStatePtr = CAN_ERRORSTATE_BUSOFF;
        return E_OK;
    }

    ecr = node->ECR;
    if (((ecr >> 8u) & 0xFFu) >= 128u || (ecr & 0xFFu) >= 128u) {
        *ErrorStatePtr = CAN_ERRORSTATE_PASSIVE;
    } else {
        *ErrorStatePtr = CAN_ERRORSTATE_ACTIVE;
    }

    return E_OK;
}

Std_ReturnType Can_GetControllerRxErrorCounter(uint8 ControllerId, uint8* RxErrorCounterPtr)
{
    volatile Can_NodeType* node;

    if (RxErrorCounterPtr == NULL_PTR) {
        Det_ReportError(CAN_MODULE_ID, ControllerId, CAN_GET_RX_ERROR_COUNTER_API_ID, CAN_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (ControllerId >= CAN_MAX_CONTROLLERS) {
        Det_ReportError(CAN_MODULE_ID, ControllerId, CAN_GET_RX_ERROR_COUNTER_API_ID, CAN_E_PARAM_CONTROLLER);
        return E_NOT_OK;
    }

    if (Can_Initialized == FALSE) {
        Det_ReportError(CAN_MODULE_ID, ControllerId, CAN_GET_RX_ERROR_COUNTER_API_ID, CAN_E_UNINIT);
        return E_NOT_OK;
    }

    node = Can_GetNodeBase(ControllerId);
    if (node == NULL_PTR) {
        return E_NOT_OK;
    }

    *RxErrorCounterPtr = (uint8)(node->ECR & 0xFFu);
    return E_OK;
}

Std_ReturnType Can_GetControllerTxErrorCounter(uint8 ControllerId, uint8* TxErrorCounterPtr)
{
    volatile Can_NodeType* node;

    if (TxErrorCounterPtr == NULL_PTR) {
        Det_ReportError(CAN_MODULE_ID, ControllerId, CAN_GET_TX_ERROR_COUNTER_API_ID, CAN_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (ControllerId >= CAN_MAX_CONTROLLERS) {
        Det_ReportError(CAN_MODULE_ID, ControllerId, CAN_GET_TX_ERROR_COUNTER_API_ID, CAN_E_PARAM_CONTROLLER);
        return E_NOT_OK;
    }

    if (Can_Initialized == FALSE) {
        Det_ReportError(CAN_MODULE_ID, ControllerId, CAN_GET_TX_ERROR_COUNTER_API_ID, CAN_E_UNINIT);
        return E_NOT_OK;
    }

    node = Can_GetNodeBase(ControllerId);
    if (node == NULL_PTR) {
        return E_NOT_OK;
    }

    *TxErrorCounterPtr = (uint8)((node->ECR >> 8u) & 0xFFu);
    return E_OK;
}

/**
 * @brief Write CAN frame
 * @param Hth Hardware transmit handle
 * @param PduPtr Pointer to CAN PDU
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details AUTOSAR MCAL SWS: Can_Write
 */
Std_ReturnType Can_Write(
    Can_HwHandleType Hth,
    const Can_PduType* PduPtr
)
{
    volatile Can_MoType* mo;
    uint8 controllerId;
    uint8 moIndex;
    const Can_ControllerConfigType* ctrlConfig;
    uint8 dlc;
    uint8 copyLen;
    uint8 fdFrame;
    
    if (PduPtr == NULL_PTR) {
        Det_ReportError(CAN_MODULE_ID, 0u, CAN_WRITE_API_ID, CAN_E_PARAM_POINTER);
        return E_NOT_OK;
    }
    
    if (Can_Initialized == FALSE) {
        Det_ReportError(CAN_MODULE_ID, 0u, CAN_WRITE_API_ID, CAN_E_UNINIT);
        return E_NOT_OK;
    }
    
    /* Get controller and message object from HTH */
    controllerId = Can_GetControllerFromHth(Hth);
    moIndex = Can_GetMoIndexFromHth(Hth);
    
    if (controllerId >= CAN_MAX_CONTROLLERS) {
        Det_ReportError(CAN_MODULE_ID, controllerId, CAN_WRITE_API_ID, CAN_E_PARAM_HANDLE);
        return E_NOT_OK;
    }

    ctrlConfig = Can_GetControllerConfig(controllerId);
    if (ctrlConfig == NULL_PTR) {
        return E_NOT_OK;
    }
    
    if (Can_ControllerState[controllerId] != CAN_CS_STARTED) {
        return E_NOT_OK;
    }
    
    mo = Can_GetMoBase(controllerId, moIndex);
    if (mo == NULL_PTR) {
        return E_NOT_OK;
    }
    
    /* Check if message object is ready */
    if (mo->MOSTAT.B.TXRQ != 0u) {
        /* Message object busy */
        return E_NOT_OK;
    }
    
    if (PduPtr->length > 64u) {
        return E_NOT_OK;
    }

    if ((ctrlConfig->CanFdEnabled == 0u) && (PduPtr->length > 8u)) {
        return E_NOT_OK;
    }

    /* Configure message object */
    mo->MOAR.B.ID = PduPtr->id;
    mo->MOAR.B.IDE = (PduPtr->id > 0x7FFu) ? 1u : 0u;  /* Extended ID */
    mo->MOAR.B.MIDE = 0u;  /* Use MOAR.ID */
    
    /* Set data length */
    dlc = Can_LengthToDlc(PduPtr->length);
    mo->MOFCR.B.DLC = dlc;
    fdFrame = ((ctrlConfig->CanFdEnabled != 0u) && (PduPtr->length > 8u)) ? 1u : 0u;
    mo->MOFCR.B.EDL = fdFrame;
    mo->MOFCR.B.BRS = (fdFrame != 0u && ctrlConfig->CanFdBitRateSwitch != 0u) ? 1u : 0u;
    
    /* Copy data */
    for (uint8 i = 0u; i < 64u; i++) {
        Can_TxData[controllerId][i] = 0u;
    }

    copyLen = (PduPtr->length > 8u) ? 8u : PduPtr->length;
    for (uint8 i = 0u; i < copyLen; i++) {
        if (i < 4u) {
            mo->MODATAL.B[i] = PduPtr->sdu[i];
        } else {
            mo->MODATAH.B[i - 4u] = PduPtr->sdu[i];
        }
    }

    for (uint8 i = 0u; i < PduPtr->length; i++) {
        Can_TxData[controllerId][i] = PduPtr->sdu[i];
    }

    if (moIndex < CAN_MAX_MO_PER_CONTROLLER) {
        Can_TxPduHandle[controllerId][moIndex] = PduPtr->swPduHandle;
        Can_TxPduHandleValid[controllerId][moIndex] = 1u;
    }
    
    /* Request transmission */
    mo->MOCTR = CAN_MOCTR_SET_TXRQ;
    
    return E_OK;
}

/**
 * @brief Disable controller interrupt
 * @param ControllerId Controller identifier
 * @details AUTOSAR MCAL SWS: Can_DisableControllerInterrupt
 */
void Can_DisableControllerInterrupt(uint8 ControllerId)
{
    volatile Can_NodeType* node = Can_GetNodeBase(ControllerId);
    
    if (node != NULL_PTR) {
        node->NIER.U = 0u;  /* Disable all interrupts */
    }
}

/**
 * @brief Enable controller interrupt
 * @param ControllerId Controller identifier
 * @details AUTOSAR MCAL SWS: Can_EnableControllerInterrupt
 */
void Can_EnableControllerInterrupt(uint8 ControllerId)
{
    volatile Can_NodeType* node = Can_GetNodeBase(ControllerId);
    
    if (node != NULL_PTR) {
        /* Enable receive and transmit interrupts */
        node->NIER.B.RXI = 1u;
        node->NIER.B.TXI = 1u;
        node->NIER.B.ALI = 1u;  /* Alert interrupt (bus-off) */
    }
}

/**
 * @brief Check wake-up
 * @param ControllerId Controller identifier
 * @return TRUE if wake-up detected, FALSE otherwise
 * @details AUTOSAR MCAL SWS: Can_CheckWakeup
 */
boolean Can_CheckWakeup(uint8 ControllerId)
{
    volatile Can_NodeType* node = Can_GetNodeBase(ControllerId);
    
    if (node == NULL_PTR) {
        return FALSE;
    }
    
    /* Check wake-up status */
    if (node->NSR.B.WUPD != 0u) {
        node->NSR.B.WUPD = 0u;  /* Clear wake-up flag */
        return TRUE;
    }
    
    return FALSE;
}

/**
 * @brief Get version information
 * @param versioninfo Pointer to version information structure
 * @details AUTOSAR MCAL SWS: Can_GetVersionInfo
 */
void Can_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
    if (versioninfo != NULL_PTR) {
        versioninfo->vendorID = CAN_VENDOR_ID;
        versioninfo->moduleID = CAN_MODULE_ID;
        versioninfo->sw_major_version = CAN_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = CAN_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = CAN_SW_PATCH_VERSION;
    }
}

/**
 * @brief Register callback functions
 * @param RxIndicationCallback Receive indication callback
 * @param TxConfirmationCallback Transmission confirmation callback
 * @param ControllerBusOffCallback Bus-off callback
 * @param ControllerModeIndicationCallback Mode indication callback
 * @details Called by upper layer to register callbacks
 */
void Can_RegisterCallbacks(
    Can_RxIndicationCallbackType RxIndicationCallback,
    Can_TxConfirmationCallbackType TxConfirmationCallback,
    Can_ControllerBusOffCallbackType ControllerBusOffCallback,
    Can_ControllerModeIndicationCallbackType ControllerModeIndicationCallback
)
{
    Can_RxIndicationCallback = RxIndicationCallback;
    Can_TxConfirmationCallback = TxConfirmationCallback;
    Can_ControllerBusOffCallback = ControllerBusOffCallback;
    Can_ControllerModeIndicationCallback = ControllerModeIndicationCallback;
}

/**
 * @brief CAN interrupt handler
 * @param ControllerId Controller identifier
 * @details Called from interrupt service routine
 */
void Can_IsrHandler(uint8 ControllerId)
{
    volatile Can_NodeType* node = Can_GetNodeBase(ControllerId);
    volatile Can_MoType* mo;
    Can_HwType mailbox;
    uint32 intStatus;
    
    if (node == NULL_PTR) {
        return;
    }
    
    intStatus = node->NSR.U;
    
    /* Handle bus-off */
    if (intStatus & CAN_NSR_ALERT_MASK) {
        if (node->NSR.B.BOFF != 0u) {
            /* Bus-off detected */
            if (Can_ControllerBusOffCallback != NULL_PTR) {
                Can_ControllerBusOffCallback(ControllerId);
            }
        }
    }
    
    /* Handle receive interrupt */
    if (intStatus & CAN_NSR_RXOK_MASK) {
        for (uint8 moIndex = 0u; moIndex < CAN_MAX_MO_PER_CONTROLLER; moIndex++) {
            mo = Can_GetMoBase(ControllerId, moIndex);
            if (mo == NULL_PTR) {
                continue;
            }

            if (mo->MOSTAT.B.NEWDAT == 0u) {
                continue;
            }

            uint8 dlc = (uint8)mo->MOFCR.B.DLC;
            uint8 length = Can_DlcToLength(dlc);
            uint8 copyLen = (length > 8u) ? 8u : length;

            if (mo->MOFCR.B.EDL == 0u && length > 8u) {
                length = 8u;
                copyLen = 8u;
            }

            for (uint8 i = 0u; i < 64u; i++) {
                Can_RxData[ControllerId][i] = 0u;
            }

            for (uint8 i = 0u; i < copyLen; i++) {
                if (i < 4u) {
                    Can_RxData[ControllerId][i] = mo->MODATAL.B[i];
                } else {
                    Can_RxData[ControllerId][i] = mo->MODATAH.B[i - 4u];
                }
            }

            mailbox.CanId = mo->MOAR.B.ID;
            mailbox.Hoh = (uint8)moIndex;
            mailbox.ControllerId = ControllerId;
            mailbox.length = length;
            mailbox.sdu = Can_RxData[ControllerId];

            if (Can_RxIndicationCallback != NULL_PTR) {
                Can_RxIndicationCallback((Can_HwHandleType)((ControllerId << 4u) | (moIndex & 0x0Fu)), &mailbox);
            }

            mo->MOCTR = CAN_MOCTR_CLR_NEWDAT;
        }
    }
    
    /* Handle transmit interrupt */
    if (intStatus & CAN_NSR_TXOK_MASK) {
        if (Can_TxConfirmationCallback != NULL_PTR) {
            for (uint8 moIndex = 0u; moIndex < CAN_MAX_MO_PER_CONTROLLER; moIndex++) {
                if (Can_TxPduHandleValid[ControllerId][moIndex] != 0u) {
                    Can_TxConfirmationCallback(Can_TxPduHandle[ControllerId][moIndex]);
                    Can_TxPduHandleValid[ControllerId][moIndex] = 0u;
                }
            }
        }
    }
}

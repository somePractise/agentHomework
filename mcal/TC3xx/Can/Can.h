/**
 * @file Can.h
 * @brief CAN Driver - Header File
 * @details AUTOSAR MCAL SWS compliant implementation for TC3xx family
 * @module Can
 * @target TC3xx (TC397, TC387, etc.)
 */

#ifndef CAN_H
#define CAN_H

#include "Std_Types.h"

/* Forward declarations */
#ifndef PDU_ID_TYPE_DEFINED
typedef uint16 PduIdType;
#endif

/* Module Version Information */
#define CAN_SW_MAJOR_VERSION    1u
#define CAN_SW_MINOR_VERSION    0u
#define CAN_SW_PATCH_VERSION    0u

/* Module ID */
#define CAN_MODULE_ID           30u

/* API IDs */
#define CAN_INIT_API_ID         0u
#define CAN_SET_CONTROLLER_MODE_API_ID 1u
#define CAN_GET_CONTROLLER_STATE_API_ID 2u
#define CAN_WRITE_API_ID        3u
#define CAN_SET_BAUDRATE_API_ID 4u
#define CAN_GET_ERROR_STATE_API_ID 5u
#define CAN_GET_RX_ERROR_COUNTER_API_ID 6u
#define CAN_GET_TX_ERROR_COUNTER_API_ID 7u

/* Error IDs */
#define CAN_E_UNINIT            0x01u
#define CAN_E_PARAM_POINTER     0x02u
#define CAN_E_PARAM_CONTROLLER  0x03u
#define CAN_E_PARAM_HANDLE      0x04u
#define CAN_E_TRANSITION        0x05u

/* Controller State Type */
typedef uint8 Can_ControllerStateType;
#define CAN_CS_UNINIT           0u
#define CAN_CS_STOPPED           1u
#define CAN_CS_STARTED          2u
#define CAN_CS_SLEEP             3u

/* Hardware Handle Type */
typedef uint8 Can_HwHandleType;

/* Hardware Type */
typedef struct {
    uint32 CanId;           /* CAN identifier */
    uint8 Hoh;              /* Hardware object handle */
    uint8 ControllerId;     /* Controller identifier */
    uint8 length;           /* Data length (0-64) */
    const uint8* sdu;       /* Pointer to data */
} Can_HwType;

/* PDU Type */
typedef struct {
    PduIdType swPduHandle;  /* Software PDU handle */
    uint8 length;           /* PDU length (0-64) */
    uint8* sdu;             /* Service data unit pointer */
    uint32 id;              /* CAN identifier */
} Can_PduType;

typedef uint8 Can_ErrorStateType;
#define CAN_ERRORSTATE_ACTIVE   0u
#define CAN_ERRORSTATE_PASSIVE  1u
#define CAN_ERRORSTATE_BUSOFF   2u

/* Configuration Type */
typedef struct {
    uint8 ControllerId;
    uint32 BaudRate;        /* Baud rate in bps */
    uint16 SamplePoint;      /* Sample point in 0.1% (e.g., 875 = 87.5%) */
    uint8 SyncJumpWidth;     /* Synchronization jump width */
    uint8 PropSeg;           /* Propagation segment */
    uint8 PhaseSeg1;         /* Phase segment 1 */
    uint8 PhaseSeg2;         /* Phase segment 2 */
    uint8 Prescaler;         /* Prescaler value */
    uint8 CanFdEnabled;      /* CAN FD enable */
    uint8 CanFdBitRateSwitch;/* Bit rate switch enable */
    uint32 DataBaudRate;     /* CAN FD data baud rate */
    uint16 DataSamplePoint;  /* Data phase sample point (0.1%) */
    uint8 DataSyncJumpWidth; /* Data phase SJW */
    uint8 DataPropSeg;       /* Data phase Propagation segment */
    uint8 DataPhaseSeg1;     /* Data phase segment 1 */
    uint8 DataPhaseSeg2;     /* Data phase segment 2 */
    uint8 DataPrescaler;     /* Data phase prescaler */
} Can_ControllerConfigType;

typedef struct {
    const Can_ControllerConfigType* ControllerConfig;
    uint8 ControllerConfigSize;
} Can_ConfigType;

/* Callback function types */
typedef void (*Can_RxIndicationCallbackType)(Can_HwHandleType Hrh, const Can_HwType* Mailbox);
typedef void (*Can_TxConfirmationCallbackType)(PduIdType CanTxPduId);
typedef void (*Can_ControllerBusOffCallbackType)(uint8 ControllerId);
typedef void (*Can_ControllerModeIndicationCallbackType)(uint8 ControllerId, Can_ControllerStateType ControllerMode);

/**
 * @brief Initialize CAN driver
 * @param ConfigPtr Pointer to configuration
 * @details AUTOSAR MCAL SWS: Can_Init
 */
void Can_Init(const Can_ConfigType* ConfigPtr);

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
);

/**
 * @brief Get controller state
 * @param ControllerId Controller identifier
 * @return Current controller state
 * @details AUTOSAR MCAL SWS: Can_GetControllerState
 */
Can_ControllerStateType Can_GetControllerState(uint8 ControllerId);

/**
 * @brief Set baudrate configuration
 * @param ControllerId Controller identifier
 * @param BaudRateConfigID Configuration index
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details AUTOSAR MCAL SWS: Can_SetBaudrate
 */
Std_ReturnType Can_SetBaudrate(uint8 ControllerId, uint16 BaudRateConfigID);

/**
 * @brief Get controller error state
 * @param ControllerId Controller identifier
 * @param ErrorStatePtr Pointer to error state
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details AUTOSAR MCAL SWS: Can_GetControllerErrorState
 */
Std_ReturnType Can_GetControllerErrorState(uint8 ControllerId, Can_ErrorStateType* ErrorStatePtr);

/**
 * @brief Get receive error counter
 * @param ControllerId Controller identifier
 * @param RxErrorCounterPtr Pointer to counter
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details AUTOSAR MCAL SWS: Can_GetControllerRxErrorCounter
 */
Std_ReturnType Can_GetControllerRxErrorCounter(uint8 ControllerId, uint8* RxErrorCounterPtr);

/**
 * @brief Get transmit error counter
 * @param ControllerId Controller identifier
 * @param TxErrorCounterPtr Pointer to counter
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details AUTOSAR MCAL SWS: Can_GetControllerTxErrorCounter
 */
Std_ReturnType Can_GetControllerTxErrorCounter(uint8 ControllerId, uint8* TxErrorCounterPtr);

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
);

/**
 * @brief Disable controller interrupt
 * @param ControllerId Controller identifier
 * @details AUTOSAR MCAL SWS: Can_DisableControllerInterrupt
 */
void Can_DisableControllerInterrupt(uint8 ControllerId);

/**
 * @brief Enable controller interrupt
 * @param ControllerId Controller identifier
 * @details AUTOSAR MCAL SWS: Can_EnableControllerInterrupt
 */
void Can_EnableControllerInterrupt(uint8 ControllerId);

/**
 * @brief Check wake-up
 * @param ControllerId Controller identifier
 * @return TRUE if wake-up detected, FALSE otherwise
 * @details AUTOSAR MCAL SWS: Can_CheckWakeup
 */
boolean Can_CheckWakeup(uint8 ControllerId);

/**
 * @brief Get version information
 * @param versioninfo Pointer to version information structure
 * @details AUTOSAR MCAL SWS: Can_GetVersionInfo
 */
void Can_GetVersionInfo(Std_VersionInfoType* versioninfo);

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
);

/**
 * @brief CAN interrupt handler
 * @param ControllerId Controller identifier
 * @details Called from interrupt service routine
 */
void Can_IsrHandler(uint8 ControllerId);

#endif /* CAN_H */

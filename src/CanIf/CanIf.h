/**
 * @file CanIf.h
 * @brief CAN Interface - Header File
 * @details AUTOSAR SWS R24-11 compliant
 * @module CanIf
 */

#ifndef CANIF_H
#define CANIF_H

#include "Std_Types.h"
#include "CanIf_Types.h"
#include "PduR_Types.h"
#include "Can.h"
#include "CanTrcv_Types.h"

/* Module Version Information */
#define CANIF_SW_MAJOR_VERSION    1u
#define CANIF_SW_MINOR_VERSION    0u
#define CANIF_SW_PATCH_VERSION    0u

/* Module ID */
#define CANIF_MODULE_ID           23u

/* API IDs */
#define CANIF_INIT_API_ID                     0u
#define CANIF_SET_CONTROLLER_MODE_API_ID      1u
#define CANIF_TRANSMIT_API_ID                 2u
#define CANIF_SET_PDU_MODE_API_ID             3u
#define CANIF_GET_PDU_MODE_API_ID             4u
#define CANIF_SET_DYNAMIC_TX_ID_API_ID        5u
#define CANIF_SET_TRCV_MODE_API_ID            6u
#define CANIF_GET_TRCV_MODE_API_ID            7u
#define CANIF_CHECK_WAKEUP_API_ID             8u
#define CANIF_RXINDICATION_API_ID             9u
#define CANIF_TXCONFIRMATION_API_ID           10u
#define CANIF_CONTROLLERBUSOFF_API_ID         11u
#define CANIF_CONTROLLERMODEINDICATION_API_ID 12u
#define CANIF_GET_CONTROLLER_MODE_API_ID      13u

/* Error IDs */
#define CANIF_E_UNINIT            0x01u
#define CANIF_E_PARAM_POINTER     0x02u
#define CANIF_E_PARAM_CONTROLLER  0x03u
#define CANIF_E_PARAM_PDU_ID      0x04u
#define CANIF_E_PARAM_LPDU        0x05u
#define CANIF_E_PARAM_LENGTH      0x06u
#define CANIF_E_PARAM_TRCV        0x07u

/* CAN DLC limit (classic 0-8, FD up to 64) */
#define CANIF_MAX_CAN_DLC         64u

/**
 * @brief Initialize CAN Interface
 * @param ConfigPtr Pointer to configuration
 * @details SWS Requirement: CanIf_Init
 * @todo Implement initialization
 * @todo Initialize controller configuration
 */
void CanIf_Init(const CanIf_ConfigType* ConfigPtr);

/**
 * @brief Set controller mode
 * @param ControllerId Controller identifier
 * @param ControllerMode Requested controller mode
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: CanIf_SetControllerMode
 * @todo Implement controller mode setting
 * @todo Call Can driver
 */
Std_ReturnType CanIf_SetControllerMode(
    uint8 ControllerId,
    CanIf_ControllerModeType ControllerMode
);

/**
 * @brief Get controller mode
 * @param ControllerId Controller identifier
 * @param ControllerModePtr Pointer to controller mode
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: CanIf_GetControllerMode
 * @todo Implement controller mode retrieval
 */
Std_ReturnType CanIf_GetControllerMode(
    uint8 ControllerId,
    CanIf_ControllerModeType* ControllerModePtr
);

/**
 * @brief Transmit PDU
 * @param TxPduId PDU identifier for transmission
 * @param PduInfoPtr Pointer to PDU information
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: CanIf_Transmit
 * @todo Implement PDU transmission
 * @todo Map PDU to CAN frame
 * @todo Call Can driver
 */
Std_ReturnType CanIf_Transmit(
    PduIdType TxPduId,
    const PduInfoType* PduInfoPtr
);

/**
 * @brief Set PDU mode for controller
 * @param ControllerId Controller identifier
 * @param PduMode PDU mode
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: CanIf_SetPduMode
 */
Std_ReturnType CanIf_SetPduMode(uint8 ControllerId, CanIf_PduModeType PduMode);

/**
 * @brief Get PDU mode for controller
 * @param ControllerId Controller identifier
 * @param PduModePtr Pointer to PDU mode
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: CanIf_GetPduMode
 */
Std_ReturnType CanIf_GetPduMode(uint8 ControllerId, CanIf_PduModeType* PduModePtr);

/**
 * @brief Set dynamic Tx CAN ID
 * @param CanIfTxSduId PDU identifier
 * @param CanId New CAN ID
 * @details SWS Requirement: CanIf_SetDynamicTxId
 */
void CanIf_SetDynamicTxId(PduIdType CanIfTxSduId, uint32 CanId);

/**
 * @brief Set transceiver mode
 * @param TransceiverId Transceiver identifier
 * @param TransceiverMode Requested transceiver mode
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: CanIf_SetTrcvMode
 */
Std_ReturnType CanIf_SetTrcvMode(uint8 TransceiverId, CanTrcv_TrcvModeType TransceiverMode);

/**
 * @brief Get transceiver mode
 * @param TransceiverId Transceiver identifier
 * @param TransceiverModePtr Pointer to transceiver mode
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: CanIf_GetTrcvMode
 */
Std_ReturnType CanIf_GetTrcvMode(uint8 TransceiverId, CanTrcv_TrcvModeType* TransceiverModePtr);

/**
 * @brief Check wakeup for transceiver
 * @param TransceiverId Transceiver identifier
 * @return E_OK if wakeup detected, E_NOT_OK otherwise
 * @details SWS Requirement: CanIf_CheckWakeup
 */
Std_ReturnType CanIf_CheckWakeup(uint8 TransceiverId);

/**
 * @brief Main function (called periodically)
 * @details SWS Requirement: CanIf_MainFunction
 * @todo Implement periodic processing
 */
void CanIf_MainFunction(void);

/**
 * @brief CAN reception indication (called by Can driver)
 * @param Hth Hardware transmit handle
 * @param Mailbox Pointer to CAN mailbox
 * @details SWS Requirement: CanIf_RxIndication
 * @todo Implement reception handling
 * @todo Route to PduR
 */
void CanIf_RxIndication(
    uint8 Hth,
    const Can_HwType* Mailbox
);

/**
 * @brief CAN transmission confirmation (called by Can driver)
 * @param CanTxPduId CAN PDU identifier
 * @details SWS Requirement: CanIf_TxConfirmation
 * @todo Implement transmission confirmation
 * @todo Route to PduR
 */
void CanIf_TxConfirmation(PduIdType CanTxPduId);

/**
 * @brief Controller bus-off indication (called by Can driver)
 * @param ControllerId Controller identifier
 * @details SWS Requirement: CanIf_ControllerBusOff
 * @todo Implement bus-off handling
 * @todo Report to CanSM
 */
void CanIf_ControllerBusOff(uint8 ControllerId);

/**
 * @brief Controller mode indication (called by Can driver)
 * @param ControllerId Controller identifier
 * @param ControllerMode Controller mode
 * @details SWS Requirement: CanIf_ControllerModeIndication
 * @todo Implement mode indication handling
 * @todo Report to CanSM
 */
void CanIf_ControllerModeIndication(
    uint8 ControllerId,
    CanIf_ControllerModeType ControllerMode
);

#endif /* CANIF_H */


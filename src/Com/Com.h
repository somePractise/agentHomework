/**
 * @file Com.h
 * @brief Communication - Header File
 * @details AUTOSAR SWS R24-11 compliant
 * @module Com
 */

#ifndef COM_H
#define COM_H

#include "Std_Types.h"
#include "Com_Types.h"
#include "PduR_Types.h"

/* Module Version Information */
#define COM_SW_MAJOR_VERSION    1u
#define COM_SW_MINOR_VERSION    0u
#define COM_SW_PATCH_VERSION    0u

/* Module ID */
#define COM_MODULE_ID           20u

/* API IDs */
#define COM_INIT_API_ID         0u
#define COM_SEND_SIGNAL_API_ID  1u
#define COM_RECEIVE_SIGNAL_API_ID 2u
#define COM_MAINFUNCTION_TX_API_ID 3u
#define COM_MAINFUNCTION_RX_API_ID 4u

/* Error IDs */
#define COM_E_UNINIT            0x01u
#define COM_E_PARAM_POINTER     0x02u
#define COM_E_PARAM_SIGNAL_ID   0x03u
#define COM_E_INIT_FAILED       0x04u
#define COM_E_PARAM_LENGTH      0x05u
#define COM_E_RX_TIMEOUT        0x06u

/**
 * @brief Initialize Communication module
 * @param ConfigPtr Pointer to configuration
 * @details SWS Requirement: Com_Init
 * @todo Implement initialization
 * @todo Initialize signal buffers
 * @todo Initialize PDU buffers
 */
void Com_Init(const Com_ConfigType* ConfigPtr);

/**
 * @brief Send signal
 * @param SignalId Signal identifier
 * @param SignalDataPtr Pointer to signal data
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: Com_SendSignal
 * @todo Implement signal transmission
 * @todo Map signal to PDU
 * @todo Trigger PDU transmission
 */
Std_ReturnType Com_SendSignal(
    Com_SignalIdType SignalId,
    const void* SignalDataPtr
);

/**
 * @brief Receive signal
 * @param SignalId Signal identifier
 * @param SignalDataPtr Pointer to signal data buffer
 * @details SWS Requirement: Com_ReceiveSignal
 * @todo Implement signal reception
 * @todo Copy signal data from buffer
 */
void Com_ReceiveSignal(
    Com_SignalIdType SignalId,
    void* SignalDataPtr
);

/**
 * @brief Send signal group
 * @param SignalGroupId Signal group identifier
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: Com_SendSignalGroup
 * @todo Implement signal group transmission
 */
Std_ReturnType Com_SendSignalGroup(Com_SignalGroupIdType SignalGroupId);

/**
 * @brief Receive signal group
 * @param SignalGroupId Signal group identifier
 * @param SignalDataPtr Pointer to signal group data
 * @details SWS Requirement: Com_ReceiveSignalGroup
 * @todo Implement signal group reception
 */
void Com_ReceiveSignalGroup(
    Com_SignalGroupIdType SignalGroupId,
    void* SignalDataPtr
);

/**
 * @brief Main function for transmission
 * @details SWS Requirement: Com_MainFunctionTx
 * @todo Implement transmission scheduling
 * @todo Process pending transmissions
 */
void Com_MainFunctionTx(void);

/**
 * @brief Main function for reception
 * @details SWS Requirement: Com_MainFunctionRx
 * @todo Implement reception processing
 * @todo Process received signals
 */
void Com_MainFunctionRx(void);

/**
 * @brief PDU reception indication (called by PduR)
 * @param RxPduId Received PDU identifier
 * @param PduInfoPtr Pointer to PDU information
 * @details SWS Requirement: Com_RxIndication
 * @todo Implement PDU reception handling
 * @todo Extract signals from PDU
 * @todo Update signal buffers
 */
void Com_RxIndication(
    PduIdType RxPduId,
    const PduInfoType* PduInfoPtr
);

/**
 * @brief PDU transmission confirmation (called by PduR)
 * @param TxPduId Transmitted PDU identifier
 * @param result Transmission result
 * @details SWS Requirement: Com_TxConfirmation
 * @todo Implement transmission confirmation handling
 */
void Com_TxConfirmation(
    PduIdType TxPduId,
    Std_ReturnType result
);

/*
 * AUTOSAR routing/TP hooks (skeletons)
 * - Com_TriggerTransmit: called by lower layer / PduR to request PDU data
 * - Com_CopyTxData / Com_CopyRxData: TP copy callbacks (if TP is used)
 */
Std_ReturnType Com_TriggerTransmit(
    PduIdType TxPduId,
    PduInfoType* PduInfoPtr
);

/* Transport protocol copy callbacks (buffered TP support) */
BufReq_ReturnType Com_CopyTxData(
    PduIdType TxPduId,
    PduInfoType* PduInfoPtr,
    PduLengthType* AvailableDataPtr
);

BufReq_ReturnType Com_CopyRxData(
    PduIdType RxPduId,
    const PduInfoType* PduInfoPtr,
    PduLengthType* BufferSizePtr
);

#endif /* COM_H */


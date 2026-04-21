/**
 * @file PduR.h
 * @brief PDU Router - Header File
 * @details AUTOSAR SWS R24-11 compliant
 * @module PduR
 */

#ifndef PDUR_H
#define PDUR_H

#include "Std_Types.h"
#include "PduR_Types.h"
#include "Com_Types.h"
#include "CanIf_Types.h"

/* Module Version Information */
#define PDUR_SW_MAJOR_VERSION    1u
#define PDUR_SW_MINOR_VERSION    0u
#define PDUR_SW_PATCH_VERSION    0u

/* Module ID */
#define PDUR_MODULE_ID           21u

/* API IDs */
#define PDUR_INIT_API_ID                     0u
#define PDUR_TRANSMIT_API_ID                 1u
#define PDUR_CANIF_RX_INDICATION_API_ID      2u
#define PDUR_CANIF_TX_CONFIRMATION_API_ID    3u
#define PDUR_CANTP_START_OF_RECEPTION_API_ID 4u
#define PDUR_CANTP_COPY_RX_DATA_API_ID       5u
#define PDUR_CANTP_COPY_TX_DATA_API_ID       6u
#define PDUR_TP_TRANSMIT_API_ID              7u
#define PDUR_TP_RECEIVE_API_ID               8u

/* Error IDs */
#define PDUR_E_UNINIT            0x01u
#define PDUR_E_PARAM_POINTER     0x02u
#define PDUR_E_PARAM_PDU_ID      0x03u
#define PDUR_E_INIT_FAILED       0x04u

/**
 * @brief Initialize PDU Router
 * @param ConfigPtr Pointer to configuration
 * @details SWS Requirement: PduR_Init
 * @todo Implement initialization
 * @todo Initialize routing tables
 */
void PduR_Init(const PduR_ConfigType* ConfigPtr);

/**
 * @brief Transmit PDU
 * @param TxPduId PDU identifier for transmission
 * @param PduInfoPtr Pointer to PDU information
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: PduR_Transmit
 * @todo Implement PDU routing
 * @todo Route to lower layer (CanIf)
 */
Std_ReturnType PduR_Transmit(
    PduIdType TxPduId,
    const PduInfoType* PduInfoPtr
);

/**
 * @brief CAN Interface reception indication (called by CanIf)
 * @param RxPduId Received PDU identifier
 * @param PduInfoPtr Pointer to PDU information
 * @details SWS Requirement: PduR_CanIfRxIndication
 * @todo Implement reception routing
 * @todo Route to upper layer (Com)
 */
void PduR_CanIfRxIndication(
    PduIdType RxPduId,
    const PduInfoType* PduInfoPtr
);

/**
 * @brief CAN Interface transmission confirmation (called by CanIf)
 * @param TxPduId Transmitted PDU identifier
 * @param result Transmission result
 * @details SWS Requirement: PduR_CanIfTxConfirmation
 * @todo Implement transmission confirmation routing
 * @todo Route to upper layer (Com)
 */
void PduR_CanIfTxConfirmation(
    PduIdType TxPduId,
    Std_ReturnType result
);

/**
 * @brief Com reception indication (called by PduR)
 * @param RxPduId Received PDU identifier
 * @param PduInfoPtr Pointer to PDU information
 * @details Called by PduR to route to Com
 */
void PduR_ComRxIndication(
    PduIdType RxPduId,
    const PduInfoType* PduInfoPtr
);

/**
 * @brief Com transmission confirmation (called by PduR)
 * @param TxPduId Transmitted PDU identifier
 * @param result Transmission result
 * @details Called by PduR to route to Com
 */
void PduR_ComTxConfirmation(
    PduIdType TxPduId,
    Std_ReturnType result
);

/**
 * @brief Provide TP TX data and trigger CanTp transmit
 * @param TxPduId TP PDU identifier
 * @param data Pointer to SDU data
 * @param length SDU length
 * @return E_OK if accepted, E_NOT_OK otherwise
 */
Std_ReturnType PduR_TpTransmit(
    PduIdType TxPduId,
    const uint8* data,
    PduLengthType length
);

/**
 * @brief Read completed TP RX data
 * @param RxPduId TP PDU identifier
 * @param data Buffer for received SDU
 * @param length In: buffer size, Out: received length
 * @return E_OK if data copied, E_NOT_OK otherwise
 */
Std_ReturnType PduR_TpReceive(
    PduIdType RxPduId,
    uint8* data,
    PduLengthType* length
);

/**
 * @brief CanTp start of reception (called by CanTp)
 * @param RxPduId TP PDU identifier
 * @param info PDU info
 * @param TpSduLength Total SDU length
 * @param bufferSizePtr Pointer to available buffer size
 * @return Buffer request result
 */
BufReq_ReturnType PduR_CanTpStartOfReception(
    PduIdType RxPduId,
    const PduInfoType* info,
    PduLengthType TpSduLength,
    PduLengthType* bufferSizePtr
);

/**
 * @brief CanTp copy Rx data (called by CanTp)
 * @param RxPduId TP PDU identifier
 * @param info PDU info
 * @param bufferSizePtr Pointer to remaining buffer size
 * @return Buffer request result
 */
BufReq_ReturnType PduR_CanTpCopyRxData(
    PduIdType RxPduId,
    const PduInfoType* info,
    PduLengthType* bufferSizePtr
);

/**
 * @brief CanTp copy Tx data (called by CanTp)
 * @param TxPduId TP PDU identifier
 * @param info PDU info
 * @param availableDataPtr Pointer to remaining data length
 * @return Buffer request result
 */
BufReq_ReturnType PduR_CanTpCopyTxData(
    PduIdType TxPduId,
    PduInfoType* info,
    PduLengthType* availableDataPtr
);

/**
 * @brief CanTp Rx indication (called by CanTp)
 * @param RxPduId TP PDU identifier
 * @param result Result of reception
 */
void PduR_CanTpRxIndication(PduIdType RxPduId, Std_ReturnType result);

/**
 * @brief CanTp Tx confirmation (called by CanTp)
 * @param TxPduId TP PDU identifier
 * @param result Result of transmission
 */
void PduR_CanTpTxConfirmation(PduIdType TxPduId, Std_ReturnType result);

#endif /* PDUR_H */


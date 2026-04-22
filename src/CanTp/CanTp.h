/**
 * @file CanTp.h
 * @brief CAN Transport Protocol - Header File
 * @details AUTOSAR SWS R24-11 compliant
 * @module CanTp
 */

#ifndef CANTP_H
#define CANTP_H

#include "Std_Types.h"
#include "PduR_Types.h"

/* Module Version Information */
#define CANTP_SW_MAJOR_VERSION    1u
#define CANTP_SW_MINOR_VERSION    0u
#define CANTP_SW_PATCH_VERSION    0u

/* Module ID */
#define CANTP_MODULE_ID           35u

/* API IDs */
#define CANTP_INIT_API_ID         0u
#define CANTP_TRANSMIT_API_ID     1u
#define CANTP_RXIND_API_ID        2u
#define CANTP_TXCONF_API_ID       3u
#define CANTP_MAINFUNCTION_API_ID 4u

/* Error IDs */
#define CANTP_E_UNINIT            0x01u
#define CANTP_E_PARAM_POINTER     0x02u
#define CANTP_E_PARAM_CHANNEL     0x03u
#define CANTP_E_PARAM_LENGTH      0x04u
#define CANTP_E_INVALID_STATE     0x05u

typedef struct {
    uint8 ChannelId;
    PduIdType TxPduId;
    PduIdType RxPduId;
    uint8* TxBuffer;
    uint16 TxBufferLength;
    uint8* RxBuffer;
    uint16 RxBufferLength;
    uint8 BlockSize;
    uint8 STmin;
    uint16 N_BsTimeoutMs;
    uint16 N_CrTimeoutMs;
    uint16 N_CsTimeoutMs;
    /* ISO 15765-2 network timers added in Phase 5b:
     *   N_As — sender: time from queuing a frame (CanIf_Transmit) until the
     *          CAN controller confirms transmission (CanTp_TxConfirmation).
     *          Expiry aborts the in-flight segmented session with E_NOT_OK.
     *   N_Ar — receiver: time from receiving one frame until the receiver
     *          has consumed it into its local buffer (PduR copy complete).
     * Keep at end of struct so existing positional-init Cfg.c sources stay
     * valid with 0 values (which the runtime treats as "disabled"). */
    uint16 N_AsTimeoutMs;
    uint16 N_ArTimeoutMs;
} CanTp_ChannelConfigType;

typedef struct {
    const CanTp_ChannelConfigType* Channels;
    uint8 ChannelCount;
} CanTp_ConfigType;

/**
 * @brief Initialize CanTp
 * @param ConfigPtr Pointer to configuration
 * @details SWS Requirement: CanTp_Init
 */
void CanTp_Init(const CanTp_ConfigType* ConfigPtr);

/**
 * @brief Transmit TP SDU
 * @param TxPduId PDU identifier
 * @param PduInfoPtr PDU info with SDU data
 * @return E_OK if accepted, E_NOT_OK otherwise
 * @details SWS Requirement: CanTp_Transmit
 */
Std_ReturnType CanTp_Transmit(PduIdType TxPduId, const PduInfoType* PduInfoPtr);

/**
 * @brief Receive indication from lower layer
 * @param RxPduId PDU identifier
 * @param PduInfoPtr PDU info with frame data
 * @details SWS Requirement: CanTp_RxIndication
 */
void CanTp_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr);

/**
 * @brief Tx confirmation from lower layer
 * @param TxPduId PDU identifier
 * @param result Transmission result
 * @details SWS Requirement: CanTp_TxConfirmation
 */
void CanTp_TxConfirmation(PduIdType TxPduId, Std_ReturnType result);

/**
 * @brief Main function (called periodically)
 * @details SWS Requirement: CanTp_MainFunction
 */
void CanTp_MainFunction(void);

#endif /* CANTP_H */

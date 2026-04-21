/**
 * @file CanNm.h
 * @brief CAN Network Management - Header File
 * @details AUTOSAR SWS R24-11 compliant
 * @module CanNm
 */

#ifndef CANNM_H
#define CANNM_H

#include "Std_Types.h"
#include "PduR_Types.h"
#include "Nm.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Module Version Information */
#define CANNM_SW_MAJOR_VERSION    1u
#define CANNM_SW_MINOR_VERSION    0u
#define CANNM_SW_PATCH_VERSION    0u

/* Module ID */
#define CANNM_MODULE_ID           30u

/* API IDs */
#define CANNM_INIT_API_ID         0u
#define CANNM_NETWORK_REQUEST_API_ID 1u
#define CANNM_NETWORK_RELEASE_API_ID 2u
#define CANNM_GET_STATE_API_ID    3u
#define CANNM_MAINFUNCTION_API_ID 4u
#define CANNM_RXIND_API_ID        5u
#define CANNM_TXCONF_API_ID       6u

/* Error IDs */
#define CANNM_E_UNINIT            0x01u
#define CANNM_E_PARAM_POINTER     0x02u
#define CANNM_E_PARAM_NETWORK     0x03u
#define CANNM_E_PARAM_PDU_ID      0x04u

typedef struct {
    uint8 NetworkHandle;
    uint8 NodeId;
    PduIdType TxPduId;
    PduIdType RxPduId;
    uint16 MsgCycleTimeMs;
    uint16 TimeoutTimeMs;
    uint16 WaitBusSleepTimeMs;
    uint16 RepeatMessageTimeMs;
} CanNm_NetworkConfigType;

typedef struct {
    const CanNm_NetworkConfigType* Networks;
    uint8 NetworkCount;
} CanNm_ConfigType;

/**
 * @brief Initialize CAN NM
 * @param ConfigPtr Pointer to configuration
 * @details SWS Requirement: CanNm_Init
 */
void CanNm_Init(const CanNm_ConfigType* ConfigPtr);

/**
 * @brief Request network
 * @param NetworkHandle Network handle
 * @details SWS Requirement: CanNm_NetworkRequest
 */
void CanNm_NetworkRequest(uint8 NetworkHandle);

/**
 * @brief Release network
 * @param NetworkHandle Network handle
 * @details SWS Requirement: CanNm_NetworkRelease
 */
void CanNm_NetworkRelease(uint8 NetworkHandle);

/**
 * @brief Get state and mode
 * @param NetworkHandle Network handle
 * @param StatePtr Pointer to state
 * @param ModePtr Pointer to mode
 * @return E_OK if successful, E_NOT_OK otherwise
 * @details SWS Requirement: CanNm_GetState
 */
Std_ReturnType CanNm_GetState(uint8 NetworkHandle, Nm_StateType* StatePtr, Nm_ModeType* ModePtr);

/**
 * @brief Main function (called periodically)
 * @details SWS Requirement: CanNm_MainFunction
 */
void CanNm_MainFunction(void);

/**
 * @brief Rx indication from lower layer
 * @param RxPduId PDU identifier
 * @param PduInfoPtr PDU info
 * @details SWS Requirement: CanNm_RxIndication
 */
void CanNm_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr);

/**
 * @brief Tx confirmation from lower layer
 * @param TxPduId PDU identifier
 * @param result Transmission result
 * @details SWS Requirement: CanNm_TxConfirmation
 */
void CanNm_TxConfirmation(PduIdType TxPduId, Std_ReturnType result);

#ifdef __cplusplus
}
#endif

#endif /* CANNM_H */

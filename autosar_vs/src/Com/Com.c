/*
 * Minimal Com module implementation for unit tests.
 * Implements packing/unpacking and shadow buffer atomicity semantics
 * Uses com_pack_bits / com_unpack_bits helpers.
 */

#include "Com.h"
#include "../Det.h"
#include <string.h>

/* Local identifications for Det reporting */
#define COM_MODULE_ID           20u
#define COM_INIT_API_ID         0u
#define COM_SEND_SIGNAL_API_ID  1u
#define COM_RECEIVE_SIGNAL_API_ID 2u
#define COM_TRIGGER_TX_API_ID   3u

#define COM_E_PARAM_POINTER     0x01u
#define COM_E_PARAM_SIGNAL_ID   0x02u
#define COM_E_PARAM_LENGTH      0x03u
#define COM_E_UNINIT            0x04u

/* Maximum PDU size supported by this test implementation */
#define COM_MAX_PDU_LENGTH 64u

static const Com_ConfigType* Com_ConfigPtr = (const Com_ConfigType*)NULL_PTR;
static uint8 Com_ShadowPdu[COM_MAX_PDU_LENGTH];

Std_ReturnType Com_Init(const Com_ConfigType* config)
{
    if (config == (const Com_ConfigType*)NULL_PTR) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_INIT_API_ID, COM_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    Com_ConfigPtr = config;
    /* initialize shadow to zero */
    (void)memset(Com_ShadowPdu, 0, (size_t)COM_MAX_PDU_LENGTH);
    return E_OK;
}

Std_ReturnType Com_SendSignal(PduIdType pduId, uint32 startBit, uint8 bitLength, uint64 value)
{
    if (Com_ConfigPtr == (const Com_ConfigType*)NULL_PTR) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_SEND_SIGNAL_API_ID, COM_E_UNINIT);
        return E_NOT_OK;
    }

    if (pduId >= Com_ConfigPtr->PduCount) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_SEND_SIGNAL_API_ID, COM_E_PARAM_SIGNAL_ID);
        return E_NOT_OK;
    }

    /* Atomic write via temporary buffer then memcpy */
    uint8 tmp[COM_MAX_PDU_LENGTH];
    (void)memcpy(tmp, Com_ShadowPdu, (size_t)COM_MAX_PDU_LENGTH);

    com_pack_bits(tmp, (size_t)startBit, (size_t)bitLength, value);

    /* replace shadow atomically (memcpy is atomic at caller level) */
    (void)memcpy(Com_ShadowPdu, tmp, (size_t)COM_MAX_PDU_LENGTH);

    return E_OK;
}

Std_ReturnType Com_ReceiveSignal(PduIdType pduId, uint32 startBit, uint8 bitLength, uint64* outValue)
{
    if (outValue == (uint64*)NULL_PTR) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_RECEIVE_SIGNAL_API_ID, COM_E_PARAM_POINTER);
        return E_NOT_OK;
    }
    if (Com_ConfigPtr == (const Com_ConfigType*)NULL_PTR) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_RECEIVE_SIGNAL_API_ID, COM_E_UNINIT);
        return E_NOT_OK;
    }

    if (pduId >= Com_ConfigPtr->PduCount) {
        return E_NOT_OK;
    }

    *outValue = com_unpack_bits(Com_ShadowPdu, (size_t)startBit, (size_t)bitLength);
    return E_OK;
}

Std_ReturnType Com_TriggerTransmit(PduIdType pduId, PduInfoType* PduInfoPtr)
{
    if (Com_ConfigPtr == (const Com_ConfigType*)NULL_PTR) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_TRIGGER_TX_API_ID, COM_E_UNINIT);
        return E_NOT_OK;
    }
    if (PduInfoPtr == (PduInfoType*)NULL_PTR) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_TRIGGER_TX_API_ID, COM_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (pduId >= Com_ConfigPtr->PduCount) {
        Det_ReportError(COM_MODULE_ID, 0u, COM_TRIGGER_TX_API_ID, COM_E_PARAM_SIGNAL_ID);
        return E_NOT_OK;
    }

    /* Copy available bytes from shadow into provided buffer up to configured length */
    uint32 cfgLen = Com_ConfigPtr->PduConfig[pduId].Length;
    uint32 copyLen = (PduInfoPtr->SduLength < cfgLen) ? PduInfoPtr->SduLength : cfgLen;
    (void)memcpy(PduInfoPtr->SduDataPtr, Com_ShadowPdu, (size_t)copyLen);

    /* Call TxConfirmation immediately for tests */
    if (Com_ConfigPtr->PduConfig[pduId].TxConfirmation != (Com_TxConfirmationType)NULL_PTR) {
        Com_ConfigPtr->PduConfig[pduId].TxConfirmation(pduId);
    }

    return E_OK;
}

void Com_MainFunctionTx(void)
{
    /* For this minimal implementation nothing is scheduled. Tests call APIs directly. */
    return;
}

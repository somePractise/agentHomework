#include "PduR_Stub.h"
#include <string.h>

static uint8 g_rxCalled = 0u;
static uint8 g_txCalled = 0u;
static PduIdType g_lastPduId = 0u;
static uint16 g_lastLen = 0u;
static uint8 g_lastData[64];

void PduRStub_Reset(void)
{
    g_rxCalled = 0u;
    g_txCalled = 0u;
    g_lastPduId = 0u;
    g_lastLen = 0u;
    (void)memset(g_lastData, 0, sizeof(g_lastData));
}

uint8 PduRStub_RxCalled(void)
{
    return g_rxCalled;
}

uint8 PduRStub_TxCalled(void)
{
    return g_txCalled;
}

PduIdType PduRStub_LastPduId(void)
{
    return g_lastPduId;
}

uint16 PduRStub_LastLength(void)
{
    return g_lastLen;
}

const uint8* PduRStub_LastData(void)
{
    return g_lastData;
}

void PduR_CanIfRxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr)
{
    if (PduInfoPtr == NULL_PTR) {
        return;
    }

    g_rxCalled = 1u;
    g_lastPduId = RxPduId;
    g_lastLen = PduInfoPtr->SduLength;
    if (PduInfoPtr->SduLength <= sizeof(g_lastData)) {
        (void)memcpy(g_lastData, PduInfoPtr->SduDataPtr, PduInfoPtr->SduLength);
    }
}

void PduR_CanIfTxConfirmation(PduIdType TxPduId, Std_ReturnType result)
{
    (void)result;
    g_txCalled = 1u;
    g_lastPduId = TxPduId;
}

void PduR_ComRxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr)
{
    (void)RxPduId;
    (void)PduInfoPtr;
}

void PduR_ComTxConfirmation(PduIdType TxPduId, Std_ReturnType result)
{
    (void)TxPduId;
    (void)result;
}

void PduR_Init(const PduR_ConfigType* ConfigPtr)
{
    (void)ConfigPtr;
}

Std_ReturnType PduR_Transmit(PduIdType TxPduId, const PduInfoType* PduInfoPtr)
{
    (void)TxPduId;
    (void)PduInfoPtr;
    return E_OK;
}

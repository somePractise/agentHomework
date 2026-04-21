/* Minimal Can driver sandbox implementation for unit tests */

#include "Can.h"
#include <string.h>
#include "../PduR/PduR.h" /* allow Can to call back into CanIf via PduR if tests want */

static Std_ReturnType nextResult = E_OK;
static uint8 called = 0u;
static PduIdType lastPdu = 0u;
static uint8 lastData[64];
static uint32 lastLen = 0u;

void Can_Reset(void)
{
    nextResult = E_OK;
    called = 0u;
    lastPdu = 0u;
    lastLen = 0u;
    memset(lastData, 0, sizeof(lastData));
}

void Can_SetNextTransmitResult(Std_ReturnType r)
{
    nextResult = r;
}

uint8 Can_WasCalled(void) { return called; }
PduIdType Can_LastPduId(void) { return lastPdu; }
uint32 Can_LastLength(void) { return lastLen; }
const uint8* Can_LastData(void) { return lastData; }

Std_ReturnType Can_Transmit(PduIdType hth, const PduInfoType* PduInfoPtr)
{
    if (PduInfoPtr == (PduInfoType*)NULL_PTR) {
        return E_NOT_OK;
    }
    called = 1u;
    lastPdu = hth;
    lastLen = PduInfoPtr->SduLength;
    if (PduInfoPtr->SduDataPtr != (uint8*)NULL_PTR && PduInfoPtr->SduLength <= sizeof(lastData)) {
        memcpy(lastData, PduInfoPtr->SduDataPtr, (size_t)PduInfoPtr->SduLength);
    }

    return nextResult;
}

/* Simulate lower-layer calling upper-layer confirmation */
void Can_TxConfirmation(PduIdType hth)
{
    /* In real stack, CanIf is upper layer of Can; call the CanIf confirmation API */
    extern void CanIf_TxConfirmation(uint32_t);
    CanIf_TxConfirmation(hth);
}

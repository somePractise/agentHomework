/**
 * @file Com_Stub.c
 * @brief Minimal Com-layer stub for unit tests that call into PduR ->
 *        PduR_ComRxIndication / PduR_ComTxConfirmation paths.
 *
 * Only the symbols PduR forwards to are provided. Swap in the real
 * src/Com/Com.c if the test needs signal unpack/pack behaviour.
 */

#include "Std_Types.h"
#include "PduR_Types.h"   /* PduIdType, PduInfoType */

void Com_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr)
{
    (void)RxPduId;
    (void)PduInfoPtr;
}

void Com_TxConfirmation(PduIdType TxPduId, Std_ReturnType result)
{
    (void)TxPduId;
    (void)result;
}

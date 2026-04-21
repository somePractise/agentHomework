#include "Std_Types.h"
#include "PduR_Types.h"
#include "Nm.h"

void CanNm_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr)
{
    (void)RxPduId;
    (void)PduInfoPtr;
}

void CanNm_TxConfirmation(PduIdType TxPduId, Std_ReturnType result)
{
    (void)TxPduId;
    (void)result;
}

void CanNm_NetworkRequest(uint8 NetworkHandle)
{
    (void)NetworkHandle;
}

void CanNm_NetworkRelease(uint8 NetworkHandle)
{
    (void)NetworkHandle;
}

Std_ReturnType CanNm_GetState(uint8 NetworkHandle, Nm_StateType* StatePtr, Nm_ModeType* ModePtr)
{
    (void)NetworkHandle;

    if (StatePtr == NULL_PTR || ModePtr == NULL_PTR) {
        return E_NOT_OK;
    }

    *StatePtr = NM_STATE_BUS_SLEEP;
    *ModePtr = NM_MODE_BUS_SLEEP;
    return E_OK;
}

void CanNm_MainFunction(void)
{
}

/* Unit tests for CanIf routing, confirmation, and error paths */

#include <stdio.h>
#include <string.h>
#include "../../include/Std_Types.h"
#include "../src/CanIf/CanIf.h"
#include "../src/Can/Can.h"
#include "../src/PduR/PduR.h"

static PduIdType routeMap[] = { 10u, 11u };
static uint32 pduLen[] = { 8u, 4u };
static const CanIf_ConfigType CanIf_Config = {
    .CanIfPduCount = 2u,
    .RouteToPdu = routeMap,
    .PduLength = pduLen
};

int main(void)
{
    Std_ReturnType r;
    PduInfoType info;
    uint8 txdata[8] = { 0xAA,0xBB,0xCC,0xDD,0x11,0x22,0x33,0x44 };

    /* init modules */
    Can_Reset();
    PduR_Reset();
    r = CanIf_Init(&CanIf_Config);
    if (r != E_OK) {
        printf("CanIf_Init failed\n");
        return 1;
    }

    /* Test 1: successful transmit routing */
    info.SduDataPtr = txdata;
    info.SduLength = 8u;
    r = CanIf_Transmit(0u, &info);
    if (r != E_OK) {
        printf("CanIf_Transmit returned error\n");
        return 2;
    }
    if (!Can_WasCalled()) {
        printf("Can_Transmit was not called\n");
        return 3;
    }
    if (Can_LastPduId() != 0u) {
        printf("Can_Transmit called with wrong PDU id %u\n", (unsigned)Can_LastPduId());
        return 4;
    }

    /* simulate confirmation from Can driver */
    Can_TxConfirmation(0u);
    if (!PduR_WasConfirmed()) {
        printf("PduR did not receive confirmation\n");
        return 5;
    }
    if (PduR_LastConfirmed() != 10u) {
        printf("PduR confirmation mapped to wrong id %u\n", (unsigned)PduR_LastConfirmed());
        return 6;
    }

    /* Test 2: transmit failure path propagated from CAN */
    Can_Reset();
    PduR_Reset();
    Can_SetNextTransmitResult(E_NOT_OK);
    r = CanIf_Transmit(0u, &info);
    if (r != E_NOT_OK) {
        printf("CanIf_Transmit should have returned E_NOT_OK on CAN failure\n");
        return 7;
    }
    if (PduR_WasConfirmed()) {
        printf("PduR should not be confirmed on failed transmit\n");
        return 8;
    }

    /* Test 3: invalid pdu id */
    r = CanIf_Transmit(5u, &info);
    if (r != E_NOT_OK) {
        printf("CanIf_Transmit should reject invalid PDU id\n");
        return 9;
    }

    /* Test 4: length mismatch */
    info.SduLength = 12u; /* longer than configured 8 */
    r = CanIf_Transmit(0u, &info);
    if (r != E_NOT_OK) {
        /* expected E_NOT_OK */
    } else {
        printf("CanIf_Transmit should return E_NOT_OK when length exceeds configured\n");
        return 10;
    }

    printf("CanIf unit tests passed\n");
    return 0;
}

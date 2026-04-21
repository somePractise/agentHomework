/*
 * Simple unit tests for PduR routing and TP buffering
 */

#include <stdio.h>
#include <string.h>
#include "../../include/Std_Types.h"
#include "../src/PduR/PduR.h"
#include "../src/PduR/PduR_Cfg.h"
#include "../../tests/unit/stubs/CanIf_Stub.h"

int main(void)
{
    Std_ReturnType r;
    PduInfoType info;
    uint8 txdata[4] = { 0x11, 0x22, 0x33, 0x44 };

    /* Reset stub and init PduR */
    CanIfStub_Reset();
    PduR_Init(&PduR_Config);

    /* Test 1: Transmit routing - should call CanIf_Transmit with lower layer PDU id */
    info.SduDataPtr = txdata;
    info.SduLength = 4u;
    info.MetaDataPtr = NULL_PTR;

    r = PduR_Transmit(0u, &info);
    if (r != E_OK) {
        printf("PduR_Transmit returned error\n");
        return 1;
    }
    if (!CanIfStub_WasCalled()) {
        printf("CanIf was not called by PduR_Transmit\n");
        return 2;
    }
    if (CanIfStub_LastPduId() != 0u) {
        printf("CanIf called with unexpected PDU id %u\n", CanIfStub_LastPduId());
        return 3;
    }
    if (CanIfStub_LastLength() != 4u) {
        printf("CanIf called with unexpected length %u\n", CanIfStub_LastLength());
        return 4;
    }

    /* Test 2: TP receive buffering flow - simulate segmented reception via PduR CanTp APIs */
    PduLengthType bufAvail = 0u;
    r = (Std_ReturnType)PduR_CanTpStartOfReception(4u, NULL, 10u, &bufAvail);
    if (r != BUFREQ_OK) {
        printf("StartOfReception failed (ret=%d)\n", (int)r);
        return 5;
    }

    uint8 part1[6] = { 1,2,3,4,5,6 };
    info.SduDataPtr = part1;
    info.SduLength = 6u;
    info.MetaDataPtr = NULL_PTR;
    r = (Std_ReturnType)PduR_CanTpCopyRxData(4u, &info, &bufAvail);
    if (r != BUFREQ_OK) {
        printf("CopyRxData part1 failed\n");
        return 6;
    }

    uint8 part2[4] = { 7,8,9,10 };
    info.SduDataPtr = part2;
    info.SduLength = 4u;
    r = (Std_ReturnType)PduR_CanTpCopyRxData(4u, &info, &bufAvail);
    if (r != BUFREQ_OK) {
        printf("CopyRxData part2 failed\n");
        return 7;
    }

    /* Indicate reception complete */
    PduR_CanTpRxIndication(4u, E_OK);

    /* Now read assembled SDU via PduR_TpReceive */
    uint8 out[16];
    PduLengthType outLen = sizeof(out);
    r = PduR_TpReceive(4u, out, &outLen);
    if (r != E_OK) {
        printf("PduR_TpReceive failed\n");
        return 8;
    }
    if (outLen != 10u) {
        printf("PduR_TpReceive returned wrong length %u\n", outLen);
        return 9;
    }
    for (uint8 i = 0u; i < outLen; i++) {
        uint8 expected = (uint8)(i + 1u);
        if (out[i] != expected) {
            printf("TP reassembled mismatch at %u: got %u expected %u\n", i, out[i], expected);
            return 10;
        }
    }

    printf("PduR unit tests passed\n");
    return 0;
}

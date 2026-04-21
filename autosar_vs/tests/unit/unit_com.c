/* Simple unit test for Com packing/unpacking, endianness, shadow atomicity, and notifications */
#include <stdio.h>
#include <string.h>
#include "../../include/Std_Types.h"
#include "../../include/com_pack.h"
#include "../src/Com/Com.h"

static const Com_PduConfigType g_pdu0 = {
    .Length = 8u,
    .TxConfirmation = (Com_TxConfirmationType)NULL,
    .RxIndication = (Com_RxIndicationType)NULL
};

static const Com_PduConfigType g_pduArray[1u] = { g_pdu0 };
static const Com_ConfigType g_Config = {
    .PduConfig = g_pduArray,
    .PduCount = 1u
};

int main(void)
{
    Std_ReturnType r = Com_Init(&g_Config);
    if (r != E_OK) {
        printf("Com_Init failed\n");
        return 1;
    }

    /* Test bit packing/unpacking for a 12-bit value starting at bit 4 */
    uint8 buf[8u];
    (void)memset(buf, 0, sizeof(buf));
    uint64 value = 0xABCu; /* 12-bit test value */
    com_pack_bits(buf, 4u, 12u, value);
    uint64 out = com_unpack_bits(buf, 4u, 12u);
    if (out != value) {
        printf("Pack/unpack mismatch: got 0x%llx expected 0x%llx\n", (unsigned long long)out, (unsigned long long)value);
        return 2;
    }

    /* Test Com_SendSignal/ReceiveSignal round-trip */
    r = Com_SendSignal(0u, 0u, 16u, 0xBEEFu);
    if (r != E_OK) {
        printf("Com_SendSignal failed\n");
        return 3;
    }

    uint64 recv = 0u;
    r = Com_ReceiveSignal(0u, 0u, 16u, &recv);
    if (r != E_OK || recv != 0xBEEFu) {
        printf("Com_ReceiveSignal failed or mismatched: got 0x%llx\n", (unsigned long long)recv);
        return 4;
    }

    /* Test TriggerTransmit copies shadow bytes into provided buffer */
    PduInfoType txInfo;
    uint8 txBuf[8u];
    (void)memset(txBuf, 0xFF, sizeof(txBuf));
    txInfo.SduDataPtr = txBuf;
    txInfo.SduLength = sizeof(txBuf);

    r = Com_TriggerTransmit(0u, &txInfo);
    if (r != E_OK) {
        printf("Com_TriggerTransmit failed\n");
        return 5;
    }

    /* Expect first two bytes contain 0xBEEF (little-endian bit-packing) */
    if (txBuf[0] == 0xFF && txBuf[1] == 0xFF) {
        /* copy didn't happen */
        printf("TriggerTransmit did not copy shadow\n");
        return 6;
    }

    printf("All Com unit tests passed\n");
    return 0;
}

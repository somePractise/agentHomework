/* Unit test for Det integration with Com and Rte in autosar_vs */
#include <stdio.h>
#include "../../include/Std_Types.h"
#include "../../include/com_pack.h"
#include "../src/Com/Com.h"
#include "../src/Det.h"
#include "../include/Rte.h"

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
    Det_Init();

    /* Call Com_SendSignal before Com_Init -> should report Det error */
    (void)Com_SendSignal(0u, 0u, 8u, 0u);
    if (Det_GetErrorCount() != 1u) {
        printf("Det did not record Com uninit error\n");
        return 1;
    }
    Det_ErrorType e = Det_GetLastError();
    if (e.ModuleId != 20u) {
        printf("Unexpected module id %u\n", (unsigned)e.ModuleId);
        return 2;
    }

    /* Initialize Com and trigger invalid PDU id to cause second error */
    if (Com_Init(&g_Config) != E_OK) {
        printf("Com_Init failed in unit_det\n");
        return 3;
    }

    (void)Com_SendSignal(5u, 0u, 8u, 0u); /* invalid pduId */
    if (Det_GetErrorCount() != 2u) {
        printf("Det did not record Com invalid-pdu error\n");
        return 4;
    }

    /* Rte write with invalid port should report Det error */
    uint8 buf[4] = {0};
    (void)Rte_Write(RTE_MAX_PORTS, buf, 1u);
    if (Det_GetErrorCount() != 3u) {
        printf("Det did not record Rte invalid-port error\n");
        return 5;
    }

    printf("Det integration unit test passed\n");
    return 0;
}

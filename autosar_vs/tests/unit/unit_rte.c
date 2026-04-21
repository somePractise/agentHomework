#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
#include "Rte.h"

int main(void)
{
    Rte_Init();

    uint32_t v = 0x12345678u;
    uint32_t r = 0u;

    if (Rte_Write(1u, &v, sizeof(v)) != RTE_E_OK) {
        printf("Rte_Write failed\n");
        return 2;
    }

    if (Rte_Read(1u, &r, sizeof(r)) != RTE_E_OK) {
        printf("Rte_Read failed\n");
        return 3;
    }

    if (r != v) {
        printf("Rte value mismatch: wrote 0x%08x read 0x%08x\n", (unsigned)v, (unsigned)r);
        return 4;
    }

    /* test partial read (larger buffer than written) */
    uint8_t buf[8];
    memset(buf, 0xAA, sizeof(buf));
    if (Rte_Read(1u, buf, sizeof(buf)) != RTE_E_OK) {
        printf("Rte_Read partial failed\n");
        return 5;
    }

    /* first 4 bytes should match v, rest zero */
    uint32_t v2;
    memcpy(&v2, buf, sizeof(v2));
    if (v2 != v) {
        printf("Partial read mismatch\n");
        return 6;
    }
    for (size_t i = 4; i < sizeof(buf); ++i) {
        if (buf[i] != 0) {
            printf("Partial read tail not zero\n");
            return 7;
        }
    }

    printf("unit_rte: OK\n");
    return 0;
}

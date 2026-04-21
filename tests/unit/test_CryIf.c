/*
 * Minimal unit test stub for CryIf module.
 * This is a lightweight test that can be expanded to the project's test framework.
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "CryIf.h"

int main(void)
{
    uint8_t src[] = { 0x01, 0x02, 0x03, 0x04 };
    uint8_t dst[sizeof(src)];
    uint8_t out[sizeof(src)];

    /* Test init */
    assert(CryIf_Init() == CRYIF_OK);

    /* Test encrypt (stub: pass-through) */
    assert(CryIf_Encrypt(src, dst, sizeof(src)) == CRYIF_OK);
    assert(memcmp(src, dst, sizeof(src)) == 0);

    /* Test decrypt (stub: pass-through) */
    assert(CryIf_Decrypt(dst, out, sizeof(dst)) == CRYIF_OK);
    assert(memcmp(dst, out, sizeof(dst)) == 0);

    /* Test null pointers */
    assert(CryIf_Encrypt(NULL, dst, 1) == CRYIF_NOT_OK);
    assert(CryIf_Decrypt(dst, NULL, 1) == CRYIF_NOT_OK || CryIf_Decrypt(dst, NULL, 1) == CRYIF_NOT_OK);

    printf("test_CryIf: all assertions passed\n");
    return 0;
}

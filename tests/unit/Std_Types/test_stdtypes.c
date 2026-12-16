#include <stdio.h>
#include <stdint.h>

#include "Std_Types/Std_Types.h"

#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
#define STATIC_ASSERT(cond, msg) _Static_assert((cond), msg)
#else
/* Fallback that still fails compilation with a usable diagnostic on most compilers. */
#define STATIC_ASSERT(cond, msg) typedef char static_assertion_##msg[(cond) ? 1 : -1]
#endif

/*
 * Contract checks for Std_Types return codes.
 *
 * Requirements evidence scope: only the return-code portion of Std_Types-REQ-001.
 * Each check is compile-time and does not depend on NDEBUG.
 */
STATIC_ASSERT(_Generic((Std_ReturnType *)0, uint8_t *: 1, default: 0),
              "Std_ReturnType must be compatible with uint8_t");
STATIC_ASSERT((E_OK) == 0x00u, E_OK_must_equal_0x00u);
STATIC_ASSERT((E_NOT_OK) == 0x01u, E_NOT_OK_must_equal_0x01u);
STATIC_ASSERT((E_PENDING) == 0x02u, E_PENDING_must_equal_0x02u);

int main(void)
{
    printf("test_stdtypes: PASS\n");
    return 0;
}

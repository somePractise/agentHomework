#include <stdio.h>
#include <stdint.h>

#include "Std_Types/Std_Types.h"

/*
 * Contract checks for Std_Types return codes.
 *
 * Requirements evidence scope: only the return-code portion of Std_Types-REQ-001.
 * Each check is compile-time and does not depend on NDEBUG.
 */
#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
_Static_assert(_Generic((Std_ReturnType *)0, uint8_t * : 1, default : 0),
               "Std_ReturnType must be compatible with uint8_t");
_Static_assert((E_OK) == 0x00u, "E_OK must equal 0x00u");
_Static_assert((E_NOT_OK) == 0x01u, "E_NOT_OK must equal 0x01u");
_Static_assert((E_PENDING) == 0x02u, "E_PENDING must equal 0x02u");
#else
/*
 * C11 _Static_assert is not available; fail compilation via negative array size.
 * Keeping the four checks as-is (no wrapper macro) to avoid losing diagnostics.
 */
typedef char Std_ReturnType_must_be_compatible_with_uint8[
    _Generic((Std_ReturnType *)0, uint8_t * : 1, default : -1)];
typedef char E_OK_must_equal_0x00u[((E_OK) == 0x00u) ? 1 : -1];
typedef char E_NOT_OK_must_equal_0x01u[((E_NOT_OK) == 0x01u) ? 1 : -1];
typedef char E_PENDING_must_equal_0x02u[((E_PENDING) == 0x02u) ? 1 : -1];
#endif

int main(void)
{
    printf("test_stdtypes: PASS\n");
    return 0;
}

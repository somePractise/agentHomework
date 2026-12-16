#include <stdio.h>
#include <stdint.h>

#include "Std_Types/Std_Types.h"

/*
 * Contract checks for Std_Types return codes.
 *
 * Requirements evidence scope: only the return-code portion of Std_Types-REQ-001.
 * Each check is compile-time and does not depend on NDEBUG.
 */
_Static_assert(_Generic((Std_ReturnType *)0, uint8_t * : 1, default : 0),
               "Std_ReturnType must be compatible with uint8_t");
_Static_assert((E_OK) == 0x00u, "E_OK must equal 0x00u");
_Static_assert((E_NOT_OK) == 0x01u, "E_NOT_OK must equal 0x01u");
_Static_assert((E_PENDING) == 0x02u, "E_PENDING must equal 0x02u");

int main(void)
{
    printf("test_stdtypes: PASS\n");
    return 0;
}

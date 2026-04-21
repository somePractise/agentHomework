#include <stdint.h>

/*
 * TC377 fallback startup.
 * Used only when no toolchain-provided startup is linked.
 */

extern int main(void);

void _start(void)
{
    /* No C runtime initialization in fallback startup. */
    (void)main();

    while (1) {
    }
}

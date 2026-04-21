#include <stdint.h>

/*
 * TC377 fallback interrupt vector table.
 * Toolchain startup provides the real TriCore vector layout.
 */

typedef void (*IsrHandler)(void);

void Default_Handler(void)
{
    while (1) {
    }
}

__attribute__((weak)) void Cpu0_Trap_Handler(void) { Default_Handler(); }
__attribute__((weak)) void Cpu0_Int_Handler(void) { Default_Handler(); }

__attribute__((section(".inttab")))
const IsrHandler g_IsrVectorTable[] = {
    Cpu0_Trap_Handler,
    Cpu0_Int_Handler
};

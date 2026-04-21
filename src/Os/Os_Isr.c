/**
 * @file Os_Isr.c
 * @brief ISR entry points for OS (stubs)
 */

#include "Os_Isr.h"
#include "Os.h"

void Os_Isr_Timer0(void)
{
    (void)IncrementCounter(0u);
}

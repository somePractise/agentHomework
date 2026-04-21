/* unit_schm.c - tests for SchM behavior */
#include "SchM.h"
#include <stdio.h>
#include <assert.h>

/* Provide a mock time source for deterministic tests */
static uint32_t mock_time = 1000u;
uint32_t SchM_GetTimeUs(void) { return mock_time; }

/* Track IRQ enable/disable calls */
static int irq_disabled_calls = 0;
void SchM_DisableIRQs(void) { irq_disabled_calls++; }
void SchM_EnableIRQs(void) { irq_disabled_calls--; }

int main(void)
{
    /* basic enter/exit increments irq disable */
    SchM_SetBudgetUs(SchM_Module_EcuM, 50);
    assert(!SchM_IsInISR());
    SchM_Enter_EcuM();
    assert(irq_disabled_calls == 1);

    /* nested enter should not call disable again */
    SchM_Enter_EcuM();
    assert(irq_disabled_calls == 1);

    /* advance time within budget */
    mock_time += 30;
    SchM_Exit_EcuM();
    assert(irq_disabled_calls == 1);

    /* exit last, within budget -> no printed violation; irq re-enabled */
    mock_time += 10;
    SchM_Exit_EcuM();
    assert(irq_disabled_calls == 0);

    /* timing violation path */
    SchM_Enter_EcuM();
    mock_time += 200; /* exceed 50us budget */
    SchM_Exit_EcuM();

    /* ISR enter/exit tracking */
    SchM_IsrEnter();
    assert(SchM_IsInISR());
    SchM_IsrExit();
    assert(!SchM_IsInISR());

    puts("unit_schm: PASS");
    return 0;
}

/*
 * SchM.c - Hardened schedule manager helpers for unit-testing and ASIL D tracing
 * - Tracks critical section nesting per-module
 * - Saves/restores IRQ state via platform hooks
 * - Tracks ISR nesting and provides SchM_IsInISR()
 * - Measures enter/exit durations and enforces simple budget checks
 */

#include "SchM.h"
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

/* Simple platform hook implementations — weak-style: users may replace
 * by providing their own functions with the same names at link time. */

/* Default IRQ disable/enable: no-op (must be provided by platform for real HW) */
void SchM_DisableIRQs(void) { /* no-op default */ }
void SchM_EnableIRQs(void) { /* no-op default */ }

/* Default time source: monotonic microsecond counter for timing checks.
 * Default returns 0 which disables timing checks unless overridden. */
uint32_t SchM_GetTimeUs(void) { return 0u; }

/* Internal state */
static volatile uint32_t irq_lock_count = 0u; /* protection for global IRQ disable */
static volatile uint32_t isr_nesting = 0u;
static uint32_t enter_time_us[SchM_Module_Count];
static uint32_t budget_us[SchM_Module_Count];
static uint32_t nesting_count[SchM_Module_Count];

/* Helpers */
bool SchM_IsInISR(void) { return isr_nesting != 0u; }

void SchM_IsrEnter(void)
{
    /* Called from ISR prologue — increment nesting. No IRQ masking here. */
    ++isr_nesting;
}

void SchM_IsrExit(void)
{
    if (isr_nesting > 0u) {
        --isr_nesting;
    }
}

void SchM_SetBudgetUs(SchM_ModuleType m, uint32_t budget)
{
    if (m < SchM_Module_Count) {
        budget_us[m] = budget;
    }
}

/* Core critical section: per-module nesting with global IRQ disable on first enter.
 * Behavior: first Enter for module performs SchM_DisableIRQs() and records time.
 * Subsequent nested enters increment nesting_count. Exit decrements and on zero
 * restores IRQs and validates timing budgets.
 */
void SchM_Enter(SchM_ModuleType m)
{
    if (m >= SchM_Module_Count) return;

    /* disable IRQs on first global entry */
    if (irq_lock_count == 0u) {
        SchM_DisableIRQs();
    }
    ++irq_lock_count;

    /* record per-module nesting */
    if (nesting_count[m] == 0u) {
        /* first entry for module, record enter time */
        enter_time_us[m] = SchM_GetTimeUs();
    }
    ++nesting_count[m];
}

void SchM_Exit(SchM_ModuleType m)
{
    if (m >= SchM_Module_Count) return;

    if (nesting_count[m] == 0u) {
        /* unmatched exit — safety callback could be added */
        return;
    }

    --nesting_count[m];
    if (nesting_count[m] == 0u) {
        /* timing check */
        uint32_t now = SchM_GetTimeUs();
        uint32_t start = enter_time_us[m];
        if (budget_us[m] != 0u && now > start) {
            uint32_t delta = now - start;
            if (delta > budget_us[m]) {
                /* Timing violation: for now print message; real system should escalate */
                (void)printf("SchM: timing violation module %u: %u us > %u us\n", (unsigned)m, (unsigned)delta, (unsigned)budget_us[m]);
            }
        }
    }

    /* release global IRQ disable on last unlock */
    if (irq_lock_count > 0u) {
        --irq_lock_count;
        if (irq_lock_count == 0u) {
            SchM_EnableIRQs();
        }
    }
}

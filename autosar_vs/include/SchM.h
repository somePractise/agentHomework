/*
 * Minimal hardened SchM for ASIL D targets (mockable hooks)
 * - Provides critical section APIs with nesting and IRQ state
 * - ISR enter/exit hooks to detect ISR context
 * - Timing-invariant enter/exit with configurable budget checks
 *
 * Note: This is a simplified, platform-portable reference. Platform
 * must provide implementations for `SchM_DisableIRQs()` and
 * `SchM_EnableIRQs()` or link-time override of the hook pointers.
 */
#ifndef AUTOSAR_SCHM_H
#define AUTOSAR_SCHM_H

#include <stdint.h>
#include <stdbool.h>

/* Module IDs used by per-module critical sections */
typedef enum {
    SchM_Module_EcuM = 0,
    SchM_Module_CanIf,
    SchM_Module_CanSM,
    SchM_Module_Com,
    SchM_Module_Count
} SchM_ModuleType;

/* Enter/Exit critical section for a module */
void SchM_Enter(SchM_ModuleType m);
void SchM_Exit(SchM_ModuleType m);

/* Convenience macros used by generated code / callers */
#define SchM_Enter_EcuM()    SchM_Enter(SchM_Module_EcuM)
#define SchM_Exit_EcuM()     SchM_Exit(SchM_Module_EcuM)
#define SchM_Enter_CanIf()   SchM_Enter(SchM_Module_CanIf)
#define SchM_Exit_CanIf()    SchM_Exit(SchM_Module_CanIf)
#define SchM_Enter_CanSM()   SchM_Enter(SchM_Module_CanSM)
#define SchM_Exit_CanSM()    SchM_Exit(SchM_Module_CanSM)
#define SchM_Enter_Com()     SchM_Enter(SchM_Module_Com)
#define SchM_Exit_Com()      SchM_Exit(SchM_Module_Com)

/* ISR protection hooks - to be called by ISR prologue/epilogue on target */
void SchM_IsrEnter(void);
void SchM_IsrExit(void);

/* Query helpers */
bool SchM_IsInISR(void);

/* Timing protection: set per-module budget in microseconds */
void SchM_SetBudgetUs(SchM_ModuleType m, uint32_t budget_us);

/* Hooks for platform integration: default implementations in SchM.c
 * can be overridden by providing symbols with same names. */
void SchM_DisableIRQs(void);
void SchM_EnableIRQs(void);
uint32_t SchM_GetTimeUs(void);

#endif /* AUTOSAR_SCHM_H */

/**
 * @file EcuM_Stub.c
 * @brief Minimal EcuM symbol stub for unit tests.
 *
 * Satisfies link dependencies from modules that call into EcuM wakeup or
 * startup hooks during host-mode unit tests, without dragging in the full
 * EcuM state machine.
 */

#include "Std_Types.h"

/* Minimal local declaration to avoid pulling the full EcuM header tree.
 * The real typedef is in src/EcuM/EcuM.h (typedef uint32 EcuM_WakeupSourceType).
 * Keeping it local here means a unit test only needs to link this .c
 * against its own stub entry point. */
typedef uint32 EcuM_WakeupSourceType;

void EcuM_SetWakeupEvent(EcuM_WakeupSourceType sources)
{
    (void)sources;
}

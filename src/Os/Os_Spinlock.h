/**
 * @file Os_Spinlock.h
 * @brief OS spinlock for inter-core shared data
 */

#ifndef OS_SPINLOCK_H
#define OS_SPINLOCK_H

#include "Std_Types.h"

typedef uint8 Os_SpinlockIdType;

void Os_GetSpinlock(Os_SpinlockIdType id);
void Os_ReleaseSpinlock(Os_SpinlockIdType id);

#endif /* OS_SPINLOCK_H */

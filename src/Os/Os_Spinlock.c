#include "Os_Spinlock.h"

#define OS_SPINLOCK_COUNT 4u

static volatile uint32 Os_Spinlocks[OS_SPINLOCK_COUNT];

static inline uint32 Os_AtomicTestAndSet(volatile uint32* addr)
{
#if defined(__GNUC__)
    return __sync_lock_test_and_set(addr, 1u);
#else
    uint32 old = *addr;
    *addr = 1u;
    return old;
#endif
}

static inline void Os_AtomicClear(volatile uint32* addr)
{
#if defined(__GNUC__)
    __sync_lock_release(addr);
#else
    *addr = 0u;
#endif
}

void Os_GetSpinlock(Os_SpinlockIdType id)
{
    if (id >= OS_SPINLOCK_COUNT) {
        return;
    }

    while (Os_AtomicTestAndSet(&Os_Spinlocks[id]) != 0u) {
        /* spin */
    }
}

void Os_ReleaseSpinlock(Os_SpinlockIdType id)
{
    if (id >= OS_SPINLOCK_COUNT) {
        return;
    }

    Os_AtomicClear(&Os_Spinlocks[id]);
}

#include "Os_Spinlock.h"

/* TriCore path: use iLLD's IfxCpu_{set,reset}SpinLock which wrap TriCore's
 * architectural __cmpAndSwap intrinsic — architecturally atomic on the
 * local bus, multi-core-safe. iLLD header only available in target builds
 * (iLLD_ROOT on CMake include path); host builds stay on the __GNUC__
 * fallback below. */
#if defined(__TRICORE__)
#include "IfxCpu.h"
#endif

#define OS_SPINLOCK_COUNT 4u

static volatile uint32 Os_Spinlocks[OS_SPINLOCK_COUNT];

static inline uint32 Os_AtomicTestAndSet(volatile uint32* addr)
{
    /* Caller (Os_GetSpinlock) loops on non-zero return: 0 = acquired,
     * non-zero = still locked, keep spinning. */
#if defined(__TRICORE__)
    /* IfxCpu_setSpinLock returns TRUE on acquire, FALSE on timeout.
     * 0xFFFFu ≈ 65 k internal CAS retries before giving up and letting
     * the outer Os_GetSpinlock loop retry; keeps the critical region
     * short and avoids an unbounded inner spin if the holder is stalled.
     * IfxCpu_spinLock is typedef'd to `unsigned int` in IfxCpu.h so the
     * pointer cast is a width-match cast, not a reinterpretation. */
    if (IfxCpu_setSpinLock((IfxCpu_spinLock *)addr, 0xFFFFu) == TRUE) {
        return 0u;  /* acquired */
    }
    return 1u;      /* still locked, Os_GetSpinlock's outer loop retries */
#elif defined(__GNUC__)
    return __sync_lock_test_and_set(addr, 1u);
#else
    uint32 old = *addr;
    *addr = 1u;
    return old;
#endif
}

static inline void Os_AtomicClear(volatile uint32* addr)
{
#if defined(__TRICORE__)
    IfxCpu_resetSpinLock((IfxCpu_spinLock *)addr);
#elif defined(__GNUC__)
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

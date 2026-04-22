#include "Os_Spinlock.h"

#define OS_SPINLOCK_COUNT 4u

static volatile uint32 Os_Spinlocks[OS_SPINLOCK_COUNT];

static inline uint32 Os_AtomicTestAndSet(volatile uint32* addr)
{
    /* TODO(phase7-multicore): TriCore gcc 4.9.4 libgcc does not supply
     * __sync_lock_test_and_set_4 — the real multi-core implementation must
     * use the TriCore SWAP.W instruction via inline asm (architecturally
     * atomic on the local bus). The non-atomic load-store below is
     * correct-but-not-atomic and only safe for single-core bring-up
     * (v0.1 targets CPU0 only; CPU1/CPU2 stay in BHALT per startup_tc377.c).
     * Multi-core support (SC3+) is Phase 7 work and will land with a
     * Codex + Grok dual review of the full spinlock contract. */
#if defined(__TRICORE__)
    uint32 old = *addr;
    *addr = 1u;
    return old;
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
    /* Same TriCore libgcc gap — __sync_lock_release_4 is absent. Plain
     * store is fine for single-core release. See TODO on TestAndSet. */
#if defined(__TRICORE__)
    *addr = 0u;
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

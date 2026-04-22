# Codex Re-Review — PR #7 fixup commit 6c17bd9

- **Date:** 2026-04-22
- **PR:** https://github.com/dturcu/miniautosar/pull/7
- **Commit reviewed:** `6c17bd9` (applies the 2 P2 fixes from the prior review)
- **Reviewer:** OpenAI Codex CLI 0.118.0 (gpt-5.4), `model_reasoning_effort="high"`
- **Session:** `019db605-7f56-7df3-87f9-ac4848b07bbc`

## Findings

### Spinlock item — PASS

> [src/Os/Os_Spinlock.c](src/Os/Os_Spinlock.c) now uses iLLD's CAS loop;
> `IfxCpu_setSpinLock()` returns `TRUE` only when the prior lock value was `0`,
> so mapping `TRUE → 0u` and `FALSE → 1u` preserves
> `while (Os_AtomicTestAndSet(...) != 0u)`. `IfxCpu_spinLock` is `unsigned int`
> in IfxCpu.h, and the helper itself casts to `unsigned int *`, so the cast is
> width/alignment-safe for this 32-bit lock array on TriCore. `0xFFFFu` matches
> the iLLD example and is a reasonable bounded inner retry count; with the
> outer infinite retry loop, changing it would be tuning, not a correctness fix.

**Verdict:** no new [P1]/[P2]. Fix lands clean.

### `savedIE` item — INCOMPLETE [P2 from re-review]

> [mcal/TC3xx/Can/Can_iLLD_Adapter.c:125](mcal/TC3xx/Can/Can_iLLD_Adapter.c#L125)
> The `savedIE = 0u` change removes the stale warm-reinit value, but the fix
> does not fully land clean. `Can_EnableControllerInterrupt()` still writes
> `IE = savedIE` whenever `intDisableNest == 0` (same file, line 534).
> `IfxCan_Can_initNode()` enables the configured interrupt bits during init
> (IfxCan_Can.c:603, 648, 718), so a first unmatched
> `Can_EnableControllerInterrupt()` after reinit now clears `IE` to `0u`
> instead of restoring the live mask. This should either snapshot `savedIE`
> after `IfxCan_Can_initNode()`, or restore only on a real `1 → 0` nesting
> transition.

**Verdict:** [P2] — incomplete fix, new hole introduced.

## Resolution (applied on top of 6c17bd9)

Changed `Can_EnableControllerInterrupt` to guard the IE restore on the
pre-decrement nesting count (`> 0u`) — the only path that writes IE is now
a real 1 → 0 transition. Unmatched Enable calls become silent no-ops,
matching the safer interpretation of AUTOSAR's undefined-on-mismatch
contract.

```c
void Can_EnableControllerInterrupt(uint8 ControllerId)
{
    ...
    if (st->intDisableNest > 0u) {
        st->intDisableNest--;
        if (st->intDisableNest == 0u) {
            st->node.node->IE.U = st->savedIE;
        }
    }
    /* Unmatched Enable (nest was already 0): no-op. savedIE may be stale
     * or zero — touching IE here would clobber the live mask that
     * IfxCan_Can_initNode programmed. */
}
```

The `savedIE = 0u` in `Can_Init` stays as defence-in-depth — the no-op
guard alone would be correct even without it, but keeping both closes
the hazard if a future refactor loses the guard.

**Verification:**
- `cmake --build build_tc377 --target app` → clean, `app.elf` produced.
- `build_host` ctest → 23/23 PASS, 0.7 s.

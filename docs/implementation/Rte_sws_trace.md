**Rte SWS Expansion and Design (R24-11, ASIL D)**

Overview:
- **Scope:** Design and implementation notes for the AUTOSAR Rte (evolution of RteLite) minimal implementation used in this project.
- **Goal:** Provide SWS-compliant APIs, shadow buffering for inter-task data transfer, and ASIL D concurrency measures.

API Summary (public):
- `void Rte_Init(void)` : Initialize RTE runtime.
- `Rte_StatusType Rte_Write(uint32_t portId, const void *data, size_t size)` : Publish data to a port.
- `Rte_StatusType Rte_Read(uint32_t portId, void *data, size_t size)` : Read last published data from a port.

Design details:
- **Port model:** Fixed small set of logical ports (configurable MAX_PORTS). Each port is a sized data slot.
- **Shadow buffers:** Each port uses double-buffering combined with a sequence counter (seqlock pattern). Writers publish by incrementing a sequence counter to an odd value, writing the buffer, then making the sequence even. Readers repeat read until the sequence hasn't changed (atomic snapshot): this ensures wait-free readers and simple bounded-time writers.
- **Atomicity & memory ordering:** All sequence counters are C11 atomics. Writers use store-release; readers use load-acquire semantics so that data written is visible to readers after sequence becomes even.

ASIL D Concurrency Measures and Deviations:
- **Seqlock pattern** avoids blocking primitives in readers and provides deterministic timing characteristics suitable for ASIL D when used on single-core systems.
- **No dynamic memory allocation** inside RTE: all buffers are static to avoid heap nondeterminism.
- **No OS calls**: Implementation uses standard C11 atomics and does not rely on OS mutexes; on targets without C11 atomics the platform must provide equivalent atomic primitives.
- **Reentrancy:** Public APIs are reentrant for different ports. The seqlock ensures safe concurrent writer/reader interaction for the same port.
- **Interrupt safety:** Writers using the seqlock must be executed with interrupts masked if writers are used from both ISR and task contexts and the platform requires it. This implementation does not automatically mask interrupts — the integrator must ensure proper ISR/task separation or provide platform atomic primitives.
- **Timing & Worst-Case Execution Time (WCET):** Writers increment a small integer and perform a memcpy of bounded size. Readers may retry if concurrent write occurs; retry count is typically small. For ASIL D certification the integrator must bound `MAX_DATA_SIZE` and the number of retries in the worst-case scenario and account for them in timing analysis.

Deviations from full AUTOSAR SWS:
- This implementation provides a compact subset focused on deterministic inter-context data exchange and does not implement full RTE features (e.g., per-assembly runnables, activation contexts, inter-core communication, complex ports and sender-receiver glue for generated code).
- The naming and signatures are simplified to a small, testable API compatible with R24-11-style names where practical.

Validation and Tests:
- Unit tests in `autosar_vs/tests/unit/unit_rte.c` verify basic write-read behavior and buffer sizing. Concurrency testing should be performed on the target hardware with representative ISR/task mixes.

Integration Guidance:
- Increase `MAX_PORTS` and `MAX_DATA_SIZE` in `Rte.h` as needed. Ensure these values are fixed and accounted for in safety analyses.
- For multi-core or for environments where C11 atomics are not available, replace the atomic sequence and ordering primitives with platform-provided equivalents that guarantee required memory ordering.

Contact:
- For questions about deviations or to request feature extensions, open an issue in the project tracker and reference this file.
# AUTOSAR RTE SWS (R24-11) — Trace to implementation

Target: AUTOSAR Classic Platform R24-11
Safety target: ASIL D

Scope: RTE API, data consistency, interaction with SW-Cs, activation semantics.

Current refs
- Sandbox: [autosar_vs/src/RteLite.c](autosar_vs/src/RteLite.c)
- Headers: [autosar_vs/include/RteLite.h](autosar_vs/include/RteLite.h)

Initial gaps
- Full SWS API signatures, communication semantics, reentrancy and timing guarantees for ASIL D.

Next tasks
- Produce requirement-level trace matrix and plan evolution from `RteLite` to SWS-compliant RTE incrementally.

# TC377 Target Integration

This folder contains target-specific startup and linker assets for the TC377
(KIT_A2G_TC377_5V_TRB_S).

## Toolchains
- HighTec GCC: use `tools/toolchain-tc3xx-hightec.cmake`
  - Startup: `target/tc377/startup/hightec/startup_tc377.S`,
    `target/tc377/startup/hightec/startup_tc377.c`,
    `target/tc377/startup/hightec/vectors_tc377.S`
  - Linker: `target/tc377/linker/hightec/tc377.ld`
- Tasking: use `tools/toolchain-tc3xx-tasking.cmake`
  - Startup: `target/tc377/startup/tasking/cstart*.c`
  - Linker: `target/tc377/linker/tasking/tc377.lsl`

## Memory Map Notes (HighTec)
- Vector tables: INTTAB at `0xA00F0000`, TRAPTAB at `0xA00F6000` with per-core offsets.
- `.data`/`.bss` placed in LMU (128 KB). Adjust if size grows.
- Core1/2 CSA and stacks use global DSPR aliases (`0x6000_0000` and `0x5000_0000`)
  to allow a single-image link. If you want local addressing, split per-core images.

## Boot Notes
- HighTec startup includes a BMHD0 with Infineon iLLD defaults. Confirm against
  board/UCB configuration before flashing.

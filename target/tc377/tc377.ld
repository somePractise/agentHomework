/* tc377.ld — Linker script for Infineon TC377 (HITEX KIT_A2G_TC377_5V_TRB_S)
 *
 * Reference: TC37x User Manual V1.1+, Chapter "Memory Map and Memory Protection"
 *   https://www.infineon.com/dgdl/Infineon-AURIX_TC37x-UserManual-v01_10-EN.pdf
 *   (search "AURIX TC37x User Manual" on infineon.com for latest version)
 *
 * Memory map (TC377, single-core bring-up on CPU0):
 *   PMU0 PFlash  0x80000000  4MB    (cached)     — code, const, rodata
 *   PMU0 PFlash  0xA0000000  4MB    (non-cached) — mirror; use for DMA-target buffers
 *   PMU1 PFlash  0x80400000  4MB    (cached)
 *   DFlash0      0xAF000000  768KB  (non-cached) — NvM / EEPROM emulation
 *   CPU0 DSPR    0x70000000  240KB  (CPU0 local data scratch) — .data, .bss, stack
 *   CPU1 DSPR    0x60000000  240KB  (CPU1 local data scratch) — multi-core only
 *   CPU2 DSPR    0x50000000  96KB   (CPU2 local data scratch) — multi-core only
 *   CPU0 PSPR    0x70100000  64KB   (CPU0 program scratch) — hot-path code (optional)
 *   LMU RAM      0xB0000000  32KB   (shared) — inter-core data, if needed
 *
 * Cached vs. non-cached:
 *   0x8xxxxxxx addresses go through the data/instruction cache.
 *   0xAxxxxxxx addresses bypass the cache (use for DMA-coherent buffers or NvM).
 *   This script places all code and data in cached regions for v0.1 bring-up.
 *   Add a non-cached MEMORY region (e.g. PFLASH0_NC at 0xA0000000) when DMA
 *   coherency is required (Phase 2, DMA bring-up per TARGET_VERIFICATION_CHECKLIST Step 9).
 *
 * Board: HITEX KIT_A2G_TC377_5V_TRB_S TriBoard. No external RAM fitted.
 *
 * This script targets single-core bring-up on CPU0.
 * Adjust MEMORY regions and section placement for multi-core configurations.
 */

OUTPUT_FORMAT("elf32-tricore")
OUTPUT_ARCH(tricore)
ENTRY(_start)

MEMORY
{
    /* Primary flash (cached) — code and read-only data */
    PFLASH0 (rx)  : ORIGIN = 0x80000000, LENGTH = 4M
    PFLASH1 (rx)  : ORIGIN = 0x80400000, LENGTH = 4M

    /* CPU0 data scratch RAM — .data, .bss, stack, heap */
    DSPR0   (rwx) : ORIGIN = 0x70000000, LENGTH = 240K

    /* CPU0 program scratch RAM — performance-critical code (optional) */
    PSPR0   (rwx) : ORIGIN = 0x70100000, LENGTH = 64K

    /* LMU shared RAM — shared BSS/data between cores (if needed) */
    LMU     (rwx) : ORIGIN = 0xB0000000, LENGTH = 32K
}

/* Stack and heap sizes — adjust for application requirements */
_stack_size = 0x2000;   /* 8KB CPU0 stack */
_heap_size  = 0x1000;   /* 4KB heap (malloc, if used) */

SECTIONS
{
    /* ------------------------------------------------------------------ */
    /* Flash sections                                                       */
    /* ------------------------------------------------------------------ */

    .startup ORIGIN(PFLASH0) :
    {
        KEEP(*(.startup))
        KEEP(*(.startup.*))
    } > PFLASH0

    .vectors :
    {
        KEEP(*(.biv))       /* Base Interrupt Vector */
        KEEP(*(.vectors))
        KEEP(*(.vectors.*))
    } > PFLASH0

    .text :
    {
        *(.text)
        *(.text.*)
        *(.gnu.linkonce.t.*)
    } > PFLASH0

    .rodata :
    {
        *(.rodata)
        *(.rodata.*)
        *(.gnu.linkonce.r.*)
        . = ALIGN(4);
    } > PFLASH0

    /* ARM/TriCore exception tables (unused in bare-metal C, keep for C++) */
    .ARM.extab : { *(.ARM.extab*) } > PFLASH0
    .ARM.exidx : { *(.ARM.exidx*) } > PFLASH0

    /* ------------------------------------------------------------------ */
    /* Initialized data: stored in flash, copied to RAM at startup         */
    /* ------------------------------------------------------------------ */

    _sidata = LOADADDR(.data);

    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data)
        *(.data.*)
        *(.gnu.linkonce.d.*)
        . = ALIGN(4);
        _edata = .;
    } > DSPR0 AT > PFLASH0

    /* ------------------------------------------------------------------ */
    /* BSS: zero-initialized RAM                                            */
    /* ------------------------------------------------------------------ */

    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss)
        *(.bss.*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > DSPR0

    /* ------------------------------------------------------------------ */
    /* Stack and heap                                                       */
    /* ------------------------------------------------------------------ */

    .heap (NOLOAD) :
    {
        . = ALIGN(8);
        _sheap = .;
        . += _heap_size;
        _eheap = .;
    } > DSPR0

    .stack (NOLOAD) :
    {
        . = ALIGN(8);
        _sstack = .;
        . += _stack_size;
        _estack = .;        /* Stack grows downward from _estack */
    } > DSPR0

    /* ------------------------------------------------------------------ */
    /* Debug sections (discarded in release builds)                        */
    /* ------------------------------------------------------------------ */

    /DISCARD/ :
    {
        *(.comment)
        *(.note*)
    }

    .debug_info     0 : { *(.debug_info)     }
    .debug_abbrev   0 : { *(.debug_abbrev)   }
    .debug_loc      0 : { *(.debug_loc)      }
    .debug_ranges   0 : { *(.debug_ranges)   }
    .debug_line     0 : { *(.debug_line)     }
    .debug_str      0 : { *(.debug_str)      }
    .debug_frame    0 : { *(.debug_frame)    }
}

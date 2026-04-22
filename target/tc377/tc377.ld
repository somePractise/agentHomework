/* tc377.ld — Linker script for Infineon TC377 (HITEX KIT_A2G_TC377_5V_TRB_S)
 *
 * Reference: TC37x User Manual V1.1+, Chapter "Memory Map and Memory Protection"
 *   https://www.infineon.com/dgdl/Infineon-AURIX_TC37x-UserManual-v01_10-EN.pdf
 *
 * Memory map (TC377, single-core bring-up on CPU0):
 *   PMU0 PFlash  0x80000000  4MB    (cached)     — code, const, rodata
 *   PMU0 PFlash  0xA0000000  4MB    (non-cached) — mirror; use for DMA buffers
 *   PMU1 PFlash  0x80400000  4MB    (cached)
 *   DFlash0      0xAF000000  768KB  (non-cached) — NvM / EEPROM emulation
 *   CPU0 DSPR    0x70000000  240KB  — .data, .bss, stacks, CSA (this script)
 *   CPU0 PSPR    0x70100000  64KB   — hot-path code (optional, unused here)
 *   LMU RAM      0xB0000000  32KB   — CPU1/CPU2 stub stacks/CSA (single-core)
 *
 * Cached vs. non-cached:
 *   0x8xxxxxxx = cached. 0xAxxxxxxx = non-cached (DMA-coherent).
 *   Add a PFLASH0_NC region at 0xA0000000 when DMA coherency is required
 *   (Phase 2 per TARGET_VERIFICATION_CHECKLIST.md Step 9).
 *
 * Board: HITEX KIT_A2G_TC377_5V_TRB_S TriBoard. No external RAM.
 *
 * Symbol contract with startup_tc377.c / startup_tc377.S:
 *   __data_load_start  — LMA of .data section (in flash)
 *   __data_start       — VMA of .data section (in RAM)
 *   __data_end         — end of .data section (in RAM)
 *   __bss_start        — start of .bss section
 *   __bss_end          — end of .bss section
 *   __A0/A1/A8/A9_MEM  — SDA base register initial values (set to 0: no SDA opt)
 *   __INTTAB_CPUn      — defined in vectors_tc377.S, placed by this script
 *   __TRAPTAB_CPUn     — defined in vectors_tc377.S, placed by this script
 *   __ISTACKn          — top (high address) of interrupt stack per core
 *   __USTACKn          — top (high address) of user stack per core
 *   __CSAn/__CSAn_END  — bounds of Context Save Area per core
 */

OUTPUT_FORMAT("elf32-tricore")
OUTPUT_ARCH(tricore)
ENTRY(_start)

/* --------------------------------------------------------------------- */
/* SDA base registers — set to 0 (no small-data-area optimisation).      */
/* If you enable SDA (-msmall-data), set these to the SDA section bases. */
/* --------------------------------------------------------------------- */
PROVIDE(__A0_MEM = 0);
PROVIDE(__A1_MEM = 0);
PROVIDE(__A8_MEM = 0);
PROVIDE(__A9_MEM = 0);

/* --------------------------------------------------------------------- */
/* Size configuration — adjust for application needs                     */
/* --------------------------------------------------------------------- */
_ustack0_size = 0x2000;  /* CPU0 user stack:      8 KB  */
_istack0_size = 0x0400;  /* CPU0 interrupt stack: 1 KB  */
_csa0_entries = 64;      /* CPU0 CSA entries:     64 × 64 B = 4 KB */

/* CPU1/CPU2 stubs (cores held in halt for single-core bring-up) */
_ustack12_size = 0x0200; /* 512 B each — minimal, cores stay in halt */
_istack12_size = 0x0100; /* 256 B each */
_csa12_entries = 16;     /* 16 × 64 B = 1 KB each */

MEMORY
{
    /* Primary flash (cached) — code, rodata, vector tables, BMHD */
    PFLASH0  (rx)  : ORIGIN = 0x80000000, LENGTH = 4M
    PFLASH1  (rx)  : ORIGIN = 0x80400000, LENGTH = 4M

    /* CPU0 data scratch — .data, .bss, CSA, stacks */
    DSPR0    (rwx) : ORIGIN = 0x70000000, LENGTH = 240K

    /* CPU0 program scratch — optional, unused for v0.1 */
    PSPR0    (rwx) : ORIGIN = 0x70100000, LENGTH = 64K

    /* LMU shared — CPU1/CPU2 stub stacks + CSA for single-core mode */
    LMU      (rwx) : ORIGIN = 0xB0000000, LENGTH = 32K
}

SECTIONS
{
    /* ================================================================== */
    /* FLASH SECTIONS                                                      */
    /* ================================================================== */

    /* Boot Mode Header — TC377 reads this at reset.
     * Must be at the beginning of PFLASH0 (0x80000000).
     * Content supplied by startup_tc377.c (.bmhd_0 section). */
    .bmhd_0 ORIGIN(PFLASH0) :
    {
        KEEP(*(.bmhd_0))
        KEEP(*(.bmhd_0.*))
    } > PFLASH0

    /* Startup entry (_start / _START in startup_tc377.S) */
    .startup :
    {
        KEEP(*(.start))
        KEEP(*(.start.*))
    } > PFLASH0

    /* Trap tables: BTV must point here.
     * 8 classes × 32 bytes = 256 bytes per CPU; 256-byte aligned.
     * Labels __TRAPTAB_CPUn defined in vectors_tc377.S. */
    .traptab_cpu0 : ALIGN(0x100) { KEEP(*(.traptab_cpu0)) } > PFLASH0
    .traptab_cpu1 : ALIGN(0x100) { KEEP(*(.traptab_cpu1)) } > PFLASH0
    .traptab_cpu2 : ALIGN(0x100) { KEEP(*(.traptab_cpu2)) } > PFLASH0

    /* Interrupt tables: BIV must point here.
     * 256 vectors × 32 bytes = 8 KB per CPU; BIV requires 8 KB alignment.
     * Labels __INTTAB_CPUn defined in vectors_tc377.S. */
    .inttab_cpu0 : ALIGN(0x2000) { KEEP(*(.inttab_cpu0)) } > PFLASH0
    .inttab_cpu1 : ALIGN(0x2000) { KEEP(*(.inttab_cpu1)) } > PFLASH0
    .inttab_cpu2 : ALIGN(0x2000) { KEEP(*(.inttab_cpu2)) } > PFLASH0

    /* Code */
    .text :
    {
        *(.text)
        *(.text.*)
        *(.text.core_start)
        *(.gnu.linkonce.t.*)
    } > PFLASH0

    /* Read-only data */
    .rodata :
    {
        *(.rodata)
        *(.rodata.*)
        *(.gnu.linkonce.r.*)
        . = ALIGN(4);
    } > PFLASH0

    /* ================================================================== */
    /* INITIALISED DATA — LMA in flash, VMA in DSPR0                      */
    /* ================================================================== */

    /* __data_load_start: used by startup_tc377.c tc_init_data_bss() */
    __data_load_start = LOADADDR(.data);

    .data :
    {
        . = ALIGN(4);
        __data_start = .;
        *(.data)
        *(.data.*)
        *(.gnu.linkonce.d.*)
        . = ALIGN(4);
        __data_end = .;
    } > DSPR0 AT > PFLASH0

    /* ================================================================== */
    /* BSS — zero-initialised by startup_tc377.c tc_init_data_bss()       */
    /* ================================================================== */

    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        __bss_start = .;
        *(.bss)
        *(.bss.*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end = .;
    } > DSPR0

    /* ================================================================== */
    /* CPU0 — Context Save Area, stacks                                   */
    /* CSA must be 64-byte aligned; each entry is 64 bytes (16 words).   */
    /* FCX/LCX values are derived from CSA addresses by startup code.     */
    /* ================================================================== */

    .csa_cpu0 (NOLOAD) : ALIGN(64)
    {
        __CSA0 = .;
        /* 64 entries × 64 bytes each = 4096 bytes.
         * GNU ld mis-evaluated `_csa0_entries * 64` to 0x5b000 (364 KB,
         * factor-91 inflation) — root cause unclear, possibly an ld bug
         * with expression evaluation inside NOLOAD section-definition
         * bodies on this binutils version. Literal constants link clean. */
        . += 4096;
        __CSA0_END = .;
    } > DSPR0

    /* Interrupt stack — __ISTACK0 = top (stack grows downward) */
    .istack_cpu0 (NOLOAD) : ALIGN(8)
    {
        . += _istack0_size;
        __ISTACK0 = .;
    } > DSPR0

    /* User stack — __USTACK0 = top (stack grows downward, SP loaded here) */
    .ustack_cpu0 (NOLOAD) : ALIGN(8)
    {
        . += _ustack0_size;
        __USTACK0 = .;
    } > DSPR0

    /* ================================================================== */
    /* CPU1 / CPU2 stubs in LMU — cores held in BHALT for single-core    */
    /* All symbols must be defined to satisfy startup_tc377.c link.       */
    /* ================================================================== */

    .cpu1_stubs (NOLOAD) : ALIGN(64)
    {
        __CSA1 = .;
        . += _csa12_entries * 64;
        __CSA1_END = .;
        . = ALIGN(8);
        . += _istack12_size;
        __ISTACK1 = .;
        . = ALIGN(8);
        . += _ustack12_size;
        __USTACK1 = .;
    } > LMU

    .cpu2_stubs (NOLOAD) : ALIGN(64)
    {
        __CSA2 = .;
        . += _csa12_entries * 64;
        __CSA2_END = .;
        . = ALIGN(8);
        . += _istack12_size;
        __ISTACK2 = .;
        . = ALIGN(8);
        . += _ustack12_size;
        __USTACK2 = .;
    } > LMU

    /* ================================================================== */
    /* Debug sections                                                      */
    /* ================================================================== */

    .debug_info     0 : { *(.debug_info)     }
    .debug_abbrev   0 : { *(.debug_abbrev)   }
    .debug_loc      0 : { *(.debug_loc)      }
    .debug_ranges   0 : { *(.debug_ranges)   }
    .debug_line     0 : { *(.debug_line)     }
    .debug_str      0 : { *(.debug_str)      }
    .debug_frame    0 : { *(.debug_frame)    }

    /DISCARD/ : { *(.comment) *(.note*) }
}

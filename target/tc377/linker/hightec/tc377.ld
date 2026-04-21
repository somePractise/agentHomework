/*
 * TC377 HighTec GCC linker script.
 * Memory map follows TC37x family defaults (non-cached flash aliases).
 */

OUTPUT_FORMAT("elf32-tricore")
OUTPUT_ARCH(tricore)
ENTRY(_start)

MEMORY
{
    PFLASH0 (rx)  : ORIGIN = 0xA0000000, LENGTH = 0x00300000
    PFLASH1 (rx)  : ORIGIN = 0xA0300000, LENGTH = 0x00300000
    LMU     (rwx) : ORIGIN = 0x90040000, LENGTH = 0x00020000
    DLMU0   (rwx) : ORIGIN = 0x90000000, LENGTH = 0x00010000
    DLMU1   (rwx) : ORIGIN = 0x90010000, LENGTH = 0x00010000
    DLMU2   (rwx) : ORIGIN = 0x90020000, LENGTH = 0x00010000
    DSPR0   (rwx) : ORIGIN = 0xD0000000, LENGTH = 0x0003C000
    DSPR1   (rwx) : ORIGIN = 0x60000000, LENGTH = 0x0003C000
    DSPR2   (rwx) : ORIGIN = 0x50000000, LENGTH = 0x00018000
}

__USTACK0_SIZE = 0x00004000;
__ISTACK0_SIZE = 0x00000400;
__USTACK1_SIZE = 0x00000400;
__ISTACK1_SIZE = 0x00000400;
__USTACK2_SIZE = 0x00000400;
__ISTACK2_SIZE = 0x00000400;

__CSA0_SIZE = 64 * 64;
__CSA1_SIZE = 64 * 64;
__CSA2_SIZE = 64 * 64;

SECTIONS
{
    .bmhd_0 0xA0000000 :
    {
        KEEP(*(.bmhd_0))
    } > PFLASH0

    .start 0xA0000020 :
    {
        KEEP(*(.start))
    } > PFLASH0

    .text :
    {
        *(.text.core_start*)
        *(.text*)
        *(.rodata*)
        *(.gnu.linkonce.t*)
        *(.gnu.linkonce.r*)
        KEEP(*(.init))
        KEEP(*(.fini))
    } > PFLASH0

    .inttab_cpu0 0xA00F0000 :
    {
        KEEP(*(.inttab_cpu0))
    } > PFLASH0

    .inttab_cpu1 0xA00F2000 :
    {
        KEEP(*(.inttab_cpu1))
    } > PFLASH0

    .inttab_cpu2 0xA00F4000 :
    {
        KEEP(*(.inttab_cpu2))
    } > PFLASH0

    .traptab_cpu0 0xA00F6000 :
    {
        KEEP(*(.traptab_cpu0))
    } > PFLASH0

    .traptab_cpu1 0xA00F6100 :
    {
        KEEP(*(.traptab_cpu1))
    } > PFLASH0

    .traptab_cpu2 0xA00F6200 :
    {
        KEEP(*(.traptab_cpu2))
    } > PFLASH0

    .data :
    {
        __data_start = .;
        *(.data*)
        *(.gnu.linkonce.d*)
        __data_end = .;
    } > LMU AT> PFLASH0
    __data_load_start = LOADADDR(.data);

    .sdata :
    {
        __sdata_start = .;
        *(.sdata .sdata.*)
        __sdata_end = .;
    } > LMU

    .sdata2 :
    {
        __sdata2_start = .;
        *(.sdata2 .sdata2.*)
        __sdata2_end = .;
    } > LMU

    .bss (NOLOAD) :
    {
        __bss_start = .;
        *(.bss*)
        *(COMMON)
        __bss_end = .;
    } > LMU

    .sbss (NOLOAD) :
    {
        __sbss_start = .;
        *(.sbss .sbss.*)
        __sbss_end = .;
    } > LMU

    .sbss2 (NOLOAD) :
    {
        __sbss2_start = .;
        *(.sbss2 .sbss2.*)
        __sbss2_end = .;
    } > LMU

    __A0_MEM = __sdata_start + ((__sdata_end - __sdata_start) / 2);
    __A1_MEM = __sdata2_start + ((__sdata2_end - __sdata2_start) / 2);
    __A8_MEM = __A0_MEM;
    __A9_MEM = __A1_MEM;

    .csa0 (NOLOAD) :
    {
        . = ALIGN(64);
        __CSA0 = .;
        . += __CSA0_SIZE;
        __CSA0_END = .;
    } > DSPR0

    .ustack0 (NOLOAD) :
    {
        . = ALIGN(8);
        __USTACK0 = . + __USTACK0_SIZE;
        . += __USTACK0_SIZE;
    } > DSPR0

    .istack0 (NOLOAD) :
    {
        . = ALIGN(8);
        __ISTACK0 = . + __ISTACK0_SIZE;
        . += __ISTACK0_SIZE;
    } > DSPR0

    .csa1 (NOLOAD) :
    {
        . = ALIGN(64);
        __CSA1 = .;
        . += __CSA1_SIZE;
        __CSA1_END = .;
    } > DSPR1

    .ustack1 (NOLOAD) :
    {
        . = ALIGN(8);
        __USTACK1 = . + __USTACK1_SIZE;
        . += __USTACK1_SIZE;
    } > DSPR1

    .istack1 (NOLOAD) :
    {
        . = ALIGN(8);
        __ISTACK1 = . + __ISTACK1_SIZE;
        . += __ISTACK1_SIZE;
    } > DSPR1

    .csa2 (NOLOAD) :
    {
        . = ALIGN(64);
        __CSA2 = .;
        . += __CSA2_SIZE;
        __CSA2_END = .;
    } > DSPR2

    .ustack2 (NOLOAD) :
    {
        . = ALIGN(8);
        __USTACK2 = . + __USTACK2_SIZE;
        . += __USTACK2_SIZE;
    } > DSPR2

    .istack2 (NOLOAD) :
    {
        . = ALIGN(8);
        __ISTACK2 = . + __ISTACK2_SIZE;
        . += __ISTACK2_SIZE;
    } > DSPR2

    .heap (NOLOAD) :
    {
        __heap_start = .;
        . = ORIGIN(LMU) + LENGTH(LMU);
        __heap_end = .;
    } > LMU
}

/* TC377 interrupt and trap tables (HighTec GCC) */

    .macro INT_ENTRY handler
        svlcx
        movh.a %a14, hi:\handler
        lea %a14, [%a14]lo:\handler
        ji %a14
        nop
        nop
        nop
        nop
    .endm

    .section .inttab_cpu0,"ax",@progbits
    .align 5
    .global __INTTAB_CPU0
__INTTAB_CPU0:
    .rept 256
        INT_ENTRY __int_default
    .endr

    .section .inttab_cpu1,"ax",@progbits
    .align 5
    .global __INTTAB_CPU1
__INTTAB_CPU1:
    .rept 256
        INT_ENTRY __int_default
    .endr

    .section .inttab_cpu2,"ax",@progbits
    .align 5
    .global __INTTAB_CPU2
__INTTAB_CPU2:
    .rept 256
        INT_ENTRY __int_default
    .endr

    .section .traptab_cpu0,"ax",@progbits
    .align 5
    .global __TRAPTAB_CPU0
__TRAPTAB_CPU0:
    .rept 8
        INT_ENTRY __trap_default
    .endr

    .section .traptab_cpu1,"ax",@progbits
    .align 5
    .global __TRAPTAB_CPU1
__TRAPTAB_CPU1:
    .rept 8
        INT_ENTRY __trap_default
    .endr

    .section .traptab_cpu2,"ax",@progbits
    .align 5
    .global __TRAPTAB_CPU2
__TRAPTAB_CPU2:
    .rept 8
        INT_ENTRY __trap_default
    .endr

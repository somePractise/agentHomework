/* TC377 startup entry points (HighTec GCC) */

    .section .start,"ax",@progbits
    .align 4
    .global _start
    .global _START
    .type _start, @function
    .type _START, @function
_start:
_START:
    movh.a %a15, hi:__USTACK0
    lea %a15, [%a15]lo:__USTACK0
    mov.aa %sp, %a15    /* address→address; mov.a is data→address and fails */
    j core0_startup

    .section .text.core_start,"ax",@progbits
    .align 4
    .global _start_tc1
    .type _start_tc1, @function
_start_tc1:
    movh.a %a15, hi:__USTACK1
    lea %a15, [%a15]lo:__USTACK1
    mov.aa %sp, %a15    /* address→address; mov.a is data→address and fails */
    j core1_startup

    .global _start_tc2
    .type _start_tc2, @function
_start_tc2:
    movh.a %a15, hi:__USTACK2
    lea %a15, [%a15]lo:__USTACK2
    mov.aa %sp, %a15    /* address→address; mov.a is data→address and fails */
    j core2_startup

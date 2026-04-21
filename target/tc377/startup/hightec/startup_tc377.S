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
    mov.a sp, %a15
    j core0_startup

    .section .text.core_start,"ax",@progbits
    .align 4
    .global _start_tc1
    .type _start_tc1, @function
_start_tc1:
    movh.a %a15, hi:__USTACK1
    lea %a15, [%a15]lo:__USTACK1
    mov.a sp, %a15
    j core1_startup

    .global _start_tc2
    .type _start_tc2, @function
_start_tc2:
    movh.a %a15, hi:__USTACK2
    lea %a15, [%a15]lo:__USTACK2
    mov.a sp, %a15
    j core2_startup

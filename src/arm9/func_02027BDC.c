#include "types.h"

/* Soft-float double a >= b on (lo, hi) word pairs (runtime helper written in
 * assembly in the original): r0 = result, also returned in the C flag; NaN gives 0. */
asm s32 func_arm9_02027BDC(u32 alo, u32 ahi, u32 blo, u32 bhi)
{
    nofralloc
    mov ip, #0x200000
    cmn ip, r1, lsl #1
    bhs a_special
    cmn ip, r3, lsl #1
    bhs b_special
main:
    orrs ip, r3, r1
    bmi neg
    cmp r1, r3
    cmpeq r0, r2
    movhs r0, #1
    movlo r0, #0
    bx lr
unord:
    mov r0, #0
    mrs ip, CPSR
    bic ip, ip, #0x20000000
    msr CPSR_f, ip
    bx lr
neg:
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #1
    mrs ip, CPSR
    orr ip, ip, #0x20000000
    msr CPSR_f, ip
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    movhs r0, #1
    movlo r0, #0
    bx lr
a_special:
    bne unord
    cmp r0, #0
    bhi unord
    cmn ip, r3, lsl #1
    blo main
b_special:
    bne unord
    cmp r2, #0
    bhi unord
    b main
}

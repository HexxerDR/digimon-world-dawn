#include "types.h"

/* Soft-float single-precision equality (runtime helper written in assembly in the
 * original): r0 = (a == b), also returned in the Z flag. NaN is unequal, +0 == -0. */
asm s32 func_arm9_0202801C(u32 a, u32 b)
{
    nofralloc
    mov r3, #0xff000000
    cmp r3, r0, lsl #1
    blo nan
    cmp r3, r1, lsl #1
    blo nan
    orr r3, r0, r1
    movs r3, r3, lsl #1
    moveq r0, #1
    bne cmpw
    mrs ip, CPSR
    orr ip, ip, #0x40000000
    msr CPSR_f, ip
    bx lr
cmpw:
    cmp r0, r1
    moveq r0, #1
    movne r0, #0
    mrs ip, CPSR
    orreq ip, ip, #0x40000000
    bicne ip, ip, #0x40000000
    msr CPSR_f, ip
    bx lr
nan:
    mov r0, #0
    mrs ip, CPSR
    bic ip, ip, #0x40000000
    msr CPSR_f, ip
    bx lr
}

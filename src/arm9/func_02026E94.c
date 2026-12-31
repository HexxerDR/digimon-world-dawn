#include "types.h"

/* Soft-float double (lo, hi) to single precision, round to nearest even (runtime
 * helper written in assembly in the original). Its signed-zero and signed-infinity
 * exits are the pieces that follow it, at 0x02026F84 and 0x02026F8C. */
extern void func_arm9_02026F84(void);
extern void func_arm9_02026F8C(void);

asm u32 func_arm9_02026E94(u32 lo, u32 hi)
{
    nofralloc
    and r2, r1, #0x80000000
    mov ip, r1, lsr #20
    bics ip, ip, #0x800
    beq zexp
    mov r3, ip, lsl #21
    cmn r3, #0x200000
    bhs maxexp
    subs ip, ip, #0x380
    bls under
    cmp ip, #0xff
    bge func_arm9_02026F8C
    mov r1, r1, lsl #12
    orr r3, r2, r1, lsr #9
    orr r3, r3, r0, lsr #29
    movs r1, r0, lsl #3
    orr r0, r3, ip, lsl #23
    bxeq lr
    tst r1, #0x80000000
    bxeq lr
    movs r1, r1, lsl #1
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
maxexp:
    orrs r3, r0, r1, lsl #12
    bne nan
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
nan:
    mvn r0, #0x80000000
    bx lr
zexp:
    orrs r3, r0, r1, lsl #12
    bne func_arm9_02026F84
    mov r0, r2
    bx lr
under:
    cmn ip, #0x17
    beq half
    bmi func_arm9_02026F84
    mov r1, r1, lsl #11
    orr r1, r1, #0x80000000
    mov r3, r1, lsr #8
    orr r3, r3, r0, lsr #29
    rsb ip, ip, #1
    movs r1, r0, lsl #3
    orr r0, r2, r3, lsr ip
    rsb ip, ip, #0x20
    mov r3, r3, lsl ip
    orrne r3, r3, #1
    movs r1, r3
    bxeq lr
    tst r1, #0x80000000
    bxeq lr
    movs r1, r1, lsl #1
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
half:
    orr r0, r0, r1, lsl #12
    movs r1, r0
    mov r0, r2
    addne r0, r0, #1
    bx lr
}


#include "types.h"

/* Soft-float single-precision multiply, round to nearest even (runtime helper
 * written in assembly in the original). Some exits are the pieces that follow it
 * (0x0202877C NaN, 0x02028784 infinity, 0x02028790 tiny result, 0x020287A0 /
 * 0x020287A8 signed zero). */
extern void func_arm9_0202877C(void);
extern void func_arm9_02028784(void);
extern void func_arm9_02028790(void);
extern void func_arm9_020287A0(void);
extern void func_arm9_020287A8(void);

asm u32 func_arm9_020285D0(u32 a, u32 b)
{
    nofralloc
    eor r2, r0, r1
    and r2, r2, #0x80000000
    mov ip, #0xff
    ands r3, ip, r0, lsr #23
    mov r0, r0, lsl #8
    cmpne r3, #0xff
    beq a_special
    orr r0, r0, #0x80000000
    ands ip, ip, r1, lsr #23
    mov r1, r1, lsl #8
    cmpne ip, #0xff
    beq b_special
    orr r1, r1, #0x80000000
mul:
    add ip, r3, ip
    umull r1, r3, r0, r1
    movs r0, r3
    addpl r0, r0, r0
    subpl ip, ip, #1
    subs ip, ip, #0x7f
    bmi under
    cmp ip, #0xfe
    bge func_arm9_02028784
    ands r3, r0, #0xff
    orr r0, r2, r0, lsr #8
    add r0, r0, ip, lsl #23
    tst r3, #0x80
    bxeq lr
    orrs r1, r1, r3, lsl #25
    andeqs r3, r0, #1
    addne r0, r0, #1
    bx lr
a_special:
    cmp r3, #0
    beq a_denorm
    movs r0, r0, lsl #1
    bne nan
    mov ip, r1, lsr #23
    mov r1, r1, lsl #9
    ands ip, ip, #0xff
    beq inf_b0
    cmp ip, #0xff
    blt inf
    cmp r1, #0
    beq inf
    b nan
inf_b0:
    cmp r1, #0
    beq func_arm9_0202877C
    b inf
b_special:
    cmp ip, #0
    beq b_denorm
b_max:
    movs r1, r1, lsl #1
    bne nan
    b inf
a_denorm:
    movs r0, r0, lsl #1
    beq a_zero
    mov r0, r0, lsr #1
    clz r3, r0
    movs r0, r0, lsl r3
    rsb r3, r3, #1
    mov ip, r1, lsr #23
    mov r1, r1, lsl #8
    ands ip, ip, #0xff
    beq b_denorm
    cmp ip, #0xff
    beq b_max
    orr r1, r1, #0x80000000
    b mul
a_zero:
    mov ip, r1, lsr #23
    mov r1, r1, lsl #9
    ands ip, ip, #0xff
    beq func_arm9_020287A8
    cmp ip, #0xff
    blt func_arm9_020287A8
    cmp r1, #0
    beq func_arm9_0202877C
    b nan
b_denorm:
    movs r1, r1, lsl #1
    beq func_arm9_020287A8
    mov r1, r1, lsr #1
    clz ip, r1
    movs r1, r1, lsl ip
    rsb ip, ip, #1
    b mul
under:
    cmn ip, #0x18
    beq tiny
    bmi func_arm9_020287A0
    cmp r1, #0
    orrne r0, r0, #1
    mov r3, r0
    mov r0, r0, lsr #8
    rsb ip, ip, #0
    orr r0, r2, r0, lsr ip
    rsb ip, ip, #0x18
    movs r1, r3, lsl ip
    bxeq lr
    tst r1, #0x80000000
    bxeq lr
    movs r1, r1, lsl #1
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
tiny:
    mov r0, r0, lsl #1
    b func_arm9_02028790
inf:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
nan:
    mvn r0, #0x80000000
    bx lr
}

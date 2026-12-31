#include "types.h"

/* _fsub: soft-float single-precision subtract, round to nearest even (runtime
 * helper written in assembly in the original). Operands of different sign go to
 * the add routine's same-sign entry 0x020279C4 (__fadd_start) with b's sign
 * flipped; 0x020288AC (__fsub_start) is this routine's own second entry, which the
 * add routine enters the same way. */
extern void func_arm9_020279C4(void);

asm u32 func_arm9_020288A0(u32 a, u32 b)
{
    nofralloc
    eors r2, r0, r1
    eormi r1, r1, #0x80000000
    bmi func_arm9_020279C4
fsub_start: /* 0x020288AC __fsub_start */
    subs ip, r0, r1
    eorlo ip, ip, #0x80000000
    sublo r0, r0, ip
    addlo r1, r1, ip
    mov r2, #0x80000000
    mov r3, r0, lsr #23
    orr r0, r2, r0, lsl #8
    ands ip, r3, #0xff
    cmpne ip, #0xff
    beq a_special
    mov ip, r1, lsr #23
    orr r1, r2, r1, lsl #8
    ands r2, ip, #0xff
    beq b_special
align:
    subs ip, r3, ip
    beq same_exp
    rsb r2, ip, #0x20
    movs r2, r1, lsl r2
    mov r1, r1, lsr ip
    orrne r1, r1, #1
    subs r0, r0, r1
    bpl renorm
    ands r1, r0, #0xff
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
same_exp:
    subs r0, r0, r1
    beq zero
    mov r2, r3, lsl #23
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz ip, r0
    movs r0, r0, lsl ip
    sub r3, r3, ip
    cmp r3, #0
    bgt same_norm
    rsb r3, r3, #9
    orr r0, r2, r0, lsr r3
    bx lr
same_norm:
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
renorm:
    mov r2, r3, lsl #23
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz ip, r0
    movs r0, r0, lsl ip
    sub r3, r3, ip
    cmp r3, #0
    bgt renorm_round
    rsb r3, r3, #9
    orr r0, r2, r0, lsr r3
    bx lr
renorm_round:
    ands r1, r0, #0xff
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
a_special:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    ands r3, r3, #0xff
    beq a_denorm
    movs r0, r0, lsl #1
    bne nan2
    mov ip, r1, lsr #23
    mov r1, r1, lsl #9
    ands ip, ip, #0xff
    beq inf
    cmp ip, #0xff
    blt inf
    cmp r1, #0
    beq nan3
    b nan2
b_special:
    cmp ip, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    and r3, r3, #0xff
    ands ip, ip, #0xff
    beq b_denorm
b_max:
    eor r2, r2, #0x80000000
    movs r1, r1, lsl #1
    bne nan2
    b inf
a_denorm:
    movs r0, r0, lsl #1
    beq a_zero
    mov r0, r0, lsr #1
    mov r3, #1
    mov ip, r1, lsr #23
    mov r1, r1, lsl #8
    ands ip, ip, #0xff
    beq b_denorm
    cmp ip, #0xff
    beq b_max
    orr r1, r1, #0x80000000
    orr r3, r3, r2, lsr #23
    orr ip, ip, r2, lsr #23
    b align
a_zero:
    mov r3, r1, lsr #23
    mov r0, r1, lsl #9
    ands r2, r3, #0xff
    beq a_zero_b_den
    cmp r2, #0xff
    blt ret_b
    cmp r0, #0
    bne nan1
    b inf
a_zero_b_den:
    cmp r0, #0
    beq zero
    b ret_b
b_denorm:
    movs r1, r1, lsl #1
    beq ret_a
    mov r1, r1, lsr #1
    mov ip, #1
    orr ip, ip, r2, lsr #23
    orr r3, r3, r2, lsr #23
    b align
ret_b:
    mov r0, r1
    bx lr
ret_a:
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
zero:
    mov r0, #0
    bx lr
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
nan1:
    mvn r0, #0x80000000
    bx lr
inf:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
nan2:
    mvn r0, #0x80000000
    bx lr
nan3:
    mvn r0, #0x80000000
    bx lr
}

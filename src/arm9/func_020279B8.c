#include "types.h"

/* _fadd: soft-float single-precision add, round to nearest even (runtime helper
 * written in assembly in the original). One routine over the whole 0x21C bytes:
 * operands of different sign go to the subtract body at 0x020288AC with b's sign
 * flipped; 0x020279C4 (__fadd_start) is its second entry, the same-sign add, which
 * the subtract routine enters the same way. */
extern void func_arm9_020288AC(void);

asm u32 func_arm9_020279B8(u32 a, u32 b)
{
    nofralloc
    eors r2, r0, r1
    eormi r1, r1, #0x80000000
    bmi func_arm9_020288AC
fadd_start: /* 0x020279C4 __fadd_start, also entered from the subtract routine */
    subs ip, r0, r1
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
    beq add
    rsb r2, ip, #0x20
    movs r2, r1, lsl r2
    mov r1, r1, lsr ip
    orrne r1, r1, #1
add:
    adds r0, r0, r1
    bcc round
    and r1, r0, #1
    orr r0, r1, r0, rrx
    add r3, r3, #1
    and r2, r3, #0xff
    cmp r2, #0xff
    beq overflow
round:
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
    beq inf2
    cmp ip, #0xff
    blt inf2
    cmp r1, #0
    beq inf2
    b nan2
b_special:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    and r3, r3, #0xff
    ands ip, ip, #0xff
    beq b_denorm
b_max:
    movs r1, r1, lsl #1
    bne nan2
    b inf2
a_denorm:
    movs r0, r0, lsl #1
    beq a_zero
    mov r3, #1
    mov r0, r0, lsr #1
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
    ands r3, r3, #0xff
    beq ret_b
    cmp r3, #0xff
    blt ret_b
    cmp r0, #0
    beq inf2
    b nan1
b_denorm:
    movs r1, r1, lsl #1
    beq ret_a
    mov r1, r1, lsr #1
    mov ip, #1
    orr r3, r3, r2, lsr #23
    orr ip, ip, r2, lsr #23
    cmp r0, #0
    bmi align
    adds r0, r0, r1
    bcc dround
    and r1, r0, #1
    orr r0, r1, r0, rrx
    add ip, ip, #1
dround:
    cmp r0, #0
    subge ip, ip, #1
    ands r1, r0, #0xff
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, ip, lsl #23
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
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
overflow:
    cmp r3, #0x100
    movge r2, #0x80000000
    movlt r2, #0
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
nan1:
    mvn r0, #0x80000000
    bx lr
inf2:
    mov r0, #0xff000000
    orr r0, r2, r0, lsr #1
    bx lr
nan2:
    mvn r0, #0x80000000
    bx lr
}



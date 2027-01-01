/* The remainder of an unsigned 64-bit division (CodeWarrior's runtime, ll_div.s). Asm by origin: it jumps into the middle of
 * two other runtime functions.
 * Public code: fossil-fighters, libs/msl/src/runtime_arm.c, function _ull_mod, a file of its own here. The two targets are
 * written with their addresses, as in our own C: 02028B9C stands in the 64-bit division (_ll_udiv), 02028F54 is the entry of
 * _u32_div_f for a divisor that is not 0. */
#include "types.h"

extern void __ll_div_common(void);
extern void _u32_div_not_0_f(void);

asm void _ull_mod(void)
{
    nofralloc
    stmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    mov r4, #1
    orrs r5, r3, r2
    bne chk
    ldmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    bx lr
chk:
    orrs r5, r1, r3
    bne __ll_div_common
    mov r1, r2
    bl _u32_div_not_0_f
    cmp r4, #0
    movne r0, r1
    mov r1, #0
    ldmfd sp!, {r4, r5, r6, r7, r11, r12, lr}
    bx lr
}

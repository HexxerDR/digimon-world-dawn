/* The product of two 64-bit numbers (CodeWarrior's runtime, ll_mul.s). Asm by origin.
 * Our own assembly function; the name is from pokediamond, arm9/asm/RUNTIME_ll_mul.s. */
#include "types.h"

asm void _ll_mul(void)
{
    nofralloc
    stmfd sp!, {r4, r5, lr}
    umull r5, r4, r0, r2
    mla r4, r0, r3, r4
    mla r4, r2, r1, r4
    mov r1, r4
    mov r0, r5
    ldmfd sp!, {r4, r5, lr}
    bx lr
}

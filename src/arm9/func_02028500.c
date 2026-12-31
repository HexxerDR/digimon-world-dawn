#include "types.h"
#include "arm9_lib9.h"

asm u32 func_arm9_02028500(float x)
{
    nofralloc
    tst r0, #0x80000000
    bne neg
    mov r1, #0x9e
    subs r1, r1, r0, lsr #23
    blt sat
    mov r2, r0, lsl #8
    orr r0, r2, #0x80000000
    mov r0, r0, lsr r1
    bx lr
neg:
    mov r2, #0xff000000
    cmp r2, r0, lsl #1
    movhs r0, #0
    mvnlo r0, #0
    bx lr
sat:
    mvn r0, #0
    bx lr
}

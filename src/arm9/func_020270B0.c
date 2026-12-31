#include "types.h"
#include "arm9_lib9.h"

asm double func_arm9_020270B0(s32 x)
{
    nofralloc
    cmp r0, #0
    mov r1, #0
    bxeq lr
    mov r3, #0x400
    add r3, r3, #0x1e
    bmi neg
    clz ip, r0
    movs r0, r0, lsl ip
    sub r3, r3, ip
neg:
    mov r1, r0
    mov r0, r1, lsl #21
    add r1, r1, r1
    mov r1, r1, lsr #12
    orr r1, r1, r3, lsl #20
    bx lr
}

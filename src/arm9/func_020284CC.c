#include "types.h"
#include "arm9_lib9.h"

asm s32 func_arm9_020284CC(float x)
{
    nofralloc
    bic r1, r0, #0x80000000
    mov r2, #0x9e
    subs r2, r2, r1, lsr #23
    ble sat
    mov r1, r1, lsl #8
    orr r1, r1, #0x80000000
    cmp r0, #0
    mov r0, r1, lsr r2
    rsbmi r0, r0, #0
    bx lr
sat:
    mvn r0, r0, asr #31
    add r0, r0, #0x80000000
    bx lr
}

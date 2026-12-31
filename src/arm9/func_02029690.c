#include "types.h"
#include "arm9_j.h"

asm void func_arm9_02029690(s32 a)
{
    nofralloc
    str lr, [sp, #-4]!
    mov r1, r0
    mov r0, #3
    swi 0x123456
    ldr pc, [sp], #4
}

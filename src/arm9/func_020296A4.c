#include "types.h"
#include "arm9_lib9.h"

asm void func_arm9_020296A4(void)
{
    nofralloc
    str lr, [sp, #-4]!
    mov r1, #0
    mov r0, #7
    swi 0x123456
    ldr pc, [sp], #4
    mov r1, #0
    mov r0, #0x18
    swi 0x123456
    mov pc, lr
}

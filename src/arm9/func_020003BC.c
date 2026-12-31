#include "types.h"

/* BIOS call stub Mod (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_020003BC(void)
{
    nofralloc
    swi 9
    mov r0, r1
    bx lr
}


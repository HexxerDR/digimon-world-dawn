#include "types.h"

/* BIOS call stub Halt (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_02000086(void)
{
    nofralloc
    swi 6
    bx lr
}


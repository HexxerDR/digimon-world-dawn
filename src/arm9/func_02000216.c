#include "types.h"

/* BIOS call stub Sqrt (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_02000216(void)
{
    nofralloc
    swi 0xd
    bx lr
}


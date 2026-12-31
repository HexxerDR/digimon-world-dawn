#include "types.h"

/* BIOS call stub CpuFastSet (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_02000288(void)
{
    nofralloc
    swi 0xc
    bx lr
}


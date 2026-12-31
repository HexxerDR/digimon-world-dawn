#include "types.h"

/* BIOS call stub CpuSet (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_020005E0(void)
{
    nofralloc
    swi 0xb
    bx lr
}


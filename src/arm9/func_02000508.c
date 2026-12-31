#include "types.h"

/* BIOS call stub IsDebugger (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_02000508(void)
{
    nofralloc
    swi 0xf
    bx lr
}


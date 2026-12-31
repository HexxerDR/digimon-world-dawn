#include "types.h"

/* BIOS call stub RLUnCompReadNormalWrite8bit (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_020001B0(void)
{
    nofralloc
    swi 0x14
    bx lr
}


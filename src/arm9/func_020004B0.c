#include "types.h"

/* BIOS call stub LZ77UnCompReadNormalWrite8bit (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_020004B0(void)
{
    nofralloc
    swi 0x11
    bx lr
}


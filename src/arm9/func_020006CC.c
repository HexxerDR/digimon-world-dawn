#include "types.h"

/* BIOS call stub HuffUnCompReadByCallback (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_020006CC(void)
{
    nofralloc
    swi 0x13
    bx lr
}


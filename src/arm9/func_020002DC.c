#include "types.h"

/* BIOS call stub BitUnPack (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_020002DC(void)
{
    nofralloc
    swi 0x10
    bx lr
}


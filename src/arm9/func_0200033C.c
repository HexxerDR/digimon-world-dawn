#include "types.h"

/* BIOS call stub SoftReset (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_0200033C(void)
{
    nofralloc
    swi 0
    bx lr
}


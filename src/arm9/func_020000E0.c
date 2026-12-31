#include "types.h"

/* BIOS call stub IntrWait (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_020000E0(void)
{
    nofralloc
    swi 4
    bx lr
}


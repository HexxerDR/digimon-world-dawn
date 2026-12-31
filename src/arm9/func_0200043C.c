#include "types.h"

/* BIOS call stub WaitByLoop (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_0200043C(void)
{
    nofralloc
    swi 3
    bx lr
}


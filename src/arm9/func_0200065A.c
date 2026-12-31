#include "types.h"

/* BIOS call stub Div (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_0200065A(void)
{
    nofralloc
    swi 9
    bx lr
}


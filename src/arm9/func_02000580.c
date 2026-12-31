#include "types.h"

/* BIOS call stub RLUnCompReadByCallbackWrite16bit (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_02000580(void)
{
    nofralloc
    swi 0x15
    bx lr
}


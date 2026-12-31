#include "types.h"

/* BIOS call stub LZ77UnCompReadByCallbackWrite16bit (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_0200078A(void)
{
    nofralloc
    swi 0x12
    bx lr
}


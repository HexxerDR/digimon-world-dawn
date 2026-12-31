#include "types.h"

/* BIOS call stub GetCRC16 (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_0200072C(void)
{
    nofralloc
    swi 0xe
    bx lr
}


#include "types.h"

/* BIOS call stub VBlankIntrWait (NitroSDK libsyscall, Thumb) */
#pragma thumb on

asm void func_arm9_02000146(void)
{
    nofralloc
    mov r2, #0
    swi 5
    bx lr
}


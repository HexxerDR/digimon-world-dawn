#include "types.h"
#include "arm9_ha.h"

void func_arm9_020EB894(u8 *p)
{
    *(s32 *)(p + 0x20) = 0;
    *(s32 *)(p + 0x4c) = 0x7f;
    *(s32 *)(p + 0x50) = 0;
    *(u16 *)(p + 0x54) = 0;
    *(u16 *)(p + 0x56) = 0;
    *(u16 *)(p + 0x58) = 0;
    *(u16 *)(p + 0x5a) = 0;
}

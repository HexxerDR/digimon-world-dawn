#include "types.h"
#include "arm9_ha.h"

s16 *sub_020d05f8(s16 *);

void func_arm9_020D0834(u8 *obj, s16 *e)
{
    s16 i = e[1];
    u16 a = e[2];
    u16 b = e[3];

    *(u16 *)(*(u8 **)(obj + 8) + i * 0x20 + 0x14) = a;
    *(u16 *)(*(u8 **)(obj + 8) + i * 0x20 + 0x18) = b;
    *(s32 *)(obj + 0x30) = 1;
    sub_020d05f8(e);
}

#include "types.h"

extern s16 *sub_020d05f8(s16 *);

void func_arm9_020D0870(u8 *a, s16 *b)
{
    s16 i = b[1];
    s16 x = b[2];
    s16 y = b[3];
    *(s16 *)(*(u8 **)(a + 8) + i * 0x20 + 0x16) = x;
    *(s16 *)(*(u8 **)(a + 8) + i * 0x20 + 0x1a) = y;
    *(s32 *)(a + 0x30) = 1;
    sub_020d05f8(b);
}

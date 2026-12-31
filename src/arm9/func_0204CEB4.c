#include "types.h"

extern s32 sub_0204d7b0(u8 *);

s32 func_arm9_0204CEB4(s16 a, s16 b, s32 c, u8 d, s16 e, u8 *base)
{
    s32 i = sub_0204d7b0(base);
    base[i * 0x18] = 1;
    base = base + i * 0x18;
    base[1] = d;
    base[2] = 0;
    *(s32 *)(base + 4) = 0;
    *(s16 *)(base + 8) = a;
    *(s16 *)(base + 10) = b;
    *(s32 *)(base + 0xc) = c;
    *(u16 *)(base + 0x10) = e & 0x1f;
    *(u16 *)(base + 0x12) = e & 0x3e0;
    *(u16 *)(base + 0x14) = e & 0x7c00;
    return i;
}

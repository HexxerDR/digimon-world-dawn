#include "types.h"

extern u16 g_arm9_0213A9C8[];
extern s32 sub_020358a0(s32);
extern u16 Rand(u16);

s16 func_arm9_02035818(s32 a, s32 b)
{
    s32 lv = g_arm9_0213A9C8[0x28];
    s32 s;
    if (lv > 999)
        lv = 999;
    s = sub_020358a0(a) + sub_020358a0(b) + lv / 10;
    return (s * 0xb2 * (Rand(21) + 0x5a)) / 100;
}

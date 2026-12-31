#include "types.h"

extern u8 g_arm9_0211BA58[];

s32 sub_02093bb0(s32);
s32 func_arm9_0201DDD4(u8 *, u8 *, s32);

typedef struct {
    u8 lo : 4;
    u8 hi : 4;
} Nibbles;

s32 func_arm9_020954B4(u8 *p)
{
    u32 v;
    u8 *q;

    q = (u8 *)sub_02093bb0(0x10);
    v = ((Nibbles *)(q + 0xd0c))->lo;
    if (v == 0 || v == 6) {
        if (func_arm9_0201DDD4(p + 0xc, g_arm9_0211BA58, 8) == 0) {
            return 8;
        }
    }
    return 0;
}

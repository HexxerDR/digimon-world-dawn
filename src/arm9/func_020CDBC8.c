#include "types.h"
extern s16 *sub_0204a05c(u32);
extern void sub_020194ec(s32, s32, s32, s32, s16 *);
extern u8 g_arm9_020CDB14[];
static inline s32 ilog2(s32 x)
{
    s32 r;
    asm { clz x, x }
    r = 31 - x;
    return r;
}
void func_arm9_020CDBC8(s32 o)
{
    s32 n = 8;
    s32 d;
    if (ilog2(n) <= 0) d = 4; else d = (ilog2(n) + 1) * 4 * 2;
    sub_020194ec(o + 0x30, 8, 4, (s32)g_arm9_020CDB14, sub_0204a05c(d));
}

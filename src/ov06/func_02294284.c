#include "types.h"
#include "ov06_s.h"

extern s32 sub_0203e578(s32);
extern void sub_0203ebf8(s32, u8, s16);

s32 func_ov06_02294284(s32 a, s32 b, s32 c, s32 d)
{
    s32 h = sub_0203e578(0xE7);
    sub_0203ebf8(h, 0, a);
    sub_0203ebf8(h, 1, b);
    sub_0203ebf8(h, 2, c);
    sub_0203ebf8(h, 3, 0);
    sub_0203ebf8(h, 4, d);
    sub_0203ebf8(h, 5, 0xE2);
    return h;
}

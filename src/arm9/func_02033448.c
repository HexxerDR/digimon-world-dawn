#include "types.h"

extern s16 g_arm9_02100F24[];
extern s32 sub_0207aaa8(u16, s16, s32, u16, u16);
extern void sub_0207a7f0(s32, s16, s32, u16, s32, s32);
extern void sub_0207c078(s32, s16, s32);

s32 func_arm9_02033448(u32 idx, s16 b, s32 c, u16 d, u16 e)
{
    s32 h;
    if (idx >= 9)
        return -1;
    h = e;
    if (h == 0xffff) {
        h = sub_0207aaa8(0x93, b, c, d, 0);
    } else {
        sub_0207a7f0(0x93, b, c, d, 0, h);
    }
    sub_0207c078(h, g_arm9_02100F24[idx], -1);
    return h;
}



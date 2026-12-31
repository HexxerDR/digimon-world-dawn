#include "types.h"

extern s32 func_arm9_020DD25C_r(s32);
extern s32 sub_020dd264(s32);
extern void sub_020ddf34(s32, s32, s32);
extern s32 sub_020dc334(u8 *, s32, u32);
extern u8 g_arm9_0212F844[];
extern u8 g_arm9_0212F848[];

void func_arm9_020DDC04(s32 a, s32 b)
{
    s32 x = func_arm9_020DD25C_r(a);
    s32 y = sub_020dd264(a);
    sub_020ddf34(x, y, b);
    if (b != 0) {
        sub_020dc334(g_arm9_0212F848, 2, 0x80000000);
    } else {
        sub_020dc334(g_arm9_0212F844, 2, 0x80000000);
    }
}

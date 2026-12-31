#include "types.h"
#include "arm9_cb.h"

extern u8 *sub_0203d720_r(s16);
extern s32 sub_0203dd40_r(u16);
extern void sub_0203db84_r(s32, u8 *);

s32 func_arm9_02079F4C(s32 a, s32 b)
{
    u16 tab[30] = {
        0x1b, 0x1c, 0x1d, 0x1e, 0, 0, 0, 0, 0, 0,
        0x1f, 0x20, 0x21, 0x22, 0, 0, 0, 0, 0, 0,
        0x23, 0x24, 0x25, 0, 0, 0, 0, 0, 0, 0
    };
    s32 r = sub_0203df2c(tab[a]);

    if (b != -1) {
        sub_0203db84_r(0, sub_0203d720_r(b));
        sub_0203db84_r(1, (u8 *)sub_0203dd40_r(sub_02030714(b)));
    }
    return sub_0203c5e8(r);
}


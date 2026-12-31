#include "types.h"

extern u16 sub_0207a944(u16, s16, s32, u16, u16);
extern void sub_0207a6a4(u16, s16, s16, u16, u16, s32);
extern const u16 g_arm9_02100F36[];

u32 func_arm9_020336B4(u32 a, s16 b, s16 c, u16 d, u16 e)
{
    u32 r = e;
    if (a >= 9) {
        a = 9;
    }
    if (r == 0xffff) {
        r = sub_0207a944(g_arm9_02100F36[a], b, c, d, 0);
    } else {
        sub_0207a6a4(g_arm9_02100F36[a], b, c, d, 0, r);
    }
    return r;
}

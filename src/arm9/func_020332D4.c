#include "types.h"

extern const u16 g_arm9_02100F14[];
extern s32 sub_0207a944(s32, s16, s16, u16, s32);
extern void sub_0207a6a4(s32, s16, s16, u16, s32, s32);

s32 func_arm9_020332D4(u32 a, s16 b, s16 c, u16 d, u16 e)
{
    s32 r;
    if (a >= 8) {
        return -1;
    }
    if (e == 0xffff) {
        r = sub_0207a944(g_arm9_02100F14[a], b, c, d, 0);
    } else {
        sub_0207a6a4(g_arm9_02100F14[a], b, c, d, 0, e);
        r = e;
    }
    return r;
}

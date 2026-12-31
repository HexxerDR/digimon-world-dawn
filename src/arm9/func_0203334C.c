#include "types.h"
#include "arm9_ca.h"

extern const u16 g_arm9_02100F14[];
extern u16 sub_0207aaa8(u16, s16, s16, u16, u16);
extern void sub_0207a7f0(u16, s16, s16, u16, u16, s32);

s32 func_arm9_0203334C(u32 a, s16 b, s16 c, u16 d, u16 e)
{
    s32 r;
    if (a >= 8) {
        return -1;
    }
    if (e == 0xffff) {
        r = sub_0207aaa8(g_arm9_02100F14[a], b, c, d, 0);
    } else {
        sub_0207a7f0(g_arm9_02100F14[a], b, c, d, 0, e);
        r = e;
    }
    return r;
}

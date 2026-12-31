#include "types.h"
#include "arm9_ca.h"

extern u16 sub_0207aaa8(u16, s16, s16, u16, u16);
extern void sub_0207d298(s32, u16);
extern void sub_0207d358(u16, u16);
extern void sub_0207c078(s32 a, s16 b, s32 c);

u16 func_arm9_0202E4F8(u16 a, s16 b, s16 c, u16 d, u16 e, s16 f, u16 g, s16 h)
{
    u16 r;
    if (f < 0) {
        f = 0;
    }
    r = sub_0207aaa8(a, b, c, d, e);
    sub_0207d298(r, g);
    sub_0207d358(r, f);
    sub_0207c078(r, h, -1);
    return r;
}

#include "types.h"
#include "arm9_ca.h"

extern u16 sub_0207a944(u16, s16, s32, u16, u16);
extern void sub_0207D260(s32, u16);
extern void sub_0207d320(u16, u16);
extern void sub_0207c034(s32 a, s16 b, s32 c);

u16 func_arm9_0202E4A0(u16 a, s16 b, s32 c, u16 d, u16 e, s16 f, u16 g, s16 h)
{
    u16 r;
    if (f < 0) {
        f = 0;
    }
    r = sub_0207a944(a, b, c, d, e);
    sub_0207D260(r, g);
    sub_0207d320(r, f);
    sub_0207c034(r, h, -1);
    return r;
}

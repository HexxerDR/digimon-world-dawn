#include "types.h"
#include "arm9_d.h"

extern s32 sub_02049800(s32);
extern s32 sub_0202eafc(s32);
extern void sub_022048a4(s32, s16 *, s16 *, s16 *, s16 *, s32);
extern void sub_0206486c(u16, u8, s16, s16, s8);

void func_arm9_0204085C(s32 id)
{
    u16 a = sub_02049800(id);
    u8 b = sub_02049800(id);
    u16 c = sub_02049800(id);
    s8 d = sub_02049800(id);
    s16 x, y, w, h;

    if (sub_0202eafc(0xc1d) == 0) {
        sub_022048a4(c, &x, &y, &w, &h, 0);
        w = w << 3;
        h = h << 3;
        x = x << 3;
        y = y << 3;
        w = w + 8;
        h = h + 8;
        sub_0206486c(a, b, (w + x) / 2, (h + y) / 2, d);
    }
}

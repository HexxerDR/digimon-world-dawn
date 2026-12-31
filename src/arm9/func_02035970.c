#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0213AA20[];
extern void sub_020341f4(u8 *, s32 *, s32, s32 *, s32);

s32 func_arm9_02035970(s32 a, s32 b, s32 *c, s32 d, s32 *e, s32 f)
{
    u8 *o = (u8 *)sub_02032B4C(sub_02030c64(a));
    u8 *t;

    if (o == 0) {
        return 0;
    }
    o[0x1f] = a;
    o[0x1e] = 0;
    *(s16 *)(o + 0x20) = b;
    func_arm9_02030B7C((u32)o, 0x10);
    sub_020341f4(o, c, d, e, f);
    t = g_arm9_0213AA20 + a * 8;
    *(s8 *)(t + 1) += 1;
    if (*(s8 *)(t + 1) > 99) {
        *(s8 *)(t + 1) = 99;
    }
    if (*(s16 *)(t + 6) < b) {
        *(s16 *)(t + 6) = b;
        *(s16 *)(t + 2) = c[1];
        *(s16 *)(t + 4) = e[1];
    }
    return *(s32 *)o;
}

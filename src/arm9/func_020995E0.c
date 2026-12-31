#include "types.h"

u32 sub_0201db5c(u8 *p);
s32 sub_020992a8(u8 *self, s32 *q, s32 n);
s32 sub_020048ec(s32 a, s32 b, void *c, s32 d, s32 e);
extern s32 data_021298C4[];
extern s32 data_02129918[];

s32 func_arm9_020995E0(u8 *self)
{
    s32 *q;
    u8 *base;
    s32 h, f, p;
    s32 r;

    q = (s32 *)(self + 0x19f4);
    if (*(s32 *)(self + 0x1008) == 0) {
        base = (u8 *)data_021298C4;
    } else {
        base = (u8 *)data_02129918;
    }
    h = (s32)sub_0201db5c((u8 *)*(s32 *)(self + 0x1124));
    f = (s32)sub_0201db5c(base);
    p = (s32)sub_0201db5c((u8 *)*(s32 *)(self + 0x1128));
    h += f - 4 + p;
    if (sub_020992a8(self, (s32 *)(self + 0x19f4), h + 0x400) != 1) {
        return 1;
    }
    r = sub_020048ec(q[1], q[3], base, *(s32 *)(self + 0x1128), *(s32 *)(self + 0x1124));
    q[1] = q[1] + r;
    return 0;
}

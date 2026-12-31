#include "types.h"

u32 sub_0201db5c(u8 *p);
s32 sub_020991a8(u8 *self, s32 *q, s32 n);
s32 sub_0201de44(s32 a, void *b);
s32 sub_0201a108(u8 *a, u8 *b, s32 c);
s32 sub_020048ec(u8 *a, s32 b, void *c, void *d, void *e);
extern s32 data_021298B8[];
extern s32 data_021297B0[];

s32 func_arm9_020994F0(u8 *self, u8 *p1, u8 *p2)
{
    s32 *q;
    s32 n;
    s32 t0;
    s32 len;
    s8 ch;
    u8 *dst;
    s32 t1;
    s32 r;

    q = (s32 *)(self + 0x19f4);
    n = (s32)sub_0201db5c(p2);
    t0 = (s32)sub_0201db5c((u8 *)data_021298B8);
    n = n + ((t0 - 4) + (s32)sub_0201db5c(p1));
    len = q[2] - q[1];
    if (n + 1 > len) {
        if (sub_020991a8(self, q, n - len + 1) == 0) {
            return 1;
        }
    }
    dst = (u8 *)sub_0201de44(q[0], data_021297B0) + 2;
    ch = *(s8 *)(dst);
    t1 = (s32)sub_0201db5c(dst);
    sub_0201a108(dst + n, dst, t1 + 1);
    r = sub_020048ec(dst, n + 1, data_021298B8, p1, p2);
    dst[r] = ch;
    q[1] = q[1] + n;
    return 0;
}

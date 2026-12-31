#include "types.h"

u32 sub_0201db5c(u8 *p);
s32 sub_020991a8(u8 *self, s32 *q, s32 n);
s32 sub_020048ec(s32 a, s32 b, void *c, void *d);
extern s32 data_021298A8[];

s32 func_arm9_02099324(u8 *self, u8 *p)
{
    s32 n;
    s32 *q;
    s32 a;
    s32 len;
    s32 r;

    q = (s32 *)(self + 0x19f4);
    n = (s32)sub_0201db5c(p);
    a = q[1];
    len = q[2] - a;
    if (n > len) {
        if (sub_020991a8(self, q, n - len + 1) == 0) {
            return 1;
        }
        a = q[1];
        len = q[2] - a;
    }
    r = sub_020048ec(a, len, data_021298A8, p);
    if (r != n) {
        return 1;
    }
    q[1] = q[1] + r;
    return 0;
}



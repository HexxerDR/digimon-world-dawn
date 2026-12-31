#include "types.h"
#include "arm9_j.h"

s16 sub_020497b0(u8 *, s16);
s32 func_arm9_0202BDAC(s32, u8 *);

void func_arm9_0203EF38(u8 *s)
{
    s32 v;
    s32 u;
    u16 *q;
    v = sub_020497b0(s, *(s16 *)(*(u8 **)(s + 0x18) + 2));
    u = func_arm9_0202BDAC(v, s + 0x6c);
    q = *(u16 **)(s + 0x18);
    if (u == q[2]) {
        q = q + 3;
    } else {
        q = q + q[0];
    }
    *(u16 **)(s + 0x18) = q;
}

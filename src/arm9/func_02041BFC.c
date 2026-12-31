#include "types.h"
#include "arm9_ca.h"

extern s16 sub_020497b0(u8 *, s16);
extern s32 sub_0203d528(s32);
extern void sub_0203DB84(s16, u8 *);
extern s32 sub_0205ee2c(u16, s32);

void func_arm9_02041BFC(u8 *p)
{
    s16 r = sub_020497b0(p, *(s16 *)(*(u8 **)(p + 0x18) + 2));
    u8 *t = (u8 *)sub_0203d528(r);
    sub_0203DB84(0, t);
    if (sub_0205ee2c(r, 1) == 1) {
        *(u8 **)(p + 0x18) = *(u8 **)(p + 0x18) + 4;
    } else {
        u16 *q = *(u16 **)(p + 0x18);
        *(u16 **)(p + 0x18) = q + q[0];
    }
}

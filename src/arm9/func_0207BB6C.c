#include "types.h"
#include "arm9_cb.h"

extern u8 *sub_0207c2f4(void);
extern s32 sub_0207b124(s32);
extern s32 sub_0207b2e4(s16);
extern s32 *sub_0207b19c(void);
extern u32 sub_0207e2e4(s32, s32 *);
extern void sub_0204cba0(s32, s32, s32);

void func_arm9_0207BB6C(s32 unused, s32 b)
{
    u8 *p = sub_0207c2f4();
    s32 *q;
    s32 *r;
    if (p == 0) return;
    sub_0207b2e4((u16)sub_0207b124(*(u16 *)(p + 0x18)));
    q = sub_0207b19c();
    r = (s32 *)q[2];
    sub_0204cba0(b * 0x10 + 0x900, sub_0207e2e4(q[1], r) >> 1, r[3]);
}

#include "types.h"
#include "arm9_aa.h"

extern s32 func_arm9_02049800(void);
extern void sub_0207ed64(s16 *, s16 *, s32, s32);
extern u8 *sub_0207c2f4(s32);
extern u8 *func_arm9_02062338(u32);
extern void sub_0207edac(s16 *, s16 *, s32, s32);
extern u8 *sub_0207c338(s32);
extern u8 *func_arm9_02062370(s32);

void func_arm9_020463F4(u16 *o)
{
    s32 v;
    u8 *r;
    u8 *t;
    s16 b[2];
    s16 a[2];

    v = func_arm9_02049800();
    if (o[0x10] != 0xffff) {
        sub_0207ed64(b, a, 0, 0);
        r = sub_0207c2f4(o[0x10]);
        t = func_arm9_02062338(v);
    } else {
        if (o[0x11] == 0xffff) {
            return;
        }
        sub_0207edac(b, a, 0, 0);
        r = sub_0207c338(o[0x11]);
        t = func_arm9_02062370(v);
    }
    *o = *o & ~0x300;
    if (v == -2) {
        return;
    }
    if (v == -1) {
        o[0x41] = b[1] + *(s16 *)(r + 2);
        o[0x42] = a[1] + *(s16 *)(r + 6);
        *o = *o | 0x100;
        return;
    }
    if (t == 0) {
        return;
    }
    o[0x40] = v;
    o[0x41] = (b[1] + *(s16 *)(r + 2)) - *(s16 *)(t + 2);
    o[0x42] = (a[1] + *(s16 *)(r + 6)) - *(s16 *)(t + 6);
    *o = *o | 0x200;
}

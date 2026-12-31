#include "types.h"

typedef struct {
    u8 type;
    u8 e;
    u8 z;
    u8 pad3;
    s32 g2;
    u16 a;
    u16 b;
    u16 *dst;
    u16 f0;
    u16 f1;
    u16 f2;
    u16 pad16;
} R0204D670;

extern s32 sub_0204d788(R0204D670 *);
extern void sub_020075bc(u8 *, void *, s32);
extern void sub_0204ca6c(s32, s32, s16, void *);

s32 func_arm9_0204D670(s32 a, s32 b, s32 c, s32 d, s16 e, s16 f, s16 g, u8 *h, R0204D670 *p)
{
    s32 t;
    u16 *dst;
    u16 *src;
    s32 ff;

    t = sub_0204d788(p);
    dst = (u16 *)(h + 0x2400) + a;
    src = (u16 *)(h + 0x4800) + a;
    ff = f;
    if (ff < 1) ff = 1;
    sub_020075bc((u8 *)src, dst, b * 2);
    sub_0204ca6c(c, b, d * 31 / 100, dst);
    if (g == 0x2710) {
        p[t].type = 0xd;
    } else {
        p[t].type = 0xc;
    }
    p[t].e = e;
    p[t].z = 0;
    p[t].a = a;
    p[t].b = b;
    p[t].dst = dst;
    p[t].f0 = ff;
    p[t].f1 = ff << 5;
    p[t].f2 = ff << 10;
    p[t].g2 = g << 1;
    return t;
}
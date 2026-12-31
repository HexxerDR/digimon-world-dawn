#include "types.h"
#include "ov06_v.h"

typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg0228A43C;
typedef struct { u8 pad0[8]; u16 f8; } R0228A43C;
typedef struct {
    u8 pad0[0x1c]; s32 f1c; s32 f20; u8 pad24[4]; s32 f28; u8 pad2c[0x2c];
    s8 f58; u8 f59; u8 f5a; u8 f5b; s32 f5c; s32 f60;
} S0228A43C;
extern s8 sub_0204e8d4(s32, s32, s8);
extern s8 sub_0204f510(Cfg0228A43C *);
extern void sub_0204fda8(u8, s32, s32, s32, s32, s32);
extern R0228A43C *sub_0204fbdc(u8);
extern s32 sub_0203deb4(s32);
extern void sub_02051724(u8, s32, s16, s8, s32, s32, s32, u16, u16);
extern void sub_0203db84(s16, s32);
extern s32 sub_020cf314(void *, s32, s32, s32);
extern void sub_0204edbc(s32, s32, s8);
extern void sub_0204ef08(s32, s32, s32);
extern void sub_020cfc44(s32, s32, s32, s32);
extern u8 g_022980b8[];

void func_ov06_0228A43C(S0228A43C *o)
{
    Cfg0228A43C c1;
    Cfg0228A43C c2;
    Cfg0228A43C c3;
    R0228A43C *rc;
    u16 w;
    s32 sv;
    o->f58 = sub_0204e8d4(0x97, -1, o->f20 + 7);
    c1.a = ((o->f1c & 1) == 0) | 2;
    c1.b = 0;
    c1.c = 0;
    c1.d = o->f58;
    c1.e = 0;
    c1.f = 0x18;
    c1.g = 0x20;
    c1.h = 0x18;
    c1.i = 0;
    c1.j = 0;
    c1.k = 0xffff;
    c1.l = 0xffff;
    c1.m = 0xffff;
    c1.n = 0;
    o->f59 = sub_0204f510(&c1);
    if ((o->f1c & 8) == 0) {
        sub_0204fda8(o->f59, 0xe, 0x15, 0x12, 2, 0xffff);
    }
    c2.a = ((o->f1c & 1) == 0) | 4;
    c2.b = 2;
    c2.c = 4;
    c2.d = 0;
    c2.e = 2;
    c2.f = 4;
    c2.g = 0xb;
    c2.h = 10;
    c2.i = 0;
    c2.j = 0;
    c2.k = 0x4e;
    c2.l = 0xffff;
    c2.m = 0xffff;
    c2.n = 0;
    o->f5a = sub_0204f510(&c2);
    if ((o->f1c & 2) != 0) {
        rc = sub_0204fbdc(o->f5a);
        w = rc->f8;
        sv = sub_0203deb4(0xde);
        sub_02051724(o->f5a, 0, 0, 0xb, 10, sv, w, 2, 0x80);
    } else if ((o->f1c & 0x10) != 0) {
        rc = sub_0204fbdc(o->f5a);
        w = rc->f8;
        if (o->f60 != 0) {
            sub_0203db84(0, o->f60);
        }
        sub_02051724(o->f5a, 0, 0, 0xb, 10, sub_0203deb4(0xe9), w, 2, 0x80);
    }
    c3.a = ((o->f1c & 1) == 0) | 4;
    c3.b = 0x10;
    c3.c = 3;
    c3.d = 0;
    c3.e = 0x10;
    c3.f = 3;
    c3.g = 0xe;
    c3.h = 0x14;
    c3.i = 0;
    c3.j = 0;
    c3.k = 0x118;
    c3.l = 0xffff;
    c3.m = 0xffff;
    c3.n = 0;
    o->f5b = sub_0204f510(&c3);
    o->f5c = sub_020cf314(g_022980b8, 0x19, o->f20, 0);
    if ((o->f1c & 1) != 0) {
        sub_0204edbc(1, -1, 0xd);
        sub_0204edbc(4, -1, 0xb);
        sub_0204edbc(5, -1, 0xc);
    } else {
        sub_0204ef08(1, -1, 0xd);
        sub_0204ef08(4, -1, 0xb);
        sub_0204ef08(5, -1, 0xc);
    }
    o->f28 = 0;
    if ((o->f1c & 4) != 0) {
        sub_020cfc44(o->f5c, 0, 3, -1);
    }
    if ((o->f1c & 8) != 0) {
        sub_020cfc44(o->f5c, 0, 2, -1);
    }
}

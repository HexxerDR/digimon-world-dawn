#include "types.h"
#include "ov06_v.h"

typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg02293924;
typedef struct {
    u8 pad0[0x1c]; s32 f1c; s32 f20; s8 f24; u8 f25; s8 f26; u8 pad27; s8 f28; u8 f29; s8 f2a; u8 pad2b;
    s32 f2c; s32 f30; s32 f34[1];
} S02293924;
extern s8 sub_0204e95c(s32, s32, s8);
extern s8 sub_0204f510(Cfg02293924 *);
extern void sub_0204fbdc(u8);
extern s32 sub_0203deb4(s32);
extern void sub_02051724(u8, s32, s16, s8, s32, s32, s32, u16, u16);
extern s32 sub_020ceb60(s32);
extern void sub_0228c8a8(s32, s32, s32);
extern s32 sub_0207aaa8(u16, s32, s32, u16, u16);
extern void sub_0207d358(s32, u16);
extern void sub_0207c3c8(s32, u16, u16);
extern s32 sub_020cd5f4(s32);
extern s32 sub_0228cf50(s32);
extern s32 sub_0228cf9c(s32);
extern s32 sub_02295f2c(s32, s32);
extern s8 sub_0205014c(u16, s32, s32, u16, s32, s32, s32, s32, s32, s32);
extern s32 sub_020502a0(u8, s8);
extern void sub_0207c1e8(s32, s32);
extern void sub_02051a04(u8, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_0204fbf8(u8, s32, s32);

void func_ov06_02293924(S02293924 *o)
{
    Cfg02293924 c1;
    Cfg02293924 c2;
    s32 i;
    s32 n;
    s32 t;
    o->f20 = 0;
    o->f26 = 0;
    o->f24 = sub_0204e95c(0x65, -1, 8);
    c1.a = 1;
    c1.b = 0;
    t = 1;
    if (o->f26 != 0) {
        t = 0x13;
    }
    c1.c = (s16)t;
    c1.d = o->f24;
    c1.e = 0;
    c1.f = 8;
    c1.g = 0x20;
    c1.h = 4;
    c1.i = 0;
    c1.j = 0;
    c1.k = 0x24;
    c1.l = 0xffff;
    c1.m = 0xffff;
    c1.n = 0;
    o->f25 = sub_0204f510(&c1);
    sub_0204fbdc(o->f25);
    sub_02051724(o->f25, 1, 1, 0x1e, 2, sub_0203deb4(0x15d), 0, 0, 0x84);
    sub_0228c8a8(sub_020ceb60(o->f2c), -1, -1);
    o->f30 = sub_0207aaa8(0x16e, 0x10, 0xc0, 9, 0);
    sub_0207d358(o->f30, 3);
    if (o->f30 >= 0) {
        sub_0207c3c8(o->f30, 0x10, 0xc0);
    }
    n = sub_020cd5f4(o->f1c);
    for (i = 0; i < n; i++) {
        o->f34[i] = sub_02295f2c(sub_0228cf50(i), sub_0228cf9c(i));
    }
    o->f28 = sub_0204e95c(0xa0, -1, 9);
    c2.a = 3;
    c2.b = 9;
    c2.c = 7;
    c2.d = o->f28;
    c2.e = 0;
    c2.f = 0xe;
    c2.g = 0x14;
    c2.h = 8;
    c2.i = 0;
    c2.j = 0;
    c2.k = 0xffff;
    c2.l = 0x6c;
    c2.m = 0xffff;
    c2.n = 0;
    o->f29 = sub_0204f510(&c2);
    o->f2a = sub_0205014c(0x15a, 0x3e7, 0x3e7, 8, 0, 0, 0, -1, o->f29, -1);
    sub_0207c1e8(sub_020502a0(o->f29, o->f2a), 0x10);
    sub_02051a04(o->f29, 1, 1, 0x12, 3, sub_0203deb4(0), 0, 9, 3, 2, 0);
    sub_0204fbf8(o->f29, 0x3e7, 0x3e7);
}

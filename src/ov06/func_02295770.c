#include "types.h"
#include "ov06_v.h"

typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg02295770;
typedef struct { u8 pad0[0x1c]; s32 f1c; s32 *f20; s32 f24; s32 f28; s32 f2c; s8 f30; u8 f31; u8 pad32[2]; s32 f34; s32 f38; s32 f3c; } S02295770;
typedef struct { u16 v; u8 pad[14]; } T02295770;
extern T02295770 g_02298980[];
extern s8 sub_0204e95c(s32, s32, s8);
extern s8 sub_0204f510(Cfg02295770 *);
extern void sub_0204fbdc(u8);
extern s32 sub_0203deb4(s32);
extern void sub_02051724(u8, s32, s16, s8, s32, s32, s32, u16, u16);
extern s32 sub_020ceb60(s32);
extern s32 sub_020cf314(void *, s32, s32, s32);
extern void sub_020cfe24(s32, s32, s32, s32);
extern s32 sub_0204d620(s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_02295d88(S02295770 *, s32, s32);

void func_ov06_02295770(S02295770 *o)
{
    Cfg02295770 c;
    s32 i;
    o->f2c = 0;
    if (o->f24 == 0) {
        o->f2c = 1;
    }
    if (o->f2c == 1) {
        o->f28 = 1000;
        return;
    }
    o->f28 = 0;
    o->f30 = sub_0204e95c(0x65, -1, 8);
    c.a = 1;
    c.b = 0;
    c.c = 1;
    c.d = o->f30;
    c.e = 0;
    c.f = 8;
    c.g = 0x20;
    c.h = 4;
    c.i = 0;
    c.j = 0;
    c.k = 0x3c;
    c.l = 0xffff;
    c.m = 0xffff;
    c.n = 0;
    o->f31 = sub_0204f510(&c);
    sub_0204fbdc(o->f31);
    sub_02051724(o->f31, 1, 1, 0x1e, 2, sub_0203deb4(0x15c), 0, 0, 0x84);
    i = 0;
    if (o->f24 > 0) {
        do {
            g_02298980[i].v = sub_020ceb60(o->f20[i]);
            i++;
        } while (i < o->f24);
    }
    o->f34 = sub_020cf314(g_02298980, 10, 0, 1);
    for (i = o->f24; i < 8; i++) {
        sub_020cfe24(o->f34, i, 0x14f, 0);
    }
    o->f38 = sub_0204d620(0x9c8, 2, 0x7fff, 0x50, 0, 1, 0x2710);
    i = 0;
    if (o->f24 > 0) {
        do {
            if (o->f1c == o->f20[i]) {
                break;
            }
            i++;
        } while (i < o->f24);
    }
    if (i == o->f24) {
        i = 0;
    }
    o->f3c = sub_02295d88(o, i, 1);
}

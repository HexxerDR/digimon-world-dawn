#include "types.h"
#include "ov06_v.h"

typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg02285504;
typedef struct { u8 pad0[0xe]; s16 fe; s16 f10; } R02285504;
typedef struct {
    u8 pad0[0x1c]; s32 f1c; u8 pad20[4]; s32 f24; s32 f28; s8 f2c; s8 f2d; u8 f2e; u8 pad2f; s16 f30; u8 pad32[6];
    s8 f38; s8 f39;
} S02285504;
extern S02285504 *sub_0208245c(void);
extern s8 sub_0204e95c(s32, s32, s8);
extern void sub_02067828(void);
extern s32 sub_02069dc0(s32);
extern s32 sub_02068cd8(void);
extern s8 sub_0204f510(Cfg02285504 *);
extern R02285504 *sub_0204fbdc(u8);
extern void sub_0205014c(u16, s32, s32, u16, s32, s32, s32, s32, s32, s8);
extern void sub_02285c24(S02285504 *, s32);
extern void sub_02285900(S02285504 *, s32);
extern void sub_0204fe74(u8, s32, s32, s32, s32, s32);
extern void sub_0204ff40(u8);
extern void sub_02286138(void);

void func_ov06_02285504(void)
{
    S02285504 *o = sub_0208245c();
    Cfg02285504 c;
    R02285504 *rc;
    s32 v;
    switch (o->f1c) {
    case 0:
        o->f38 = 0;
        o->f39 = 0;
        o->f2c = sub_0204e95c(0x9b, -1, o->f2d);
        sub_02067828();
        o->f1c = 200;
        return;
    case 200:
        switch (o->f30) {
        case 0:
            c.b = 0;
            c.c = 1;
            c.e = 0x20;
            c.f = 0x2a;
            c.g = 0x20;
            c.h = 0x13;
            c.k = sub_02069dc0(1) + 0x40 + sub_02068cd8();
            break;
        case 1:
            c.b = 0;
            c.c = 1;
            c.e = 0xf;
            c.f = 0x15;
            c.g = 0x11;
            c.h = 0x12;
            c.k = sub_02069dc0(1);
            break;
        case 2:
            break;
        }
        c.a = 1;
        c.d = o->f2c;
        c.i = 0;
        c.j = 0;
        c.l = 0xffff;
        c.m = 0xffff;
        c.n = 0;
        o->f2e = sub_0204f510(&c);
        rc = sub_0204fbdc(o->f2e);
        v = o->f24;
        sub_0205014c(0x221, rc->fe * 8 + 0x80, rc->f10 * 8 + 0x3ff, 0xb, 0, 0, 0, 0, o->f2e, 0);
        if (o->f30 == 0) {
            sub_02285c24(o, v);
        }
        sub_02285900(o, v);
        o->f1c = 300;
        return;
    case 300:
        v = o->f28;
        if (v == o->f24) {
            return;
        }
        sub_0204fe74(o->f2e, -1, -1, -1, -1, 0xffff);
        sub_0204ff40(o->f2e);
        sub_02285900(o, v);
        if (o->f30 == 0) {
            sub_02285c24(o, v);
        }
        o->f24 = o->f28;
        return;
    case 600:
        return;
    case 700:
        sub_0204fe74(o->f2e, -1, -1, -1, -1, 0xffff);
        sub_02285c24(o, 0);
        sub_02285900(o, 0);
        o->f1c = 600;
        return;
    case 10000:
        sub_02286138();
        return;
    }
}

#include "types.h"
#include "ov06_v.h"

typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg022851F4;
typedef struct { u8 pad0[0xe]; s16 fe; s16 f10; } R022851F4;
typedef struct { u8 pad0[0x1c]; s32 f1c; s16 f20; u8 pad22[2]; s16 f24; u8 pad26[6]; s32 f2c; } Rec022851F4;
typedef struct { u8 pad0[0x2c]; s32 f2c; } Rec2022851F4;
typedef struct {
    u8 pad0[0x1c]; s32 f1c; u8 pad20[4]; s32 f24; s32 f28; s8 f2c; s8 f2d; u8 f2e; u8 pad2f; s16 f30; u8 pad32[2]; s32 f34;
    s8 f38; s8 f39;
} S022851F4;
extern S022851F4 *sub_0208245c(void);
extern s8 sub_0204e8d4(s32, s32, s8);
extern void sub_02067828(void);
extern void *sub_02082320(void *, s32);
extern s32 sub_020824b8(void *);
extern Rec2022851F4 *sub_02082478(s32);
extern s32 sub_02069dc0(s32);
extern s32 sub_02068cd8(void);
extern s8 sub_0204f510(Cfg022851F4 *);
extern R022851F4 *sub_0204fbdc(u8);
extern void sub_0205014c(u16, s32, s32, u16, s32, s32, s32, s32, s32, s8);
extern void sub_02285a2c(S022851F4 *, s32);
extern void sub_022857d4(S022851F4 *, s32);
extern void sub_0204fe74(u8, s32, s32, s32, s32, s32);
extern void sub_0204ff40(u8);
extern void sub_02286090(void);
extern u8 g_02285e1c[];

void func_ov06_022851F4(void)
{
    S022851F4 *o = sub_0208245c();
    Cfg022851F4 c;
    R022851F4 *rc;
    Rec022851F4 *rec;
    s32 v;
    switch (o->f1c) {
    case 0:
        o->f38 = 0;
        o->f39 = 0;
        o->f2c = sub_0204e8d4(0x9b, -1, o->f2d);
        sub_02067828();
        o->f1c = 200;
        return;
    case 200:
        rec = sub_02082320(g_02285e1c, 0x110);
        rec->f1c = 0;
        rec->f20 = 0;
        rec->f24 = o->f30;
        rec->f2c = o->f24;
        o->f34 = sub_020824b8(rec);
        switch (o->f30) {
        case 0:
            c.b = 0;
            c.c = 4;
            c.e = 0x20;
            c.f = 0x2a;
            c.g = 0x20;
            c.h = 0x13;
            c.k = sub_02069dc0(0) + 0x40 + sub_02068cd8();
            break;
        case 1:
            c.b = 0;
            c.c = 4;
            c.e = 0xf;
            c.f = 0x15;
            c.g = 0x11;
            c.h = 0x12;
            c.k = sub_02069dc0(0);
            break;
        case 2:
            break;
        }
        c.a = 0;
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
            sub_02285a2c(o, v);
        }
        sub_022857d4(o, v);
        o->f1c = 300;
        return;
    case 300:
        v = o->f28;
        if (v == o->f24) {
            return;
        }
        sub_02082478(o->f34)->f2c = v;
        sub_0204fe74(o->f2e, -1, -1, -1, -1, 0xffff);
        sub_0204ff40(o->f2e);
        sub_022857d4(o, v);
        if (o->f30 == 0) {
            sub_02285a2c(o, v);
        }
        o->f24 = o->f28;
        return;
    case 600:
        return;
    case 700:
        sub_0204fe74(o->f2e, -1, -1, -1, -1, 0xffff);
        sub_02285a2c(o, 0);
        sub_022857d4(o, 0);
        o->f1c = 600;
        return;
    case 10000:
        sub_02286090();
        return;
    }
}

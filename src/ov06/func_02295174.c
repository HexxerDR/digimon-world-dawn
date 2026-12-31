#include "types.h"
#include "ov06_v.h"

typedef struct { u16 w[6]; } T02295174;
typedef struct { u16 w0; u8 pad2[4]; s16 h6; u8 pad8[2]; s16 ha; } B02295174;
typedef struct { u8 pad0[4]; s8 b4; s8 b5; } C02295174;
typedef struct { u8 pad0[0x21]; u8 f21; } S02295174;
extern T02295174 g_02297ec4;
extern S02295174 *sub_022950b4(void);
extern void sub_0204fe74(u8, s32, s32, s32, s32, s32);
extern void sub_0204ff40(u8);
extern void sub_022955d4(S02295174 *, s32);
extern s32 sub_020ceb60(s32);
extern s32 sub_020ceb30(s32);
extern void *sub_0203dee4(u16);
extern void sub_02051724(u8, s32, s32, s32, s32, void *, s32, s32, s32);
extern B02295174 *sub_020ceb90(s32);
extern s32 sub_020cec20(s32);
extern s32 sub_0203deb4(u16);
extern void sub_0203db84(s16, s32);
extern void sub_0203dbac(s16, s32, s32);
extern C02295174 *sub_020cebc0(s32);

void func_ov06_02295174(s32 x)
{
    S02295174 *o;
    T02295174 t;
    s32 k;
    B02295174 *b;
    s32 v;
    o = sub_022950b4();
    sub_0204fe74(o->f21, -1, -1, -1, -1, 0xffff);
    sub_0204ff40(o->f21);
    if (x < 0 || x >= 0x30) {
        sub_022955d4(o, -1);
        return;
    }
    sub_022955d4(o, sub_020ceb60(x));
    sub_02051724(o->f21, 8, 2, 9, 2, sub_0203dee4(sub_020ceb30(x)), 0, 2, 0x80);
    t = g_02297ec4;
    b = sub_020ceb90(x);
    k = sub_020cec20(b->w0);
    sub_0203db84(0, sub_0203deb4((b->w0 & 0xff) + 0x123));
    v = b->h6;
    if (v > 9999) {
        sub_0203dbac(1, v, 9);
    } else if (v > 999) {
        sub_0203dbac(1, v, 4);
    } else if (v > 99) {
        sub_0203dbac(1, v, 3);
    } else if (v > 9) {
        sub_0203dbac(1, v, 2);
    } else {
        sub_0203dbac(1, v, 1);
    }
    v = b->ha;
    if (v > 9999) {
        sub_0203dbac(2, v, 9);
    } else if (v > 999) {
        sub_0203dbac(2, v, 4);
    } else if (v > 99) {
        sub_0203dbac(2, v, 3);
    } else if (v > 9) {
        sub_0203dbac(2, v, 2);
    } else {
        sub_0203dbac(2, v, 1);
    }
    sub_02051724(o->f21, 8, 6, 0x16, 6, (void *)sub_0203deb4(t.w[k]), 0x12, 2, 0x80);
    {
        C02295174 *c = sub_020cebc0(x);
        sub_0203dbac(0, c->b4 + c->b5, 3);
    }
    sub_02051724(o->f21, 0x13, 0xc, 4, 2, (void *)sub_0203deb4(0xf6), 0x96, 2, 0x8a);
}

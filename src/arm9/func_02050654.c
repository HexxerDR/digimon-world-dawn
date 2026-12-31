#include "types.h"
#include "arm9_d.h"

typedef struct {
    u16 f0; u16 pad2; s32 f4; s32 f8; s8 fc; u8 padd[3];
    s32 f10; s32 f14; s32 f18; s32 f1c;
    u16 f20; u16 f22; u16 f24; u16 f26; u16 f28; u16 pad2a; s32 f2c;
} Cfg02050654;

typedef struct {
    s16 a, b, c, d;
} Q02050654;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
    u8 pad12[0x1e];
    u8 b30;
} V02050654;

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    s32 w20;
    s8 b24;
    u8 b25;
    u16 h26;
    u16 h28;
    u8 pad2a[4];
    u16 h2e;
} O02050654;

extern O02050654 *sub_0208245c(void);
extern s8 sub_0204e8d4(s32, s32, u8);
extern void sub_0205093c(s16 *, u16, u16);
extern s32 sub_0204f510(Cfg02050654 *);
extern void sub_0204ff5c(u8, s8, Q02050654, s32, s32);
extern V02050654 *sub_0204fbdc(u8);
extern u16 sub_0207a944(s32, s32, s32, u16, u16);
extern void sub_0207c034(s16, s16, s32);
extern void sub_0204f99c(s32);
extern void sub_0204f384(s32);
extern void func_arm9_020823D8(void *);
extern u8 g_arm9_021699E8[];

void sub_0207c034__fit(s32 p0, s32 p1, s32);
void func_arm9_02050654(void)
{
    Q02050654 q;
    Cfg02050654 c;
    V02050654 *v;
    O02050654 *o;
    s32 side;
    s32 px, py;
    s32 pd, y1;
    u16 h;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        o->b24 = sub_0204e8d4(0xab, -1, 0xc);
        o->state = o->state + 1;
        break;
    case 1:
        sub_0205093c(&q.a, o->h2e, o->h26);
        y1 = q.b;
        px = q.c;
        pd = q.d;
        c.f0 = 2;
        c.f4 = q.a;
        c.f8 = y1;
        c.fc = o->b24;
        c.f10 = 0;
        c.f14 = 0;
        c.f18 = 0x17;
        c.f1c = 8;
        c.f20 = 0;
        c.f22 = 0;
        c.f24 = 0xffff;
        c.f26 = 0xffff;
        c.f28 = 0xffff;
        c.f2c = 0;
        o->b25 = sub_0204f510(&c);
        q.a = 0;
        q.b = (o->h28 % 10) << 2;
        q.c = 0xd;
        q.d = 4;
        sub_0204ff5c(o->b25, 1, q, 5, 2);
        v = sub_0204fbdc(o->b25);
        if (pd < (s16)(y1 << 3)) {
            side = 0;
            py = (s16)(v->h10 << 3);
            if (px < 0x40) {
                px = (s16)(v->he * 8 + 0x40);
            } else if (px > 0x77) {
                px = (s16)(v->he * 8 + 0x77);
            }
        } else {
            side = 1;
            py = (s16)(v->h10 * 8 + 0x30);
            if (px < 0x40) {
                px = (s16)(v->he * 8 + 0x31);
            } else if (px > 0x77) {
                px = (s16)(v->he * 8 + 0x77);
            }
        }
        h = sub_0207a944(0x15b, px, py, 0xb, 0);
        v->b30 = h;
        sub_0207c034__fit(h & 0xff, side, -1);
        o->w20 = 0x5a;
        o->state = o->state + 1;
        break;
    case 2:
        o->w20 = o->w20 - 1;
        if (o->w20 > 0) return;
        sub_0204f99c(o->b25);
        o->state = 10000;
        break;
    case 10000:
        sub_0204f384(o->b24);
        func_arm9_020823D8(o);
        *(s32 *)(g_arm9_021699E8 + 0x10) = 0;
        break;
    }
}

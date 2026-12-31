#include "types.h"
#include "ov06_v.h"

typedef struct { u16 w0; u8 pad2[2]; u8 b4; } A0229453C;
typedef struct { u8 pad0[2]; s16 h2; u8 pad4[2]; s16 h6; s16 h8; s16 ha; } B0229453C;
typedef struct { u8 pad0[0x94]; B0229453C *f94; } C0229453C;
typedef struct {
    A0229453C *f0; B0229453C *f4; s16 f8; u8 fa; u8 padb; u16 fc; s16 fe; s16 f10; u8 pad12[2]; s32 f14;
    s16 f18; s16 f1a; s16 f1c; u8 f1e; u8 f1f; s32 f20; s16 f24; s16 f26; u8 f28; u8 pad29[3]; s32 f2c;
} S0229453C;
extern void *sub_0228cf50(s32);
extern void sub_0202b6e8(s16 *, void *);
extern s32 sub_02062370(void *);
extern A0229453C *sub_020cebf0(s32);
extern B0229453C *sub_020ceb90(s32);

void func_ov06_0229453C(S0229453C *o, s32 mode, s32 id, s32 h)
{
    s16 r[4];
    C0229453C *c;
    s16 cx;
    s16 cy;
    s16 vx;
    s16 vy;
    sub_0202b6e8(r, sub_0228cf50(h));
    c = (C0229453C *)sub_02062370(sub_0228cf50(h));
    if (r[1] < 0x60) {
        o->fa = 1;
    } else {
        o->fa = 0;
    }
    o->f0 = sub_020cebf0(id);
    o->f4 = sub_020ceb90(id);
    switch (o->f0->b4) {
    case 0:
        cx = r[0] + r[2] / 2;
        cy = r[1] + r[3];
        break;
    case 1:
        cx = r[0] + r[2] / 2;
        cy = r[1] + r[3] / 2;
        break;
    case 2:
        cx = r[0] + r[2] / 2;
        cy = r[1] + r[3] - c->f94->h6;
        break;
    }
    vx = r[0] + r[2] / 2;
    vy = r[1] + r[3] - 0x20;
    switch (mode) {
    case 0:
        o->f8 = 6;
        o->f18 = 1;
        o->f1a = vx;
        o->f1c = vy;
        o->f1e = 0;
        o->f1f = 0;
        o->f20 = o->f4->h2;
        o->f24 = vx;
        o->f26 = vy;
        o->f28 = 0;
        o->f2c = o->f4->ha;
        return;
    case 1:
        o->f8 = 2;
        o->f18 = 2;
        o->f1a = vx;
        o->f1c = vy;
        o->f1e = 0;
        o->f1f = 0;
        return;
    case 2:
        o->f8 = 5;
        o->fc = o->f0->w0;
        o->fe = cx;
        o->f10 = cy;
        o->f14 = -1;
        o->f20 = o->f4->h6;
        o->f24 = vx;
        o->f26 = vy;
        o->f28 = 0;
        o->f2c = o->f4->ha;
        return;
    case 3:
        o->f8 = 7;
        o->f18 = 0;
        o->f1a = vx;
        o->f1c = vy;
        o->f1e = 0;
        o->f1f = 3;
        o->fc = o->f0->w0;
        o->fe = cx;
        o->f10 = cy;
        o->f14 = -1;
        o->f20 = o->f4->h8;
        o->f24 = vx;
        o->f26 = vy;
        o->f28 = 0;
        o->f2c = o->f4->ha;
        return;
    }
}

#include "types.h"
#include "arm9_bb.h"

typedef struct {
    s32 f0;
    s32 f4;
    s16 f8;
    s16 pad_a;
    s32 fc;
    s32 f10;
} Q020E905C;

typedef struct {
    Q020E905C q;
    s32 f14;
    s32 f18;
    s32 f1c;
} P020E905C;

typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[8];
    s32 w1c;
    s32 w20;
    s32 w24;
    u8 b28;
    u8 pad29;
    u16 h2a;
    u16 h2c;
    u8 b2e;
    u8 b2f;
    s32 w30;
    s32 w34;
    s32 w38;
    u8 pad3c[4];
    s32 w40;
    s32 w44;
    s32 w48;
    s8 b4c;
    u8 b4d;
    u8 b4e;
    u8 b4f;
    s32 w50;
    s32 w54;
    s32 w58;
    s32 w5c;
} O020E905C;

typedef struct {
    s32 w0;
    u8 pad4[0x74];
    s32 w78;
    u8 pad7c[0x74];
    s32 wf0;
    u8 padf4[0x74];
    s32 w168;
} R020E905C;

extern char g_arm9_020E99D4[];
extern void sub_020e9804(void);
extern s32 g_arm9_021FA8E4[];
extern O020E905C *sub_02082320(char *, s32);
extern u16 sub_020e8f48(u16);
extern u32 sub_0201926c(u16);
extern void sub_020e946c(O020E905C *, Q020E905C);
extern s32 sub_020824b8(O020E905C *);

void func_arm9_020E905C(s32 a, R020E905C *r, s32 c, P020E905C p)
{
    O020E905C *o;

    o = sub_02082320(g_arm9_020E99D4, 0x110);
    o->w10 = (s32)sub_020e9804;
    o->w38 = 0;
    o->w1c = a;
    o->w20 = (s32)r;
    o->w24 = c;
    o->h2a = p.q.f0;
    o->h2c = p.q.f4;
    o->b28 = p.q.f8;
    o->w34 = p.q.f10;
    if (o->h2c == 0 && (o->h2a & 1) == 0) {
        o->h2a = o->h2a & ~1;
        o->h2c = sub_020e8f48(o->h2a);
    }
    if (o->h2c == 1 && (o->h2a & 2) == 0) {
        o->h2a = o->h2a & ~2;
        o->h2c = sub_020e8f48(o->h2a);
    }
    if (r->w168 == 0) {
        o->h2a = o->h2a & ~0x20;
        if (o->h2c == 5) {
            o->h2c = sub_020e8f48(o->h2a);
        }
    }
    if (r->wf0 == 0) {
        o->h2a = o->h2a & ~0x10;
        if (o->h2c == 4) {
            o->h2c = sub_020e8f48(o->h2a);
        }
    }
    if (r->w78 == 0) {
        o->h2a = o->h2a & ~8;
        if (o->h2c == 3) {
            o->h2c = sub_020e8f48(o->h2a);
        }
    }
    if (r->w0 == 0) {
        o->h2a = o->h2a & ~4;
        if (o->h2c == 2) {
            o->h2c = sub_020e8f48(o->h2a);
        }
    }
    if (o->h2c == 6 && (o->h2a & 0x40) == 0) {
        o->h2a = o->h2a & ~0x40;
        o->h2c = sub_020e8f48(o->h2a);
    }
    if (sub_0201926c(o->h2a) == 0) {
        o->h2a = 1;
        o->h2c = 0;
    }
    if (sub_0201926c(o->h2a) == 1) {
        p.f1c = p.f1c | 4;
    }
    o->b2e = p.f14;
    o->b2f = p.f18;
    o->w30 = p.f1c;
    o->b4c = -1;
    o->b4d = 0xff;
    o->b4e = 0xff;
    o->b4f = 0xff;
    o->w50 = -1;
    o->w54 = 0;
    o->w58 = 0;
    o->w5c = 0;
    o->w40 = 1;
    o->w44 = 0;
    o->w48 = 0;
    sub_020e946c(o, p.q);
    g_arm9_021FA8E4[0] = sub_020824b8(o);
}

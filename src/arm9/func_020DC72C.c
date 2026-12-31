#include "types.h"

typedef void (*Cb020DC72C)(u32, s32, u32);

typedef struct {
    u8 pad0[0x20];
    u32 w20;
    u32 w24;
    u8 *w28;
    Cb020DC72C w2c;
    u8 b30;
} G020DC72C;

typedef struct {
    u8 b0;
    u8 pad1[3];
    s32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
    u32 w14;
    u8 pad18[0x18];
    u8 b30[1];
} A020DC72C;

extern G020DC72C *g_arm9_021FA878;
extern void sub_020075bc(u8 *, void *, s32);

s32 func_arm9_020DC72C(A020DC72C *a)
{
    G020DC72C *g = g_arm9_021FA878;
    s32 ret = 0;
    u32 ok = (g != 0);
    u32 t;
    u8 *buf;
    Cb020DC72C cb;

    if (ok == 0) {
        return 0;
    }
    if (a->w4 == -1) {
        return 0;
    }
    g->b30 = 0;
    t = g->w20;
    if (t == 0 || (buf = g->w28) == 0) {
        return 0;
    }
    if (a->w10 > t) {
        g->b30 = 2;
        return 0;
    }
    if (g->w24 + 1 != a->w14) {
        g->b30 = 3;
        return 0;
    }
    sub_020075bc(a->b30, buf + a->wc, a->w8);
    g->w24 = a->w14;
    if (a->w10 == a->w8 + a->wc) {
        cb = g->w2c;
        if (cb != 0) {
            cb(a->b0, a->w4, a->w10);
        }
        g->w24 = 0;
        ret = 1;
    }
    return ret;
}

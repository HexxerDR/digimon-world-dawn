#include "types.h"
typedef struct {
    void *w0;
    s32 w4;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
} Q02064224;
typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
    u8 pad8[0x1c];
    u32 w24;
    u8 pad28[0xc4];
    s32 wec;
    Q02064224 q;
} O02064224;
extern O02064224 *func_arm9_02062370(s32);
void func_arm9_02064224(s32 x, s32 w, s32 h)
{
    O02064224 *o = func_arm9_02062370(x);
    Q02064224 *q;
    o->w24 = (o->w24 & ~0xf0) | 0x60;
    o->wec = 4;
    q = &o->q;
    q->w0 = o;
    q->w4 = 0;
    q->h8 = o->h2 - (w >> 1);
    q->ha = o->h6 - (h >> 1);
    q->hc = q->h8 + w;
    q->he = q->ha + h;
    q->h10 = 0;
}

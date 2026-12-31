#include "types.h"

typedef struct {
    u8 b0;
    s8 b1;
    s16 h2;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 pad7;
    s32 w8;
    s32 wc;
    s32 w10;
} Blk02072910;

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[6];
    s32 *w8;
    u8 padc[0x1a - 0xc];
    u16 h1a;
    s16 h1c;
    s16 h1e;
    u8 pad20[0x9c - 0x20];
    Blk02072910 a9c;
    u8 pada8[0x140 - 0xb0];
    Blk02072910 a140;
    u8 pad154[0x1e4 - 0x154];
} Obj02072910;

extern Obj02072910 g_arm9_021803F0[];

void func_arm9_02072910(s16 idx, s32 *w)
{
    Obj02072910 *p;
    Blk02072910 *q;
    s32 t0;
    s32 t1;

    p = &g_arm9_021803F0[idx];
    if ((p->b1 & 1) == 0) {
        return;
    }
    p->b1 = p->b1 | 2;
    p->w8 = w;
    p->a9c.b0 = 0;
    p->a9c.b1 = p->h1c;
    p->a9c.h2 = p->h1e + 0x1f;
    p->a9c.b4 = p->h1a;
    p->a9c.b5 = 0;
    p->a9c.b6 = 4;
    t0 = 0;
    if (p->w8 != 0) {
        t0 = p->w8[0xf];
    }
    p->a9c.w8 = t0;
    p->a9c.wc = 0;
    t1 = 0;
    if (p->w8 != 0) {
        t1 = p->w8[0x10];
    }
    p->a9c.w10 = t1;
    q = &p->a140;
    q->b0 = 1;
    q->b1 = p->h1c;
    q->h2 = p->h1e + 0x23;
    q->b4 = p->h1a;
    q->b5 = 0;
    q->b6 = 4;
    t0 = 0;
    if (p->w8 != 0) {
        t0 = ((s16 *)p->w8)[0x22];
    }
    q->w8 = t0;
    q->wc = 0;
    t1 = 0;
    if (p->w8 != 0) {
        t1 = ((s16 *)p->w8)[0x23];
    }
    q->w10 = t1;
}

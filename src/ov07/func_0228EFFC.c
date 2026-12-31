#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x3c];
    s32 w3c;
    s32 w40;
    s16 h44;
    s16 h46;
} Tgt0228EFFC;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 pad7;
    s32 w8;
    s32 wc;
    s32 w10;
} Sub0228EFFC;

typedef struct {
    u8 pad0;
    u8 flags;
    u8 pad2[6];
    Tgt0228EFFC *p8;
    u8 pad_c[0x1a - 0xc];
    u16 h1a;
    u8 pad1c[2];
    s16 h1e;
    s16 h20;
    u8 pad22[0xc8 - 0x22];
    Sub0228EFFC a;
    u8 pad_dc[0x16c - 0xdc];
    Sub0228EFFC b;
} Slot0228EFFC;

typedef struct {
    u8 pad0[0x1c];
    u8 *p1c;
} Root0228EFFC;

typedef struct {
    u8 pad0[4];
    Root0228EFFC *root;
} G0228EFFC;

extern G0228EFFC g_022A4784;

void func_ov07_0228EFFC(s16 idx, Tgt0228EFFC *t)
{
    Slot0228EFFC *s;
    s32 x;
    s32 y;
    s32 w;
    Sub0228EFFC *q;
    s32 z;

    if (g_022A4784.root == 0) {
        return;
    }
    s = (Slot0228EFFC *)(g_022A4784.root->p1c + 0x284 + idx * 0x210);
    if ((s->flags & 1) == 0) {
        return;
    }
    s->flags |= 2;
    s->p8 = t;
    s->a.b0 = 0;
    s->a.b1 = s->h1e;
    s->a.h2 = s->h20 + 0x1b;
    s->a.b4 = s->h1a;
    s->a.b5 = 0;
    s->a.b6 = 4;
    x = 0;
    if (s->p8 != 0) {
        x = s->p8->w3c;
    }
    s->a.w8 = x;
    s->a.wc = 0;
    y = 0;
    if (s->p8 != 0) {
        y = s->p8->w40;
    }
    s->a.w10 = y;
    s->b.b0 = 1;
    q = &s->b;
    q->b1 = s->h1e;
    q->h2 = s->h20 + 0x26;
    q->b4 = s->h1a;
    q->b5 = 0;
    q->b6 = 4;
    z = 0;
    if (s->p8 != 0) {
        z = s->p8->h44;
    }
    q->w8 = z;
    q->wc = 0;
    w = 0;
    if (s->p8 != 0) {
        w = s->p8->h46;
    }
    q->w10 = w;
}

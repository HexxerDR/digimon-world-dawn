#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x3c];
    s32 w3c;
    s32 w40;
    s16 h44;
    s16 h46;
} Tgt0228ECD4;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    Tgt0228ECD4 *w8;
    u16 hc;
    u16 he;
    u16 h10;
    u16 h12;
    s16 h14;
    s16 h16;
    u16 h18;
} Src0228ECD4;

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
} Sub0228ECD4;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    Tgt0228ECD4 *p8;
    s32 wc;
    u16 h10;
    u8 pad12[2];
    s32 w14;
    u16 h18;
    u16 h1a;
    u16 h1c;
    s16 h1e;
    s16 h20;
    u16 h22;
    u16 h24;
    u8 pad26[0xc8 - 0x26];
    Sub0228ECD4 a;
    u8 pad_dc[0x16c - 0xdc];
    Sub0228ECD4 b;
} Slot0228ECD4;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} Pos0228ECD4;

typedef struct {
    u8 pad0[0x1c];
    u8 *p1c;
} Root0228ECD4;

typedef struct {
    u8 pad0[4];
    Root0228ECD4 *root;
} G0228ECD4;

extern G0228ECD4 g_022A4784;

void func_0201A154(void *, s32, s32);
Pos0228ECD4 *sub_0204fbdc(u8);
s32 sub_0207aaa8(u16, s32, s32, u16, u16);
void sub_0207d298(s32, u16);
void sub_0207c250(s32, s32);
s32 sub_02033448(u16, s32, s32, u16, u16);
s32 sub_0207a944(u16, s32, s32, u16, u16);
void sub_0207d260(s32, u16);
void sub_0207c21c(s32, s32);
s32 sub_020333c4(u16, s32, s32, u16, u16);
void sub_02052f98(Sub0228ECD4 *);
void sub_02052ec8(Sub0228ECD4 *);

void func_ov07_0228ECD4(s32 idx, Src0228ECD4 *s)
{
    Slot0228ECD4 *e;
    Pos0228ECD4 *pos;
    Sub0228ECD4 *q;
    s32 x;
    s32 y;
    s32 z;
    s32 w;

    if (g_022A4784.root == 0) {
        return;
    }
    e = (Slot0228ECD4 *)(g_022A4784.root->p1c + 0x284 + idx * 0x210);
    if (e->b1 & 1) {
        return;
    }
    e->b0 = s->b0;
    e->b1 = 3;
    e->h2 = s->h2;
    e->h4 = s->h4;
    e->p8 = s->w8;
    e->h10 = s->hc;
    e->h18 = s->he;
    e->h1a = s->h10;
    e->h1c = s->h12;
    e->h1e = s->h14;
    e->h20 = s->h16;
    e->h22 = s->h18;
    e->h24 = 0x29;
    func_0201A154((u8 *)e + 0x28, 0, 0x28);
    func_0201A154((u8 *)e + 0x50, 0, 0x28);
    func_0201A154((u8 *)e + 0x78, 0, 0x28);
    func_0201A154((u8 *)e + 0xa0, 0, 0x28);
    pos = sub_0204fbdc(e->b0);
    if (e->h22 & 1) {
        e->wc = sub_0207aaa8(0x1ed, (pos->he + e->h2) * 8, (pos->h10 + (e->h4 + 1)) * 8, e->h10, 0);
        sub_0207d298(e->wc, e->h1c);
        sub_0207c250(e->wc, 0x10);
        e->w14 = sub_02033448(0, (pos->he + e->h2) * 8, (pos->h10 + (e->h4 + 6)) * 8, e->h18, 0xffff);
        sub_0207d298(e->w14, e->h1c);
        sub_0207c250(e->w14, 0x10);
    } else {
        e->wc = sub_0207a944(0x1ed, (pos->he + e->h2) * 8, (pos->h10 + (e->h4 + 1)) * 8, e->h10, 0);
        sub_0207d260(e->wc, e->h1c);
        sub_0207c21c(e->wc, 0x10);
        e->w14 = sub_020333c4(0, (pos->he + e->h2) * 8, (pos->h10 + (e->h4 + 6)) * 8, e->h18, 0xffff);
        sub_0207d260(e->w14, e->h1c);
        sub_0207c21c(e->w14, 0x10);
    }
    e->a.b0 = 0;
    e->a.b1 = e->h1e;
    e->a.h2 = e->h20 + 0x1b;
    e->a.b4 = e->h1a;
    e->a.b5 = 0;
    e->a.b6 = 4;
    x = 0;
    if (e->p8 != 0) {
        x = e->p8->w3c;
    }
    e->a.w8 = x;
    e->a.wc = 0;
    y = 0;
    if (e->p8 != 0) {
        y = e->p8->w40;
    }
    e->a.w10 = y;
    if (e->h22 & 1) {
        sub_02052f98(&e->a);
    } else {
        sub_02052ec8(&e->a);
    }
    e->b.b0 = 1;
    q = &e->b;
    q->b1 = e->h1e;
    q->h2 = e->h20 + 0x26;
    q->b4 = e->h1a;
    q->b5 = 0;
    q->b6 = 4;
    z = 0;
    if (e->p8 != 0) {
        z = e->p8->h44;
    }
    q->w8 = z;
    q->wc = 0;
    w = 0;
    if (e->p8 != 0) {
        w = e->p8->h46;
    }
    q->w10 = w;
    if (e->h22 & 1) {
        sub_02052f98(q);
    } else {
        sub_02052ec8(q);
    }
}

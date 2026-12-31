#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    s32 w8;
    u16 hC;
    u16 hE;
    u16 h10;
    u16 h12;
    u16 h14;
    s16 h16;
    s16 h18;
    u16 h1A;
} In3AC78;

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x34];
    s32 w3c;
    s32 w40;
    s16 h44;
    s16 h46;
} P3AC78;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 pad7;
    s32 w8;
    s32 wC;
    s32 w10;
} Sub3AC78;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    P3AC78 *p8;
    s32 wC;
    u16 h10;
    u8 pad12[2];
    s32 w14;
    u16 h18;
    u8 pad1A[2];
    s32 w1C;
    u16 h20;
    u16 h22;
    u16 h24;
    s16 h26;
    s16 h28;
    u16 h2A;
    u16 h2C;
    u8 pad2E[2];
    u8 a30[0x28];
    u8 a58[0x28];
    u8 a80[0x28];
    u8 aA8[0x28];
    Sub3AC78 sD0;
    u8 padE4[0x174 - 0xE4];
    Sub3AC78 s174;
    u8 pad188[0x218 - 0x188];
} Ent3AC78;

extern Ent3AC78 g_0213DC58[];
extern void sub_0201A154(u8 *, s32, s32);
extern s16 *sub_0204fbdc(u8);
extern s32 sub_0207aaa8(s32, s32, s32, u16, u16);
extern void sub_0207d298(s32, u16);
extern void sub_0207c250(s32, s32);
extern s32 sub_02033448(s32, s32, s32, u16, u16);
extern s32 sub_020306ec(s32);
extern s32 sub_0207a944(s32, s32, s32, u16, u16);
extern void sub_0207d260(s32, u16);
extern void sub_0207c21c(s32, s32);
extern s32 sub_020333c4(s32, s32, s32, u16, u16);
extern void sub_02052f98(void *);
extern void sub_02052ec8(void *);

void func_arm9_0203AC78(s32 idx, In3AC78 *in)
{
    Ent3AC78 *o = &g_0213DC58[idx];
    s16 *p;
    Sub3AC78 *q;

    if ((o->b1 & 1) != 0) {
        return;
    }
    o->b0 = in->b0;
    o->b1 = 3;
    o->h2 = in->h2;
    o->h4 = in->h4;
    o->p8 = (P3AC78 *)in->w8;
    o->h10 = in->hC;
    o->h20 = in->h10;
    o->h18 = in->hE;
    o->h22 = in->h12;
    o->h24 = in->h14;
    o->h26 = in->h16;
    o->h28 = in->h18;
    o->h2A = in->h1A;
    o->h2C = 0x29;
    sub_0201A154(o->a30, 0, 0x28);
    sub_0201A154(o->a58, 0, 0x28);
    sub_0201A154(o->a80, 0, 0x28);
    sub_0201A154(o->aA8, 0, 0x28);
    p = sub_0204fbdc(o->b0);
    if ((o->h2A & 1) != 0) {
        o->wC = sub_0207aaa8(0x1ed, (p[7] + (o->h2 + 4)) << 3, (p[8] + (o->h4 - 1)) << 3, o->h10, 0);
        sub_0207d298(o->wC, o->h24);
        sub_0207c250(o->wC, 0x10);
        o->w1C = sub_02033448(0, (p[7] + (o->h2 + 0xd)) << 3, (p[8] + (o->h4 + 2)) << 3, o->h20, 0xffff);
        sub_0207d298(o->w1C, o->h24);
        sub_0207c250(o->w1C, 0x10);
        o->w14 = sub_0207aaa8(sub_020306ec(o->p8->w4), (p[7] + o->h2) << 3, (p[8] + o->h4) << 3, o->h18, 0);
        sub_0207d298(o->w1C, o->h24);
        sub_0207c250(o->w1C, 0x10);
    } else {
        o->wC = sub_0207a944(0x1ed, (p[7] + (o->h2 + 4)) << 3, (p[8] + (o->h4 - 1)) << 3, o->h10, 0);
        sub_0207d260(o->wC, o->h24);
        sub_0207c21c(o->wC, 0x10);
        o->w1C = sub_020333c4(0, (p[7] + (o->h2 + 0xd)) << 3, (p[8] + (o->h4 + 2)) << 3, o->h20, 0xffff);
        sub_0207d260(o->w1C, o->h24);
        sub_0207c21c(o->w1C, 0x10);
        o->w14 = sub_0207aaa8(sub_020306ec(o->p8->w4), (p[7] + o->h2) << 3, (p[8] + o->h4) << 3, o->h18, 0);
        sub_0207d298(o->w1C, o->h24);
        sub_0207c250(o->w1C, 0x10);
    }
    o->sD0.b0 = 0;
    o->sD0.b1 = o->h26;
    o->sD0.h2 = o->h28 + 0x1b;
    o->sD0.b4 = o->h22;
    o->sD0.b5 = 0;
    o->sD0.b6 = 4;
    o->sD0.w8 = (o->p8 != 0) ? o->p8->w3c : 0;
    o->sD0.wC = 0;
    o->sD0.w10 = (o->p8 != 0) ? o->p8->w40 : 0;
    if ((o->h2A & 1) != 0) {
        sub_02052f98(&o->sD0);
    } else {
        sub_02052ec8(&o->sD0);
    }
    o->s174.b0 = 1;
    q = &o->s174;
    q->b1 = o->h26;
    q->h2 = o->h28 + 0x26;
    q->b4 = o->h22;
    q->b5 = 0;
    q->b6 = 4;
    q->w8 = (o->p8 != 0) ? o->p8->h44 : 0;
    q->wC = 0;
    q->w10 = (o->p8 != 0) ? o->p8->h46 : 0;
    if ((o->h2A & 1) != 0) {
        sub_02052f98(q);
    } else {
        sub_02052ec8(q);
    }
}


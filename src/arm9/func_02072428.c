#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} Rec02072428;

typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    s32 w8;
    u16 hc;
    u16 he;
    u16 h10;
    s16 h12;
    s16 h14;
    u16 h16;
} In02072428;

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
} Blk02072428;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    s32 *w8;
    s32 wc;
    u16 h10;
    u8 pad12[2];
    s32 w14;
    u16 h18;
    u16 h1a;
    s16 h1c;
    s16 h1e;
    u16 h20;
    s16 h22;
    u8 b24[0x28];
    u8 b4c[0x28];
    u8 b74[0x28];
    Blk02072428 a9c;
    u8 pada8[0x90];
    Blk02072428 a140;
    u8 pad154[0x90];
} Obj02072428;

extern Obj02072428 g_arm9_021803F0[];
extern void sub_0201A154(void *, s32, s32);
extern Rec02072428 *sub_0204fbdc(u8);
extern u16 sub_0207aaa8(u16, s32, s32, u16, u16);
extern void sub_0207d298(s32, u16);
extern void sub_0207c250(s32, s32);
extern s32 sub_02033448(u16, s32, s32, u16, u16);
extern u16 sub_0207a944(u16, s32, s32, u16, u16);
extern void sub_0207d260(s32, u16);
extern void sub_0207c21c(s32, s32);
extern s32 sub_020333c4(u16, s32, s32, u16, u16);
extern void sub_02052f98(void *);
extern void sub_02052ec8(void *);

void func_arm9_02072428(s16 idx, In02072428 *in)
{
    Obj02072428 *p;
    Rec02072428 *e;
    Blk02072428 *q;
    s32 t0;
    s32 t1;

    p = &g_arm9_021803F0[idx];
    if ((p->b1 & 1) != 0) {
        return;
    }
    p->b0 = in->b0;
    p->b1 = 3;
    p->h2 = in->h2;
    p->h4 = in->h4;
    p->w8 = (s32 *)in->w8;
    p->h10 = in->hc;
    p->h18 = in->he;
    p->h1a = in->h10;
    p->h1c = in->h12;
    p->h1e = in->h14;
    p->h20 = in->h16;
    p->h22 = 0x26;
    sub_0201A154(p->b24, 0, 0x28);
    sub_0201A154(p->b4c, 0, 0x28);
    sub_0201A154(p->b74, 0, 0x28);
    if (p->b0 != 0xff) {
        e = sub_0204fbdc(p->b0);
        if ((p->h20 & 1) != 0) {
            p->wc = sub_0207aaa8(0x1ee, (e->he + p->h2) * 8, (e->h10 + (p->h4 + 1)) * 8, p->h10, 0);
            sub_0207d298(p->wc, 2);
            sub_0207c250(p->wc, 0x10);
            p->w14 = sub_02033448(0, (e->he + p->h2) * 8, (e->h10 + (p->h4 + 6)) * 8, p->h18, 0xffff);
            sub_0207c250(p->w14, 0x10);
        } else {
            p->wc = sub_0207a944(0x1ee, (e->he + p->h2) * 8, (e->h10 + (p->h4 + 1)) * 8, p->h10, 0);
            sub_0207d260(p->wc, 2);
            sub_0207c21c(p->wc, 0x10);
            p->w14 = sub_020333c4(0, (e->he + p->h2) * 8, (e->h10 + (p->h4 + 6)) * 8, p->h18, 0xffff);
            sub_0207c21c(p->w14, 0x10);
        }
    } else {
        if ((p->h20 & 1) != 0) {
            p->wc = sub_0207aaa8(0x1ee, p->h2 << 3, (p->h4 + 1) * 8, p->h10, 0);
            sub_0207d298(p->wc, 2);
            sub_0207c250(p->wc, 0x10);
            p->w14 = sub_02033448(0, p->h2 << 3, (p->h4 + 6) * 8, p->h18, 0xffff);
            sub_0207c250(p->w14, 0x10);
        } else {
            p->wc = sub_0207a944(0x1ee, p->h2 << 3, (p->h4 + 1) * 8, p->h10, 0);
            sub_0207d260(p->wc, 2);
            sub_0207c21c(p->wc, 0x10);
            p->w14 = sub_020333c4(0, p->h2 << 3, (p->h4 + 6) * 8, p->h18, 0xffff);
            sub_0207c21c(p->w14, 0x10);
        }
    }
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
    if ((p->h20 & 1) != 0) {
        sub_02052f98(&p->a9c);
    } else {
        sub_02052ec8(&p->a9c);
    }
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
    if ((p->h20 & 1) != 0) {
        sub_02052f98(q);
    } else {
        sub_02052ec8(q);
    }
}

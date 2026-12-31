#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} Ent0203B7F0;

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
} In0203B7F0;

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    s32 *w8;
    s32 wc;
    u16 h10;
    u16 h12;
    u16 h14;
    s16 h16;
    s16 h18;
    u16 h1a;
    u16 h1c;
    u8 pad1e[2];
    u8 b20[0x28];
    u8 b48[0x28];
    u8 b70;
    s8 b71;
    s16 h72;
    u8 b74;
    u8 b75;
    u8 b76;
    u8 pad77;
    s32 w78;
    s32 w7c;
    s32 w80;
    u8 pad84[0x114 - 0x84];
} S0203B7F0;

extern S0203B7F0 g_arm9_0213D91C[];
extern void sub_0201A154(void *, s32, s32);
extern Ent0203B7F0 *sub_0204fbdc(u8);
extern u16 sub_0207aaa8(u16, s32, s32, u16, u16);
extern void sub_0207c078(s32, s16, s32);
extern void sub_0207d298(s32, u16);
extern void sub_0207c250(s32, s32);
extern u16 sub_0207a944(u16, s32, s32, u16, u16);
extern void sub_0207c034(s32, s16, s32);
extern void sub_0207d260(s32, u16);
extern void sub_0207c21c(s32, s32);
extern void sub_02052f98(void *);
extern void sub_02052ec8(void *);

void func_arm9_0203B7F0(s32 idx, In0203B7F0 *in)
{
    S0203B7F0 *p;
    Ent0203B7F0 *e;
    s32 t0;
    s32 t1;

    p = &g_arm9_0213D91C[idx];
    if ((p->b1 & 1) != 0) {
        return;
    }
    p->b0 = in->b0;
    p->b1 = 3;
    p->h2 = in->h2;
    p->h4 = in->h4;
    p->w8 = (s32 *)in->w8;
    p->h10 = in->hc;
    p->h12 = in->he;
    p->h14 = in->h10;
    p->h16 = in->h12;
    p->h18 = in->h14;
    p->h1a = in->h16;
    p->h1c = 0x29;
    sub_0201A154(p->b20, 0, 0x28);
    sub_0201A154(p->b48, 0, 0x28);
    e = sub_0204fbdc(p->b0);
    if ((p->h1a & 1) != 0) {
        p->wc = sub_0207aaa8(0x1ed, (e->he + p->h2) * 8, (e->h10 + (p->h4 + 1)) * 8, p->h10, 0);
        sub_0207c078(p->wc, 2, -1);
        sub_0207d298(p->wc, p->h14);
        sub_0207c250(p->wc, 0x10);
    } else {
        p->wc = sub_0207a944(0x1ed, (e->he + p->h2) * 8, (e->h10 + (p->h4 + 1)) * 8, p->h10, 0);
        sub_0207c034(p->wc, 2, -1);
        sub_0207d260(p->wc, p->h14);
        sub_0207c21c(p->wc, 0x10);
    }
    p->b70 = 0;
    p->b71 = p->h16;
    p->h72 = p->h18 + 0x14;
    p->b74 = p->h12;
    p->b75 = 0;
    p->b76 = 4;
    t0 = 0;
    if (p->w8 != 0) {
        t0 = p->w8[0xf];
    }
    p->w78 = t0;
    p->w7c = 0;
    t1 = 0;
    if (p->w8 != 0) {
        t1 = p->w8[0x10];
    }
    p->w80 = t1;
    if ((p->h1a & 1) != 0) {
        sub_02052f98(&p->b70);
    } else {
        sub_02052ec8(&p->b70);
    }
}

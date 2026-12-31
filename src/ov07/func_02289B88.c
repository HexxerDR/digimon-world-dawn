#include "types.h"

/* Main state machine (task data from 0x0208245c), states in o->st (0x44). */

typedef struct {
    u8 pad0[0x30];
    u8 a30[0x108 - 0x30];
    s32 w108[5];
    u8 pad11c[4];
    s32 w120;
    u8 pad124[8];
    s32 w12c;
    s32 w130;
    s32 w134;
    s32 w138;
} P1c9B88;

typedef struct {
    u8 pad0[8];
    s16 h8;
} P28_9B88;

typedef struct {
    s32 w0;
    s32 w4;
} P2c9B88;

typedef struct {
    u8 pad0[0x1c];
    P1c9B88 *p1c;
    u8 pad20[8];
    P28_9B88 *p28;
    P2c9B88 *p2c;
    u16 h30;
    u8 pad32[6];
    s32 w38;
    u8 pad3c[8];
    u16 st;
    u8 pad46[0x54 - 0x46];
    u8 b54;
    u8 b55;
    u8 b56;
    u8 b57;
} O9B88;

typedef struct {
    u8 id;
    u8 pad;
    s16 b2;
    s16 b4;
    s16 b6;
} S8_9B88;

typedef struct {
    u8 id;
    u8 v;
} S2_9B88;

typedef struct {
    u8 b0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    s32 w14;
    s16 h18;
    s16 h1a;
} Cfg9B88;

typedef struct {
    u8 pad0[0xe];
    s16 he;
    s16 h10;
} R4fbdc9B88;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
} R7c338_9B88;

extern struct {
    s32 w0;
    s32 w4;
} g_022A4784;

extern const u16 D_022A43E4[];

extern O9B88 *sub_0208245c(void);
extern void sub_020823d8(O9B88 *);
extern void sub_02289a08(O9B88 *);
extern u8 sub_022901ec(s32, s32, s32, s32);
extern s32 sub_0207aaa8(s32, s32, s32, s32, s32);
extern s32 sub_0207a944(u16, s16, s32, u16, u16);
extern void sub_0207c21c(s32, s32);
extern void sub_0207c284(s32, s32);
extern void sub_0207d260(s32, s32);
extern void sub_0207c034(s32, s32, s32);
extern void sub_0228bea8(O9B88 *);
extern void sub_0228bedc(O9B88 *);
extern void sub_0228c0bc(O9B88 *);
extern void sub_0228c124(O9B88 *);
extern void sub_0228c214(O9B88 *);
extern void sub_0228c2dc(O9B88 *);
extern void sub_0228c3c8(O9B88 *, s32);
extern void sub_0228c560(O9B88 *);
extern void sub_0228d514(O9B88 *);
extern void sub_0228df88(O9B88 *);
extern void sub_0228cdf4(O9B88 *);
extern void sub_0204cca4(s32, s32, u16, s16, s16);
extern void sub_0204cd00(s32, s32, u16, s16, s16);
extern void sub_0204cd5c(s32, s32, u16, s16, s16);
extern void sub_0204cdb4(s32, s32, u16, s16, s16);
extern s32 sub_0204cf78(s32);
extern s32 sub_0204cf8c(s32);
extern void sub_0228b208(O9B88 *);
extern void sub_0228ebec(void);
extern void sub_02067588(u16 *, s32, s32, s32, s32);
extern void sub_0228bf30(O9B88 *);
extern void sub_0228b350(O9B88 *);
extern void sub_0204bfa4(s32);
extern void sub_0228b378(O9B88 *);
extern void sub_0228b5a0(O9B88 *);
extern void sub_02067cc0(S8_9B88 *);
extern s32 sub_02067db4(u8);
extern void sub_0228b7b4(O9B88 *);
extern void sub_020677e0(void);
extern void sub_02289130(O9B88 *);
extern void sub_0228b718(O9B88 *);
extern void sub_0228b9cc(O9B88 *);
extern void sub_02067fa8(S2_9B88 *);
extern s32 sub_02068024(u8);
extern void sub_0204f99c(u8);
extern void sub_0228b388(O9B88 *);
extern void sub_0229ae90(s32);
extern u8 sub_0229b0a8(void);
extern void sub_02288e2c(void);
extern void sub_0204a3a4(Cfg9B88 *);
extern R4fbdc9B88 *sub_0204fbdc(u8);
extern R7c338_9B88 *sub_0207c338(s32);
extern void sub_0228bd04(O9B88 *);
extern void sub_0228eaec(O9B88 *);
extern void sub_0228dcac(O9B88 *, s32);
extern void sub_0228bd78(O9B88 *);
extern void sub_022892b0(O9B88 *);
extern void sub_02077b48(s32, s32);
extern void sub_02077b54(s32, s32);
extern s32 sub_02078638(void);
extern void sub_0203109c(P2c9B88 *, s32, u16 *);
extern void sub_0203154c(P2c9B88 *, s32, u16 *);
extern void sub_0205f204(s32, s32);
extern void sub_020330b8(s32);
extern void sub_0228fa64(s16);
extern void sub_0228f900(s16);
extern void sub_0207f84c(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_0228bdc0(O9B88 *);
extern void sub_0228be34(O9B88 *);
extern void sub_0229035c(P2c9B88 *, u16);
extern u8 sub_022905e0(void);
extern void sub_0207fc20(P2c9B88 *);
extern s32 sub_0207fd5c(void);
extern void sub_0228b744(O9B88 *);
extern void sub_0228cfbc(O9B88 *);
extern void sub_0228c934(O9B88 *);
extern void sub_0228f0f4(void);
extern void sub_0228fabc(void);
extern void sub_0228dafc(O9B88 *);

void func_ov07_02289B88(void)
{
    O9B88 *o;
    S8_9B88 s;
    S2_9B88 s2;
    s32 i;
    s32 a;
    s32 b;
    s32 c;
    R4fbdc9B88 *p;
    R7c338_9B88 *q;

    o = sub_0208245c();
    switch (o->st) {
    case 0:
        sub_02289a08(o);
        o->b56 = sub_022901ec(0, 1, 0, 0);
        o->b54 = sub_022901ec(2, 1, 1, 8);
        o->b55 = sub_022901ec(2, 1, 0x10, 8);
        o->p1c->w134 = sub_0207aaa8(0x1e5, 0, 0, 0xf, 0);
        o->p1c->w120 = sub_0207a944(0x22d, 0, 0, 0xd, 0);
        sub_0207c21c(o->p1c->w120, 0x10);
        sub_0207d260(o->p1c->w120, 1);
        o->p1c->w12c = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0);
        sub_0207c034(o->p1c->w12c, 1, -1);
        o->p1c->w130 = sub_0207a944(0x171, 0x14, 0x88, 0xf, 0);
        sub_0207d260(o->p1c->w130, 1);
        o->p1c->w138 = sub_0207a944(0x17e, 0xa4, 0xb0, 0xe, 0);
        for (i = 0; i < 5; i++) {
            o->p1c->w108[i] = sub_0207a944(D_022A43E4[i], 0, 0, 0xc, 0);
            sub_0207c21c(o->p1c->w108[i], 0x10);
            sub_0207d260(o->p1c->w108[i], 3);
        }
        sub_0228bea8(o);
        sub_0228bedc(o);
        sub_0228c0bc(o);
        sub_0228c124(o);
        sub_0228c214(o);
        sub_0228c2dc(o);
        sub_0228c3c8(o, 0);
        sub_0228c560(o);
        sub_0228d514(o);
        sub_0228df88(o);
        sub_0228cdf4(o);
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cd00(0, 0x100, 0, 0, 4);
        sub_0204cd00(0x900, 0x100, 0, 0, 4);
        o->st++;
        break;
    case 1:
        if (sub_0204cf78(-1) == 1) {
            break;
        }
        sub_0228b208(o);
        sub_0228ebec();
        sub_02067588(&o->st, 0x2332, 2, 0, 0);
        o->st = 0xa;
        break;
    case 2:
    case 0xa:
    case 0x64:
        break;
    case 0x3f2:
        sub_0228bf30(o);
        sub_0228b350(o);
        sub_0228c560(o);
        o->st++;
        break;
    case 0x3f3:
        sub_0228b208(o);
        o->st = 0xa;
        break;
    case 0x7da:
        sub_0204bfa4(1);
        sub_0228ebec();
        sub_0228b378(o);
        o->b57 = sub_022901ec(1, 0, -7, 3);
        sub_0228b5a0(o);
        o->st++;
        break;
    case 0x7db:
        s.id = o->b57; s.b2 = 1; s.b4 = 3; s.b6 = 1;
        sub_02067cc0(&s);
        o->st++;
        break;
    case 0x7dc:
        if (sub_02067db4(o->b57) == 0) {
            break;
        }
        o->st++;
        break;
    case 0x7dd:
        sub_0228b7b4(o);
        sub_02067588(&o->st, 0x238c, 2, 0, 0);
        o->st = 0x64;
        break;
    case 0x2332:
        sub_0204bfa4(3);
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->st++;
        break;
    case 0x2333:
        if (sub_0204cf78(-1) == 1) {
            break;
        }
        o->st++;
        break;
    case 0x2334:
        sub_0228b350(o);
        sub_020677e0();
        o->st++;
        break;
    case 0x2335:
        sub_02289130(o);
        sub_020823d8(sub_0208245c());
        g_022A4784.w4 = 0;
        return;
    case 0x44c:
        sub_020677e0();
        sub_0228b718(o);
        sub_0228b9cc(o);
        s2.id = o->b57; s2.v = 2;
        sub_02067fa8(&s2);
        o->st++;
        break;
    case 0x44d:
        if (sub_02068024(o->b57) == 0) {
            break;
        }
        o->st++;
        break;
    case 0x44e:
        if (o->b57 != 0xff) {
            sub_0204f99c(o->b57);
            o->b57 = 0xff;
        }
        o->st++;
        break;
    case 0x44f:
        switch (o->p28->h8) {
        case 0:
            o->st = 0x78;
            break;
        case 1:
            o->st = 0x96;
            break;
        case 2:
            o->st = 0xc8;
            break;
        case 3:
            o->st = 0x238c;
            break;
        }
        break;
    case 0x238c:
        sub_0204bfa4(3);
        sub_020677e0();
        sub_0228b718(o);
        sub_0228b9cc(o);
        s2.id = o->b57; s2.v = 2;
        sub_02067fa8(&s2);
        o->st++;
        break;
    case 0x238d:
        if (sub_02068024(o->b57) == 0) {
            break;
        }
        o->st++;
        break;
    case 0x238e:
        if (o->b57 != 0xff) {
            sub_0204f99c(o->b57);
            o->b57 = 0xff;
        }
        o->st++;
        break;
    case 0x238f:
        sub_0228b388(o);
        sub_02067588(&o->st, 0x2332, 2, 0, 0);
        o->st = 0xa;
        break;
    case 0x78:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->st++;
        break;
    case 0x79:
        if (sub_0204cf78(-1) == 1) {
            break;
        }
        sub_02289130(o);
        o->st++;
        return;
    case 0x7a:
        sub_0229ae90(o->w38);
        o->st++;
        return;
    case 0x7b:
        if (sub_0229b0a8() != 0) {
            o->st++;
        }
        return;
    case 0x7c:
        sub_02288e2c();
        return;
    case 0x96: {
        Cfg9B88 cfg;
        s.id = o->b54; s.b2 = 1; s.b4 = 3; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b55; s.b2 = 0x10; s.b4 = 3; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b56; s.b2 = 0; s.b4 = -8; s.b6 = 1;
        sub_02067cc0(&s);
        sub_0207c21c(o->p1c->w12c, 0x10);
        sub_0207c21c(o->p1c->w130, 0x10);
        sub_0207c21c(o->p1c->w138, 0x10);
        cfg.b0 = 0;
        cfg.h2 = 0;
        cfg.h4 = 5;
        cfg.h6 = 0;
        cfg.h8 = 0x14;
        cfg.ha = 0;
        cfg.hc = 0x14;
        cfg.he = 0x20;
        cfg.h10 = 4;
        cfg.w14 = 0;
        cfg.h18 = 0x20;
        cfg.h1a = 4;
        sub_0204a3a4(&cfg);
        o->st++;
        break;
    }
    case 0x97:
        a = sub_02067db4(o->b54);
        b = sub_02067db4(o->b55);
        c = sub_02067db4(o->b56);
        p = sub_0204fbdc(o->b56);
        q = sub_0207c338(o->p1c->w134);
        q->h2 = p->he << 3;
        q->h6 = p->h10 << 3;
        if (a == 0 || b == 0 || c == 0) {
            break;
        }
        o->st++;
        break;
    case 0x98:
        sub_0228bd04(o);
        sub_0228eaec(o);
        sub_0228dcac(o, 0);
        o->st = 0x9b;
        break;
    case 0x9b:
        sub_0228bd78(o);
        break;
    case 0x47e:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        o->st++;
        break;
    case 0x47f:
        if (sub_0204cf78(-1) == 1) {
            break;
        }
        sub_0228b350(o);
        o->st++;
        break;
    case 0x480:
        sub_022892b0(o);
        o->st++;
        return;
    case 0x481:
        sub_02077b48(o->p2c->w4, o->w38);
        o->st++;
        return;
    case 0x482:
        if (sub_02078638() != 0) {
            o->st = 0x866;
        }
        return;
    case 0x866:
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->st++;
        return;
    case 0x867:
        if (sub_0204cf8c(-1) == 1) {
            break;
        }
        sub_0203109c(o->p2c, o->w38, &o->h30);
        sub_0205f204(o->p2c->w0, 2);
        sub_0205f204(o->p2c->w0, 1);
        sub_0205f204(o->p2c->w0, 0);
        sub_020330b8(o->w38);
        sub_02289130(o);
        o->st = 0x190;
        return;
    case 0x868:
        sub_02288e2c();
        return;
    case 0x23be:
        sub_0228fa64(0);
        sub_0228fa64(1);
        sub_0228f900(0);
        sub_0228f900(1);
        o->st++;
        break;
    case 0x23bf:
        s.id = o->b54; s.b2 = 1; s.b4 = 8; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b55; s.b2 = 0x10; s.b4 = 8; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b56; s.b2 = 0; s.b4 = 0; s.b6 = 1;
        sub_02067cc0(&s);
        sub_0207c284(o->p1c->w12c, 0x10);
        sub_0207c284(o->p1c->w130, 0x10);
        sub_0207c284(o->p1c->w138, 0x10);
        sub_0207f84c(o->p1c->a30, 0, 5, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
        o->st++;
        break;
    case 0x23c0:
        a = sub_02067db4(o->b54);
        b = sub_02067db4(o->b55);
        c = sub_02067db4(o->b56);
        p = sub_0204fbdc(o->b56);
        q = sub_0207c338(o->p1c->w134);
        q->h2 = p->he << 3;
        q->h6 = p->h10 << 3;
        if (a == 0 || b == 0 || c == 0) {
            break;
        }
        o->st++;
        break;
    case 0x23c1:
        sub_0228df88(o);
        o->st = 0x7da;
        break;
    case 0xc8: {
        Cfg9B88 cfg2;
        s.id = o->b54; s.b2 = 1; s.b4 = 3; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b55; s.b2 = 0x10; s.b4 = 3; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b56; s.b2 = 0; s.b4 = -8; s.b6 = 1;
        sub_02067cc0(&s);
        sub_0207c21c(o->p1c->w12c, 0x10);
        sub_0207c21c(o->p1c->w130, 0x10);
        sub_0207c21c(o->p1c->w138, 0x10);
        cfg2.b0 = 0;
        cfg2.h2 = 0;
        cfg2.h4 = 5;
        cfg2.h6 = 0;
        cfg2.h8 = 0x14;
        cfg2.ha = 0;
        cfg2.hc = 0x14;
        cfg2.he = 0x20;
        cfg2.h10 = 4;
        cfg2.w14 = 0;
        cfg2.h18 = 0x20;
        cfg2.h1a = 4;
        sub_0204a3a4(&cfg2);
        o->st++;
        break;
    }
    case 0xc9:
        a = sub_02067db4(o->b54);
        b = sub_02067db4(o->b55);
        c = sub_02067db4(o->b56);
        p = sub_0204fbdc(o->b56);
        q = sub_0207c338(o->p1c->w134);
        q->h2 = p->he << 3;
        q->h6 = p->h10 << 3;
        if (a == 0 || b == 0 || c == 0) {
            break;
        }
        o->st++;
        break;
    case 0xca:
        sub_0228bdc0(o);
        sub_0228eaec(o);
        sub_0228dcac(o, 1);
        o->st = 0xcd;
        break;
    case 0xcd:
        sub_0228be34(o);
        break;
    case 0x4b0:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        o->st++;
        break;
    case 0x4b1:
        if (sub_0204cf78(-1) == 1) {
            break;
        }
        sub_0228b350(o);
        o->st++;
        break;
    case 0x4b2:
        sub_022892b0(o);
        o->st++;
        return;
    case 0x4b3:
        sub_02077b54(o->p2c->w4, o->w38);
        o->st++;
        return;
    case 0x4b4:
        if (sub_02078638() != 0) {
            o->st = 0x898;
        }
        return;
    case 0x898:
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->st++;
        return;
    case 0x899:
        if (sub_0204cf8c(-1) == 1) {
            break;
        }
        sub_0203154c(o->p2c, o->w38, &o->h30);
        sub_0205f204(o->p2c->w0, 2);
        sub_0205f204(o->p2c->w0, 1);
        sub_0205f204(o->p2c->w0, 0);
        sub_020330b8(o->w38);
        sub_02289130(o);
        o->st = 0x190;
        return;
    case 0x89a:
        sub_02288e2c();
        return;
    case 0x23f0:
        sub_0228fa64(0);
        sub_0228fa64(1);
        sub_0228f900(0);
        sub_0228f900(1);
        o->st++;
        break;
    case 0x23f1:
        s.id = o->b54; s.b2 = 1; s.b4 = 8; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b55; s.b2 = 0x10; s.b4 = 8; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b56; s.b2 = 0; s.b4 = 0; s.b6 = 1;
        sub_02067cc0(&s);
        sub_0207c284(o->p1c->w12c, 0x10);
        sub_0207c284(o->p1c->w130, 0x10);
        sub_0207c284(o->p1c->w138, 0x10);
        sub_0207f84c(o->p1c->a30, 0, 5, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
        o->st++;
        break;
    case 0x23f2:
        a = sub_02067db4(o->b54);
        b = sub_02067db4(o->b55);
        c = sub_02067db4(o->b56);
        p = sub_0204fbdc(o->b56);
        q = sub_0207c338(o->p1c->w134);
        q->h2 = p->he << 3;
        q->h6 = p->h10 << 3;
        if (a == 0 || b == 0 || c == 0) {
            break;
        }
        o->st++;
        break;
    case 0x23f3:
        sub_0228df88(o);
        o->st = 0x7da;
        break;
    case 0x12c:
        sub_0229035c(o->p2c, o->h30);
        o->st++;
        return;
    case 0x12d:
        if (sub_022905e0() != 0) {
            o->st++;
        }
        return;
    case 0x12e:
        o->st = 0x190;
        return;
    case 0x190:
        sub_0207fc20(o->p2c);
        o->st++;
        return;
    case 0x191:
        if (sub_0207fd5c() != 0) {
            o->st++;
        }
        return;
    case 0x192:
        sub_02288e2c();
        return;
    }
    sub_0228b744(o);
    sub_0228cfbc(o);
    sub_0228c934(o);
    sub_0228f0f4();
    sub_0228fabc();
    sub_0228dafc(o);
}

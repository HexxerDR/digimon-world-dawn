#include "types.h"

/* Main state machine of the task created by 0x0229035C (callback 0x02290600). */

typedef struct {
    u8 pad0[0x18];
    u8 a18[0x18];
    s32 w30;
    s32 w34;
    s32 w38;
} P1c02290600;

typedef struct {
    u8 pad0[8];
    s16 idx;
} Sel02290600;

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad1[0x22 - 8];
    u16 h22[4];
    u8 pad2[0x2c - 0x2a];
    s32 w2c[4];
} Tab02290600;

typedef struct {
    u8 pad0[0x1c];
    P1c02290600 *p1c;
    Sel02290600 *sel;
    Tab02290600 *tab;
    u16 h28;
    u16 h2a;
    u8 b2c;
    u8 b2d;
    u8 b2e;
    u8 b2f;
    u8 b30;
    u8 b31;
} O02290600;

typedef struct {
    u8 id;
    u8 pad;
    s16 b2;
    s16 b4;
    s16 b6;
} S8_02290600;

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
} Cfg02290600;

typedef struct {
    u8 pad0[2];
    s16 h2;
    s16 h4;
} R0208020C;

extern struct {
    s32 w0;
    s32 w4;
    O02290600 *t;
} g_022A4784;

extern O02290600 *sub_0208245c(void);
extern void sub_0229158c(O02290600 *);
extern u8 sub_020687d0(s32, s32, s32, s32);
extern void sub_022917f0(O02290600 *);
extern s32 sub_0207aaa8(s32, s32, s32, s32, s32);
extern s32 sub_0207a944(s32, s32, s32, s32, s32);
extern void sub_0207c034(s32, s32, s32);
extern s32 sub_020306dc(s32);
extern R0208020C *sub_0208020c(u16);
extern void sub_021fc7d0(u16, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_021fd8f4(s32, s32, s32);
extern void sub_021fec18(s32, s32, s32);
extern s32 sub_0204cca4(s32, s32, u16, s16, s16);
extern s32 sub_0204cd00(s32, s32, u16, s16, s16);
extern s32 sub_0204cf78(s32);
extern void sub_02067cc0(S8_02290600 *);
extern s32 sub_02067db4(u8);
extern void sub_022919fc(O02290600 *);
extern void sub_02291adc(O02290600 *);
extern void sub_0207c21c(s32, s32);
extern void sub_0207c284(s32, s32);
extern void sub_0204a3a4(Cfg02290600 *);
extern void sub_02291e5c(void);
extern void sub_02291e90(O02290600 *);
extern void sub_02291ed8(O02290600 *);
extern void sub_02291f48(O02290600 *);
extern void sub_02291f90(O02290600 *, u16, u16);
extern void sub_02291ba4(O02290600 *);
extern void sub_02067588(u16 *, s32, s32, s32, s32);
extern void sub_0207f84c(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_020677e0(void);
extern void sub_0204cd5c(s32, s32, u16, s16, s16);
extern void sub_0204cdb4(s32, s32, u16, s16, s16);
extern void sub_022904dc(O02290600 *);
extern void sub_020823d8(O02290600 *);

static inline void SetCfg_02290600(Cfg02290600 *pc)
{
    __clear(pc, sizeof(*pc));
    pc->b0 = 2;
    pc->h2 = 0;
    pc->h4 = 0xe;
    pc->h6 = 0;
    pc->h8 = 0x14;
    pc->ha = 0;
    pc->hc = 0x14;
    pc->he = 0x20;
    pc->h10 = 4;
    pc->w14 = 0;
    pc->h18 = 0x20;
    pc->h1a = 4;
    sub_0204a3a4(pc);
}

void func_ov07_02290600(void)
{
    O02290600 *o = sub_0208245c();
    Cfg02290600 cfg;

    switch (o->h2a) {
    case 0: {
        s32 id;
        R0208020C *q;
        sub_0229158c(o);
        o->b2d = sub_020687d0(0, 1, -17, 7);
        o->b2f = sub_020687d0(3, 0, -17, 2);
        o->b30 = sub_020687d0(8, 0, 0x20, 4);
        o->b31 = sub_020687d0(0xe, 0, 0x20, 0xf);
        o->b2c = sub_020687d0(0xa, 1, 0, 0);
        sub_022917f0(o);
        o->p1c->w34 = sub_0207aaa8(0x1e5, 0, 0, 5, 0);
        o->p1c->w30 = sub_0207a944(0x16d, 0x10, 0xa8, 0xe, 0);
        sub_0207c034(o->p1c->w30, 1, -1);
        o->p1c->w38 = sub_0207a944(0x182, 0xa4, 0xb0, 0xf, 0);
        id = sub_020306dc(o->tab->w4);
        q = sub_0208020c(id);
        sub_021fc7d0(id, q->h2 + 0xb8, q->h4 + q->h4 / 2 + 0xa8, 0, 0, 0, 0, 0, 0x40);
        sub_021fd8f4(0, 0x10, 0x40);
        sub_021fec18(0, 3, 0x40);
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cca4(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cd00(0, 0x100, 0, 0, 4);
        sub_0204cd00(0x900, 0x100, 0, 0, 4);
        sub_0204cd00(0xa00, 0x7fd, 0, 0, 4);
        o->h2a++;
        return;
    }
    case 1: {
        S8_02290600 s;
        if (sub_0204cf78(-1) == 1) return;
        s.id = o->b2d; s.b2 = 1; s.b4 = 7; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b2f; s.b2 = 1; s.b4 = 2; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b30; s.b2 = 0x10; s.b4 = 4; s.b6 = 1;
        sub_02067cc0(&s);
        s.id = o->b31; s.b2 = 0x10; s.b4 = 0xf; s.b6 = 1;
        sub_02067cc0(&s);
        o->h2a++;
        return;
    }
    case 2: {
        s32 a = sub_02067db4(o->b2d);
        s32 b = sub_02067db4(o->b2f);
        s32 c = sub_02067db4(o->b30);
        s32 d = sub_02067db4(o->b31);
        if (a == 0 || b == 0 || c == 0 || d == 0) return;
        o->h2a++;
        return;
    }
    case 3:
        sub_022919fc(o);
        sub_02291adc(o);
        o->h2a = 10;
        return;
    case 10: {
        sub_0207c21c(o->p1c->w30, 0x10);
        sub_0207c21c(o->p1c->w38, 0x10);
        SetCfg_02290600(&cfg);
        sub_02291e5c();
        o->h2a++;
        return;
    }
    case 11:
        sub_02291f90(o, 1010, 2010);
        return;
    case 1010:
        sub_02291ba4(o);
        sub_02067588(&o->h2a, 9100, 2, 0, 0);
        o->h2a = 100;
        return;
    case 2010:
        sub_0207c284(o->p1c->w30, 0x10);
        sub_0207c284(o->p1c->w38, 0x10);
        sub_0207f84c(o->p1c->a18, 2, 0xe, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
        o->h2a = 20;
        return;
    case 20: {
        sub_0207c21c(o->p1c->w30, 0x10);
        sub_0207c21c(o->p1c->w38, 0x10);
        SetCfg_02290600(&cfg);
        sub_02291e90(o);
        o->h2a++;
        return;
    }
    case 21:
        sub_02291f90(o, 1020, 2020);
        return;
    case 1020:
        o->h2a = 9010;
        return;
    case 2020:
        sub_0207c284(o->p1c->w30, 0x10);
        sub_0207c284(o->p1c->w38, 0x10);
        sub_0207f84c(o->p1c->a18, 2, 0xe, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
        o->h2a = 10;
        return;
    case 30: {
        sub_0207c21c(o->p1c->w30, 0x10);
        sub_0207c21c(o->p1c->w38, 0x10);
        SetCfg_02290600(&cfg);
        sub_02291ed8(o);
        o->h2a++;
        return;
    }
    case 31:
        sub_02291f90(o, 1030, 2030);
        return;
    case 1030:
        o->h2a = 200;
        sub_02067588(&o->h2a, 9100, 2, 0, 0);
        sub_0207c284(o->p1c->w30, 0x10);
        sub_0207c284(o->p1c->w38, 0x10);
        sub_0207f84c(o->p1c->a18, 2, 0xe, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
        return;
    case 2030:
        sub_02291ba4(o);
        sub_02067588(&o->h2a, 9100, 2, 0, 0);
        sub_0207c284(o->p1c->w30, 0x10);
        sub_0207c284(o->p1c->w38, 0x10);
        sub_0207f84c(o->p1c->a18, 2, 0xe, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
        o->h2a = 100;
        return;
    case 40: {
        sub_0207c21c(o->p1c->w30, 0x10);
        sub_0207c21c(o->p1c->w38, 0x10);
        SetCfg_02290600(&cfg);
        sub_02291f48(o);
        o->h2a++;
        return;
    }
    case 41:
        sub_02291f90(o, 1040, 2040);
        return;
    case 1040:
        o->h2a = 9010;
        return;
    case 2040:
        sub_02291ba4(o);
        sub_02067588(&o->h2a, 9100, 2, 0, 0);
        sub_0207c284(o->p1c->w30, 0x10);
        sub_0207c284(o->p1c->w38, 0x10);
        sub_0207f84c(o->p1c->a18, 2, 0xe, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
        o->h2a = 100;
        return;
    case 100:
        return;
    case 1100:
        sub_020677e0();
        o->h2a = 30;
        return;
    case 9100:
        sub_02291adc(o);
        sub_020677e0();
        o->h2a = 40;
        return;
    case 200:
        o->tab->h22[o->sel->idx] = o->h28;
        o->tab->w2c[o->sel->idx] = o->tab->w4;
        sub_020677e0();
        o->h2a = 900;
        return;
    case 9010:
        sub_020677e0();
        o->h2a = 900;
        return;
    case 900:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->h2a++;
        return;
    case 901:
        if (sub_0204cf78(-1) == 1) return;
        sub_022904dc(o);
        o->h2a++;
        return;
    case 902:
        sub_020823d8(sub_0208245c());
        g_022A4784.t = 0;
        return;
    }
}

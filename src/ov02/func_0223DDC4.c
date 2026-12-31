#include "types.h"

/* Battle action script interpreter: runs the s16 command list built by 0x0223B980 (task->pc). */

typedef struct Task0223DDC4 {
    u8 unk0[0x1C];
    u8 unk1C;       /* 0x1C */
    u8 unk1D[7];
    s16 *pc;        /* 0x24 */
    s16 wait;       /* 0x28 */
} Task0223DDC4;

typedef struct Fighter0223DDC4 {
    s8 slot;        /* 0x00 */
    u8 posMask;     /* 0x01 */
    u8 unk2[2];
    s32 uid;        /* 0x04 */
    s32 species;    /* 0x08 */
    u8 unkC[8];
    s32 hp;         /* 0x14 */
    u8 unk18[0xC0];
} Fighter0223DDC4;  /* size 0xD8 */


typedef union Fx0223DDC4 {
    s32 v;
    struct {
        u16 lo;
        s16 hi;
    } h;
} Fx0223DDC4;

typedef struct E10 {
    s8 slot;        /* 0x00 */
    u8 b1;          /* 0x01 */
    u8 b2;          /* 0x02 */
    u8 b3;
    s16 h4;         /* 0x04 */
    u16 h6;
    Fx0223DDC4 x;   /* 0x08 */
    Fx0223DDC4 y;   /* 0x0C */
} E10;              /* 12 at battle+0x6CA8 */

typedef struct E24 {
    s8 slot;        /* 0x00: bit7 = hidden */
    u8 b1;          /* 0x01 */
    u8 b2[2];
    s32 w4;         /* 0x04 */
    s32 w8;         /* 0x08 */
    s32 wC;
    s32 w10;        /* 0x10 */
    s32 w14;        /* 0x14 */
    s32 w18;
    s32 w1C;        /* 0x1C */
    s32 w20;        /* 0x20 */
} E24;              /* 12 at battle+0x6D68 */

typedef struct Spr0223DDC4 {
    u8 unk0[0x14];
    Fx0223DDC4 a14; /* 0x14 */
    Fx0223DDC4 a18; /* 0x18 */
} Spr0223DDC4;
typedef struct E4 {
    s8 slot;
    u8 b1;
    s16 h2;
} E4;              /* 12 at battle+0x6F18 */

typedef struct E4b {
    s8 slot;
    u8 b1;
    u8 b2;
    u8 b3;
} E4b;              /* 6 at battle+0x6F4E and 6 at battle+0x6F66 */

typedef struct Gfx0223DDC4 {
    u8 unk0[0x38];
    u16 h38;        /* 0x38 */
} Gfx0223DDC4;

typedef struct Hp0223DDC4 {
    s32 w0;         /* 0x00 */
    s32 w4;         /* 0x04 */
    u8 b8;          /* 0x08 */
    u8 unk9[3];
} Hp0223DDC4;       /* 12 per slot at 0x02256AD8 */

typedef struct Ov02S0223DDC4 {
    u8 unk0;
    u8 unk1;
} Ov02S0223DDC4;

typedef struct Info0223DDC4 {
    s16 unk0;
    s16 unk2;       /* 0x02 */
    u8 unk4[0xC];
    u8 unk10;       /* 0x10 */
} Info0223DDC4;

typedef struct ResHdr0223DDC4 {
    u16 w;
    u16 h;
    u8 unk4[8];
    void *unkC;
} ResHdr0223DDC4;

typedef struct BgRes0223DDC4 {
    s32 res[3];
    ResHdr0223DDC4 *out[3];
    u16 colors[0x100];
    u16 unk218;
    u16 unk21A;
} BgRes0223DDC4;    /* size 0x21C, array at battle+0x1B8C */

typedef struct BgLayer0223DDC4 {
    u8 layer;
    u8 unk1;
    u16 pal;
    u16 unk4;
    s16 x0;
    s16 y0;
    s16 unkA;
    s16 unkC;
    s16 x1;
    s16 y1;
    u8 unk12[2];
    void *data;
    u16 w;
    u16 h;
} BgLayer0223DDC4;

typedef struct E12 {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
} E12;

typedef union P4 {
    s32 v;
    struct {
        s16 a;
        s16 b;
    } h;
} P4;

extern Hp0223DDC4 data_02256AD8[];
#define g_Ov02State0223DDC4 g_Ov02State
extern Ov02S0223DDC4 g_Ov02State;
typedef struct FxP0223DDC4 {
    Fx0223DDC4 a;
    Fx0223DDC4 b;
} FxP0223DDC4;

typedef struct BV0223DDC4 {
    u8 unk0[0x18];
    BgRes0223DDC4 bgMain[4];        /* 0x0018 */
    u8 unk888[0x1B88 - 0x888];
    u8 u1B88[4];                    /* 0x1B88 */
    BgRes0223DDC4 bgA[4];           /* 0x1B8C */
    u8 u23FC[4];                    /* 0x23FC */
    BgRes0223DDC4 bgB[4];           /* 0x2400 */
    Fighter0223DDC4 fighters[12];   /* 0x2C70 */
    u8 unk3690[0x386C - 0x3690];
    s8 formation[3];                /* 0x386C */
    u8 unk386F[0x48A1 - 0x386F];
    u8 u48A1;                       /* 0x48A1 */
    u8 u48A2;
    u8 u48A3;
    u8 unk48A4[0x4E8D - 0x48A4];
    u8 u4E8D;                       /* 0x4E8D */
    u8 unk4E8E[0x5755 - 0x4E8E];
    u8 u5755;                       /* 0x5755 */
    u8 unk5756[4];
    u8 u575A;                       /* 0x575A */
    u8 unk575B[0x6C94 - 0x575B];
    s8 actor;                       /* 0x6C94 */
    u8 unk6C95;
    u8 u6C96;                       /* 0x6C96 */
    u8 unk6C97[0x6CA8 - 0x6C97];
    E10 e10[12];                    /* 0x6CA8 */
    E24 e24[12];                    /* 0x6D68 */
    E4 e4[12];                      /* 0x6F18 */
    s8 s6F48[6];                    /* 0x6F48 */
    E4b eA[6];                      /* 0x6F4E */
    E4b eB[6];                      /* 0x6F66 */
    u8 unk6F7E[2];
    E12 c1[4];                      /* 0x6F80 */
    E12 c2[4];                      /* 0x6FB0 */
    u8 pal0[4];                     /* 0x6FE0 */
    u8 pal1[4];                     /* 0x6FE4 */
    u8 fd0[4];                      /* 0x6FE8 */
    u8 fd1[4];                      /* 0x6FEC */
    s32 w6FF0;                      /* 0x6FF0 */
    s32 w6FF4;                      /* 0x6FF4 */
    u8 u6FF8;                       /* 0x6FF8 */
    u8 unk6FF9[3];
    FxP0223DDC4 pa[4];              /* 0x6FFC */
    FxP0223DDC4 pb[4];              /* 0x701C */
    u8 unk703C[0x7110 - 0x703C];
    u8 u7110;                       /* 0x7110 */
    u8 u7111;
} BV0223DDC4;

typedef struct Pos0218A870 {
    Fx0223DDC4 x;   /* 0x00 */
    Fx0223DDC4 unk4;
    Fx0223DDC4 y;   /* 0x08 */
} Pos0218A870;

extern BV0223DDC4 *g_Battle;
#define BV g_Battle
extern Pos0218A870 data_ov02_0218A870;

#define GB(off) (g_Battle[off])
#define GBS8(off) (*(s8 *)(g_Battle + (off)))
#define GBH(off) (*(s16 *)(g_Battle + (off)))
#define GBW(off) (*(s32 *)(g_Battle + (off)))
#define FIGHTERS ((Fighter0223DDC4 *)((u8 *)g_Battle + 0x2C70))

s32 func_02055D18(s32 species);
s32 func_02028D40(s32 a, s32 b);
void func_02251444(void);
void func_02251458(void);
void func_021FABA0(void);
void func_021FABDC(void);
void func_021FAC14(void);
void func_021FAC30(void);
void func_021FC26C(s16 x, s16 y);
void func_0204B62C(s32 a, s16 b, s16 c);
void func_02049D94(s32 a, s32 b, s32 c, s32 d);
void func_0207D2D0(s32 a);
void func_021FECB8(s32 a, s32 b);
void func_0222CBD0(u8 a, u16 b);
void func_0222CDF8(s32 a, s32 b);
s32 func_021FEAD8(u16 pos, s16 *x, s16 *y);
s32 func_0205A34C(s8 slot);
Spr0223DDC4 *func_02058E64(s32 id);
s32 *func_021FD930(s32 id, s32 b);
s16 func_0222C934(s32 a, s16 x, s16 y, s32 d);
void func_021FD994(s32 a, u16 b, s16 c, s32 d);
u8 func_0204CD5C(s32 a, s32 b, u16 c, s32 d, s16 e);
u8 func_0204CCA4(s32 a, s32 b, u16 c, s32 d, s16 e);
u32 func_0205487C(void);
void func_02033A94(s32 a, s32 b);
s32 func_020306DC(s32 species);
void func_021FC7D0(u16 id, s16 x, s16 y, u16 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_021FD8F4(s32 id, s32 b, s32 c);
void func_02059024(s32 id, u8 b);
void func_0222EE58(void);
void func_0222E28C(s8 idx, u8 mode);
void func_0222E4C0(s8 idx, u8 keep, s16 c);
void func_0222E6D0(s8 idx, u8 keep, s16 c);
Info0223DDC4 *func_02059750(s8 slot);
void func_0205A650(s8 slot);
void func_0224B470(BV0223DDC4 *b, s8 idx, s16 delta);
void func_0224B520(BV0223DDC4 *b, s8 idx, s16 delta);
void func_02228CD0(s32 id, BgRes0223DDC4 *bg);
u16 func_0204A32C(s32 a, s32 b, ResHdr0223DDC4 *res);
u32 func_0207E2E4(s32 res, ResHdr0223DDC4 *hdr);
void func_0204CBA0(s32 a, u32 b, void *pal);
void func_0204A3A4(BgLayer0223DDC4 *p);

u16 func_0204A368(s32 a, s32 b, ResHdr0223DDC4 *res);
void func_0204CBB4(s32 a, u32 b, void *pal);
void func_0204A3D0(BgLayer0223DDC4 *p);
void func_0204A8E0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_0204A984(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_0204B934(u8 a, u16 b);
void func_0204B99C(u8 a, u16 b);
void func_02228D14(BgRes0223DDC4 *bg);
void func_02058B9C(u16 a, s16 b, s16 c, u16 d, s32 e, s32 f);
void func_02058EB8(s32 a);
void func_02058DCC(s32 a);
void func_020590CC(s32 id, u16 b);
void func_021FD258(s32 a, s32 b);
u8 func_0204CD00(s32 a, s32 b, u16 c, s32 d, s16 e);
u8 func_0204CDB4(s32 a, s32 b, u16 c, s32 d, s16 e);
void func_021FD070(s32 a);
void func_0204B64C(s32 a, s16 b, s16 c);
void func_02058F3C(s32 id, s16 x, s16 y);
void func_02058F78(s32 a, s32 b, P4 p, P4 q, u16 c, u16 d);void func_02049E24(s32 a, s32 b, s32 c, s32 d);
void func_0222B0F0(void);
void func_0222AD50(s32 a, s32 b);
void func_0222B234(void);
void func_0222B454(void);
void func_0204C1B4(void);
void func_0204C1E4(void);
void func_02049D40(u8 a);
void func_02049CA0(u8 a);
void func_0222AD28(s32 a);
s32 func_021FFA6C(void);
s32 func_02250634(void);
void func_022410B4(void);
void func_022410F8(void);
void func_022411F4(void);
void func_022414A0(void);
void func_02241604(void);
void func_02241674(void);
void func_02241738(void);
void func_022417B8(void);
void func_02241828(void);
s32 func_0204CF8C(void);
s32 func_0204CF78(void);
void func_0204D044(u8 a);
void func_0204D030(u8 a);
static inline BOOL NotLink0223DDC4(void) {
    return (func_0205487C() & 0x40) == 0;
}
void func_021FF07C(u16 fl);

BOOL func_ov02_0223DDC4(Task0223DDC4 *o) {
    u8 ret;
    s16 x4c;
    s16 x48;
    s16 a2;
    s16 a3;
    u16 fl;
    u16 u;
    u16 pos;
    s16 s;
    s16 a1;
    s32 i;
    s32 j;
    s32 k;
    s16 mask;
    u8 cnt;
    s32 n;
    u8 m;
    s16 sx;
    s16 sy;
    s16 x70;
    s16 x6e;
    s16 y6c;
    s16 v;
    Fighter0223DDC4 *f;
    s16 w;
    E10 *e10;
    E24 *e24;
    Spr0223DDC4 *spr;
    s32 *pt;
    s32 all;
    E4 *e4;
    s8 *s8p;
    s32 fx;
    s32 fy;
    E4b *e4b;
    s32 id;
    s32 hid;
    Hp0223DDC4 *hp;
    BgRes0223DDC4 *bgs;
    BgRes0223DDC4 *bg;
    BgLayer0223DDC4 prm;
    E12 *e12;
    u16 u2;
    P4 p78;
    P4 p74;
    u8 u8v;
    s32 t;
    u32 idx;
    u32 sz;
    u8 single;

    ret = 0;
    if (o->wait > 0) {
        o->wait--;
    } else {
    do {
    switch (*o->pc++) {
    case 0:
        o->pc++;
        BV->u6C96 = 0;
        for (i = 0; i < 12; i++) {
            BV->e10[i].slot = -1;
            BV->e24[i].slot = -1;
            BV->e4[i].slot = -1;
        }
        for (i = 0; i < 6; i++) {
            BV->s6F48[i] = -1;
            BV->eA[i].slot = -1;
        }
        for (i = 0; i < 4; i++) {
            BV->u1B88[i] = BV->u23FC[i] = BV->pal0[i] = BV->fd0[i] = BV->pal1[i] = BV->fd1[i] = 0xFF;
            BV->pa[i].a.v = BV->pa[i].b.v = BV->pb[i].a.v = BV->pb[i].b.v =
                BV->c1[i].h0 = BV->c2[i].h0 = 0;
        }
        BV->u575A = 0xFF;
        BV->u6FF8 = 0;
        func_02251444();
        func_021FABA0();
        func_021FABDC();
        func_021FC26C(0, 0);
        func_0204B62C(0, 0, 0);
        func_02049D94(0, 1, 2, 3);
        func_0207D2D0(1);
        func_021FECB8(3, 0);
        break;
    case 1:
        v = *o->pc++;
        func_021FAC14();
        func_021FAC30();
        if (v == 1) {
            BV->u48A1 = 2;
            BV->u48A2 = 5;
            func_02049D94(1, 2, 0, 3);
            func_0207D2D0(0);
        }
        func_02049D94(1, 2, 0, 3);
        func_021FECB8(2, 0);
        func_02251458();
        ret = 2;
        o->unk1C++;
        break;
    case 2:
        v = *o->pc++;
        func_0222CBD0(v, *o->pc++);
        BV->u6C96 = 0x4B;
        break;
    case 3:
        o->pc++;
        mask = *o->pc++;
        o->pc++;
        fl = *o->pc++;
        cnt = 0;
        for (k = 0; k < 5; k++) {
            if (mask & (0x10 >> k)) {
                cnt++;
            }
        }
        if (cnt == 2) {
            if ((mask & 8) && (mask & 2)) {
                mask |= 4;
                cnt = 3;
            } else if ((mask & 0x10) && (mask & 4)) {
                mask |= 8;
                cnt = 3;
            } else if ((mask & 4) && (mask & 1)) {
                mask |= 2;
                cnt = 3;
            }
        } else if (cnt == 4) {
            if (!(mask & 4)) {
                mask |= 4;
                cnt = 5;
            }
        }
        if (fl & 1) {
            if (cnt == 2) {
                for (k = 0; k < 5; k++) {
                    if (mask & (0x10 >> k)) {
                        x4c = k * 0x30 - 0x60;
                        x48 = 0x28;
                        break;
                    }
                }
            } else if (cnt == 4) {
                m = 0;
                for (k = 0; k < 5; k++) {
                    if (mask & (0x10 >> k)) {
                        m++;
                        if (m == 2) {
                            x4c = k * 0x30 - 0x60;
                            x48 = 0x28;
                            break;
                        }
                    }
                }
            } else {
                sy = 0;
                sx = 0;
                for (k = 0; k < 5; k++) {
                    if (mask & (0x10 >> k)) {
                        sx += k * 0x30 + 0x20;
                        sy += 0x98;
                    }
                }
                x4c = func_02028D40(sx, cnt) - 0x80;
                x48 = func_02028D40(sy, cnt) - 0x70;
            }
            x4c = x4c / 8;
            x48 = x48 / 8;
            func_021FC26C(x4c, -1);
        } else {
            if (BV->u5755 == 1) {
                for (k = 6, f = &BV->fighters[6]; k <= 11; f++, k++) {
                    if (f->slot != -1 && func_02055D18(f->uid) == f->uid) {
                        for (j = 0; j < 5; j++) {
                            if (f->posMask & (0x10 >> j)) {
                                pos = (u8)j;
                                break;
                            }
                        }
                    }
                }
            }
            if (cnt == 2) {
                m = 0;
                n = 0;
                sy = 0;
                for (k = 0; k < 5; k++) {
                    if (mask & (0x10 >> k)) {
                        m++;
                        if (func_021FEAD8(k, &x6e, &y6c) == 1) {
                            if (BV->u5755 == 1) {
                                func_021FEAD8(pos, &x70, &y6c);
                            }
                            sy += y6c;
                            n = (u8)(n + 1);
                        }
                        if (m == 1) {
                            x4c = x6e;
                        }
                    }
                }
                x48 = func_02028D40(sy, n);
            } else if (cnt == 4) {
                m = 0;
                n = 0;
                sy = 0;
                for (k = 0; k < 5; k++) {
                    if (mask & (0x10 >> k)) {
                        m++;
                        if (func_021FEAD8(k, &x6e, &y6c) == 1) {
                            if (BV->u5755 == 1) {
                                func_021FEAD8(pos, &x70, &y6c);
                            }
                            sy += y6c;
                            n = (u8)(n + 1);
                        }
                        if (m == 2) {
                            x4c = x6e;
                        }
                    }
                }
                x48 = func_02028D40(sy, n);
            } else {
                sy = 0;
                sx = 0;
                for (k = 0; k < 5; k++) {
                    if (mask & (0x10 >> k)) {
                        func_021FEAD8(k, &x6e, &y6c);
                        if (BV->u5755 == 1) {
                            func_021FEAD8(pos, &x70, &y6c);
                        }
                        sx += x6e;
                        sy += y6c;
                    }
                }
                x4c = func_02028D40(sx, cnt);
                x48 = func_02028D40(sy, cnt);
            }
            x4c = (s16)(x4c - data_ov02_0218A870.x.h.hi) / 8;
            x48 = (s16)(x48 - data_ov02_0218A870.y.h.hi) / 8;
            func_021FC26C(x4c - 0x10, x48 - 0xC);
        }
        func_021FF07C(fl);
        break;
    case 4:
        func_0222CDF8(*o->pc++, 0);
        break;
    case 5:
        v = *o->pc++;
        w = *o->pc++;
        for (i = 0, e10 = BV->e10; i < 12; e10++, i++) {
            if (e10->slot == -1) {
                e10->slot = v;
                if (w < 0x2712) {
                    e10->b1 = 0;
                    e10->b2 = 0x1E;
                } else {
                    e10->b1 = 1;
                    e10->b2 = 0x3C;
                }
                e10->y.v = 0;
                e10->x.v = 0;
                if (v <= 5) {
                    for (j = 0; j < 3; j++) {
                        if (v == BV->formation[j]) {
                            break;
                        }
                    }
                    spr = func_02058E64(func_0205A34C((s8)v));
                    e10->x.h.hi = spr->a14.h.hi + 0x19;
                    e10->y.h.hi = spr->a18.h.hi - 0x1C;
                } else if (v >= 6 && v <= 11) {
                    for (j = 6, f = &BV->fighters[6]; j <= 11; f++, j++) {
                        if (f->slot != -1) {
                            if (f->slot == v) {
                                s32 k5;
                                for (k5 = 0; k5 < 5; k5++) {
                                    if (f->posMask == (0x10 >> k5)) {
                                        cnt = k5;
                                        break;
                                    }
                                }
                                break;
                            }
                            n = (u8)(n + 1);
                        }
                    }
                    e10->x.h.hi = cnt * 0x30 + 0x21;
                    e10->y.h.hi = 0x30;
                }
                e10->h4 = func_0222C934(w, e10->x.h.hi, e10->y.h.hi, 1);
                break;
            }
        }
        break;
    case 6:
        v = *o->pc++;
        all = 0;
        if (v >= 6 && v <= 11 && BV->u5755 == 1) {
            for (i = 0, e24 = BV->e24; i < 12; e24++, i++) {
                if ((s8)(e24->slot & ~0x80) == (s8)v) {
                    break;
                }
            }
            if (i < 12) {
                break;
            }
            all = 1;
        }
        e24 = BV->e24;
        if (all == 0) {
            for (k = 0; k < 12; e24++, k++) {
                if (e24->slot == -1) {
                    e24->slot = v;
                    e24->b1 = 0x1E;
                    if (v <= 5) {
                        spr = func_02058E64(func_0205A34C((s8)v));
                        if (spr != NULL) {
                            e24->w4 = spr->a14.v;
                            e24->w8 = spr->a18.v;
                        } else {
                            e24->w4 = 0;
                            e24->w8 = 0;
                        }
                    } else if (v >= 6 && v <= 11) {
                        spr = func_02058E64(func_0205A34C((s8)v));
                        if (spr != NULL) {
                            e24->w4 = spr->a14.v;
                            e24->w8 = spr->a18.v;
                        } else {
                            e24->w4 = 0;
                            e24->w8 = 0;
                        }
                        spr = func_02058E64(v + 0x8A);
                        e24->w10 = spr->a14.v;
                        e24->w14 = spr->a18.v;
                        pt = func_021FD930(v - 6, 0);
                        if (pt != NULL) {
                            e24->w1C = pt[0];
                            e24->w20 = pt[1];
                        } else {
                            e24->w1C = 0x100;
                            e24->w20 = 0xC0;
                        }
                    }
                    break;
                }
            }
        } else {
            for (n = 0, k = 6, f = &BV->fighters[6]; k < 12; f++, k++) {
                if (f->slot != -1) {
                    for (j = 0, e24 = BV->e24; j < 12; e24++, j++) {
                        if (e24->slot == -1) {
                            e24->slot = k;
                            e24->b1 = 0x1E;
                            if (func_02055D18(f->uid) == f->uid) {
                                spr = func_02058E64(func_0205A34C((s8)k));
                                e24->w4 = spr->a14.v;
                                e24->w8 = spr->a18.v;
                                spr = func_02058E64(k + 0x8A);
                                e24->w10 = spr->a14.v;
                                e24->w14 = spr->a18.v;
                            } else {
                                e24->slot |= 0x80;
                            }
                            pt = func_021FD930(n, 0);
                            if (pt != NULL) {
                                e24->w1C = pt[0];
                                e24->w20 = pt[1];
                            }
                            n = (u8)(n + 1);
                            break;
                        }
                    }
                }
            }
        }
        break;
    case 7:
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        all = 0;
        if (v >= 6 && v <= 11 && BV->u5755 == 1) {
            for (k = 6, f = &BV->fighters[6]; k <= 11; f++, k++) {
                if (f->slot != -1 && func_02055D18(f->uid) == f->uid) {
                    for (j = 0, e4 = BV->e4; j < 12; e4++, j++) {
                        if (e4->slot == j) {
                            break;
                        }
                    }
                    break;
                }
            }
            if (j < 12) {
                break;
            }
            all = 1;
        }
        if (all == 0) {
            for (k = 0, e4 = BV->e4; k < 12; e4++, k++) {
                if (e4->slot == -1) {
                    e4->slot = v;
                    e4->b1 = 0x1E;
                    e4->h2 = a3 + ((a1 << 10) + (a2 << 5));
                    break;
                }
            }
        } else {
            for (k = 6, f = &BV->fighters[6]; k < 12; f++, k++) {
                if (f->slot != -1 && func_02055D18(f->species) == f->species) {
                    for (j = 0, e4 = BV->e4; j < 12; e4++, j++) {
                        if (e4->slot == -1) {
                            e4->slot = k;
                            e4->b1 = 0x1E;
                            e4->h2 = a3 + ((a1 << 10) + (a2 << 5));
                            break;
                        }
                    }
                    break;
                }
            }
        }
        break;
    case 8:
    {
        BV0223DDC4 *gb8;
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        all = 0;
        if (v >= 6 && v <= 11 && (gb8 = g_Battle)->u5755 == 1) {
            for (k = 6, s8p = &gb8->fighters[6].slot, n = 0; k <= 11; s8p += sizeof(Fighter0223DDC4), k++) {
                if (*s8p != -1) {
                    if (*s8p == v) {
                        for (j = 0, s8p = gb8->s6F48; j < 6; s8p++, j++) {
                            if (*s8p == n) {
                                break;
                            }
                        }
                        break;
                    }
                    n = (u8)(n + 1);
                }
            }
            if (j < 6) {
                break;
            }
            all = 1;
        }
        if (all == 0) {
            for (k = 0, s8p = BV->s6F48; k < 6; s8p++, k++) {
                if (*s8p == -1) {
                    for (j = 6, f = &BV->fighters[6], n = 0; j <= 11; f++, j++) {
                        if (f->slot != -1) {
                            if (f->slot == v) {
                                break;
                            }
                            n = (u8)(n + 1);
                        }
                    }
                    *s8p = n;
                    func_021FD994(*s8p, a1, a2, 0);
                    break;
                }
            }
        } else {
            u = a1;
            for (k = 6, f = &BV->fighters[6], n = 0; k < 12; f++, k++) {
                if (f->slot != -1) {
                    for (j = 0, s8p = BV->s6F48; j < 6; s8p++, j++) {
                        if (*s8p == -1) {
                            *s8p = n;
                            func_021FD994(*s8p, u, a2, 0);
                            break;
                        }
                    }
                    n = (u8)(n + 1);
                }
            }
        }
        break;
    }
    case 9:
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        fy = 0;
        ((Fx0223DDC4 *)&fy)->h.hi = a1 - 0x60;
        fx = 0;
        ((Fx0223DDC4 *)&fx)->h.hi = v - 0x80;
        fx -= data_ov02_0218A870.x.v;
        fy -= data_ov02_0218A870.y.v;
        fx = func_02028D40(fx, a2);
        fy = func_02028D40(fy, a2);
        BV->w6FF0 = fx;
        BV->w6FF4 = fy;
        BV->u6FF8 = a2;
        break;
    case 10:
    {
        E4b *be4b; Fighter0223DDC4 *bf;
        v = *o->pc++;
        for (i = 0, be4b = BV->eA; i < 6; be4b++, i++) {
            if (be4b->slot == -1) {
                j = 6;
                n = 0;
                bf = &BV->fighters[6];
                if (BV->u5755 == 1) {
                    for (; j <= 11; bf++, j++) {
                        if (bf->slot != -1) {
                            if (func_02055D18(bf->species) == bf->species) {
                                break;
                            }
                            n = (u8)(n + 1);
                        }
                    }
                    for (j = 0; j < 6; j++) {
                        if (be4b->slot == n) {
                            break;
                        }
                    }
                    if (j >= 6) {
                    } else {
                        goto brk;
                    }
                } else {
                    for (; j <= 11; bf++, j++) {
                        if (bf->slot != -1) {
                            if (bf->slot == v) {
                                break;
                            }
                            n = (u8)(n + 1);
                        }
                    }
                }
                be4b->slot = n;
                be4b->b3 = 0x28;
                pt = func_021FD930(n, 0);
                if (pt != NULL) {
                    be4b->b1 = func_0204CD5C((((Gfx0223DDC4 *)pt)->h38 << 8) + 0xA00, 0x100, 0x7FFF, 1, 1);
                }
                if (NotLink0223DDC4()) {
                    func_02033A94(bf->species, 1);
                }
                break;
            }
        }
        func_0222CDF8(0x26, 0);
        break;
    }
    case 11:
    {
        E4b *be4b; Fighter0223DDC4 *bf;
        v = *o->pc++;
        for (i = 0, be4b = BV->eB; i < 6; be4b++, i++) {
            if (be4b->slot == -1) {
                j = 6;
                n = 0;
                bf = &BV->fighters[6];
                if (BV->u5755 == 1) {
                    for (; j <= 11; bf++, j++) {
                        if (bf->slot != -1) {
                            if (func_02055D18(bf->species) == bf->species) {
                                break;
                            }
                            n = (u8)(n + 1);
                        }
                    }
                    for (j = 0; j < 6; j++) {
                        if (be4b->slot == n) {
                            break;
                        }
                    }
                    if (j >= 6) {
                    } else {
                        goto brk;
                    }
                } else {
                    for (; j <= 11; bf++, j++) {
                        if (bf->slot != -1) {
                            if (bf->slot == v) {
                                break;
                            }
                            n = (u8)(n + 1);
                        }
                    }
                }
                be4b->slot = n;
                be4b->b3 = 0;
                single = BV->u5755 == 0;
                id = func_020306DC(bf->species);
                if (id != 0xFFFF) {
                    for (j = 0; j < 5; j++) {
                        if (bf->posMask == (0x10 >> j)) {
                            cnt = j;
                            break;
                        }
                    }
                    func_021FC7D0(id, -1, -1, n, n, cnt, BV->u5755, single, 0);
                    func_021FD994(n, 0, -1, 0);
                    if (BV->u5755 == 1 && func_02055D18(bf->uid) != bf->uid) {
                        hid = 1;
                    } else {
                        hid = 0;
                    }
                    func_021FD8F4(n, 0x10, 0);
                    pt = func_021FD930(n, 0);
                    be4b->b1 = func_0204CCA4((((Gfx0223DDC4 *)pt)->h38 << 8) + 0xA00, 0x100, 0x7FFF, 1, 1);
                    if (hid != 0) {
                        func_021FD8F4(n, 0x10, 0);
                    }
                }
                break;
            }
        }
        func_0222CDF8(0x27, 0);
        break;
    }
    case 12:
        v = *o->pc++;
        BV->u48A1 = 1;
        BV->u48A2 = v;
        BV->u48A3 = 1;
        if (BV->u4E8D == 1) {
            func_02059024(0x2B, 2);
        }
        break;
    case 13:
        v = *o->pc++;
        BV->u48A1 = 2;
        BV->u48A2 = v;
        BV->u48A3 = 8;
        break;
    case 14:
        s = *o->pc++;
        a1 = *o->pc++;
        if (s <= 5) {
            func_0222EE58();
            func_0222E28C(s, a1);
        } else if (BV->u5755 == 1) {
            for (k = 6, f = &BV->fighters[6]; k <= 11; f++, k++) {
                if (f->slot != -1) {
                    func_0222E28C(k, a1);
                }
            }
        } else {
            func_0222E28C(s, a1);
        }
        func_02059750(s)->unk10 = data_02256AD8[s].b8;
        func_0205A650(s);
        g_Ov02State0223DDC4.unk1 = 1;
        break;
    case 15:
        s = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        if (s <= 5) {
            func_0222EE58();
            func_0222E4C0(s, a1, a2);
        } else if (BV->u5755 == 1) {
            for (k = 6, f = &BV->fighters[6]; k <= 11; f++, k++) {
                if (f->slot != -1) {
                    func_0222E4C0(k, a1, a2);
                }
            }
        } else {
            func_0222E4C0(s, a1, a2);
        }
        break;
    case 16:
        s = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        if (s <= 5) {
            func_0222EE58();
            func_0222E6D0(s, a1, a2);
        } else if (BV->u5755 == 1) {
            for (k = 6, f = &BV->fighters[6]; k <= 11; f++, k++) {
                if (f->slot != -1) {
                    func_0222E6D0(k, a1, a2);
                }
            }
        } else {
            func_0222E6D0(s, a1, a2);
        }
        break;
    case 70:
    {
        s16 bs, ba1, ba2;
        bs = *o->pc++;
        ba1 = *o->pc++;
        ba2 = *o->pc++;
        a3 = *o->pc++;
        if (bs <= 5) {
            hp = &data_02256AD8[bs];
            hp->w0 += ba1;
            hp->w4 += ba2;
            if (hp->w0 <= 0) {
                func_0222CDF8(0x26, 0);
            }
        } else if (BV->u5755 == 1) {
            for (k = 6, f = &BV->fighters[6]; k <= 11; f++, k++) {
                if (f->slot != -1) {
                    data_02256AD8[k].w0 += ba1;
                    data_02256AD8[k].w4 += ba2;
                }
            }
        } else {
            hp = &data_02256AD8[bs];
            hp->w0 += ba1;
            hp->w4 += ba2;
        }
        if (a3 != 0x80) {
            data_02256AD8[bs].b8 = a3;
        } else if (data_02256AD8[bs].b8 == 4 && ba1 < 0) {
            data_02256AD8[bs].b8 = 0xFF;
        }
        break;
    }
    case 17:
        v = *o->pc++;
        func_0224B470(BV, v, *o->pc++);
        break;
    case 18:
        v = *o->pc++;
        func_0224B520(BV, v, *o->pc++);
        break;
    case 19:
        BV->u7110 = 2;
        BV->u7111 = 0;
        break;
    case 20:
        BV->u7110 = 1;
        BV->u7111 = 0;
        break;
    case 21:
        v = *o->pc++;
        s = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        BV->u1B88[s] = v;
        bgs = BV->bgA;
        bg = (BgRes0223DDC4 *)((u8 *)bgs + s * sizeof(BgRes0223DDC4));
        func_02228CD0(v, bg);
        bg->unk218 = func_0204A32C(s, -1, bg->out[1]);
        sz = func_0207E2E4(((BgRes0223DDC4 *)((u8 *)bgs + s * sizeof(BgRes0223DDC4)))->res[0], bg->out[0]);
        func_0204CBA0(a3 << 4, sz >> 1, bg->out[0]->unkC);
        prm.layer = s;
        prm.pal = bg->unk218;
        prm.unk4 = a3;
        prm.x0 = a1;
        prm.y0 = a2;
        prm.unkA = prm.unkC = 0;
        prm.x1 = bg->out[2]->w / 8;
        prm.y1 = bg->out[2]->h / 8;
        prm.data = &bg->out[2]->unkC;
        prm.w = bg->out[2]->w / 8;
        prm.h = bg->out[2]->h / 8;
        func_0204A3A4(&prm);
        BV->pal0[s] = a3;
        break;
    case 22:
        v = *o->pc++;
        s = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        BV->u23FC[s] = v;
        bgs = BV->bgB;
        bg = (BgRes0223DDC4 *)((u8 *)bgs + s * sizeof(BgRes0223DDC4));
        func_02228CD0(v, bg);
        bg->unk218 = func_0204A368(s, -1, bg->out[1]);
        sz = func_0207E2E4(((BgRes0223DDC4 *)((u8 *)bgs + s * sizeof(BgRes0223DDC4)))->res[0], bg->out[0]);
        func_0204CBB4(a3 << 4, sz >> 1, bg->out[0]->unkC);
        prm.layer = s;
        prm.pal = bg->unk218;
        prm.unk4 = a3;
        prm.x0 = a1;
        prm.y0 = a2;
        prm.unkA = prm.unkC = 0;
        prm.x1 = bg->out[2]->w / 8;
        prm.y1 = bg->out[2]->h / 8;
        prm.data = &bg->out[2]->unkC;
        prm.w = bg->out[2]->w / 8;
        prm.h = bg->out[2]->h / 8;
        func_0204A3D0(&prm);
        BV->pal1[s] = a3;
        break;
    case 23:
        o->pc++;
        s = *o->pc++;
        bg = &(BV->bgA)[s];
        func_0204A8E0(s, 0, 0, 0x20, 0x18, 0);
        func_0204B934(s, bg->unk218);
        func_02228D14(bg);
        BV->u1B88[s] = 0xFF;
        BV->pal0[s] = 0xFF;
        BV->fd0[s] = 0xFF;
        break;
    case 24:
        o->pc++;
        s = *o->pc++;
        bg = &(BV->bgB)[s];
        func_0204A984(s, 0, 0, 0x20, 0x18, 0);
        func_0204B99C(s, bg->unk218);
        func_02228D14(bg);
        BV->u23FC[s] = 0xFF;
        BV->pal1[s] = 0xFF;
        BV->fd1[s] = 0xFF;
        break;
    case 25:
    {
        s16 bv, bs, ba1, ba2, ba3;
        bv = *o->pc++;
        bs = *o->pc++;
        ba1 = *o->pc++;
        ba2 = *o->pc++;
        ba3 = *o->pc++;
        if (ba1 == -1 && ba2 == -1) {
            spr = func_02058E64(func_0205A34C(BV->actor));
            ba1 = spr->a14.h.hi + 0x20;
            ba2 = spr->a18.h.hi - 0x20;
        }
        func_02058B9C(bv, ba1, ba2, ba3, 0, bs);
        func_02058EB8(bs);
        break;
    }
    case 26:
        func_02058DCC(*o->pc++);
        break;
    case 27:
        v = *o->pc++;
        func_020590CC(v, *o->pc++);
        break;
    case 28:
        a1 = *o->pc++;
        a2 = *o->pc++;
        f = &FIGHTERS[BV->actor];
        if (((s32 *)f)[2] == 0x19F) {
            a1 = 0x80;
            a2 = 0xBC;
        }
        func_021FC7D0(func_020306DC(f->species), a1, a2, 0, 0, 0, 0, 0, 0x40);
        func_021FD8F4(0, 0x10, 0x40);
        break;
    case 29:
        a1 = *o->pc++;
        func_021FC7D0(func_020306DC(BV->fighters[BV->actor].species), a1, *o->pc++, 0, 0, 0, 0, 0, 0x40);
        func_021FD8F4(0, 0x10, 0x40);
        break;
    case 30:
        func_021FD258(0, 0x40);
        break;
    case 31:
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        s = *o->pc++;
        BV->u575A = func_0204CD00(0xA00, 0x100, a2 | ((v << 10) | (a1 << 5)), a3, s);
        break;
    case 32:
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        s = *o->pc++;
        BV->u575A = func_0204CDB4(0xA00, 0x100, a2 | ((v << 10) | (a1 << 5)), a3, s);
        break;
    case 34:
        func_021FD994(0, *o->pc++, 1, 0x40);
        break;
    case 35:
        func_021FD070(0);
        break;
    case 36:
        f = &BV->fighters[6];
        hid = (u8)(BV->u5755 == 0);
        n = 0;
        k = 6;
        for (; k < 12; f++, k++) {
            if (f->slot != -1) {
                if (func_02059750(f->slot)->unk2 != 0) {
                    for (j = 0; j < 5; j++) {
                        if (f->posMask == (0x10 >> j)) {
                            cnt = j;
                            break;
                        }
                    }
                    id = func_020306DC(f->species);
                    if (id != 0xFFFF) {
                        func_021FC7D0(id, -1, -1, n, n, cnt, BV->u5755, hid, 0);
                        func_021FD994(n, 0, -1, 0);
                        func_021FD8F4(n, 0x10, 0);
                    }
                }
                n = (u8)(n + 1);
            }
        }
        break;
    case 37:
    {
        s16 bs, ba1, ba2;
        bs = *o->pc++;
        ba1 = *o->pc++;
        ba2 = *o->pc++;
        func_0204B62C(bs, ba1, ba2);
        BV->pa[bs].a.h.hi = ba1;
        BV->pa[bs].a.h.lo = 0;
        BV->pa[bs].b.h.hi = ba2;
        BV->pa[bs].b.h.lo = 0;
        break;
    }
    case 38:
    {
        s16 bs, ba1, ba2;
        bs = *o->pc++;
        ba1 = *o->pc++;
        ba2 = *o->pc++;
        func_0204B64C(bs, ba1, ba2);
        BV->pb[bs].a.h.hi = ba1;
        BV->pb[bs].a.h.lo = 0;
        BV->pb[bs].b.h.hi = ba2;
        BV->pb[bs].b.h.lo = 0;
        break;
    }
    case 39:
        v = *o->pc++;
        a1 = *o->pc++;
        func_02058F3C(v, a1, *o->pc++);
        break;
    case 40:
        s = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        v = *o->pc++;
        e12 = &(BV->c1)[s];
        e12->h0 = a3;
        e12->h2 = v;
        e12->h6 = a1 / 256;
        e12->h4 = a1 % 256;
        e12->hA = a2 / 256;
        e12->h8 = a2 % 256;
        break;
    case 41:
        s = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        v = *o->pc++;
        e12 = &(BV->c2)[s];
        e12->h0 = a3;
        e12->h2 = v;
        e12->h6 = a1 / 256;
        e12->h4 = a1 % 256;
        e12->hA = a2 / 256;
        e12->h8 = a2 % 256;
        break;
    case 42:
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        u = *o->pc++;
        u2 = *o->pc++;
        p78.h.b = a1 / 256;
        p78.h.a = a1 % 256;
        p74.h.b = a2 / 256;
        p74.h.a = a2 % 256;
        func_02058F78(0, v, p78, p74, u, u2);
        break;
    case 43:
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        func_02049D94(v, a1, a2, *o->pc++);
        break;
    case 44:
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        func_02049E24(v, a1, a2, *o->pc++);
        break;
    case 45:
        v = *o->pc++;
        func_02059024(v, *o->pc++);
        break;
    case 46:
        s = *o->pc++;
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        BV->fd0[s] = func_0204CCA4(BV->pal0[s] << 4, 0x10, a2 | ((v << 10) | (a1 << 5)), a3, *o->pc++);
        break;
    case 47:
        s = *o->pc++;
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        w = *o->pc++;
        u2 = a2 | ((v << 10) | (a1 << 5));
        u8v = BV->pal1[s];
        if (u8v != 0xFF && (u8v & 0x80)) {
            BV->fd1[s] = func_0204CD00(((u8v & ~0x80) << 8) + 0x100, 0x100, u2, a3, w);
        } else {
            BV->fd1[s] = func_0204CD00(u8v << 4, 0x10, u2, a3, w);
        }
        break;
    case 48:
        s = *o->pc++;
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        BV->fd0[s] = func_0204CD5C(BV->pal0[s] << 4, 0x10, a2 | ((v << 10) | (a1 << 5)), a3, *o->pc++);
        break;
    case 49:
        s = *o->pc++;
        v = *o->pc++;
        a1 = *o->pc++;
        a2 = *o->pc++;
        a3 = *o->pc++;
        w = *o->pc++;
        u2 = a2 | ((v << 10) | (a1 << 5));
        u8v = BV->pal1[s];
        if (u8v != 0xFF && (u8v & 0x80)) {
            BV->fd1[s] = func_0204CDB4(((u8v & ~0x80) << 8) + 0x100, 0x100, u2, a3, w);
        } else {
            BV->fd1[s] = func_0204CDB4(u8v << 4, 0x10, u2, a3, w);
        }
        break;
    case 50:
        v = *o->pc++;
        a1 = *o->pc++;
        if (v == 0) {
            t = func_02028D40(0x20, a1);
            func_0204CCA4(0, 0x100, 0, 0, t);
            func_0204CCA4(0x900, 0x100, 0, 0, t);
            func_0204CCA4(0xA00, 0x800, 0, 0, t);
        } else {
            t = func_02028D40(0x20, a1);
            func_0204CCA4(0, 0x100, 0x7FFF, 0, t);
            func_0204CCA4(0x900, 0x100, 0x7FFF, 0, t);
            func_0204CCA4(0xA00, 0x800, 0x7FFF, 0, t);
        }
        break;
    case 51:
        v = *o->pc++;
        a1 = *o->pc++;
        if (v == 0) {
            t = func_02028D40(0x20, a1);
            func_0204CD5C(0, 0x100, 0, 0, t);
            func_0204CD5C(0x900, 0x100, 0, 0, t);
            func_0204CD5C(0xA00, 0x800, 0, 0, t);
        } else {
            t = func_02028D40(0x20, a1);
            func_0204CD5C(0, 0x100, 0x7FFF, 0, t);
            func_0204CD5C(0x900, 0x100, 0x7FFF, 0, t);
            func_0204CD5C(0xA00, 0x800, 0x7FFF, 0, t);
        }
        break;
    case 52:
        v = *o->pc++;
        a1 = *o->pc++;
        if (v == 0) {
            t = func_02028D40(0x20, a1);
            func_0204CD00(0, 0x100, 0, 0, t);
            func_0204CD00(0x900, 0x100, 0, 0, t);
            func_0204CD00(0xA00, 0x800, 0, 0, t);
        } else {
            t = func_02028D40(0x20, a1);
            func_0204CD00(0, 0x100, 0x7FFF, 0, t);
            func_0204CD00(0x900, 0x100, 0x7FFF, 0, t);
            func_0204CD00(0xA00, 0x800, 0x7FFF, 0, t);
        }
        break;
    case 53:
        v = *o->pc++;
        a1 = *o->pc++;
        if (v == 0) {
            t = func_02028D40(0x20, a1);
            func_0204CDB4(0, 0x100, 0, 0, t);
            func_0204CDB4(0x900, 0x100, 0, 0, t);
            func_0204CDB4(0xA00, 0x800, 0, 0, t);
        } else {
            t = func_02028D40(0x20, a1);
            func_0204CDB4(0, 0x100, 0x7FFF, 0, t);
            func_0204CDB4(0x900, 0x100, 0x7FFF, 0, t);
            func_0204CDB4(0xA00, 0x800, 0x7FFF, 0, t);
        }
        break;
    case 54:
        func_0222B0F0();
        func_0222AD50(3, 2);
        func_02049E24(0, 1, 2, 3);
        break;
    case 55:
        func_0222AD50(3, 0);
        break;
    case 56:
        func_0222B234();
        break;
    case 57:
        func_0222B454();
        for (i = 0, bg = BV->bgMain; i < 4; bg++, i++) {
            func_02228D14(bg);
            if (i < 3) {
                func_0204B99C(i, bg->unk218);
            }
        }
        break;
    case 60:
        func_0204C1B4();
        break;
    case 61:
        func_0204C1E4();
        break;
    case 62:
        func_02049D40(*o->pc++);
        break;
    case 63:
        func_02049CA0(*o->pc++);
        break;
    case 64:
        func_0222AD28(*o->pc++);
        break;
    case 65:
        u = *o->pc++;
        func_021FC26C(0, 0);
        func_021FF07C(u);
        break;
    case 66:
        v = *o->pc++;
        ret = 1;
        o->wait = v;
        break;
    case 67:
        for (i = 0, s8p = BV->s6F48; i < 6; s8p++, i++) {
            if (*s8p != -1) {
                break;
            }
        }
        if (i < 6) {
            ret = 1;
            o->pc--;
        }
        break;
    case 68:
        if (func_021FFA6C() == 0) {
            ret = 1;
            o->pc--;
            break;
        }
        func_0204A8E0(0, 0, 0, 0x20, 0x20, 0);
        break;
    case 69:
        if (func_02250634() == 0) {
            ret = 1;
            o->pc--;
        }
        break;
    }
    brk:;
    } while (ret == 0);
    }
    func_022410B4();
    func_022410F8();
    func_022411F4();
    func_022414A0();
    func_02241604();
    func_02241674();
    func_02241738();
    func_022417B8();
    if (BV->u575A != 0xFF && func_0204CF8C() == 0) {
        func_0204D044(BV->u575A);
        BV->u575A = 0xFF;
    }
    for (i = 0; i < 4; i++) {
        if (BV->fd0[i] != 0xFF && func_0204CF78() == 0) {
            func_0204D030(BV->fd0[i]);
            BV->fd0[i] = 0xFF;
        }
        if (BV->fd1[i] != 0xFF && func_0204CF8C() == 0) {
            func_0204D044(BV->fd1[i]);
            BV->fd1[i] = 0xFF;
        }
    }
    func_02241828();
    if (ret == 1) {
        return 0;
    }
    return ret == 2 ? 1 : 0;
}


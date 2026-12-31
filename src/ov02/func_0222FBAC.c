#include "types.h"

typedef union S32h0222FBAC {
    s32 w;
    struct {
        u16 lo;
        s16 hi;
    } h;
} S32h0222FBAC;

typedef struct Hdr0222FBAC {
    u16 w;
    u16 h;
    u8 pad4[8];
    void *unkC;
} Hdr0222FBAC;

typedef struct Bg0222FBAC {
    s32 res[3];
    Hdr0222FBAC *out[3];
    u8 colors[0x200];
    u16 unk218;
    u16 unk21A;
} Bg0222FBAC;

typedef struct Ftr0222FBAC {
    s8 slot;
    u8 posMask;
    u8 pad2[2];
    s32 uid;
    u8 core[0xD0];
} Ftr0222FBAC;

typedef struct Turn0222FBAC {
    s8 fighter;
    u8 pad1[3];
    u32 time;
} Turn0222FBAC;

typedef struct Btl0222FBAC {
    u8 pad0[0x18];
    Bg0222FBAC bgMain[4];
    u8 pad888[4];
    Bg0222FBAC bg[9];
    u8 pad1B88[0x2C70 - 0x1B88];
    Ftr0222FBAC fighters[12];
    u8 pad3690[0x386C - 0x3690];
    s8 formation[2][6];
    Turn0222FBAC turns[200];
    u8 pad3EB8[0x485E - 0x3EB8];
    u8 u485E;
    u8 u485F;
    u8 pad4860[4];
    S32h0222FBAC w4864;
    S32h0222FBAC w4868;
    u16 h486C;
    u8 pad486E[0x5755 - 0x486E];
    u8 u5755;
    u8 u5756;
    u8 u5757;
    s8 s5758;
    s8 s5759;
    u8 u575A;
    u8 u575B;
    s32 w575C;
    u8 pad5760[0x715C - 0x5760];
    s32 w715C[6];
} Btl0222FBAC;

typedef struct G0222FBAC {
    Btl0222FBAC *b;
    u8 pad4[0x1E];
    s16 h22[5];
    u8 pad2C[0x7C - 0x2C];
    s16 tbl[6];
} G0222FBAC;

typedef struct Task0222FBAC {
    u8 pad0[0x1C];
    u8 b1C;
    u8 b1D;
    u8 b1E;
    u8 pad1F;
    u8 b20;
    u8 pad21[0x27];
    s32 w48;
    s32 w4C;
} Task0222FBAC;

typedef struct Par0222FBAC {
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
    u8 pad12[2];
    void *data;
    u16 w;
    u16 h;
} Par0222FBAC;

extern G0222FBAC data_02254440;
typedef struct Cam0222FBAC {
    S32h0222FBAC x;
    s32 w4;
    S32h0222FBAC y;
    s32 wC;
    u8 pad10[0x18 - 0x10];
    s32 w18;
} Cam0222FBAC;

extern Cam0222FBAC data_0218A870;
extern s16 data_022545DC[][2];
extern s16 data_022544BC[];
extern s32 data_02254B0C[];

extern void sub_0204c1cc(void);
extern void sub_0204c1e4(void);
extern u8 sub_0204cca4(s32, s32, u16, s16, s16);
extern void sub_0204cd00(s32, s32, u16, s16, s16);
extern void sub_02251444(void);
extern void sub_0222cdf8(s32, u16);
extern s32 sub_02055d18(s32);
extern void sub_02058b9c(u16, s16, s16, u16, s32, s32);
extern void sub_020590cc(s32, u16);
extern void sub_02059024(s32, u8);
extern void sub_02059074(s32, s32);
extern void sub_02058eb8(s32);
extern void sub_0204a8e0(s32, s32, s32, s32, s32, s32);
extern void sub_0204a3a4(Par0222FBAC *);
extern void sub_0204a3d0(Par0222FBAC *);
extern void sub_021faba0(void);
extern void sub_021fc26c(s16, s16);
extern void sub_0224b93c(Btl0222FBAC *);
extern void sub_021fe990(u16, s16 *, s16 *);
extern void sub_021ff07c(s32);
extern void sub_021fd8f4(u8, s32, s32);
extern u16 *sub_021fd930(u8, s32);
extern void sub_02006fdc(void);
extern u32 sub_0205487c(void);
extern u16 *sub_0203d720(s16);
extern void sub_0203d840(void *, u16 *);
extern u8 *sub_02053e6c(s32);
extern s32 sub_0203c984(u16 *, s16, s16, s32, s32, s32, s32, s32);
extern s32 sub_02082090(u16);
extern void sub_0222c934(s16, s32, s32, s32);
extern void sub_0204d094(u8);
extern void sub_0204d108(u8);
extern s32 sub_020590bc(s32);
extern void sub_0204bfc4(void);
extern s32 sub_02054844(void);
extern s32 sub_02033b88(s32, s16);
extern void sub_02058dcc(s32);
extern s32 sub_0204cf78(u8);
extern void sub_0204d030(u8);
extern void sub_0203d174(s32);
extern void sub_021fec18(u8, s32, s32);
extern void sub_021fac14(void);
extern void sub_02228d14(Bg0222FBAC *);
extern void sub_0204b934(s32, u16);
extern void sub_02049d94(s32, s32, s32, s32);
extern void sub_021fecb8(s32, s32);
extern void sub_021fe848(u16, s16 *, s16 *);
extern void sub_0205b238(s16, u8);
extern void sub_0222ae1c(s32, s32);
extern void sub_0204b99c(u8, u16);
extern void sub_0204a984(u8, s32, s32, s32, s32, s32);
extern void sub_0222ad50(u8, u8);
extern void sub_0222ae64(void);
extern void sub_02058f78(s32, s32, S32h0222FBAC, S32h0222FBAC, u16, u16);
extern s32 sub_02028d40(s32, s32);
extern void sub_0222dce0(u8, s16, s16);
extern void sub_0222e1e0(s32, u8, S32h0222FBAC, S32h0222FBAC, u16, u16);
extern s32 sub_0205489c(void);
extern void sub_02228cd0(s32, Bg0222FBAC *);
extern u16 sub_0204a368(s32, s32, Hdr0222FBAC *);
extern void sub_0204cbb4(u16, u16, void *);
extern void sub_0222ee58(void);
extern void sub_0222d774(s32, s32);
extern void sub_0222e15c(s32, S32h0222FBAC, S32h0222FBAC, u16, u16);
extern void sub_0222e108(u8);
extern void sub_0222d58c(u8, s32);

static inline BOOL inl_0222FBAC(void)
{
    return (sub_0205487c() & 0x40) == 0;
}

void func_ov02_0222FBAC(Task0222FBAC *o)
{
    Par0222FBAC p;
    u16 buf[10];
    S32h0222FBAC s44;
    S32h0222FBAC s40;
    S32h0222FBAC y5;
    S32h0222FBAC y4;
    S32h0222FBAC y3;
    S32h0222FBAC y2;
    S32h0222FBAC y1;
    S32h0222FBAC x5;
    S32h0222FBAC x4;
    S32h0222FBAC x3;
    S32h0222FBAC x2;
    S32h0222FBAC x1;
    s16 ax;
    s16 ay;
    s16 bx;
    s16 by;
    Btl0222FBAC *b;
    Bg0222FBAC *res;
    Turn0222FBAC *t;
    u16 *q;
    s32 i;
    Ftr0222FBAC *f;
    s32 j;
    s32 k;
    s32 col;
    u8 cnt;
    s32 n;
    s32 m;
    u16 v;
    u16 pct;
    u16 rest;
    u16 step;
    u16 wait;
    u8 row;
    s8 fi;
    s8 fs;

    switch (o->b1D) {
    case 0:
        sub_0204c1cc();
        sub_0204c1e4();
        sub_0204cca4(0, 0x100, 0x7FFF, 0, 2);
        sub_0204cca4(0x900, 0x100, 0x7FFF, 0, 2);
        sub_0204cca4(0xA00, 0x800, 0x7FFF, 0, 2);
        sub_0204cd00(0, 0x100, 0x7FFF, 0, 2);
        sub_0204cd00(0x900, 0x100, 0x7FFF, 0, 2);
        sub_0204cd00(0xA00, 0x800, 0x7FFF, 0, 2);
        o->w48 = 0x3C;
        sub_02251444();
        data_02254440.b->u575B = 0;
        o->b1D = 1;
        o->b1E = 0;
        break;
    case 1:
        if (--o->w48 == 0) {
            o->b1D = 0xC;
            sub_0222cdf8(0x24, 0);
        }
        break;
    case 2:
        data_02254440.b->s5758 = 1;
        data_02254440.b->u5756 = 0;
        b = data_02254440.b;
        if (b->u5755 == 1) {
            f = &b->fighters[6];
            for (i = 6; i <= 0xB; i++, f++) {
                if (f->slot != -1) {
                    if (sub_02055d18(f->uid) == f->uid) {
                        break;
                    }
                    data_02254440.b->u5756++;
                }
            }
        }
        o->b1D = 3;
    case 3:
        b = data_02254440.b;
        if (b->s5758 < 0xD) {
            res = &b->bg[4];
            if (b->s5758 == 0xC) {
                sub_0222cdf8(0x27, 0);
                sub_02058b9c(0xA0, 0xC0, 0x30, 3, 0, 0x31);
                sub_020590cc(0x31, 5);
                sub_02059024(0x31, 1);
                sub_02059074(0x31, 0x80);
                sub_02058eb8(0x31);
                sub_02058b9c(0xA0, 0xB8, 0x40, 3, 0, 0x32);
                sub_020590cc(0x32, 6);
                sub_02059024(0x32, 1);
                sub_02059074(0x32, 0x80);
                sub_02058eb8(0x32);
            }
            sub_0204a8e0(1, 0, 0, 0x20, 0x20, 0);
            p.layer = 1;
            p.pal = res->unk218;
            p.unk4 = 0xF;
            p.x0 = 0;
            p.y0 = 0xC - data_02254440.b->s5758;
            p.unkA = p.unkC = 0;
            p.x1 = 0x20;
            p.y1 = data_02254440.b->s5758;
            p.data = &res->out[2]->unkC;
            p.w = p.h = 0x20;
            sub_0204a3a4(&p);
            p.layer = 1;
            p.pal = res->unk218;
            p.unk4 = 0xF;
            p.y0 = 0xC;
            p.x0 = p.unkA = 0;
            p.unkC = 0x18 - data_02254440.b->s5758;
            p.x1 = 0x20;
            p.y1 = data_02254440.b->s5758;
            p.data = &res->out[2]->unkC;
            p.w = p.h = 0x20;
            sub_0204a3a4(&p);
            data_02254440.b->s5758 = data_02254440.b->s5758 + 1;
            break;
        }
        sub_021faba0();
        sub_021fc26c(0, 0);
        sub_0204a8e0(0, 0, 0, 0x20, 0x20, 0);
        sub_0224b93c(data_02254440.b);
        o->b1D = 4;
        break;
    case 4:
        b = data_02254440.b;
        cnt = 0;
        for (i = 0, f = &b->fighters[6]; i < 6; i++, f++) {
            if (f->slot != -1) {
                if (b->u5756 == cnt) {
                    for (col = 0; col < 5; col++) {
                        if (f->posMask & (0x10 >> col)) {
                            break;
                        }
                    }
                    break;
                }
                cnt++;
            }
        }
        sub_021fe990(col, &ax, &ay);
        ax -= data_0218A870.x.h.hi;
        ay -= data_0218A870.y.h.hi;
        ax /= 8;
        ay /= 8;
        sub_021fc26c(ax - 0x10, ay - 0xC);
        sub_021ff07c(0x3F0);
        o->w48 = 0x1E;
        o->b1D = 5;
        break;
    case 5:
        if (o->w48 > 0) {
            o->w48--;
            break;
        }
        sub_02058b9c(0xA0, 0x78, 0xB0, 3, 0, 0x33);
        sub_02058eb8(0x33);
        sub_021fd8f4(data_02254440.b->u5756, 0x10, 0);
        q = sub_021fd930(data_02254440.b->u5756, 0);
        if (q == 0) {
            sub_02006fdc();
        }
        data_02254440.b->u575A = sub_0204cca4((q[0x1C] << 8) + 0xA00, 0x100, 0x7FFF, 1, 1);
        b = data_02254440.b;
        cnt = 0;
        for (i = 0, f = &b->fighters[6]; i < 6; i++, f++) {
            if (f->slot != -1) {
                if (b->u5756 == cnt) {
                    for (col = 0; col < 5; col++) {
                        if (f->posMask & (0x10 >> col)) {
                            break;
                        }
                    }
                    break;
                }
                cnt++;
            }
        }
        if (inl_0222FBAC()) {
            sub_0203d840(sub_0203d720(f->uid), buf);
        } else {
            sub_0203d840(sub_02053e6c(f->uid) + 8, buf);
        }
        data_02254440.b->w575C = sub_0203c984(buf, 0x10, 0x1D, 0, 0, 0, 1, 0);
        n = sub_02082090(0xA);
        m = sub_02082090(9);
        sub_0222c934((u16)(n + ((m + 1) * 100 + sub_02082090(0xA) * 10)), 0x30, 0xAB, 0);
        sub_0222cdf8(0x29, 0);
        o->w48 = 0x14;
        o->b1D = 6;
        break;
    case 6:
        if (o->w48 > 0) {
            if (o->w48 == 0x14) {
                sub_0204d094(data_02254440.b->u575A);
            }
            o->w48--;
            v = sub_02082090(9) + 1;
            if (sub_020590bc(0x2C) == v) {
                v++;
            }
            if (v > 0xA) {
                v = 1;
            }
            sub_020590cc(0x2C, v);
            v = sub_02082090(0xA);
            if (sub_020590bc(0x2D) == v) {
                v++;
            }
            if (v > 0xA) {
                v = 0;
            }
            sub_020590cc(0x2D, v);
            v = sub_02082090(0xA);
            if (sub_020590bc(0x2E) == v) {
                v++;
            }
            if (v > 0xA) {
                v = 0;
            }
            sub_020590cc(0x2E, v);
            if (o->w48 == 0) {
                sub_0204bfc4();
            }
            break;
        }
        sub_0204d108(data_02254440.b->u575A);
        if (inl_0222FBAC() && sub_02054844() == 1) {
            b = data_02254440.b;
            cnt = 0;
            for (i = 0, f = &b->fighters[6]; i < 6; i++, f++) {
                if (f->slot != -1) {
                    if (b->u5756 == cnt) {
                        break;
                    }
                    cnt++;
                }
            }
            pct = sub_02033b88(f->uid, b->w715C[i]);
            rest = pct;
            if (pct < 100) {
                sub_02058b9c(0xA0, 0x98, 0xA8, 3, 0, 0x34);
                sub_020590cc(0x34, 1);
                sub_02058eb8(0x34);
                sub_020590cc(0x33, 2);
            } else {
                sub_02058b9c(0xA0, 0xD0, 0xA8, 3, 0, 0x34);
                sub_020590cc(0x34, 3);
                sub_02058eb8(0x34);
                sub_020590cc(0x33, 4);
            }
            if (pct >= 100) {
                sub_020590cc(0x2C, pct / 100);
                rest %= 100;
            } else {
                sub_02058dcc(0x2C);
            }
            if (rest >= 10 || pct >= 100) {
                sub_020590cc(0x2D, rest / 10);
                rest %= 10;
            } else {
                sub_02058dcc(0x2D);
            }
            sub_020590cc(0x2E, rest);
        } else {
            sub_020590cc(0x2C, 0xD);
            sub_020590cc(0x2D, 0xD);
            sub_020590cc(0x2E, 0xD);
            sub_02058b9c(0xA0, 0x98, 0xA8, 3, 0, 0x34);
            sub_020590cc(0x34, 1);
            sub_02058eb8(0x34);
            sub_020590cc(0x33, 2);
        }
        sub_0222cdf8(0x2A, 0);
        o->b1D = 7;
        break;
    case 7:
        if (sub_0204cf78(data_02254440.b->u575A) != 0) {
            break;
        }
        sub_0204d030(data_02254440.b->u575A);
        sub_0203d174(data_02254440.b->w575C);
        for (i = 0; i < 3; i++) {
            sub_02058dcc(i + 0x2C);
        }
        sub_021fec18(data_02254440.b->u5756, 3, 0);
        data_02254440.b->u5756++;
        b = data_02254440.b;
        if (b->u5757 <= b->u5756) {
            sub_021fac14();
            for (i = 0x34; i >= 0x31; i--) {
                sub_02058dcc(i);
            }
            o->b1D = 9;
            break;
        }
        cnt = 0;
        for (i = 0, f = &b->fighters[6]; i < 6; i++, f++) {
            if (f->slot != -1) {
                if (b->u5756 == cnt) {
                    for (col = 0; col < 5; col++) {
                        if (f->posMask & (0x10 >> col)) {
                            break;
                        }
                    }
                    break;
                }
                cnt++;
            }
        }
        b->w4868.w = 0;
        data_02254440.b->w4864.w = data_02254440.b->w4868.w;
        data_02254440.b->w4864.h.hi = data_02254440.h22[col] - data_0218A870.x.h.hi;
        data_02254440.b->w4864.w /= 5;
        data_02254440.b->w4868.h.hi = 0x3C - data_0218A870.y.h.hi;
        data_02254440.b->w4868.w /= 5;
        data_02254440.b->h486C = 5;
        data_02254440.b->u485E = 2;
        o->w48 = 5;
        o->b1D = 8;
        break;
    case 8:
        if (--o->w48 > 0) {
            break;
        }
        b = data_02254440.b;
        cnt = 0;
        for (i = 0, f = &b->fighters[6]; i < 6; i++, f++) {
            if (f->slot != -1) {
                if (b->u5756 == cnt) {
                    break;
                }
                cnt++;
            }
        }
        sub_02058dcc(0x34);
        sub_02058dcc(0x33);
        o->b1D = 4;
        break;
    case 9:
        b = data_02254440.b;
        if (b->s5758 < 0) {
            break;
        }
        res = &b->bg[4];
        sub_0204a8e0(1, 0, 0, 0x20, 0x20, 0);
        if (data_02254440.b->s5758 >= 1) {
            p.layer = 1;
            p.pal = res->unk218;
            p.unk4 = 0xF;
            p.y0 = 0xC - data_02254440.b->s5758;
            p.x0 = p.unkA = p.unkC = 0;
            p.x1 = 0x20;
            p.y1 = data_02254440.b->s5758;
            p.data = &res->out[2]->unkC;
            p.w = p.h = 0x20;
            sub_0204a3a4(&p);
            p.layer = 1;
            p.pal = res->unk218;
            p.unk4 = 0xF;
            p.y0 = 0xC;
            p.x0 = p.unkA = 0;
            p.unkC = 0x18 - data_02254440.b->s5758;
            p.x1 = 0x20;
            p.y1 = data_02254440.b->s5758;
            p.data = &res->out[2]->unkC;
            p.w = p.h = 0x20;
            sub_0204a3a4(&p);
        } else {
            sub_02228d14(res);
            sub_0204b934(1, res->unk218);
            sub_0204a8e0(0, 0, 0, 0x20, 0x20, 0);
            sub_02049d94(1, 2, 0, 3);
            sub_021fecb8(2, 0);
            o->b1D = 0xC;
            if (o->b1D == 5) {
                o->b1E = 6;
            }
        }
        data_02254440.b->s5758 = data_02254440.b->s5758 - 1;
        break;
    case 10:
        t = data_02254440.b->turns;
        o->b20 = 0xC8;
        for (k = 0; k < 0xC8; k++, t++) {
            for (i = 0; i < 3; i++) {
                fs = data_02254440.b->formation[0][i];
                if (fs != -1 && t->fighter == fs) {
                    o->b20 = k;
                    break;
                }
            }
            if (o->b20 != 0xC8) {
                break;
            }
            for (i = 0; i < 5; i++) {
                fs = data_02254440.b->formation[1][i];
                if (fs != -1 && t->fighter == fs) {
                    o->b20 = k;
                    break;
                }
            }
            if (o->b20 != 0xC8) {
                break;
            }
        }
        fi = t->fighter;
        if (fi <= 5) {
            data_02254440.b->u485E = 0;
            data_02254440.b->u485F = 1;
        } else if (fi >= 6) {
            b = data_02254440.b;
            f = &b->fighters[6];
            if (b->u5755 == 1) {
                for (i = 6; i <= 0xB; i++, f++) {
                    if (f->slot != -1 && sub_02055d18(f->uid) == f->uid) {
                        for (col = 0; col < 5; col++) {
                            if (f->posMask & (0x10 >> col)) {
                                sub_021fe848(col, &bx, &by);
                                break;
                            }
                        }
                        break;
                    }
                }
            } else {
                for (i = 6; i <= 0xB; i++, f++) {
                    if (f->slot != -1 && f->slot == fi) {
                        for (col = 0; col < 5; col++) {
                            if (f->posMask & (0x10 >> col)) {
                                sub_021fe848(col, &bx, &by);
                                break;
                            }
                        }
                        break;
                    }
                }
            }
            data_02254440.b->w4868.w = 0;
            data_02254440.b->w4864.w = data_02254440.b->w4868.w;
            data_02254440.b->w4864.h.hi = bx - 0x80;
            data_02254440.b->w4864.w -= data_0218A870.x.w;
            data_02254440.b->w4864.w /= 0x16;
            data_02254440.b->w4868.h.hi = by - 0x60;
            data_02254440.b->w4868.w -= data_0218A870.y.w;
            data_02254440.b->w4868.w /= 0x16;
            data_02254440.b->h486C = 0x16;
            data_02254440.b->u485E = 2;
        }
        o->b1D = 0xB;
        o->w48 = 0x14;
    case 11:
        if (o->w48 > 0) {
            o->w48--;
            break;
        }
        o->b1C = 2;
        o->b1D = 0;
        break;
    case 12:
        break;
    }

    switch (o->b1E) {
    case 0:
        data_02254440.b->u575B++;
        n = data_02254440.b->u575B;
        sub_0205b238(0x500 - n * 0x20, n << 4);
        sub_0222ae1c(data_02254440.b->u575B / 2, 0);
        if (data_02254440.b->u575B != 0x20) {
            return;
        }
        o->w4C = 0x3C;
        o->b1D = 2;
        o->b1E = 1;
        sub_0205b238(0x100, 0);
        sub_02049d94(0, 1, 2, 3);
        sub_021fecb8(1, 0);
        return;
    case 1:
        if (--o->w4C > 0) {
            return;
        }
        b = data_02254440.b;
        res = &b->bgMain[2];
        sub_02228d14(res);
        sub_0204b99c(2, res->unk218);
        data_02254440.b->s5759 = 1;
        o->b1E = 2;
        return;
    case 2:
        b = data_02254440.b;
        res = &b->bgMain[0];
        if (b->s5759 <= 9) {
            sub_0204a984(0, 0, 0, 0x20, 0x20, 0);
            p.layer = 0;
            p.pal = res->unk218;
            p.unk4 = 0;
            p.x0 = 0x17 - data_02254440.b->s5759;
            p.y0 = p.unkA = p.unkC = 0;
            p.x1 = data_02254440.b->s5759;
            p.y1 = 0x20;
            p.data = &res->out[2]->unkC;
            p.w = res->out[2]->w / 8;
            p.h = res->out[2]->h / 8;
            sub_0204a3d0(&p);
            if (data_02254440.b->s5759 > 1) {
                p.layer = 0;
                p.pal = res->unk218;
                p.unk4 = 0;
                p.x0 = 0x17;
                p.y0 = 0;
                p.unkA = 0x11 - (data_02254440.b->s5759 - 1);
                p.unkC = 0;
                p.x1 = data_02254440.b->s5759 - 1;
                p.y1 = 0x20;
                p.data = &res->out[2]->unkC;
                p.w = res->out[2]->w / 8;
                p.h = res->out[2]->h / 8;
                sub_0204a3d0(&p);
            }
            data_02254440.b->s5759 = data_02254440.b->s5759 + 1;
            return;
        }
        sub_02228d14(res);
        sub_0204b99c(0, res->unk218);
        data_02254440.b->s5759 = 1;
        o->b1E = 3;
        return;
    case 3:
        b = data_02254440.b;
        res = &b->bgMain[1];
        if (b->s5759 <= 4) {
            sub_0204a984(1, 0, 0, 0x20, 0x20, 0);
            p.layer = 1;
            p.pal = res->unk218;
            p.unk4 = 1;
            p.y0 = 0x14 - data_02254440.b->s5759;
            p.x0 = p.unkA = p.unkC = 0;
            p.x1 = 0x20;
            p.y1 = data_02254440.b->s5759;
            p.data = &res->out[2]->unkC;
            p.w = res->out[2]->w / 8;
            p.h = res->out[2]->h / 8;
            sub_0204a3d0(&p);
            p.layer = 1;
            p.pal = res->unk218;
            p.unk4 = 1;
            p.y0 = 0x14;
            p.x0 = p.unkA = 0;
            p.unkC = 8 - data_02254440.b->s5759;
            p.x1 = 0x20;
            p.y1 = data_02254440.b->s5759;
            p.data = &res->out[2]->unkC;
            p.w = res->out[2]->w / 8;
            p.h = res->out[2]->h / 8;
            sub_0204a3d0(&p);
            data_02254440.b->s5759 = data_02254440.b->s5759 + 1;
            return;
        }
        sub_02228d14(res);
        sub_0204b99c(1, res->unk218);
        data_02254440.b->u575B = 0;
        o->b1E = 4;
        return;
    case 4:
        data_02254440.b->u575B++;
        n = data_02254440.b->u575B;
        sub_0205b238((n << 6) + 0x100, -(n << 4));
        b = data_02254440.b;
        if (b->u575B == 0x40) {
            sub_02228d14(&b->bgMain[3]);
            sub_0204a984(3, 0, 0, 0x20, 0x20, 0);
            sub_0205b238(0x100, 0);
            sub_0222ad50(3, 0);
            sub_0222ae64();
            if (o->b1D == 0xC) {
                o->b1E = 6;
            } else {
                o->b1E = 5;
            }
            return;
        }
        sub_0222ae1c(0x10 - (b->u575B / 4), 0x10);
        return;
    case 5:
        if (o->b1D == 0xC) {
            o->b1E = 6;
        }
        return;
    case 6:
        sub_02058eb8(0x80);
        s44.w = 0;
        s44.h.hi = 8;
        s40.w = 0;
        sub_02058f78(0, 0x80, s44, s40, 0xE, 0);
        wait = 0;
        y1.w = 0;
        x1.w = 0;
        y1.h.hi = 4;
        for (i = 0; i < 5; i++) {
            step = sub_02028d40(data_022544BC[i + 1], y1.h.hi);
            sub_0222dce0(i, 0, 0);
            sub_0222e1e0(0, i, x1, y1, step, wait);
            sub_0222cdf8(0x2C, wait + step);
            wait += step / 2;
        }
        o->w4C = wait;
        b = data_02254440.b;
        res = &b->bgMain[3];
        sub_02228cd0(data_02254B0C[sub_0205489c()], res);
        res->unk218 = sub_0204a368(3, -1, res->out[1]);
        sub_0204cbb4(0x30, 0x30, res->out[0]->unkC);
        data_02254440.b->s5759 = 1;
        o->b1E = 7;
        return;
    case 7:
        if (--o->w4C <= 0) {
            y2.w = 0;
            x2.w = 0;
            y2.h.hi = 4;
            v = sub_02028d40(data_02254440.tbl[0] - data_02254440.tbl[1], y2.h.hi);
            sub_0222e1e0(0, 0, x2, y2, v, 0);
            o->w4C = v;
            o->b1E = 8;
        }
        b = data_02254440.b;
        res = &b->bgMain[3];
        if (b->s5759 <= 9) {
            sub_0204a984(3, 0, 0, 0x20, 0x20, 0);
            p.layer = 3;
            p.pal = res->unk218;
            p.unk4 = 3;
            p.x0 = 0x17 - data_02254440.b->s5759;
            p.y0 = p.unkA = p.unkC = 0;
            p.x1 = data_02254440.b->s5759;
            p.y1 = 0x20;
            p.data = &res->out[2]->unkC;
            p.w = res->out[2]->w / 8;
            p.h = res->out[2]->h / 8;
            sub_0204a3d0(&p);
            if (data_02254440.b->s5759 > 1) {
                p.layer = 3;
                p.pal = res->unk218;
                p.unk4 = 3;
                p.x0 = 0x17;
                p.unkA = 0x11 - (data_02254440.b->s5759 - 1);
                p.y0 = p.unkC = 0;
                p.x1 = data_02254440.b->s5759 - 1;
                p.y1 = 0x20;
                p.data = &res->out[2]->unkC;
                p.w = res->out[2]->w / 8;
                p.h = res->out[2]->h / 8;
                sub_0204a3d0(&p);
            }
            data_02254440.b->s5759 = data_02254440.b->s5759 + 1;
            return;
        }
        if (b->s5759 != 10) {
            return;
        }
        sub_02228d14(res);
        sub_0222ee58();
        cnt = 0;
        for (i = 6, f = &data_02254440.b->fighters[6]; i < 12; i++, f++) {
            if (f->slot != -1) {
                sub_02058eb8(cnt + 0x90);
                cnt++;
            }
        }
        data_02254440.b->s5759 = data_02254440.b->s5759 + 1;
        return;
    case 8:
        if (--o->w4C > 0) {
            return;
        }
        sub_0222d774(0, -0x10);
        x3.w = 0;
        y3.w = 0x80000;
        sub_0222e15c(2, x3, y3, 0x16, 0);
        sub_02058b9c(0x26, -0x60, 0xC0, 0xF, 0, 0x1D);
        sub_02058eb8(0x1D);
        x4.w = 0x80000;
        y4.w = 0;
        sub_02058f78(0, 0x1D, x4, y4, 0xC, 0);
        sub_0222cdf8(0xE, 0);
        sub_0222cdf8(0x2C, 0x14);
        for (i = 4; i >= 0; i--) {
            sub_0222e108(i);
        }
        b = data_02254440.b;
        row = 0;
        wait = 1;
        for (k = 0; k < 0xC8; k++) {
            for (i = 3; i < 6; i++) {
                if (b->turns[k].fighter == b->formation[0][i]) {
                    break;
                }
            }
            if (i == 6) {
                break;
            }
        }
        for (k++; k < 0xC8; k++) {
            for (i = 3; i < 6; i++) {
                if (data_02254440.b->turns[k].fighter == data_02254440.b->formation[0][i]) {
                    break;
                }
            }
            if (i >= 6) {
                bx = data_022545DC[row][0];
                by = data_022545DC[row][1];
                sub_0222d58c(row, data_02254440.b->turns[k].fighter);
                sub_0222dce0(row, bx, by);
                y5.w = 0;
                x5.w = 0;
                y5.h.hi = 4;
                step = sub_02028d40(data_022544BC[row + 1] - by, y5.h.hi);
                sub_0222e1e0(0, row, x5, y5, step, wait);
                sub_0222cdf8(0x2C, wait + step);
                wait += step / 2;
                row++;
                if (row == 5) {
                    break;
                }
            }
        }
        o->b1D = 0xA;
        o->b1E = 9;
        break;
    case 9:
        break;
    }
}

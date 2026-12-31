#include "types.h"

/* Battle formation / target-select state machine (state at w+0x1d), called from 0x02227EC0. */

typedef union W4_02241C44 {
    s32 w;
    struct {
        u16 lo;
        s16 hi;
    } h;
} W4_02241C44;

typedef struct Unit_02241C44 {
    s8 unk0;
    u8 unk1;
    u8 unk2[0x14 - 0x2];
    s32 hp;
    u8 unk18[0xD8 - 0x18];
} Unit_02241C44;

typedef struct Fade_02241C44 {
    u8 id;
    u8 mode;
    u8 count;
} Fade_02241C44;

typedef struct BV_02241C44 {
    u8 unk0[0x2C70];
    Unit_02241C44 units[12];    /* 0x2C70 */
    u8 unk3690[0x386C - 0x3690];
    s8 formation[12];           /* 0x386C */
    u8 unk3878[0x48A1 - 0x3878];
    u8 unk48A1;
    u8 unk48A2;
    u8 unk48A3;
    u8 unk48A4[0x686C - 0x48A4];
    s8 wait;                    /* 0x686C */
    u8 unk686D[3];
    s32 unk6870;
    u8 unk6874;
    u8 unk6875;
    u8 unk6876[0x6897 - 0x6876];
    u8 unk6897;
    u8 unk6898[0x6C88 - 0x6898];
    s32 unk6C88;
    Fade_02241C44 fades[2];     /* 0x6C8C */
    u8 unk6C92;
    u8 unk6C93;
    u8 unk6C94[0x703E - 0x6C94];
    s8 sel0;                    /* 0x703E */
    s8 sel1;                    /* 0x703F */
    u8 col;                     /* 0x7040 */
    u8 mode;                    /* 0x7041 */
    u8 unk7042[0x7110 - 0x7042];
    u8 unk7110;
    u8 unk7111;
} BV_02241C44;

typedef struct Cfg_02241C44 {
    u16 f0;
    s32 f4;
    s32 f8;
    u8 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    s32 f2c;
} Cfg_02241C44;

typedef struct G_02241C44 {
    BV_02241C44 *b;             /* 0x02254440: battle pointer */
    u8 unk4[0x590 - 0x4];
    Cfg_02241C44 cfg[2];        /* 0x022549D0 */
} G_02241C44;

typedef struct R4_02241C44 {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} R4_02241C44;

typedef struct G640_02241C44 {
    u8 unk0[0x28];
    R4_02241C44 r;              /* 0x02254668 */
} G640_02241C44;

typedef struct S16x2_02241C44 {
    s16 x;
    s16 y;
} S16x2_02241C44;

typedef struct Spr_02241C44 {
    u8 unk0[0x16];
    s16 x;
    u8 unk18[2];
    s16 y;
} Spr_02241C44;

typedef struct Gfx_02241C44 {
    u16 h0;
    u8 unk2[0x10];
    s16 x;
    s16 y;
    u8 unk16[0xA];
    s32 w20;
} Gfx_02241C44;

typedef struct W_02241C44 {
    u8 unk0[0x1C];
    u8 unk1C;
    u8 state;
    u8 unk1E;
    u8 next;
} W_02241C44;

extern G_02241C44 data_02254440;
extern G640_02241C44 data_02254640;
extern u8 data_02256AC0;
extern u8 data_0225456C[];
extern u8 data_02254698[];
extern u8 data_02254574[];
extern u8 data_022546D0[];
extern S16x2_02241C44 data_022546E8[];

#define BTL (data_02254440.b)

void func_02058B9C(u16 a, s16 b, s16 c, u16 d, s32 e, s32 f);
void func_ov02_0222CBD0(s32 a, s32 b);
void func_02049D94(s32 a, s32 b, s32 c, s32 d);
void func_ov00_021FECB8(s32 a, s32 b);
void func_0207BB6C(s32 a, s32 b);
void func_ov02_0222CD38(void);
void func_ov02_0222AD84(s32 a, s32 b, s32 c, s32 d);
void func_ov02_0223A988(void);
void func_ov02_0223A768(s32 a, s32 b);
u16 func_02055D70(void *a, s32 b);
u32 func_02080ABC(void);
u32 func_02080AEC(void);
void func_ov02_0222CDF8(s32 a, s32 b);
void func_02058F78(s32 a, s32 b, W4_02241C44 p, W4_02241C44 q, u16 c, u16 d);
void func_02058EB8(s32 a);
Spr_02241C44 *func_02058E64(s32 id);
void func_02058F3C(s32 id, s16 x, s16 y);
void func_0205A134(s32 a, s32 b, W4_02241C44 c, W4_02241C44 d, u16 e, s32 f);
s32 func_0205A1A8(s32 a);
s32 *func_0205ADF0(s32 a);
void func_0204E89C(s32 *a, s32 b, s32 c, s32 d);
u8 func_0204F510(Cfg_02241C44 *c);
Gfx_02241C44 *func_0204FBDC(u8 id);
void func_0205045C(s32 a, s32 x, s32 y, s32 d, s32 e);
void func_0204FF40(u8 id);
s32 func_ov02_0223AC8C(void);
void func_ov02_0223ADE8(void);
s32 func_0202A7C4(s32 a, s32 b, void (*f)(void));
void func_0202B93C(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_0202B7FC(s32 a, s32 b);
void func_0204FF5C(u8 id, s8 b, R4_02241C44 r, s32 c, s32 d);
void func_0202B404(s32 a);
void func_0204F99C(u8 id);
void func_0204F384(s32 a);
void func_ov02_0222F240(void);
void func_ov02_0222EE58(void);
void func_02058FFC(s32 id, s32 x, s32 y);
void func_0204C8AC(s32 a, s32 b, s32 c);
void func_0204C1FC(void);
void func_02058DCC(s32 a);
void func_ov02_0222AE50(void);
void func_ov02_02251444(void);
void func_ov02_02251458(void);

void func_ov02_02241C44(W_02241C44 *w)
{
    u8 result;
    s32 i;
    s32 j;
    u8 x;
    u8 y;
    u16 r;

    W4_02241C44 p;
    W4_02241C44 q;
    W4_02241C44 n13;
    W4_02241C44 n7;
    W4_02241C44 n6;
    W4_02241C44 e5;
    W4_02241C44 zz5;
    W4_02241C44 a5;
    W4_02241C44 z3;
    W4_02241C44 m13;
    W4_02241C44 m7;
    W4_02241C44 d5;
    W4_02241C44 z5;
    W4_02241C44 t3;

    switch (w->state) {
    case 0:
        BTL->wait = 0xC;
        w->state = 1;
        BTL->unk6897 = 0;
        func_02058B9C(0x16, 0x100, 0x20, 0xD, 0, 0x24);
        data_02256AC0 = 0;
    case 1:
        if (BTL->wait > 0) {
            BTL->wait--;
            break;
        }
        func_ov02_0222CBD0(0x13, 0);
        func_02049D94(0, 1, 2, 3);
        func_ov00_021FECB8(3, 0);
        BTL->wait = 0x78;
        func_0207BB6C(0x24, 0xE);
        w->state = 2;
    case 2:
        if (BTL->wait > 0) {
            BTL->wait--;
            break;
        }
        func_ov02_0222CD38();
        {
            BV_02241C44 *b = BTL;
            s32 idx = b->formation[0];
            for (i = 0; i < 5; i++) {
                if (b->units[idx].unk1 & (0x10 >> i)) {
                    b->col = i;
                    BTL->sel0 = idx;
                    break;
                }
            }
        }
        BTL->sel1 = BTL->formation[3];
        BTL->mode = 0;
        func_02049D94(0, 1, 2, 3);
        func_ov00_021FECB8(3, 0);
        func_ov02_0222AD84(1, 0x32, 0xA, 0xC);
        BTL->unk48A1 = 1;
        BTL->unk48A2 = 6;
        BTL->unk48A3 = 0;
        BTL->wait = 0x10;
        w->state = 3;
        break;
    case 3:
        if (BTL->wait > 0) {
            BTL->wait--;
            if (BTL->wait == 0) {
                Unit_02241C44 *u = &BTL->units[BTL->sel0];
                func_ov02_0223A988();
                func_ov02_0223A768(0, u->unk1);
            }
            break;
        }
        {
            x = 0;
            result = 0;
            y = BTL->col;
            if (BTL->mode == 1 && (func_02055D70(data_0225456C, 1) >> 8) != 0xFF) {
                result = 4;
                BTL->unk6897 = 1;
            }
            r = func_02055D70(data_02254698, 5);

            if ((r >> 8) != 0xFF) {
                for (i = 0; i < 3; i++) {
                    s32 idx = BTL->formation[i];
                    if (idx != -1) {
                        Unit_02241C44 *u = &BTL->units[idx];
                        if (u->unk0 != -1 && (u->unk1 & (0x10 >> (r >> 8)))) {
                            BTL->sel0 = idx;
                            result = 1;
                            break;
                        }
                    }
                }
                BTL->unk6897 = 1;
            } else {

                if ((r & 0xFF) != 0xFF) {
                    for (i = 0; i < 3; i++) {
                        s32 idx = BTL->formation[i];
                        if (idx != -1) {
                            Unit_02241C44 *u = &BTL->units[idx];
                            if (u->unk0 != -1 && (u->unk1 & (0x10 >> (r & 0xFF))) && BTL->sel0 != idx) {
                                BTL->sel0 = idx;
                                BTL->unk6897 = 1;
                                x = 1;
                                y = r & 0xFF;
                                break;
                            }
                        }
                    }
                    BTL->unk6897 = 1;
                }
            }
            if (func_02080ABC() & 0x201) {
                result = 1;
            } else if (BTL->mode == 1 && (func_02080ABC() & 0x400)) {
                result = 4;
            } else if ((func_02080AEC() & 0x20) || (func_02080AEC() & 0x10)) {
                for (i = 0; i < 5; i++) {
                    if (func_02080AEC() & 0x20) {
                        if (y == 0) {
                            y = 5;
                        }
                        y = y - 1;
                    } else if (func_02080AEC() & 0x10) {
                        y = y + 1;
                        if (y >= 5) {
                            y = 0;
                        }
                    }
                    for (j = 0; j < 3; j++) {
                        s32 idx = BTL->formation[j];
                        if (idx != -1) {
                            Unit_02241C44 *u = &BTL->units[idx];
                            if (u->unk0 != -1 && (u->unk1 & (0x10 >> y))) {
                                BTL->col = y;
                                x = 1;
                                BTL->sel0 = idx;
                                break;
                            }
                        }
                    }
                    if (x == 1) {
                        break;
                    }
                }
            }
            if (result == 1) {
                data_02256AC0 = y;
                func_ov02_0222CDF8(1, 0);
                func_ov02_0223A988();
                func_ov02_0223A768(0, BTL->units[BTL->sel0].unk1);
                q.w = 0;
                p.w = 0;
                if (BTL->mode == 1) {
                    p.h.hi = 8;
                    func_02058F78(0, 0x24, p, q, 8, 0xC);
                }
                func_02058B9C(0x12, 0x100, 0x38, 0xD, 0, 0x25);
                func_02058EB8(0x25);
                p.h.lo = 0;
                p.h.hi = -8;
                func_02058F78(0, 0x25, p, q, 8, 0xC);
                w->state = 4;
            } else if (result == 4) {
                Spr_02241C44 *s;
                func_ov02_0222CDF8(1, 0);
                func_ov02_0223A988();
                s = func_02058E64(0x24);
                func_02058F3C(0x24, s->x - 0x10, s->y);
                t3.w = 0;
                t3.h.hi = 8;
                z3.w = 0;
                func_02058F78(0, 0x24, t3, z3, 0xA, 0xC);
                BTL->wait = 0xA;
                BTL->unk6870 = 0x24;
                BTL->unk6875 = 0xC;
                w->next = 8;
                w->state = 0xE;
            } else if (x == 1) {
                func_ov02_0222CDF8(0, 0);
                func_ov02_0223A988();
                func_ov02_0223A768(0, BTL->units[BTL->sel0].unk1);
            }
        }
        break;
    case 4:
        {
            Unit_02241C44 *u = &BTL->units[BTL->sel1];
            func_ov02_0223A988();
            func_ov02_0223A768(BTL->units[BTL->sel1].unk1, BTL->units[BTL->sel0].unk1);
            for (i = 0; i < 5; i++) {
                if (u->unk1 & (0x10 >> i)) {
                    BTL->col = i;
                    break;
                }
            }
        }
        w->state = 5;
    case 5:
        {
            y = 0;
            result = 0;
            x = BTL->col;
            if ((func_02055D70(data_02254574, 1) >> 8) != 0xFF) {
                result = 2;
                BTL->unk6897 = 1;
            }
            r = func_02055D70(data_022546D0, 3);

            if ((r >> 8) != 0xFF) {
                for (i = 3; i < 6; i++) {
                    s32 idx = BTL->formation[i];
                    if (idx != -1) {
                        Unit_02241C44 *u = &BTL->units[idx];
                        if (u->unk0 != -1 && (u->unk1 & (0x10 >> ((r >> 8) + 2)))) {
                            BTL->sel1 = idx;
                            x = (r >> 8) + 2;
                            BTL->col = x;
                            result = 1;
                            break;
                        }
                    }
                }
                BTL->unk6897 = 1;
            } else {

                if ((r & 0xFF) != 0xFF) {
                    for (i = 3; i < 6; i++) {
                        s32 idx = BTL->formation[i];
                        if (idx != -1) {
                            Unit_02241C44 *u = &BTL->units[idx];
                            if (u->unk0 != -1 && (u->unk1 & (0x10 >> ((r & 0xFF) + 2))) && BTL->sel1 != idx) {
                                BTL->sel1 = idx;
                                x = (r & 0xFF) + 2;
                                BTL->col = x;
                                y = 1;
                                break;
                            }
                        }
                    }
                    BTL->unk6897 = 1;
                }
            }
            if (func_02080ABC() & 0x201) {
                result = 1;
            } else if (func_02080ABC() & 2) {
                result = 2;
            } else if ((func_02080AEC() & 0x20) || (func_02080AEC() & 0x10)) {
                for (i = 0; i < 5; i++) {
                    if (func_02080AEC() & 0x20) {
                        if (x == 0) {
                            x = 5;
                        }
                        x = x - 1;
                    } else if (func_02080AEC() & 0x10) {
                        x = x + 1;
                        if (x >= 5) {
                            x = 0;
                        }
                    }
                    for (j = 3; j < 6; j++) {
                        s32 idx = BTL->formation[j];
                        if (idx != -1) {
                            Unit_02241C44 *u = &BTL->units[idx];
                            if (u->unk0 != -1 && (u->unk1 & (0x10 >> x))) {
                                BTL->col = x;
                                y = 1;
                                BTL->sel1 = idx;
                                break;
                            }
                        }
                    }
                    if (y == 1) {
                        break;
                    }
                }
            }
            if (result == 1) {
                if (BTL->units[BTL->sel1].hp <= 0 && BTL->units[BTL->sel0].hp <= 0) {
                    func_ov02_0222CDF8(4, 0);
                    result = 0;
                }
            }
            if (result == 1) {
                func_ov02_0222CDF8(1, 0);
                func_ov02_0223A988();
                func_ov02_0223A768(BTL->units[BTL->sel1].unk1, BTL->units[BTL->sel0].unk1);
                a5.w = 0;
                a5.h.hi = 4;
                z5.w = 0;
                func_0205A134(0, BTL->sel0, z5, a5, 0x10, 0);
                a5.h.hi = -4;
                func_0205A134(0, BTL->sel1, z5, a5, 0x10, 0);
                z5.h.lo = 0;
                z5.h.hi = 8;
                zz5.w = 0;
                func_02058F78(1, 0x25, z5, zz5, 8, 0xC);
                w->state = 6;
            } else if (result == 2) {
                Spr_02241C44 *s;
                func_ov02_0222CDF8(3, 0);
                func_ov02_0223A988();
                func_ov02_0223A768(0, BTL->units[BTL->sel0].unk1);
                e5.w = 0;
                d5.w = 0;
                s = func_02058E64(0x25);
                func_02058F3C(0x25, s->x - 0x10, s->y);
                d5.h.hi = 8;
                func_02058F78(1, 0x25, d5, e5, 0xA, 0xC);
                BTL->wait = 0xA;
                BTL->unk6870 = 0x25;
                BTL->unk6875 = 0xC;
                w->next = 0xD;
                w->state = 0xE;
            } else if (y == 1) {
                func_ov02_0222CDF8(0, 0);
                func_ov02_0223A988();
                func_ov02_0223A768(BTL->units[BTL->sel1].unk1, BTL->units[BTL->sel0].unk1);
            }
        }
        break;
    case 6:
        if (func_0205A1A8(BTL->sel0) == 1) {
            u8 a;
            u8 b;
            s32 j;
            s32 d;
            {
                BV_02241C44 *battle = BTL;
                s32 idx = battle->sel0;
                for (i = 0; i < 5; i++) {
                    if (battle->units[idx].unk1 & (0x10 >> i)) {
                        a = i;
                        break;
                    }
                }
            }
            {
                BV_02241C44 *battle = BTL;
                s32 idx = battle->sel1;
                for (j = 0; j < 5; j++) {
                    if (battle->units[idx].unk1 & (0x10 >> j)) {
                        b = j;
                        break;
                    }
                }
            }
            if (a != b) {
                p.h.hi = (b < a) ? -4 : 4;
                p.h.lo = 0;
                n6.w = 0;
                d = data_022546E8[b].x;
                d -= data_022546E8[a].x;
                if (d < 0) {
                    d = -d;
                }
                func_0205A134(0, BTL->sel0, p, n6, d / 4, 0);
                p.h.hi *= -1;
                d = data_022546E8[b].x;
                d -= data_022546E8[a].x;
                if (d < 0) {
                    d = -d;
                }
                func_0205A134(0, BTL->sel1, p, n6, d / 4, 0);
            }
            w->state = 7;
        }
        break;
    case 7:
        if (func_0205A1A8(BTL->sel0) == 1) {
            s8 k;
            s32 j;
            for (i = 0; i < 3; i++) {
                if (BTL->sel0 == BTL->formation[i]) {
                    k = i;
                    break;
                }
            }
            for (j = 3; j < 6; j++) {
                if (BTL->sel1 == BTL->formation[j]) {
                    s8 t;
                    u8 m;
                    t = BTL->formation[j];
                    BTL->formation[j] = BTL->formation[k];
                    BTL->formation[k] = t;
                    m = BTL->units[t].unk1;
                    BTL->units[t].unk1 = BTL->units[BTL->sel0].unk1;
                    BTL->units[BTL->sel0].unk1 = m;
                    break;
                }
            }
            {
                s8 a = BTL->sel0;
                s8 b = BTL->sel1;
                BTL->sel0 = b;
                BTL->sel1 = a;
            }
            {
                BV_02241C44 *bb = BTL;
                for (i = 0; i < 5; i++) {
                    if (bb->units[bb->sel0].unk1 & (0x10 >> i)) {
                        bb->col = i;
                        break;
                    }
                }
            }
            {
                for (i = 0; i <= 2; i++) {
                    s32 idx = BTL->formation[i];
                    if (idx != -1 && BTL->units[idx].hp > 0) {
                        break;
                    }
                }
                if (i > 2) {
                    BTL->mode = 0;
                } else {
                    m7.w = 0;
                    n7.w = 0;
                    m7.h.hi = -8;
                    func_02058EB8(0x24);
                    func_02058F78(0, 0x24, m7, n7, 8, 0);
                    BTL->mode = 1;
                }
            }
            func_ov02_0223A988();
            func_ov02_0223A768(0, BTL->units[BTL->sel0].unk1);
            BTL->wait = 8;
            w->state = 3;
        }
        break;
    case 8:
        if (BTL->wait > 0) {
            BTL->wait--;
            break;
        }
        func_0204E89C(func_0205ADF0(5), 0, -1, 0xD);
        {
            Fade_02241C44 *f = BTL->fades;
            Cfg_02241C44 *src = data_02254440.cfg;
            Cfg_02241C44 c;
            for (i = 0; i < 2; i++) {
                Gfx_02241C44 *g;
                c.f0 = src->f0;
                c.f4 = src->f4;
                c.f8 = src->f8;
                c.fc = src->fc;
                c.f10 = src->f10;
                c.f14 = src->f14;
                c.f18 = src->f18;
                c.f1c = src->f1c;
                c.f20 = src->f20;
                c.f22 = src->f22;
                c.f24 = src->f24;
                c.f26 = src->f26;
                c.f28 = src->f28;
                c.f2c = src->f2c;
                f->id = func_0204F510(&c);
                g = func_0204FBDC(f->id);
                f++;
                g->h0 &= ~0xC000;
                src++;
            }
        }
        w->state = 9;
        break;
    case 9:
        {
            Fade_02241C44 *f = BTL->fades;
            for (i = 0; i < 2; i++) {
                Gfx_02241C44 *g;
                f->mode = 1;
                f->count = 0xA;
                g = func_0204FBDC(f->id);
                func_0205045C(g->w20, g->x, g->y, 0, 0);
                func_0204FF40(f->id);
                f++;
            }
        }
        w->state = 0xA;
        break;
    case 10:
        if (func_ov02_0223AC8C() != 0) {
            BTL->unk6C88 = func_0202A7C4(0, 1, func_ov02_0223ADE8);
            func_0202B93C(data_02254440.cfg[0].f4 << 3, data_02254440.cfg[0].f8 << 3, data_02254440.cfg[0].f18 << 3,
                          data_02254440.cfg[0].f1c << 3, 0, BTL->unk6C88);
            func_0202B93C(data_02254440.cfg[1].f4 << 3, data_02254440.cfg[1].f8 << 3, data_02254440.cfg[1].f18 << 3,
                          data_02254440.cfg[1].f1c << 3, 0, BTL->unk6C88);
            BTL->unk6C93 = 1;
            func_0202B7FC(BTL->unk6C93, BTL->unk6C88);
            func_0204FF5C(BTL->fades[1].id, 0, data_02254640.r, 0, 0);
            func_0204FF40(BTL->fades[1].id);
            w->state = 0xB;
            BTL->unk6C92 = 0;
        }
        break;
    case 11:
        if (BTL->unk6C92 != 0) {
            func_0202B404(BTL->unk6C88);
            {
                Fade_02241C44 *f = BTL->fades;
                for (i = 0; i < 2; i++) {
                    Gfx_02241C44 *g;
                    f->mode = 2;
                    f->count = 0xA;
                    g = func_0204FBDC(f->id);
                    func_0205045C(g->w20, g->x, g->y, 0, 100);
                    func_0204FF40(f->id);
                    f++;
                }
            }
            w->state = 0xC;
        }
        break;
    case 12:
        if (func_ov02_0223AC8C() != 0) {
            u8 v;
            func_0204F99C(BTL->fades[0].id);
            func_0204F99C(BTL->fades[1].id);
            func_0204F384(0);
            v = BTL->unk6C92;
            if (v == 1) {
                result = 1;
            }
            if (v == 2) {
                result = 2;
            }
            if (result == 1) {
                BTL->unk48A1 = 2;
                BTL->unk48A2 = 6;
                BTL->unk7110 = 1;
                BTL->unk7111 = 0;
                func_ov02_0222F240();
                func_ov02_0222EE58();
                BTL->wait = 0x10;
                w->state = 0xF;
            } else if (result == 2) {
                func_ov02_0223A988();
                func_ov02_0223A768(0, BTL->units[BTL->sel0].unk1);
                BTL->wait = 0;
                w->state = 0xD;
            }
        }
        break;
    case 13:
        if (BTL->wait > 0) {
            BTL->wait--;
            break;
        }
        if (BTL->mode == 1) {
            m13.w = 0;
            m13.h.hi = -8;
            n13.w = 0;
            func_02058F78(0, 0x24, m13, n13, 8, 0);
            BTL->wait = 8;
        }
        BTL->col = data_02256AC0;
        w->state = 3;
        break;
    case 14:
        if (BTL->unk6875 != 0) {
            BTL->unk6875--;
            if (BTL->unk6875 % 3 == 0) {
                BTL->unk6874++;
                func_02058FFC(BTL->unk6870, 0xE, 0);
                if (BTL->unk6874 & 1) {
                    func_0204C8AC(0x9E0, 0x10, 0xF);
                } else {
                    func_0204C8AC(0x9E0, 0x10, 0);
                }
                func_0204C1FC();
            }
            if (BTL->unk6875 == 0) {
                func_02058FFC(BTL->unk6870, 0xD, 0);
                w->state = w->next;
            }
        }
        break;
    case 15:
        if (BTL->wait > 0) {
            BTL->wait--;
            break;
        }
        if (BTL->unk7110 == 0) {
            func_02049D94(1, 2, 0, 3);
            func_ov00_021FECB8(2, 0);
            func_02058DCC(0x24);
            func_ov02_0222AE50();
            w->unk1C = 0xF;
            w->state = 0;
        }
        break;
    }
    if (BTL->unk6897 == 1) {
        func_ov02_02251444();
        BTL->unk6897 = 2;
    } else if (BTL->unk6897 == 2) {
        func_ov02_02251458();
        BTL->unk6897 = 0;
    }
}

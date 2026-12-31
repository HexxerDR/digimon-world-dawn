#include "types.h"

typedef union Split32_0222BA48 {
    s32 w;
    struct {
        u16 lo;
        s16 hi;
    } h;
} Split32_0222BA48;

typedef struct Res0222BA48 {
    u8 pad0[0xc];
    s32 data;
} Res0222BA48;

typedef struct Area1_0222BA48 {
    u8 pad0[0xc0c];
    Res0222BA48 *pal;       /* +0xc0c */
    s32 hp;                 /* +0xc10 */
    Res0222BA48 *gfx;       /* +0xc14 */
    u8 padC18[0xe18 - 0xc18];
    u16 bar;                /* +0xe18 */
    u8 padE1A[0xee0 - 0xc4 - 0xe1a];
} Area1_0222BA48;

typedef struct Area2_0222BA48 {
    u8 pad0[0xc];
    Res0222BA48 *pal;       /* +0xc */
    s32 hp;                 /* +0x10 */
    Res0222BA48 *gfx;       /* +0x14 */
    u8 pad18[0x218 - 0x18];
    u16 bar;                /* +0x218 */
} Area2_0222BA48;

typedef struct Unit0222BA48 {
    s8 slot;
    u8 posMask;
    u8 pad2[0x16];
    s32 maxHp;              /* +0x18 */
    u8 pad1C[0xd8 - 0x1c];
} Unit0222BA48;

typedef struct Btl0222BA48 {
    u8 pad0[0xc4];
    Area1_0222BA48 area1;   /* 0xc4 */
    Area2_0222BA48 area2;   /* 0xee0 */
    u8 pad10FC[0x2c70 - 0x10fc];
    Unit0222BA48 units[12]; /* 0x2c70 */
    u8 pad3690[0x386c - 0x3690];
    s8 slotA[6];            /* 0x386c */
    s8 slotB[6];            /* 0x3872 */
    u8 pad3878[0x48a0 - 0x3878];
    u8 flags;               /* 0x48a0 */
    u8 dir;                 /* 0x48a1 */
    u8 mode;                /* 0x48a2 */
    u8 step;                /* 0x48a3 */
} Btl0222BA48;

typedef struct Desc0222BA48 {
    u8 b0;
    u16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
    s16 h10;
    s32 *p14;
    s16 h18;
    s16 h1A;
} Desc0222BA48;

typedef struct G0222BA48 {
    Btl0222BA48 *b;
} G0222BA48;

extern G0222BA48 data_02254440;
extern s16 data_022546E8[][2];

void func_0204B934(s32 a, u16 b);
void func_0204A8E0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_0204B62C(s32 a, s16 b, s16 c);
u16 func_0204A32C(s32 a, s32 b, s32 c);
void func_0204CBA0(s32 a, u32 b, s32 pal);
void func_02059914(s8 v);
void func_02059940(s32 a, s32 b, s32 c);
void func_0205A134(s32 a, s32 b, Split32_0222BA48 x, Split32_0222BA48 y, s32 e, s32 f);
void func_0205A1D4(s32 a, u16 b);
s32 func_0205A3F8(s32 a);
void func_0204A3A4(Desc0222BA48 *d);

void func_ov02_0222BA48(void)
{
    u8 st;
    s32 side;
    Area1_0222BA48 *w1;
    u8 v4;
    u8 v3;
    u8 v2;
    u8 v1;
    u8 v0;
    Area2_0222BA48 *w2;
    s32 i;
    s32 j;
    s32 slot;
    Unit0222BA48 *u;
    u8 col;
    s8 n;
    Desc0222BA48 d;
    Split32_0222BA48 x0;
    Split32_0222BA48 y0;
    Split32_0222BA48 y7;
    Split32_0222BA48 y6;
    Split32_0222BA48 y5;
    Split32_0222BA48 y4;
    Split32_0222BA48 y3;
    Split32_0222BA48 y2;
    Split32_0222BA48 y1;
    Split32_0222BA48 x7;
    Split32_0222BA48 x6;
    Split32_0222BA48 x5;
    Split32_0222BA48 x4;
    Split32_0222BA48 x3;
    Split32_0222BA48 x2;
    Split32_0222BA48 x1;
    s16 yy;

    st = data_02254440.b->dir;
    w1 = &data_02254440.b->area1;
    w2 = &data_02254440.b->area2;
    if (st == 2 && data_02254440.b->step == 0) {
        func_0204B934(1, w1->bar);
        func_0204A8E0(1, 0, 0, 0x20, 0x20, 0);
        data_02254440.b->dir = 0;
        data_02254440.b->flags = 0;
        return;
    }

    v3 = 0;
    v4 = 0;
    side = v3;
    switch (data_02254440.b->mode) {
    case 0:
        if (st == 1) {
            v1 = v0 = 0xb;
            side = 1;
            v2 = v0;
        } else if (st == 2) {
            v1 = v0 = 0xb;
            side = 2;
            v2 = v0;
        }
        break;
    case 1:
        if (st == 1) {
            v3 = 1;
            v1 = 0xb;
            side = v3;
            v2 = v1;
            v0 = 0xc;
        } else if (st == 2) {
            v3 = 2;
            v1 = 0xb;
            side = v3;
            v2 = v1;
            v0 = 0xc;
        }
        break;
    case 2:
        if (st == 1) {
            v4 = 1;
            v0 = 0xc;
            side = v4;
            v1 = v0;
            v2 = 0xb;
        } else if (st == 2) {
            v4 = 2;
            v0 = 0xc;
            side = v4;
            v1 = v0;
            v2 = 0xb;
        }
        break;
    case 3:
        v4 = 2;
        v0 = 0xc;
        side = v4;
        v1 = v0;
        v2 = 0xb;
        break;
    case 4:
        if (st == 1) {
            v1 = v0 = 0xc;
            v2 = v0;
            v3 = 1;
        } else if (st == 2) {
            v1 = v0 = 0xc;
            v2 = v0;
            v3 = 2;
        }
        break;
    case 5:
        if (st == 1) {
            v0 = 0xb;
            side = 1;
            v3 = side;
            v1 = v0;
            v2 = v0;
        } else if (st == 2) {
            v0 = 0xb;
            side = 2;
            v3 = side;
            v1 = v0;
            v2 = v0;
        }
        break;
    case 6:
        if (st == 1) {
            v4 = 1;
            v0 = 0xc;
            side = v4;
            v1 = v0;
            v2 = 0xb;
        } else {
            v4 = 2;
            v0 = 0xc;
            side = v4;
            v1 = v0;
            v2 = 0xb;
        }
        break;
    }

    if (st == 1 && data_02254440.b->step == 1) {
        func_0204B62C(1, 0, 0);
        if (!(data_02254440.b->flags & 1)) {
            w1->bar = func_0204A32C(1, -1, w1->hp);
            data_02254440.b->flags |= 1;
        }
        if (!(data_02254440.b->flags & 2)) {
            w2->bar = func_0204A32C(1, -1, w2->hp);
            data_02254440.b->flags |= 2;
        }
    }

    if (side != 0) {
        if (side == 1 && data_02254440.b->step == 1) {
            func_0204CBA0(v2 << 4, 0x10, w1->pal->data);
            y0.w = 0;
            x0.w = 0;
            y0.h.hi = -8;
            for (i = 0; i < 3; i++) {
                slot = data_02254440.b->slotA[i];
                if (slot == -1) {
                    continue;
                }
                u = &data_02254440.b->units[slot];
                if (u->slot == -1) {
                    continue;
                }
                for (j = 0; j < 5; j++) {
                    if (u->posMask == (0x10 >> j)) {
                        col = j;
                        break;
                    }
                }
                func_02059914(u->slot);
                if (data_02254440.b->mode == 1 || data_02254440.b->mode == 6) {
                    yy = data_022546E8[col][1] - 8;
                } else {
                    yy = data_022546E8[col][1];
                }
                func_02059940(u->slot, data_022546E8[col][0], yy);
                func_0205A134(0, u->slot, x0, y0, 7, 0);
                if (data_02254440.b->mode == 0 || data_02254440.b->mode == 5 || data_02254440.b->mode == 6 || data_02254440.b->mode == 2) {
                    func_0205A1D4(slot, 1);
                } else {
                    func_0205A1D4(slot, 0);
                }
            }
        }
        if (side == 1 && data_02254440.b->step == 8) {
            y1.w = 0;
            x1.w = 0;
            y1.h.hi = -8;
            for (i = 0; i < 3; i++) {
                slot = data_02254440.b->slotA[i];
                if (slot != -1 && func_0205A3F8(slot) != -1) {
                    func_0205A134(0, slot, x1, y1, 7, 0);
                    func_0205A1D4(slot, 1);
                }
            }
        }
        if (side == 2 && data_02254440.b->step == 0xf) {
            y2.w = 0;
            x2.w = 0;
            y2.h.hi = 8;
            for (i = 0; i < 3; i++) {
                slot = data_02254440.b->slotA[i];
                if (slot != -1 && func_0205A3F8(slot) != -1) {
                    func_0205A134(0, slot, x2, y2, 7, 0);
                }
            }
        }
        if (side == 2 && data_02254440.b->step == 7) {
            y3.w = 0;
            x3.w = 0;
            y3.h.hi = 8;
            for (i = 0; i < 3; i++) {
                slot = data_02254440.b->slotA[i];
                if (slot != -1 && func_0205A3F8(slot) != -1) {
                    func_0205A134(1, slot, x3, y3, 7, 1);
                }
            }
        }
        func_0204A8E0(1, 0, 9, 0x20, 0xf, 0);
        n = data_02254440.b->step;
        if (side == 1) {
            if (data_02254440.b->step > 0xe) {
                n = 0xe;
            }
        } else if (side == 2) {
            if (n >= 8) {
                n = n - 2;
            }
        }
        d.b0 = 1;
        d.h2 = w1->bar;
        d.h4 = v2;
        d.h6 = 0;
        if (data_02254440.b->mode == 1 || data_02254440.b->mode == 2 || data_02254440.b->mode == 6 || data_02254440.b->mode == 3) {
            d.h8 = 0x17 - n;
        } else {
            d.h8 = 0x18 - n;
        }
        d.hA = d.hC = 0;
        d.hE = 0x20;
        n = data_02254440.b->step;
        if (data_02254440.b->step > 6) {
            n = 6;
        }
        d.h10 = n;
        d.p14 = &w1->gfx->data;
        d.h18 = d.h1A = 0x20;
        func_0204A3A4(&d);
    }

    if (v4 != 0) {
        if (v4 == 1 && data_02254440.b->step == 8) {
            func_0204CBA0(v1 << 4, 0x10, w2->pal->data);
            y4.w = 0;
            x4.w = 0;
            y4.h.hi = -8;
            for (i = 3; i < 6; i++) {
                slot = data_02254440.b->slotA[i];
                if (slot == -1) {
                    continue;
                }
                u = &data_02254440.b->units[slot];
                if (u->slot == -1) {
                    continue;
                }
                for (j = 0; j < 5; j++) {
                    if (u->posMask == (0x10 >> j)) {
                        col = j;
                        break;
                    }
                }
                func_02059914(u->slot);
                func_02059940(u->slot, data_022546E8[col][0], data_022546E8[col][1]);
                func_0205A134(0, u->slot, x4, y4, 7, 0);
                func_0205A1D4(slot, 1);
            }
        }
        if (v4 == 2 && data_02254440.b->step == 0xf) {
            y5.w = 0;
            x5.w = 0;
            y5.h.hi = 8;
            for (i = 3; i < 6; i++) {
                slot = data_02254440.b->slotA[i];
                if (slot != -1 && func_0205A3F8(slot) != -1) {
                    func_0205A134(1, slot, x5, y5, 7, 0);
                }
            }
        }
        if (side == 1) {
            n = data_02254440.b->step - 8;
        } else if (side == 2) {
            n = data_02254440.b->step - 9;
        }
        n -= 3;
        if (n > 0) {
            d.b0 = 1;
            d.h2 = w2->bar;
            d.h4 = v1;
            d.h6 = 3;
            d.h8 = 0x17 - n;
            d.hA = d.hC = 0;
            d.hE = 0x1c;
            if (n > 4) {
                n = 4;
            }
            d.h10 = n;
            d.p14 = &w2->gfx->data;
            d.h18 = d.h1A = 0x20;
            func_0204A3A4(&d);
        }
    }

    if (v3 != 0) {
        if (v3 == 1 && (data_02254440.b->step == 2 || data_02254440.b->step == 0xf)) {
            func_0204CBA0(v0 << 4, 0x10, w1->pal->data);
            y6.w = 0;
            x6.w = 0;
            y6.h.hi = 8;
            for (i = 0; i < 6; i++) {
                slot = data_02254440.b->slotB[i];
                if (slot == -1) {
                    continue;
                }
                u = &data_02254440.b->units[slot];
                if (u->slot == -1) {
                    continue;
                }
                if (u->maxHp <= 0) {
                    continue;
                }
                for (j = 0; j < 5; j++) {
                    if (u->posMask == (0x10 >> j)) {
                        col = j;
                        break;
                    }
                }
                func_02059914(u->slot);
                func_02059940(u->slot, data_022546E8[col + 5][0], data_022546E8[col + 5][1]);
                func_0205A134(0, u->slot, x6, y6, 6, 1);
                func_0205A1D4(slot, data_02254440.b->mode == 4);
            }
        }
        if ((v3 == 2 && data_02254440.b->step == 7) || (v3 == 3 && data_02254440.b->step == 8)) {
            y7.w = 0;
            x7.w = 0;
            y7.h.hi = -8;
            for (i = 0; i < 6; i++) {
                slot = data_02254440.b->slotB[i];
                if (slot != -1 && func_0205A3F8(slot) != -1) {
                    func_0205A134(1, slot, x7, y7, 6, 0);
                }
            }
        }
        func_0204A8E0(1, 0, 0, 0x20, 7, 0);
        n = (s8)data_02254440.b->step;
        if (v3 == 1) {
            if (n >= 8) {
                n = 0x10 - n;
            }
        } else if (v3 == 2 || v3 == 3) {
            if (n >= 8) {
                n = 0xe - n;
            }
        }
        if (n >= 2) {
            d.b0 = 1;
            d.h2 = w1->bar;
            d.h4 = v0;
            d.h6 = 0;
            d.h8 = 0;
            d.hA = 0;
            d.hC = 6 - (n - 1);
            d.hE = 0x20;
            d.h10 = n - 1;
            d.p14 = &w1->gfx->data;
            d.h18 = d.h1A = 0x20;
            func_0204A3A4(&d);
        }
    }

    if (data_02254440.b->dir == 1) {
        data_02254440.b->step++;
        if (data_02254440.b->mode == 2 || data_02254440.b->mode == 6) {
            if (data_02254440.b->step < 0x10) {
                return;
            }
            data_02254440.b->step = 0xf;
            data_02254440.b->dir = 0;
            return;
        }
        if (data_02254440.b->step < 8) {
            return;
        }
        data_02254440.b->step = 7;
        data_02254440.b->dir = 0;
        return;
    }
    if (data_02254440.b->dir != 2) {
        return;
    }
    data_02254440.b->step--;
    if (data_02254440.b->mode != 2) {
        return;
    }
    if (data_02254440.b->step > 8) {
        return;
    }
    data_02254440.b->step = 7;
    data_02254440.b->dir = 0;
    func_0204B934(1, w2->bar);
    data_02254440.b->flags &= ~2;
}




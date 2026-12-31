#include "types.h"
#include "ov02_b.h"

typedef struct Word4_02243538 {
    u32 v;
} Word4_02243538;

typedef struct Unit02243538 {
    s8 slot;
    u8 posMask;
    u8 pad2[2];
    s32 uid;
    s32 species;
    u8 padC[8];
    s32 hp;
    s32 maxHp;
    u8 pad1C[0xD8 - 0x1C];
} Unit02243538;

typedef struct Turn02243538 {
    s8 unit;
    u8 pad1[7];
} Turn02243538;

typedef struct Btl02243538 {
    u8 pad0[0x2C70];
    Unit02243538 units[12];
    u8 pad3690[0x386C - 0x3690];
    s8 formation[6];
    u8 pad3872[6];
    Turn02243538 turns[200];
    u8 pad3EB8[0x485E - 0x3EB8];
    u8 u485E;
    u8 u485F;
    u8 pad4860[4];
    Split32 w4864;
    Split32 w4868;
    u16 h486C;
    u8 pad486E[0x5755 - 0x486E];
    u8 u5755;
    u8 pad5756[0x7042 - 0x5756];
    s8 s7042;
    u8 pad7043[0x710C - 0x7043];
    u32 u710C;
} Btl02243538;

typedef struct G02243538 {
    Btl02243538 *b;
    u8 pad4[0xA0 - 0x4];
    s16 hA0;
    u8 padA2[0x19C - 0xA2];
    s16 h19C[5][2];             /* 0x022545DC; the next object starts at 0x022545F0 */
} G02243538;

typedef struct Task02243538 {
    u8 pad0[0x1C];
    u8 state;
    u8 substate;
    u8 pad1E[2];
    u8 b20;
} Task02243538;

extern G02243538 data_02254440;
typedef struct Menu02256EC0 {
    u8 pad0[0x9E];
    s16 h9E;
} Menu02256EC0;

extern Menu02256EC0 data_02256EC0;
extern s16 data_022545DC[][2];
extern s16 data_022544E0[];
extern Split32 data_0218A870[4];

s32 func_02028D40(s32 a, s32 b);
void func_ov02_0222E1E0_b(s32 a, u8 idx, Split32 x, Split32 y, u16 c, u16 d);
s32 func_ov02_0222E248(u8 a);
void func_ov02_0222D55C(s8 a);
void func_ov02_0222D774(s32 a, s32 b);
void func_ov02_0222E15C(s32 a, Split32 x, Split32 y, u16 c, u16 d);
void func_02058B9C(u16 a, s16 b, s16 c, u16 d, s32 e, s32 f);
void func_02058EB8(s32 a);
void func_02058F78(s32 a, s32 b, Word4_02243538 p, Word4_02243538 q, u16 c, u16 d);
void func_ov02_0222CDF8(s32 a, u16 b);
void func_ov02_0222AA58(Turn02243538 *t);
s32 func_02055D18(s32 species);
void func_ov02_0222D58C(u8 a, s32 b);
void func_ov02_0222DCE0(u8 idx, s16 x, s16 y);
void func_021FE848(u16 col, s16 *x, s16 *y);
void func_ov02_02251444(void);

/* the turn list is a ring of 200 entries */
static inline u8 NextTurn02243538(u8 turn)
{
    turn++;
    if (turn >= 200) {
        turn = 0;
    }
    return turn;
}

void func_ov02_02243538(Task02243538 *work)
{
    Split32 x0;
    Split32 y0;
    Split32 y1;
    Word4_02243538 q;
    Split32 b;
    Split32 x1;
    Word4_02243538 p;
    Split32 a;
    s16 x;
    s16 y;
    Btl02243538 *battle;
    Unit02243538 *f;
    s8 idx;
    s8 cur;
    u8 t;
    s32 i;
    u8 cnt;
    s32 j;
    u8 start;
    u16 w;
    BOOL skip;
    u16 ofs;
    u8 n;
    s32 sp;

    switch (work->substate) {
    case 0:
        x0.w = y0.w = 0;
        y0.h.hi = 4;
        y = data_02256EC0.h9E;
        w = func_02028D40(data_02254440.hA0 - y, y0.h.hi);
        func_ov02_0222E1E0_b(0, data_02254440.b->u710C, x0, y0, w, 0);
        work->substate = 3;
        break;

    case 3:
        if (func_ov02_0222E248(0) != 1) {
            return;
        }
        start = work->b20;
        t = NextTurn02243538(start);
        for (i = 0; i < 200; i++) {
            idx = data_02254440.b->turns[t].unit;
            for (j = 3; j < 6; j++) {
                if (idx == data_02254440.b->formation[j]) {
                    break;
                }
            }
            if (j < 6 || (data_02254440.b->units[idx].hp <= 0 && data_02254440.b->units[idx].maxHp > 0)) {
                t = NextTurn02243538(t);
            } else {
                func_ov02_0222D55C(idx);
                func_ov02_0222D774(0, -0x10);
                a.w = 0;
                b.w = 0x80000;
                func_ov02_0222E15C(2, a, b, 0x16, 0);
                func_02058B9C(0x26, -0x60, 0xc0, 0xf, 0, 0x1d);
                func_02058EB8(0x1d);
                p.v = 0x80000;
                q.v = 0;
                func_02058F78(0, 0x1d, p, q, 0xc, 0);
                func_ov02_0222CDF8(0xe, 0);
                func_ov02_0222CDF8(0x2c, 0x14);
                data_02254440.b->s7042 = -1;
                work->b20 = t;
                break;
            }
        }
        if (t < start) {
            n = t + 200 - start;
        } else {
            n = t - start;
        }
        for (i = 0; i < n; i++) {
            func_ov02_0222AA58(&data_02254440.b->turns[start]);
            start = NextTurn02243538(start);
        }
        t++;
        if (t >= 200) {
            t = 0;
        }
        i = 4;
        do {
            func_ov02_0222E108(i);
            i--;
        } while (i >= 0);
        cnt = 0;
        ofs = 1;
        for (i = 0; i < 200; i++) {
            battle = data_02254440.b;
            for (j = 3; j < 6; j++) {
                if (data_02254440.b->turns[t].unit == data_02254440.b->formation[j]) {
                    break;
                }
            }
            if (j >= 6 && (data_02254440.b->units[data_02254440.b->turns[t].unit].hp > 0 ||
                           data_02254440.b->units[data_02254440.b->turns[t].unit].maxHp < 0)) {
                skip = 0;
                if (battle->u5755 == 1) {
                    sp = func_02055D18(data_02254440.b->units[data_02254440.b->turns[t].unit].species);
                    battle = data_02254440.b;
                    f = &battle->units[6];
                    j = 6;
                    do {
                        if (f->slot != -1 && f->species == sp) {
                            if (f->hp <= 0) {
                                skip = 1;
                            }
                            break;
                        }
                        j++;
                        f++;
                    } while (j <= 11);
                }
                if (!skip) {
                    x = data_022545DC[cnt][0];
                    y = data_022545DC[cnt][1];
                    func_ov02_0222D58C(cnt, battle->turns[t].unit);
                    func_ov02_0222DCE0(cnt, x, y);
                    y1.w = 0;
                    x1.w = 0;
                    y1.h.hi = 4;
                    w = func_02028D40(data_022544E0[cnt + 1] - y, y1.h.hi);
                    func_ov02_0222E1E0_b(0, cnt, x1, y1, w, ofs);
                    func_ov02_0222CDF8(0x2c, ofs + w);
                    ofs = ofs + ((u32)w >> 1);
                    cnt++;
                }
            }
            t = NextTurn02243538(t);
            if (cnt == 5) {
                break;
            }
        }
        for (;;) {
            battle = data_02254440.b;
            for (j = 3; j < 6; j++) {
                if (data_02254440.b->turns[work->b20].unit == data_02254440.b->formation[j]) {
                    break;
                }
            }
            if (j == 6 && (data_02254440.b->units[data_02254440.b->turns[work->b20].unit].hp > 0 ||
                           data_02254440.b->units[data_02254440.b->turns[work->b20].unit].maxHp < 0)) {
                break;
            }
            work->b20++;
        }
        cur = battle->turns[work->b20].unit;
        if (cur >= 6) {
            battle = data_02254440.b;
            f = &battle->units[6];
            if (battle->u5755 == 1) {
                for (i = 6; i <= 11; i++, f++) {
                    if (f->slot != -1 && func_02055D18(f->uid) == f->uid) {
                        for (j = 0; j < 5; j++) {
                            if (f->posMask & (0x10 >> j)) {
                                func_021FE848(j, &x, &y);
                                break;
                            }
                        }
                        break;
                    }
                }
            } else {
                for (i = 6; i <= 11; i++, f++) {
                    if (f->slot != -1 && f->slot == cur) {
                        for (j = 0; j < 5; j++) {
                            if (f->posMask & (0x10 >> j)) {
                                func_021FE848(j, &x, &y);
                                break;
                            }
                        }
                        break;
                    }
                }
            }
            data_02254440.b->w4868.w = 0;
            data_02254440.b->w4864.w = data_02254440.b->w4868.w;
            data_02254440.b->w4864.h.hi = x - 0x80;
            data_02254440.b->w4864.w -= data_0218A870[0].w;
            data_02254440.b->w4864.w /= 0x16;
            data_02254440.b->w4868.h.hi = y - 0x60;
            data_02254440.b->w4868.w -= data_0218A870[2].w;
            data_02254440.b->w4868.w /= 0x16;
            data_02254440.b->h486C = 0x16;
            data_02254440.b->u485E = 2;
            func_ov02_02251444();
        }
        work->substate = 4;
        break;

    case 4:
        if (func_ov02_0222E248(4) != 1) {
            return;
        }
        work->state = 2;
        work->substate = 0;
        break;
    }
}



#include "types.h"
#include "ov02_b.h"

/* Turn-order cards: removes the cards of fallen units, then closes the gaps. */

typedef struct Unit02243FB8 {
    s8 slot;
    u8 unk1[7];
    UnitCore core;
} Unit02243FB8;

typedef struct Turn02243FB8 {
    s8 unit;
    u8 pad1[7];
} Turn02243FB8;

typedef struct Btl02243FB8 {
    u8 pad0[0x2C70];
    Unit02243FB8 units[12];
    u8 pad3690[0x386C - 0x3690];
    s8 formation[6];
    u8 pad3872[6];
    Turn02243FB8 turns[200];
    u8 pad3EB8[0x5755 - 0x3EB8];
    u8 u5755;
    u8 pad5756[0x7110 - 0x5756];
    u8 u7110;
    u8 u7111;
    s8 cards[6]; /* 0x7112 */
} Btl02243FB8;

typedef struct G02243FB8 {
    Btl02243FB8 *b;
} G02243FB8;

typedef struct Task02243FB8 {
    u8 unk0[0x20];
    u8 b20;
} Task02243FB8;

typedef struct Menu02243FB8 {
    u8 unk0[0xAC];
    s16 x;
    s16 y;
} Menu02243FB8;

typedef struct SlotInfo02243FB8 {
    u8 unk0[2];
    s16 unk2;
} SlotInfo02243FB8;

extern G02243FB8 data_02254440;
extern Menu02243FB8 data_02254540;
extern s16 data_022545DC[][2];
extern s16 data_022544A4[];

void func_ov02_0222E1E0_b(s32 a, u8 idx, Split32 x, Split32 y, u16 c, u16 d);
void func_ov02_0222CDF8(s32 a, u16 b);
s32 func_ov02_0222E248(u8 a);
s32 func_ov02_0222D574(u8 i);
void func_ov02_0222D58C(u8 a, s32 b);
void func_ov02_0222DCE0(u8 idx, s16 x, s16 y);
SlotInfo02243FB8 *func_02059750_b(s8 slot);
void *func_02058E64(s32 obj);
s32 func_02055D18(s32 species);
s32 func_02028D40(s32 a, s32 b);

static inline Unit02243FB8 *GetUnit(s32 idx)
{
    return &data_02254440.b->units[idx];
}

void func_ov02_02243FB8(Task02243FB8 *task)
{
    Split32 x0;
    Split32 y0;
    Split32 y1;
    Split32 x1;
    u8 b;
    u16 w;
    s32 i;
    s32 j;
    s32 k;
    BOOL skip;
    BOOL flag;
    s16 y;
    Unit02243FB8 *f;
    u8 cnt;
    UnitCore *core;
    SlotInfo02243FB8 *info;
    s8 slot;
    u16 ofs;
    s16 x;
    s32 sp;
    BOOL moved;
    Btl02243FB8 *battle;

    switch (data_02254440.b->u7111) {
    case 0:
        x0.w = 0;
        y0.w = 0;
        x0.h.hi = -8;
        flag = FALSE;
        for (i = 0; i < 5; i++) {
            b = func_ov02_0222D574(i);
            slot = b;
            core = &GetUnit(b)->core;
            info = func_02059750_b(slot);
            if (b >= 6 && data_02254440.b->u5755 == 1) {
                for (k = 6, f = &data_02254440.b->units[6]; k <= 11; k++, f++) {
                    if (f->slot != -1) {
                        core = &f->core;
                        if (f->core.species == func_02055D18(f->core.species)) {
                            info = func_02059750_b(f->slot);
                            break;
                        }
                    }
                }
            }
            if (core->hp == 0 && info->unk2 == 0) {
                func_ov02_0222E1E0_b(0, i, x0, y0, 0x11, 0);
                flag = TRUE;
                data_02254440.b->cards[i] = -1;
            } else {
                data_02254440.b->cards[i] = slot;
            }
        }
        if (!flag) {
            data_02254440.b->u7110 = 0;
            data_02254440.b->u7111 = 0xff;
        } else {
            func_ov02_0222CDF8(0xe, 2);
        }
        data_02254440.b->u7111 = 1;
        break;

    case 1:
        flag = FALSE;
        for (i = 0; i < 5; i++) {
            if (func_ov02_0222E248(i) == 0) {
                flag = TRUE;
                break;
            }
        }
        if (flag) {
            return;
        }
        moved = FALSE;
        ofs = 0;
        for (cnt = 0; cnt < 5; cnt++) {
            if (data_02254440.b->cards[cnt] == -1 || moved == TRUE) {
                func_02058E64(cnt + 0x81);
                func_ov02_0222E108(cnt);
                b = 0;
                for (j = cnt + 1; j < 5; j++) {
                    if (data_02254440.b->cards[j] != -1) {
                        break;
                    }
                }
                if (j < 5) {
                    x = data_022545DC[j - 1][0];
                    y = data_022545DC[j - 1][1];
                    func_ov02_0222D58C(cnt, data_02254440.b->cards[j]);
                    func_ov02_0222DCE0(cnt, x, y);
                    data_02254440.b->cards[j] = -1;
                } else {
                    data_02254440.b->cards[j] = -1;
                    x = data_02254540.x;
                    y = data_02254540.y;
                    for (i = task->b20 + 1; i < 200; i++) {
                        battle = data_02254440.b;
                        for (j = 3; j < 6; j++) {
                            if (data_02254440.b->turns[i].unit == data_02254440.b->formation[j]) {
                                break;
                            }
                        }
                        if (j < 6) {
                            continue;
                        }
                        f = GetUnit(data_02254440.b->turns[i].unit);
                        if (f->core.hp > 0 || f->core.maxHp < 0) {
                            skip = FALSE;
                            if (f->slot >= 6 && battle->u5755 == 1) {
                                sp = func_02055D18(f->core.species);
                                for (j = 6, f = &data_02254440.b->units[6]; j <= 11; f++, j++) {
                                    if (f->slot != -1 && f->core.species == sp) {
                                        if (f->core.hp <= 0) {
                                            skip = TRUE;
                                        }
                                        break;
                                    }
                                }
                            }
                            if (!skip) {
                                if (b == cnt) {
                                    break;
                                }
                                b++;
                            }
                        }
                    }
                    func_ov02_0222D58C(cnt, data_02254440.b->turns[i].unit);
                    func_ov02_0222DCE0(cnt, x, y);
                }
                y1.w = 0;
                x1.w = 0;
                y1.h.hi = 4;
                w = func_02028D40(data_022544A4[cnt + 1] - y, y1.h.hi);
                func_ov02_0222E1E0_b(0, cnt, x1, y1, w, ofs);
                func_ov02_0222CDF8(0x2c, ofs + w);
                ofs = ofs + ((u32)w >> 1);
                moved = TRUE;
            }
        }
        data_02254440.b->u7111 = 2;
        break;

    case 2:
        if (func_ov02_0222E248(4) != 1) {
            return;
        }
        data_02254440.b->u7110 = 0;
        data_02254440.b->u7111 = 0xff;
        break;
    }
}
#include "types.h"
#include "ov02_b.h"

/* Turn-order cards: slides the old cards out, then builds the next five from the turn queue.
   Same data and loops as 0x02243FB8. */

typedef struct Unit02243C78 {
    s8 slot;
    u8 unk1[7];
    UnitCore core;
} Unit02243C78;

typedef struct Turn02243C78 {
    s8 unit;
    u8 pad1[7];
} Turn02243C78;

typedef struct Btl02243C78 {
    u8 pad0[0x2C70];
    Unit02243C78 units[12];
    u8 pad3690[0x386C - 0x3690];
    s8 formation[6];
    u8 pad3872[6];
    Turn02243C78 turns[200];
    u8 pad3EB8[0x5755 - 0x3EB8];
    u8 u5755;
    u8 pad5756[0x7110 - 0x5756];
    u8 u7110;
    u8 u7111;
} Btl02243C78;

typedef struct G02243C78 {
    Btl02243C78 *b;
} G02243C78;

typedef struct Task02243C78 {
    u8 unk0[0x20];
    u8 b20;
} Task02243C78;

typedef struct Menu02243C78 {
    u8 unk0[0xAC];
    s16 x;
    s16 y;
} Menu02243C78;

extern G02243C78 data_02254440;
extern Menu02243C78 data_02254540;
extern u16 data_02254498[];
void func_ov02_0222E1E0_b(s32 a, u8 idx, Split32 x, Split32 y, u16 c, u16 d);
void func_ov02_0222CDF8(s32 a, u16 b);
s32 func_ov02_0222E248(u8 a);
void func_ov02_0222AC3C(Task02243C78 *t);
void func_ov02_0222D58C(u8 a, s32 b);
void func_ov02_0222DCE0(u8 idx, s16 x, s16 y);
s32 func_02055D18(s32 species);
s32 func_02028D40(s32 a, s32 b);

static inline Unit02243C78 *GetUnit(s32 idx)
{
    return &data_02254440.b->units[idx];
}

void func_ov02_02243C78(Task02243C78 *task)
{
    Split32 x0;
    Split32 y0;
    Split32 y1;
    Split32 x1;
    u16 ofs;
    s32 n;
    u8 cnt;
    u8 t;
    s32 i;
    s32 j;
    s32 k;
    s32 sp;
    BOOL skip;
    u16 w;
    u16 v;
    Unit02243C78 *f;
    Btl02243C78 *battle;

    switch (data_02254440.b->u7111) {
    case 0:
        x0.w = 0;
        y0.w = 0;
        x0.h.hi = -8;
        v = 0;
        for (i = 0; i < 5; i++) {
            func_ov02_0222E1E0_b(0, i, x0, y0, 0x11, v);
            func_ov02_0222CDF8(0xE, v);
            v += 2;
        }
        data_02254440.b->u7111 = 1;
        break;

    case 1:
        if (func_ov02_0222E248(4) != 1) {
            return;
        }
        func_ov02_0222AC3C(task);
        for (i = 4; i >= 0; i--) {
            func_ov02_0222E108(i);
        }
        t = task->b20;
        cnt = 0;
        ofs = 0;
        for (n = 0; n < 200; n++) {
            t++;
            if (t >= 200) {
                t = 0;
            }
            battle = data_02254440.b;
            for (j = 3; j < 6; j++) {
                if (data_02254440.b->turns[t].unit == data_02254440.b->formation[j]) {
                    break;
                }
            }
            if (j < 6) {
                continue;
            }
            f = GetUnit(data_02254440.b->turns[t].unit);
            if (f->slot != -1 && (f->core.hp > 0 || f->core.maxHp < 0)) {
                skip = FALSE;
                if (f->slot >= 6 && battle->u5755 == 1) {
                    sp = func_02055D18(battle->units[data_02254440.b->turns[t].unit].core.species);
                    battle = data_02254440.b;
                    for (k = 6, f = &battle->units[6]; k <= 11; k++, f++) {
                        if (f->slot != -1 && f->core.species == sp) {
                            if (f->core.hp <= 0) {
                                skip = TRUE;
                            }
                            break;
                        }
                    }
                }
                if (!skip) {
                    func_ov02_0222D58C(cnt, battle->turns[t].unit);
                    func_ov02_0222DCE0(cnt, data_02254540.x, data_02254540.y);
                    y1.w = 0;
                    x1.w = 0;
                    y1.h.hi = 4;
                    w = func_02028D40(data_02254498[cnt + 1] - data_02254540.y, y1.h.hi);
                    func_ov02_0222E1E0_b(0, cnt, x1, y1, w, ofs);
                    func_ov02_0222CDF8(0x2C, ofs + w);
                    ofs = ofs + ((u32)w >> 1);
                    cnt++;
                }
            }
            if (cnt == 5) {
                break;
            }
        }
        data_02254440.b->u7111 = 2;
        break;

    case 2:
        if (func_ov02_0222E248(4) != 1) {
            return;
        }
        data_02254440.b->u7110 = 0;
        data_02254440.b->u7111 = 0xFF;
        break;
    }
}

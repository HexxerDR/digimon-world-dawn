#include "types.h"
#include "ov02_a.h"

static inline s32 BFlag(u8 m) { return (GetBattleFlags() & m) != 0; }

static inline s32 BNot(u8 m) { return (GetBattleFlags() & m) == 0; }

s32 *func_02032EA0(void);
s32 *func_02053E28(void);

/* 0x02229A48: assign fighter slot idx its slot number, uid and column mask, depending on battle mode flags */
s32 func_ov02_02229A48(u32 idx) {
    BattleFighter *unit = &g_Battle->fighters[idx];
    u8 mode = 0;
    s32 *p;
    s32 j;
    u8 n;

    if (idx <= 5) {
        if ((BFlag(0x40) || BFlag(8)) && idx <= 2) {
            mode = 1;
        } else if (BNot(0x40) && BNot(8)) {
            mode = 1;
        }
    } else {
        if (BFlag(0x40) && idx <= 8) {
            mode = 3;
        } else {
            mode = 2;
        }
    }
    if (mode == 1) {
        p = func_02032EA0();
        n = 0;
        for (j = 0; j < 10; j++, p++) {
            if (*p != 0) {
                if (idx == n) {
                    unit->slot = n;
                    unit->uid = *p;
                    if (j < 5) {
                        unit->posMask = 0x10 >> j;
                    } else {
                        unit->posMask = 4 >> (n - 3);
                    }
                    return 1;
                }
                n = n + 1;
            }
        }
    } else if (mode == 2) {
        n = 6;
        if (BNot(0x40)) {
            for (j = 0; j < 5; j++) {
                s32 v = g_Battle->unk4[j];
                if (v != -1 && v != 0xFFFF) {
                    if (idx == n) {
                        unit->slot = idx;
                        unit->uid = g_Battle->unk4[j];
                        unit->posMask = 0x10 >> j;
                        return 1;
                    }
                    n = n + 1;
                }
            }
        }
    } else if (mode == 3) {
        p = func_02053E28();
        n = 6;
        for (j = 0; j < 5; j++, p++) {
            if (*p != 0) {
                if (idx == n) {
                    unit->slot = n;
                    unit->uid = *p;
                    unit->posMask = 0x10 >> j;
                    return 1;
                }
                n = n + 1;
            }
        }
    }
    unit->slot = -1;
    return 0;
}

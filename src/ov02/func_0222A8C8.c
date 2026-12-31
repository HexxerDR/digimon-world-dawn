#include "types.h"
#include "ov02_a.h"

/* 0x0222A8C8: turn order. wait = 200000 / speed, with speeds compressed to at most 5:1 (see notes/code.md) */
void Battle_ComputeActionWait(s32 reset) {
    s32 max = 0;
    s32 i;
    s32 k;
    s32 min = 10000;
    s32 spd;
    BattleFighter *f;

    for (i = 0; i <= 11; i++) {
        BattleFighter *q = &g_Battle->fighters[i];
        if (q->slot != -1) {
            spd = q->core.stats[3][0] + q->core.stats[3][1] + q->core.stats[3][2];
            if (spd <= 0) {
                spd = 1;
            }
            if (spd < min) {
                min = spd;
            }
            if (max < spd) {
                max = spd;
            }
        }
    }
    f = g_Battle->fighters;
    if (min * 5 <= max) {
        k = min * 4000 / (max - min);
        for (i = 0; i <= 11; i++) {
            if (f->slot != -1) {
                s32 d;
                spd = f->core.stats[3][0] + f->core.stats[3][1] + f->core.stats[3][2];
                if (spd <= 0) {
                    spd = 1;
                }
                d = spd - min;
                f->core.wait = 200000 / (spd - (d - d * k / 1000));
                if (reset == 1) {
                    f->core.counter = f->core.wait;
                }
            }
            f++;
        }
    } else {
        for (i = 0; i <= 11; i++) {
            if (f->slot != -1) {
                spd = f->core.stats[3][0] + f->core.stats[3][1] + f->core.stats[3][2];
                if (spd <= 0) {
                    spd = 1;
                }
                f->core.wait = 200000 / spd;
                if (reset == 1) {
                    f->core.counter = f->core.wait;
                }
            }
            f++;
        }
    }
}

#include "types.h"
#include "ov02_a.h"

/* 0x022291E8: for one side, map each of the 5 columns to the living fighter standing there (-1 = none) */
void func_ov02_022291E8(s32 side, s8 *out) {
    s32 i;
    s32 j;
    for (i = 0; i < 5; i++) {
        out[i] = -1;
    }
    for (i = 0; i < 3; i++) {
        s8 idx = g_Battle->formation[side][i];
        if (idx != -1) {
            BattleFighter *f = &g_Battle->fighters[idx];
            if (f->core.hp > 0) {
                for (j = 0; j < 5; j++) {
                    if (f->posMask & (0x10 >> j)) {
                        out[j] = idx;
                        break;
                    }
                }
            }
        }
    }
}

#include "types.h"
#include "ov02_a.h"

/* 0x0222907C: reset the formation stat modifiers of one side, then apply the icons of each column */
void func_ov02_0222907C(s32 side) {
    s32 i;
    s32 j;
    s8 first = (side == 0) ? 0 : 6;
    for (i = 0; i < 6; i++) {
        if (g_Battle->fighters[first + i].slot != -1) {
            FighterCore *c = &g_Battle->fighters[first + i].core;
            for (j = 0; j <= 3; j++) {
                c->stats[j][2] = 0;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        s8 idx = g_Battle->formation[side][i];
        if (idx != -1) {
            BattleFighter *f = &g_Battle->fighters[idx];
            FighterCore *c = &f->core;
            for (j = 0; j < 5; j++) {
                if (f->posMask & (0x10 >> j)) {
                    u8 s = g_Battle->icons[j][0].id;
                    if (s != 0) {
                        c->stats[s - 1][2] += g_Battle->icons[j][0].unk1;
                    }
                    s = g_Battle->icons[j][1].id;
                    if (s != 0) {
                        c->stats[s - 1][2] += g_Battle->icons[j][1].unk1;
                    }
                    break;
                }
            }
        }
    }
}

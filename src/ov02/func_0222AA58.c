#include "types.h"
#include "ov02_a.h"

static inline BOOL IsLocalBattle(void) {
    return (GetBattleFlags() & 0x40) ? FALSE : TRUE;
}

/* 0x0222AA58: pick the next fighter to act (lowest counter; ties broken by bumping the others) */
void func_ov02_0222AA58(TurnEntry *out) {
    s8 order[12];
    s32 i;
    u32 min = 0xFFFFFFFF;
    u8 best;
    u32 cnt;

    if (IsLocalBattle()) {
        for (i = 0; i < 12; i++) {
            order[i] = i;
        }
    } else if (g_Battle->linkChild == 0) {
        for (i = 0; i < 12; i++) {
            order[i] = i;
        }
    } else {
        for (i = 6; i < 12; i++) {
            order[i - 6] = i;
        }
        for (i = 0; i <= 5; i++) {
            order[i + 6] = i;
        }
    }
    for (i = 0; i < 12; i++) {
        if (g_Battle->fighters[order[i]].slot != -1) {
            FighterCore *c = &g_Battle->fighters[order[i]].core;
            if (i < 6 || c->hp != 0) {
                if ((u32)c->counter < min) {
                    min = c->counter;
                    best = order[i];
                }
            }
        }
    }
restart:
    cnt = 0;
    for (i = 0; i < 12; i++) {
        if (g_Battle->fighters[order[i]].slot != -1) {
            FighterCore *c = &g_Battle->fighters[order[i]].core;
            if (c->counter == min) {
                if (best != order[i]) {
                    c->counter++;
                }
                cnt++;
            }
        }
        if (cnt > 1) {
            goto restart;
        }
    }
    out->fighter = best;
    out->time = min;
    {
        FighterCore *c = &g_Battle->fighters[best].core;
        c->counter += c->wait;
    }
}

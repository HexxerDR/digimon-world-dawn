#include "types.h"
#include "ov02_a.h"

/* 0x02228C7C: next value from the 30-entry battle random table, modulo n */
s32 BattleRand(s32 n) {
    s32 r = g_Battle->randTbl[g_Battle->randIdx++] % n;
    if (g_Battle->randIdx >= 30) {
        g_Battle->randIdx = 0;
    }
    return r;
}

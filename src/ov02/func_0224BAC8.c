#include "types.h"
#include "ov02_b.h"

/* 0x0224BAC8: escape check. Average SPD (base+mod1) of living enemies vs the escaper's SPD;
   success if BattleRand(106) < Flee + (avg < mine ? 75 : 50). */
BOOL Battle_TryEscape(Battle *battle, s32 idx) {
    u8 count;
    u16 spd;
    s32 i;
    BattleUnit *unit;
    u16 mine;
    s32 flee;
    count = 0;
    spd = 0;
    unit = &battle->units[6];
    for (i = 6; i <= 11; i++, unit++) {
        if (unit->unk0 != -1 && unit->core.hp > 0) {
            count++;
            spd += unit->core.stats[3][0] + unit->core.stats[3][1];
        }
    }
    spd /= count;
    unit = &battle->units[idx];
    mine = unit->core.stats[3][0] + unit->core.stats[3][1] + unit->core.stats[3][2];
    flee = func_0205547C(0, unit->unk4);
    if (spd < mine) {
        if (BattleRand(106) < flee + 75) {
            return TRUE;
        }
    } else {
        if (BattleRand(106) < flee + 50) {
            return TRUE;
        }
    }
    return FALSE;
}
// @sym Battle_TryEscape

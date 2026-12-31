#include "types.h"
#include "ov02_b.h"

/* 0x0224B5C8: adds every defeated enemy's EXP x (100 + best LuckyMedal in the party) / 100 to battle->expGain
   and returns the total. */
s32 Battle_ComputeExpReward(Battle *battle) {
    s32 i;
    s32 best = 0;
    BattleUnit *unit;
    s32 mult = 100;
    s32 s;
    s32 total;
    unit = battle->units;
    for (i = 0; i <= 5; i++, unit++) {
        if (unit->unk0 != -1) {
            s16 v = func_0205556C(0, unit->unk4);
            if (best < v) {
                best = v;
            }
        }
    }
    mult += best;
    unit = &battle->units[6];
    for (i = 0; i < 6; i++, unit++) {
        if (unit->unk0 != -1 && unit->core.hp <= 0) {
            EnemyData *data = func_02032C38(unit->core.species);
            for (s = 0; s < 8; s++) {
                battle->expGain[s] += data->exp[s] * mult / 100;
            }
        }
    }
    total = 0;
    for (s = 0; s < 8; s++) {
        total += battle->expGain[s];
    }
    return total;
}
// @sym Battle_ComputeExpReward

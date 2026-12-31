#include "types.h"
#include "ov02_b.h"

/* 0x0224C3F8: pick one of 1-3 candidate units with a uniform roll; returns that unit's byte +1. */
u8 AI_PickTargetByRoll(Battle *battle, s32 n, s8 *cands) {
    BattleUnit *unit;
    u16 roll = Rand(98) + 1;
    if (n == 1) {
        unit = &battle->units[cands[0]];
    } else if (n == 2) {
        if (roll <= 50) {
            unit = &battle->units[cands[0]];
        } else {
            unit = &battle->units[cands[1]];
        }
    } else {
        roll = Rand(98) + 1;
        if (roll <= 33) {
            unit = &battle->units[cands[0]];
        } else if (roll <= 66) {
            unit = &battle->units[cands[1]];
        } else {
            unit = &battle->units[cands[2]];
        }
    }
    return unit->unk1;
}
// @sym AI_PickTargetByRoll

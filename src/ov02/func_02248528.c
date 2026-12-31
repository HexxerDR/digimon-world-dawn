#include "types.h"
#include "ov02_b.h"

/* 0x02248528: ailment turn override. Confusion (1) acts if friendship-25 > BattleRand(101),
   paralysis (3) if 20 > BattleRand(101), sleep (4) never; returns the override command or 0. */
s32 Battle_StatusActionOverride(Battle *battle, s32 idx) {
    BattleUnit *unit = &battle->units[idx];
    s32 cmd;
    s32 chance = unit->core.friendship;
    switch (unit->core.ailment) {
    case 1:
        chance -= 25;
        cmd = 0xFFFA;
        break;
    case 3:
        chance = 20;
        cmd = 0xFFFB;
        break;
    case 4:
        chance = 0;
        cmd = 0xFFFC;
        break;
    case 0:
    case 2:
    default:
        cmd = 0;
        break;
    }
    if (cmd != 0) {
        if (chance <= 0 || !Battle_Chance(chance)) {
            return cmd;
        }
    }
    return 0;
}
// @sym Battle_StatusActionOverride

#include "types.h"
#include "ov02_b.h"

/* 0x022484DC: count down the unit's ailment; returns the ailment id when it wears off, else 0xFF. */
u8 Battle_TickAilment(Battle *battle, s32 idx) {
    BattleUnit *unit = &battle->units[idx];
    u8 ailment = unit->core.ailment;
    if (ailment != 0xFF) {
        if (unit->core.ailmentTurns == 0) {
            unit->core.ailment = 0xFF;
            unit->core.unk5A = 0;
            return ailment;
        }
        unit->core.ailmentTurns--;
    }
    return 0xFF;
}
// @sym Battle_TickAilment

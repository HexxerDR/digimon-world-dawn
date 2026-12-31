#include "types.h"
#include "ov02_b.h"

/* 0x022483E0: count down the unit's buff; when it expires clear it and its stat modifier (mod1).
   Buff ids 0..11 -> stats[id/2]; 0x18/0x19 -> resistances 1..7; 0x1A -> none. For a multi-unit enemy group
   (lead species only) it loops 6 times but never advances the pointer (as in the ROM). Returns the expired id
   or 0xFF. */
u8 Battle_TickBuff(Battle *battle, s32 idx) {
    u8 buff;
    UnitCore *core;
    BattleUnit *unit;
    s32 i;
    s32 n;
    s32 k;

    unit = &battle->units[idx];
    core = &unit->core;
    buff = core->buff;
    if (buff != 0xFF) {
        if (core->buffTurns == 0) {
            if (func_02055CA0(core->species) >= 2) {
                if (core->species == func_02055D18(core->species)) {
                    unit = &battle->units[6];
                    n = 6;
                } else {
                    return 0xFF;
                }
            } else {
                n = 1;
            }
            for (i = 0; i < n; i++) {
                core = &unit->core;
                core->buff = 0xFF;
                if (buff == 0x18 || buff == 0x19) {
                    for (k = 7; k < 14; k++) {
                        core->stats[k][1] = 0;
                    }
                } else if (buff != 0x1A) {
                    core->stats[buff / 2][1] = 0;
                }
            }
            return buff;
        }
        core->buffTurns--;
    }
    return 0xFF;
}
// @sym Battle_TickBuff

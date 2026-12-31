#include "types.h"
#include "ov02_b.h"

/* 0x0224B520: add `delta` to a unit's MP if it is above 0, clamped to [0, maxMp]; returns the new MP.
   For an enemy while battle+0x5755 == 1 the change goes to the first enemy whose species matches
   func_02055D18(species). */
s32 func_ov02_0224B520(Battle *battle, s32 idx, s32 delta) {
    BattleUnit *unit = &battle->units[idx];
    UnitCore *core = &unit->core;
    if (idx >= 6 && battle->unk5755 == 1) {
        s32 i;
        BattleUnit *p;
        p = &battle->units[6];
        for (i = 6; i <= 11; i++, p++) {
            if (p->unk0 != -1 && p->core.species == func_02055D18(core->species)) {
                break;
            }
        }
        core = &p->core;
    }
    if (core->mp > 0) {
        core->mp += delta;
        if (core->mp < 0) {
            core->mp = 0;
        }
        if (core->maxMp < core->mp) {
            core->mp = core->maxMp;
        }
    }
    return core->mp;
}

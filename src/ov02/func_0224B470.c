#include "types.h"
#include "ov02_b.h"

/* 0x0224B470: add `delta` to a unit's HP; at 0 HP the ailment byte is set to 2. Clamped to maxHp.
   Same enemy redirection as 0x0224B520. Returns the new HP. */
s32 func_ov02_0224B470(Battle *battle, s32 idx, s32 delta) {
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
    core->hp += delta;
    if (core->hp <= 0) {
        core->hp = 0;
        core->ailment = 2;
    }
    if (core->maxHp < core->hp) {
        core->hp = core->maxHp;
    }
    return core->hp;
}

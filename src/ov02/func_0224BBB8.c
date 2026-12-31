#include "types.h"
#include "ov02_b.h"

/* 0x0224BBB8: TRUE if any of the unit's 4 traits has effect type `type`. */
BOOL Battle_UnitHasTrait(Battle *battle, s32 idx, s32 type) {
    s32 i;
    for (i = 0; i < 4; i++) {
        s16 trait = battle->units[idx].core.traits[i];
        if (trait != -1 && type == GetTraitType(trait)) {
            return TRUE;
        }
    }
    return FALSE;
}
// @sym Battle_UnitHasTrait

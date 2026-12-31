#include "types.h"
#include "ov02_b.h"

/* 0x0224BC78: damage reduction from the element's Aura trait (0x24-0x2A) plus trait 0x2B. */
s32 Battle_ElementTraitReduction(Battle *battle, s32 idx, s32 element, s32 dmg) {
    s32 type;
    switch (element) {
    case 1:
        type = 0x24;
        break;
    case 0:
        type = 0x25;
        break;
    case 5:
        type = 0x26;
        break;
    case 2:
        type = 0x27;
        break;
    case 7:
        type = 0x28;
        break;
    case 6:
        type = 0x29;
        break;
    case 4:
        type = 0x2A;
        break;
    default:
        return 0;
    }
    return SumTraitEffect(type, dmg, battle->units[idx].core.traits) +
           SumTraitEffect(0x2B, dmg, battle->units[idx].core.traits);
}
// @sym Battle_ElementTraitReduction

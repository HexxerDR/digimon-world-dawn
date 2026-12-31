#include "types.h"
#include "ov02_b.h"

/* 0x0224BC0C: MP cost reduced by trait 0x1B, floored at 0. */
s16 Battle_MpCostAfterTraits(Battle *battle, s32 idx, s16 cost) {
    cost = (s16)(cost - SumTraitEffect(0x1B, cost, battle->units[idx].core.traits));
    if (cost < 0) {
        cost = 0;
    }
    return cost;
}
// @sym Battle_MpCostAfterTraits

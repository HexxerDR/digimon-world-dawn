#include "types.h"
#include "ov02_b.h"

u8 func_ov02_0224BC48(Battle *battle, s32 idx, u8 value) {
    return value + SumTraitEffect(0x1C, value, battle->units[idx].core.traits);
}

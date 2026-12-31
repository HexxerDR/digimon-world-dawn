#include "types.h"
#include "ov02_a.h"

/* 0x0222D574 */
s32 BattleUnit_GetByte1(s32 idx) {
    BattleUnit *unit = &g_BattleUnits[idx];
    return unit->byte1;
}

#include "types.h"
#include "ov02_a.h"

/* 0x0222E26C */
void func_ov02_0222E26C(s32 idx, s16 x, s16 y) {
    BattleUnit *unit = &g_BattleUnits[idx];
    func_02058FFC(unit->byte5, x, y);
}

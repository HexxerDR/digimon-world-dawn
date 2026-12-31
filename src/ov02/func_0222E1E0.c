#include "types.h"
#include "ov02_a.h"

/* 0x0222E1E0 (function index splits it at 0x0222E1E4 because of the arg-spill push) */
void func_ov02_0222E1E0(s32 mode, s32 idx, Vec2i v, u16 a, u16 b) {
    BattleUnit *unit = &g_BattleUnits[idx];
    unit->unk218 = v.x;
    unit->unk21C = v.y;
    unit->unk1CC = a;
    unit->unk1CE = b;
    g_BattleUnits[idx].flags |= 2;
    if (mode == 1) {
        unit->flags |= 4;
    }
}

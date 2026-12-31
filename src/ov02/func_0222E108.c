#include "types.h"
#include "ov02_a.h"

/* 0x0222E108 */
void func_ov02_0222E108(s32 idx) {
    BattleUnit *unit = &g_BattleUnits[idx];
    if (!(g_BattleUnits[idx].flags & 1)) {
        return;
    }
    func_02058DCC(unit->byte7);
    func_02058DCC(unit->byte6);
    func_02058DCC(unit->byte5);
    func_0203D1C0(unit->unk8);
    unit->flags &= ~1;
}

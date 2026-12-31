#include "types.h"
#include "ov02_a.h"

/* 0x0222E09C: unit0 version of 0x0222E108 */
void func_ov02_0222E09C(void) {
    BattleUnit *unit = &g_Ov02State.unit0;
    if (!(g_Ov02State.unit0.flags & 1)) {
        return;
    }
    func_02058DCC(4);
    func_02058DCC(unit->byte7);
    func_02058DCC(unit->byte6);
    func_02058DCC(unit->byte5);
    func_0203D174(unit->unk8);
    func_02059860(unit);
    unit->byte5 = 0xFF;
    unit->byte6 = 0xFF;
    unit->flags &= ~1;
}

#include "types.h"
#include "ov02_a.h"

/* 0x0222D4D8. The unit pointer must be built from a byte offset ((i - 1) * 0x220): array indexing gives mla,
   the byte form lets CW strength-reduce i * 0x220 like the original. */
void func_ov02_0222D4D8(void) {
    s32 i;
    BattleUnit *unit;
    func_02059724();
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            unit = &g_Ov02State.unit0;
        } else if (i < 6) {
            unit = (BattleUnit *)((u8 *)g_BattleUnits + (i - 1) * 0x220);
        }
        if (i > 0) {
            func_0205335C(&unit->obj84);
            func_0205335C(&unit->obj128);
        }
        if (i == 0) {
            func_02051BC4(&unit->obj0C[0]);
            func_02051BC4(&unit->obj0C[1]);
            func_02051BC4(&unit->obj0C[2]);
        }
    }
}

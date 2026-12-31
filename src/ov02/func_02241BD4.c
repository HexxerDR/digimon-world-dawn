#include "types.h"
#include "ov02_b.h"

/* Returns TRUE when none of the 3 units listed at battle+0x386C is present and alive. */
BOOL func_ov02_02241BD4(void) {
    BattleUnit *units = g_Battle->units;
    s32 i;
    for (i = 0; i < 3; i++) {
        s32 idx = g_Battle->unk386C[i];
        if (idx != -1) {
            if (units[idx].unk0 != -1 && units[idx].core.hp > 0) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

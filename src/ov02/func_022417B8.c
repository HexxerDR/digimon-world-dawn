#include "types.h"
#include "ov02_b.h"

void func_ov02_022417B8(void) {
    s32 i;
    BattleSlot4 *p = g_Battle->unk6F66;
    for (i = 0; i < 6; i++, p++) {
        if (p->id != -1 && func_0204CF78(p->unk1) == 0) {
            func_0204D030(g_Battle->unk575A);
            func_02058EB8(p->id + 0x90);
            p->id = -1;
        }
    }
}

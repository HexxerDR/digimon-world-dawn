#include "types.h"
#include "ov02_b.h"

void func_ov02_02241738(void) {
    s32 i;
    BattleSlot4 *p = g_Battle->unk6F4E;
    for (i = 0; i < 6; i++, p++) {
        if (p->id != -1 && p->timer != 0) {
            if (--p->timer == 0) {
                func_0204D030(p->unk1);
                func_021FD258(p->id, 0);
                func_02058F10(p->id + 0x90);
                p->id = -1;
            }
        }
    }
}

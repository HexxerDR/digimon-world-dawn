#include "types.h"
#include "ov02_a.h"

/* 0x0222F240 */
void func_ov02_0222F240(void) {
    s32 i;
    for (i = 2; i >= 0; i--) {
        BattlePanel *panel = &g_Battle->panels[i];
        if (panel->flags & 2) {
            func_02058DCC(panel->unk4);
            func_02058DCC(panel->unk8);
            func_02051BC4(&panel->objs[0]);
            panel->flags &= ~2;
        }
    }
    func_0204A984(3, 0xF, 2, 0x11, 0xC, 0);
    g_Battle->unk4E8C = 0;
}

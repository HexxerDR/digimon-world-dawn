#include "types.h"
#include "ov02_a.h"

/* 0x0222EA80 */
void func_ov02_0222EA80(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        BattlePanel *panel = &g_Battle->panels[i];
        if (panel->flags & 1) {
            func_02051BC4(&panel->objs[1]);
            func_02051BC4(&panel->objs[2]);
            func_02051BC4(&panel->objs[3]);
            func_0205335C(&panel->obj150);
            func_0205335C(&panel->objAC);
        }
    }
}

#include "types.h"
#include "ov02_a.h"

void func_ov02_0222ED10(void *obj, u16 a, u16 b);

/* 0x0222EAEC: refresh the three status panels (HP/MP numbers or slide-in position) */
void func_ov02_0222EAEC(void) {
    s32 i;
    BattlePanel *panel = g_Battle->panels;
    for (i = 0; i < 3; i++) {
        if (panel->flags & 2) {
            BattleSlotInfo *info = func_02059750(panel->slot);
            u8 *party = GetPartyDigimon(info->unk14);
            if (info->unk10 == 0xFF || info->unk10 == 5 || info->unk10 == 2) {
                func_020590CC(panel->unk8, party[0x1A]);
            } else {
                func_020590CC(panel->unk8, info->unk10 + 9);
            }
            if (func_02059778(panel->slot) == 1) {
                panel->objAC.unk8 = info->unk4;
                func_0205353C(&panel->objAC);
                panel->obj150.unk8 = info->unkA;
                func_0205353C(&panel->obj150);
                func_ov02_0222ED10(&panel->objs[1], info->unk4, info->unk6);
                func_02052474((panel->x + 8) / 8, (panel->y + 0x20) / 8, &panel->objs[1]);
                func_ov02_0222ED10(&panel->objs[2], info->unkA, info->unkC);
                func_02052474((panel->x + 0x40) / 8, (panel->y + 0x20) / 8, &panel->objs[2]);
            } else {
                func_02053444(&panel->objAC, panel->x + 0x10, panel->y + 0x18);
                func_02053444(&panel->obj150, panel->x + 0x48, panel->y + 0x18);
            }
        }
        panel++;
    }
}

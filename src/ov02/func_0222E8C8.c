#include "types.h"
#include "ov02_a.h"

void func_ov02_0222EC78(BattlePanel *panel);

/* 0x0222E8C8: create the status panels for the player side's front row */
void func_ov02_0222E8C8(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        BattlePanel *panel;
        u8 *info;
        if (g_Battle->formation[0][i] == -1) {
            return;
        }
        panel = &g_Battle->panels[i];
        info = func_0204F2C8(4);
        panel->objs[1].unk4 = 3;
        panel->objs[1].unk6 = 0;
        panel->objs[1].unkA = 0xFFFF;
        panel->objs[1].unkC = 4;
        panel->objs[1].unk12 = (*(u16 *)(info + 0xE) * 9 + 8) / 8;
        panel->objs[1].unk14 = 1;
        panel->objs[1].unk20 = -1;
        panel->objs[1].unk1C = -1;
        panel->objs[1].unk24 = panel->objs[1].unk26 = 0;
        panel->objs[1].unk0 = 3;
        func_02051330(&panel->objs[1]);
        panel->objs[2].unk4 = 3;
        panel->objs[2].unk6 = 0;
        panel->objs[2].unkA = 0xFFFF;
        panel->objs[2].unkC = 4;
        panel->objs[2].unk12 = (*(u16 *)(info + 0xE) * 9 + 8) / 8;
        panel->objs[2].unk14 = 1;
        panel->objs[2].unk20 = -1;
        panel->objs[2].unk1C = -1;
        panel->objs[2].unk24 = panel->objs[2].unk26 = 0;
        panel->objs[2].unk0 = 3;
        func_02051330(&panel->objs[2]);
        info = func_0204F2C8(5);
        panel->objs[3].unk4 = 3;
        panel->objs[3].unk6 = 0;
        panel->objs[3].unkA = 0xFFFF;
        panel->objs[3].unkC = 5;
        panel->objs[3].unk12 = (*(u16 *)(info + 0xE) * 2 + 8) / 8;
        panel->objs[3].unk14 = 1;
        panel->objs[3].unk20 = -1;
        panel->objs[3].unk1C = -1;
        panel->objs[3].unk24 = panel->objs[3].unk26 = 0;
        panel->objs[3].unk0 = 3;
        func_02051330(&panel->objs[3]);
        func_ov02_0222EC78(panel);
        panel->flags |= 1;
    }
}

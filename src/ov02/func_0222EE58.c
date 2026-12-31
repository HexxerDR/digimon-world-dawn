#include "types.h"
#include "ov02_a.h"

extern u8 data_02254710[];
void func_ov02_0222CB8C(void *src, Obj28 *dst);
void func_ov02_0222ED10(void *obj, u16 a, u16 b);
u16 *func_0203D76C(s32 uid);

/* 0x0222EE58: build the (up to three) player status panels from the front formation row */
void func_ov02_0222EE58(void) {
    s32 slot;
    BattlePanel *panel;
    BattleFighter *fighter;
    BattleSlotInfo *info;
    u16 buf[10];
    s32 i;

    if (g_Battle->unk4E8C == 1) {
        for (i = 2; i >= 0; i--) {
            panel = &g_Battle->panels[i];
            if (panel->flags & 2) {
                panel->flags &= ~2;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        slot = g_Battle->formation[0][i];
        if (slot == -1) {
            break;
        }
        panel = &g_Battle->panels[i];
        if ((panel->flags & 2) == 0) {
            fighter = &g_Battle->fighters[slot];
            info = func_02059750(slot);
            panel->slot = slot;
            panel->x = 0x80;
            panel->y = i * 0x20 + 8;
            if (g_Battle->unk4E8C == 0) {
                panel->unk4 = i + 0x95;
                func_02058B9C(0x1ED, panel->x, panel->y, 9, 0, panel->unk4);
                func_02059024(panel->unk4, 1);
                func_02058EB8(panel->unk4);
                func_ov02_0222CB8C(data_02254710, &panel->objs[0]);
                func_02051330(&panel->objs[0]);
                func_02052A0C(&panel->objs[0], func_0203D76C(fighter->uid), 0, 0x270F);
                func_02052474(panel->x / 8, (panel->y + 8) / 8, &panel->objs[0]);
                panel->unk8 = i + 0x98;
                func_02058B9C(0x93, panel->x + 0x48, panel->y + 0x18, 9, 0, panel->unk8);
                func_02059024(panel->unk8, 1);
                func_02058EB8(panel->unk8);
                {
                    u8 *d = GetPartyDigimon(info->unk14);
                    if (info->unk10 == 0xFF || info->unk10 == 5) {
                        func_020590CC(panel->unk8, d[0x1A]);
                    } else {
                        func_020590CC(panel->unk8, info->unk10 + 9);
                    }
                }
                func_02051330(&panel->objs[3]);
                func_0203D86C(info->level, 2, buf, 0);
                func_02052E94(&panel->objs[3], buf);
                func_02052474((panel->x + 0x60) / 8, (panel->y + 0x10) / 8, &panel->objs[3]);
            }
            panel->objAC.unk8 = info->unk4;
            panel->objAC.unkC = info->unk6;
            panel->objAC.unk10 = info->unk6;
            panel->objAC.x = panel->x + 0x10;
            panel->objAC.y = panel->y + 0x18;
            func_0205353C(&panel->objAC);
            func_02051330(&panel->objs[1]);
            func_ov02_0222ED10(&panel->objs[1], info->unk4, info->unk6);
            func_02052474((panel->x + 8) / 8, (panel->y + 0x20) / 8, &panel->objs[1]);
            panel->obj150.unk8 = info->unkA;
            panel->obj150.unkC = info->unkC;
            panel->obj150.unk10 = info->unkC;
            panel->obj150.x = panel->x + 0x48;
            panel->obj150.y = panel->y + 0x18;
            func_0205353C(&panel->obj150);
            func_02051330(&panel->objs[2]);
            func_ov02_0222ED10(&panel->objs[2], info->unkA, info->unkC);
            func_02052474((panel->x + 0x40) / 8, (panel->y + 0x20) / 8, &panel->objs[2]);
            panel->flags = 2;
        }
    }
    g_Battle->unk4E8C = 1;
}

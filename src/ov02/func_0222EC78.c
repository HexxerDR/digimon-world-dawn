#include "types.h"
#include "ov02_a.h"

/* 0x0222EC78: init the two ObjA4 sprites of a panel. */
void func_ov02_0222EC78(BattlePanel *panel) {
    ObjA4 *obj;
    panel->objAC.unk0 = 0;
    panel->objAC.unk1 = 4;
    panel->objAC.unk2 = 0xFFFF;
    panel->objAC.unk4 = 1;
    panel->objAC.unk6 = 4;
    panel->objAC.unk8 = panel->objAC.unkC = 0;
    panel->objAC.unk5 = 0;
    panel->objAC.unk10 = 1;
    panel->objAC.unk14 = panel->objAC.unk16 = 0;
    func_02052F98(&panel->objAC);
    obj = &panel->obj150;
    obj->unk0 = 1;
    obj->unk1 = 4;
    obj->unk2 = 0xFFFF;
    obj->unk4 = 1;
    obj->unk6 = 4;
    obj->unk8 = obj->unkC = 0;
    obj->unk5 = 0;
    obj->unk10 = 1;
    obj->unk14 = obj->unk16 = 0;
    func_02052F98(obj);
}

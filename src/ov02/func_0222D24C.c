#include "types.h"
#include "ov02_a.h"

/* 0x0222D24C: reset the six battle units' display objects (unit 0 also gets its three Obj28 labels) */
void func_0205967C(void);
void func_ov02_0222D24C(void) {
    s32 i;
    BattleUnit *unit;
    ObjA4 *o;
    u8 *info;

    func_0205967C();
    for (i = 0; i < 6; i++) {
        if (i == 0) {
            unit = &g_Ov02State.unit0;
        } else if (i < 6) {
            unit = (BattleUnit *)((u8 *)g_BattleUnits + (i - 1) * 0x220);
        }
        unit->flags = 0;
        if (i > 0) {
            unit->obj84.unk0 = 0;
            unit->obj84.unk1 = 4;
            unit->obj84.unk2 = 0xFFFF;
            unit->obj84.unk4 = 1;
            unit->obj84.unk6 = 4;
            unit->obj84.unk5 = unit->obj84.unk8 = unit->obj84.unkC = 0;
            unit->obj84.unk10 = 1;
            unit->obj84.unk14 = unit->obj84.unk16 = 0;
            if (i == 0 || i >= 6) {
                func_02052EC8(&unit->obj84);
            } else {
                func_02052F98(&unit->obj84);
            }
            o = &unit->obj128;
            o->unk0 = 1;
            o->unk1 = 4;
            o->unk2 = 0xFFFF;
            o->unk4 = 1;
            o->unk6 = 4;
            o->unk5 = o->unk8 = o->unkC = 0;
            o->unk10 = 1;
            o->unk14 = o->unk16 = 0;
            if (i == 0 || i >= 6) {
                func_02052EC8(o);
            } else {
                func_02052F98(o);
            }
        }
        if (i == 0) {
            info = func_0204F2C8(4);
            unit->obj0C[0].unk4 = 4;
            unit->obj0C[0].unk6 = 0;
            unit->obj0C[0].unkA = 0xFFFF;
            unit->obj0C[0].unkC = 4;
            unit->obj0C[0].unk12 = (*(u16 *)(info + 0xE) * 10 + 8) / 8;
            unit->obj0C[0].unk14 = 1;
            unit->obj0C[0].unk1C = unit->obj0C[0].unk20 = -1;
            unit->obj0C[0].unk24 = unit->obj0C[0].unk26 = 0;
            unit->obj0C[0].unk0 = 2;
            func_02051330(&unit->obj0C[0]);
            unit->obj0C[1].unk4 = 4;
            unit->obj0C[1].unk6 = 0;
            unit->obj0C[1].unkA = 0xFFFF;
            unit->obj0C[1].unkC = 4;
            unit->obj0C[1].unk12 = (*(u16 *)(info + 0xE) * 10 + 8) / 8;
            unit->obj0C[1].unk14 = 1;
            unit->obj0C[1].unk1C = unit->obj0C[1].unk20 = -1;
            unit->obj0C[1].unk24 = unit->obj0C[1].unk26 = 0;
            unit->obj0C[1].unk0 = 2;
            func_02051330(&unit->obj0C[1]);
            info = func_0204F2C8(5);
            unit->obj0C[2].unk4 = 4;
            unit->obj0C[2].unk6 = 0;
            unit->obj0C[2].unkA = 0xFFFF;
            unit->obj0C[2].unkC = 5;
            unit->obj0C[2].unk12 = (*(u16 *)(info + 0xE) * 2 + 8) / 8;
            unit->obj0C[2].unk14 = 1;
            unit->obj0C[2].unk1C = unit->obj0C[2].unk20 = -1;
            unit->obj0C[2].unk24 = unit->obj0C[2].unk26 = 0;
            unit->obj0C[2].unk0 = 2;
            func_02051330(&unit->obj0C[2]);
        }
    }
}

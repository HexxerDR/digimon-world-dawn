#include "types.h"
#include "ov02_a.h"

/* 0x0222CBD0: open the battle message window (kind 0x47 = string id `arg`, else message `kind`).
   0x0203C5E8 expands the message text it is given (ROM: r0 goes straight from one call into the next).
   Matches only with the alignment on Battle.objs4E94, which is a guess: see the comment there. The same plain C also
   matches this function's twin in Digimon World DS. */
void func_ov02_0222CBD0(u32 kind, s32 arg) {
    u16 spr;
    Battle *battle;
    void *text;
    Obj28 *obj;

    func_0204B62C(1, 0, 0);
    func_0204A8E0(1, 0, 2, 0x20, 4, 0);
    if (kind == 0x47) {
        text = func_0203D77C(arg);
    } else {
        func_0203D354(0);
        text = func_0203C5E8(func_0203D40C(kind));
    }
    battle = g_Battle;
    obj = &battle->objs4E94[0];
    func_02051BC4(obj);
    obj->unk4 = 1;
    obj->unkA = 0xFFFF;
    obj->unkC = 2;
    obj->unk12 = 0xE;
    obj->unk14 = 4;
    obj->unk1C = -1;
    obj->unk20 = -1;
    battle->objs4E94[0].unk0 = 0x84;
    func_02051330(obj);
    func_02052A0C(obj, text, 0, 9999);
    func_02052474(9, 2, obj);
    if (kind <= 8 || kind == 0x13) {
        spr = 0x48;
    } else {
        spr = 0x46;
    }
    func_02058B9C(spr, 0x80, 0x28, 0xF, 0, 0x2B);
    func_02058EB8(0x2B);
    func_02059024(0x2B, 2);
    g_Battle->unk4E8D = 1;
}

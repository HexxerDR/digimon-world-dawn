#include "types.h"
#include "ov02_a.h"

BattleSlotInfo *func_02059750(s32 slot);
void func_02059888(BattleUnit *unit, s32 a, s32 b);
u16 *func_0203D76C(s32 uid);
u16 func_020306EC(s32 id);
u16 *func_0203D720(s16 id);
void func_02058C64(u16 id, s32 x, s32 y, u16 d, s32 e, s32 f);
void func_0207BBCC(u16 a, s32 b);
s32 func_0203CC88(u16 *names, s16 x, s32 y, s32 c, s32 d, s32 e, s32 f, s32 g);
s32 func_0203D20C(void);
void func_0203D14C(s32 h, s32 x, s32 y);

/* 0x0222DCE0: initialise a battle unit's HP/MP gauge sprites and name label */
void func_ov02_0222DCE0(s32 idx, s32 a, s32 b) {
    u16 nameId;
    s32 id;
    BattleSlotInfo *info;
    BattleUnit *unit = &g_BattleUnits[idx];
    u16 *p;
    u8 icon;
    u16 *names;
    u8 *d;
    s32 i;
    s32 id5;

    info = func_02059750(unit->byte1);
    unit->state = 1;
    unit->flags = 0;
    func_02059888(unit, a, b);
    id5 = idx + 0x81;
    unit->byte5 = id5;
    if ((id5 & 0xFF) != 0xFF) {
        func_02058DCC(id5 & 0xFF);
    }
    if (unit->byte1 <= 5) {
        id = 0x2C;
        d = GetPartyDigimon(info->unk14);
        names = func_0203D76C(info->unk14);
        p = names;
        nameId = func_020306EC(*(s32 *)(d + 4));
        icon = d[0x1A];
    } else {
        BOOL f = (GetBattleFlags() & 0x40) == 0;
        if (f) {
            id = 0x2E;
            d = GetEnemyDigimonData(info->unk14);
            names = func_0203D720(info->unk14);
            p = names;
            nameId = func_020306EC(*(u16 *)d);
            icon = d[3];
        } else {
            id = 0x2E;
            d = func_02053E6C(info->unk14);
            names = (u16 *)(d + 8);
            p = names;
            nameId = func_020306EC(*(s32 *)(d + 4));
            icon = d[0x1A];
        }
    }
    func_02058C64(id, unit->pt[0].x.h.hi, unit->pt[0].y.h.hi, 7, 0, unit->byte5);
    func_02058EB8(unit->byte5);
    func_0207BBCC(unit->byte5 - 0x80, 8);
    if (unit->byte1 <= 5) {
        unit->pt[2].x.h.hi = unit->pt[0].x.h.hi + 0x40;
        unit->pt[2].y.h.hi = unit->pt[0].y.h.hi - 0x20;
    } else {
        unit->pt[2].x.h.hi = unit->pt[0].x.h.hi + 0x40;
        unit->pt[2].y.h.hi = unit->pt[0].y.h.hi - 0x18;
    }
    unit->obj84.unk8 = info->unk4;
    unit->obj84.unkC = info->unk6;
    unit->obj84.unk10 = info->unk6;
    unit->obj84.x = unit->pt[2].x.h.hi;
    unit->obj84.y = unit->pt[2].y.h.hi;
    func_0205353C(&unit->obj84);
    if (unit->byte1 <= 5) {
        unit->pt[4].x.h.hi = unit->pt[0].x.h.hi + 0x40;
        unit->pt[4].y.h.hi = unit->pt[0].y.h.hi - 0x18;
        unit->obj128.unk8 = info->unkA;
        unit->obj128.unkC = info->unkC;
        unit->obj128.unk10 = info->unkC;
        unit->obj128.x = unit->pt[4].x.h.hi;
        unit->obj128.y = unit->pt[4].y.h.hi;
        func_0205353C(&unit->obj128);
    }
    unit->byte6 = idx + 0x8B;
    unit->pt[5].x.h.hi = unit->pt[0].x.h.hi;
    unit->pt[5].y.h.hi = unit->pt[0].y.h.hi - 0x10;
    func_02058C64(0x93, unit->pt[5].x.h.hi, unit->pt[5].y.h.hi, 9, 0, unit->byte6);
    func_02058EB8(unit->byte6);
    if (info->unk10 == 0xFF || info->unk10 == 5) {
        func_020590CC(unit->byte6, icon);
    } else {
        func_020590CC(unit->byte6, info->unk10 + 9);
    }
    unit->byte7 = idx + 0x86;
    unit->pt[6].x.h.hi = unit->pt[0].x.h.hi + 0x10;
    unit->pt[6].y.h.hi = unit->pt[0].y.h.hi - 0x20;
    func_02058C64(nameId, unit->pt[6].x.h.hi, unit->pt[6].y.h.hi, idx + 10, 0, unit->byte7);
    func_02058EB8(unit->byte7);
    i = 0;
    do {
        u16 c = *p;
        p++;
        if (c == 0xFFFF) {
            break;
        }
        i++;
    } while (i < 8);
    unit->pt[8].x.h.hi = unit->pt[0].x.h.hi + 0x20;
    unit->pt[8].y.h.hi = unit->pt[0].y.h.hi - 0x10;
    unit->unk8 = func_0203CC88(names, unit->pt[8].x.h.hi, unit->pt[8].y.h.hi, 0, 0, 0, 1, 1);
    unit->pt[8].x.h.hi = unit->pt[0].x.h.hi + 0x5E - func_0203D20C();
    func_0203D14C(unit->unk8, unit->pt[8].x.v, unit->pt[8].y.v);
    unit->flags = 0x11;
}

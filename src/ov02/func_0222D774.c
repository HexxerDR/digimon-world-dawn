#include "types.h"
#include "ov02_a.h"

void func_02059888(BattleUnit *unit, s32 a, s32 b);
u16 *func_0203D76C(s32 uid);
u16 func_020306EC(s32 id);
u16 *func_0203D720(s16 id);
s32 func_0203D20C(void);
void func_0203D14C(s32 h, s32 x, s32 y);
void func_02059074(s32 id, s32 b);
void func_02052648(Obj28 *obj, s16 x, s16 y);
void func_020597B8(BattleUnit *unit, s32 a);
s32 func_0203C984(u16 *names, s16 x, s16 y, s32 c, s32 d, s32 e, s32 f, s32 g);

/* 0x0222D774: initialise unit 0 (the active party member) sprites: name label, HP/MP numbers, icons */
void func_ov02_0222D774(s32 a, s32 b) {
    BOOL enemy;
    u16 nameId;
    s32 id;
    BattleSlotInfo *info;
    BattleUnit *unit = &g_Ov02State.unit0;
    u16 *names;
    u16 *p;
    u8 icon;
    u16 buf2[6];
    s32 i;
    u16 buf1[6];
    u8 *d;

    info = func_02059750(g_Ov02State.unit0.byte1);
    g_Ov02State.unit0.state = 1;
    g_Ov02State.unit0.flags = 0;
    func_02059888(unit, a, b);
    g_Ov02State.unit0.byte5 = 1;
    if (g_Ov02State.unit0.byte5 != 0xFF) {
        func_02058DCC(unit->byte5);
    }
    if (unit->byte1 <= 5) {
        id = 0x28;
        d = GetPartyDigimon(info->unk14);
        names = func_0203D76C(info->unk14);
        p = names;
        nameId = func_020306EC(*(s32 *)(d + 4));
        icon = d[0x1A];
        enemy = 0;
    } else {
        BOOL f = (GetBattleFlags() & 0x40) == 0;
        if (f) {
            id = 0x2A;
            enemy = 1;
            d = GetEnemyDigimonData(info->unk14);
            names = func_0203D720(info->unk14);
            p = names;
            nameId = func_020306EC(*(u16 *)d);
            icon = d[3];
        } else {
            id = 0x2A;
            enemy = 1;
            d = func_02053E6C(info->unk14);
            names = (u16 *)(d + 8);
            p = names;
            nameId = func_020306EC(*(s32 *)(d + 4));
            icon = d[0x1A];
        }
    }
    func_02058B9C(id, unit->pt[0].x.h.hi, unit->pt[0].y.h.hi, 2, 0, unit->byte5);
    func_02058EB8(unit->byte5);
    func_02059074(unit->byte5, 10);
    if (unit->byte1 <= 5) {
        func_0203D86C(info->unk4, 4, buf1, 0);
        buf1[5] = 0;
        buf1[4] = 0;
        func_0203D86C(info->unk6, 4, buf2, 0);
        unit->pt[1].x.h.hi = unit->pt[0].x.h.hi + 0x35;
        unit->pt[1].y.h.hi = unit->pt[0].y.h.hi - 0x17;
        func_02052E94(&unit->obj0C[0], buf1);
        func_02052648(&unit->obj0C[0], unit->pt[1].x.h.hi, unit->pt[1].y.h.hi);
    }
    if (enemy == 1) {
        unit->flags |= 0x80;
    }
    func_020597B8(unit, 4);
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
        func_0203D86C(info->unkA, 4, buf1, 0);
        buf1[5] = 0;
        buf1[4] = 0;
        func_0203D86C(info->unkC, 4, buf2, 0);
        unit->pt[3].x.h.hi = unit->pt[0].x.h.hi + 0x35;
        unit->pt[3].y.h.hi = unit->pt[0].y.h.hi - 7;
        func_02052E94(&unit->obj0C[1], buf1);
        func_02052648(&unit->obj0C[1], unit->pt[3].x.h.hi, unit->pt[3].y.h.hi);
        unit->pt[4].x.h.hi = unit->pt[0].x.h.hi + 0x40;
        unit->pt[4].y.h.hi = unit->pt[0].y.h.hi - 0x10;
        unit->obj128.unk8 = info->unkA;
        unit->obj128.unkC = info->unkC;
        unit->obj128.unk10 = info->unkC;
        unit->obj128.x = unit->pt[4].x.h.hi;
        unit->obj128.y = unit->pt[4].y.h.hi;
        func_0205353C(&unit->obj128);
    }
    unit->byte6 = 3;
    unit->pt[5].x.h.hi = unit->pt[0].x.h.hi;
    unit->pt[5].y.h.hi = unit->pt[0].y.h.hi - 0x10;
    func_02058B9C(0x93, unit->pt[5].x.h.hi, unit->pt[5].y.h.hi, 4, 0, unit->byte6);
    func_02058EB8(unit->byte6);
    if (info->unk10 == 0xFF || info->unk10 == 5) {
        func_020590CC(unit->byte6, icon);
    } else {
        func_020590CC(unit->byte6, info->unk10 + 9);
    }
    func_02059074(unit->byte6, 10);
    unit->byte7 = 2;
    unit->pt[6].x.h.hi = unit->pt[0].x.h.hi + 0x10;
    unit->pt[6].y.h.hi = unit->pt[0].y.h.hi - 0x20;
    func_02058B9C(nameId, unit->pt[6].x.h.hi, unit->pt[6].y.h.hi, 5, 0, unit->byte7);
    func_02058EB8(unit->byte7);
    func_02059074(unit->byte7, 10);
    func_0203D86C(info->level, 2, buf1, 0);
    unit->pt[7].x.h.hi = unit->pt[0].x.h.hi + 8;
    unit->pt[7].y.h.hi = unit->pt[0].y.h.hi + 4;
    func_02052E94(&unit->obj0C[2], buf1);
    func_02052648(&unit->obj0C[2], unit->pt[7].x.h.hi, unit->pt[7].y.h.hi);
    func_02058B9C(0x1EF, unit->pt[7].x.h.hi - 0x18, unit->pt[7].y.h.hi + 8, 4, 0, 4);
    func_02058EB8(4);
    func_02059074(4, 10);
    i = 0;
    do {
        u16 c = *p;
        p++;
        if (c == 0xFFFF) {
            break;
        }
        i++;
    } while (i < 8);
    unit->pt[8].x.h.hi = unit->pt[0].x.h.hi + 0x18;
    unit->pt[8].y.h.hi = unit->pt[0].y.h.hi;
    unit->unk8 = func_0203C984(names, unit->pt[8].x.h.hi, unit->pt[8].y.h.hi, 0, 0, 0, 1, 0);
    unit->pt[8].x.h.hi = unit->pt[0].x.h.hi + 0x54 - func_0203D20C();
    func_0203D14C(unit->unk8, unit->pt[8].x.v, unit->pt[8].y.v);
    unit->flags |= 0x11;
}

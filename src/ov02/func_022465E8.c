#include "types.h"
#include "ov02_b.h"

/* Battle work beyond the fields named in ov02_b.h (offsets from the ROM). */
typedef struct Bx022465E8 {
    u8 unk0[0x174C];
    u16 unk174C;                /* 0x174C */
    u8 unk174E[0x7190 - 0x174E];
    s8 unk7190[6];              /* 0x7190 */
    s8 unk7196[6];              /* 0x7196 */
    BattleLevelUp lvl[6];       /* 0x719C */
    u8 unk71E4;
    u8 unk71E5;                 /* 0x71E5: 1 = result panels already created */
    u8 unk71E6;
    u8 unk71E7;                 /* 0x71E7 */
    u8 unk71E8[0x71F8 - 0x71E8];
    PartyDigimon before;        /* 0x71F8 */
    PartyDigimon after;         /* 0x735C */
} Bx022465E8;

typedef struct Panel022465E8 {
    u8 u0;
    u8 u1;
    u16 u2;
    u16 u4;
    u16 u6;
    u16 u8;
    u8 uA[2];
    PartyDigimon *pd;
    u16 u10;
    u16 u12;
    u16 u14;
    u16 u16;
    u8 u18[0x22 - 0x18];
    u16 u22;
    u16 u24;
    u16 u26;
    u16 u28;
    u16 u2A;
    u8 u2C;
    u8 u2D[3];
} Panel022465E8;

typedef struct Text022465E8 {
    u8 u0[0xA];
    s16 uA;
    u8 uC[0x28 - 0xC];
} Text022465E8;

typedef struct D640_022465E8 {
    u8 u0[0xFC];
    s16 xFC;
    s16 xFE;
} D640_022465E8;

typedef struct D740_022465E8 {
    u8 u0[0x12];
    s16 x12;
    s16 x14;
} D740_022465E8;

extern D640_022465E8 data_02254640;
extern D740_022465E8 data_02254740;
extern u8 data_0225473C;

u8 *GetBaseDigimonData_l(s32 species);
void func_0204FE74_l(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_02058B9C_l(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_02058EB8_l(s32 a);
void func_02069768_l(s32 a, Panel022465E8 *p);
s32 func_02069DC0_l(s32 a);
void func_0206A030_l(s32 a, PartyDigimon *pd);
s32 func_02034604_l(s32 id);
void func_0203D354_l(s32 a);
void *func_0203D40C_l(s32 id);
void func_0222CB8C_l(void *src, Text022465E8 *t);
void func_02051330_l(Text022465E8 *t);
void func_02052E94_l(Text022465E8 *t, void *text);
void func_020525B0_l(Text022465E8 *t, s32 x, s32 y, s32 c);

#define BX ((Bx022465E8 *)g_Battle)

/* add the old value of a stat to its level-up gain */
static inline void AddStat022465E8(s16 *stat, s32 old)
{
    *stat += old;
}

static inline void LimitStat022465E8(s16 *stat, s32 max)
{
    if (*stat > max) {
        *stat = max;
    }
}

void func_ov02_022465E8(s32 unitIdx)
{
    Text022465E8 txt;
    Panel022465E8 p1;
    Panel022465E8 p2;
    Battle *b;
    BattleUnit *u;
    PartyDigimon *pd;
    void *msg;
    s32 k;
    u8 slot;

    b = g_Battle;
    slot = 0;
    for (k = 0; k <= 5; k++) {
        if (unitIdx == g_Battle->unk386C[k]) {
            break;
        }
        slot++;
    }
    u = &g_Battle->units[unitIdx];
    GetBaseDigimonData_l(u->core.species);
    pd = GetPartyDigimon(u->unk4);
    MemCopy(&BX->before, pd, 0x164);
    MemCopy(&BX->after, pd, 0x164);

    for (k = 0x10; k <= 0x15; k++) {
        func_02058DCC(k);
    }
    func_0204FE74_l(BX->unk71E7, data_02254640.xFC, data_02254640.xFE, data_02254740.x12, data_02254740.x14, 0);

    BX->before.hp = u->core.hp;
    BX->before.mp = u->core.mp;
    BX->after.level = u->core.level;

    AddStat022465E8(&BX->lvl[slot].hp, BX->before.maxHp);
    LimitStat022465E8(&BX->lvl[slot].hp, 9999);
    if (BX->after.maxHp < BX->lvl[slot].hp) {
        func_02058B9C_l(0x166, 0xB4, 0x40, 2, 0, 0x10);
        func_02058EB8_l(0x10);
    }
    BX->after.maxHp = BX->lvl[slot].hp;
    BX->after.hp = BX->after.maxHp;

    AddStat022465E8(&BX->lvl[slot].mp, BX->before.maxMp);
    LimitStat022465E8(&BX->lvl[slot].mp, 9999);
    if (BX->after.maxMp < BX->lvl[slot].mp) {
        func_02058B9C_l(0x166, 0xEC, 0x40, 2, 0, 0x11);
        func_02058EB8_l(0x11);
    }
    BX->after.maxMp = BX->lvl[slot].mp;
    BX->after.mp = BX->after.maxMp;

    AddStat022465E8(&BX->lvl[slot].atk, BX->before.atk);
    LimitStat022465E8(&BX->lvl[slot].atk, 999);
    if (BX->after.atk < BX->lvl[slot].atk) {
        func_02058B9C_l(0x166, 0xD0, 0x50, 2, 0, 0x12);
        func_02058EB8_l(0x12);
    }
    BX->after.atk = BX->lvl[slot].atk;

    AddStat022465E8(&BX->lvl[slot].def, BX->before.def);
    LimitStat022465E8(&BX->lvl[slot].def, 999);
    if (BX->after.def < BX->lvl[slot].def) {
        func_02058B9C_l(0x166, 0xD0, 0x60, 2, 0, 0x13);
        func_02058EB8_l(0x13);
    }
    BX->after.def = BX->lvl[slot].def;

    AddStat022465E8(&BX->lvl[slot].spi, BX->before.spi);
    LimitStat022465E8(&BX->lvl[slot].spi, 999);
    if (BX->after.spi < BX->lvl[slot].spi) {
        func_02058B9C_l(0x166, 0xD0, 0x70, 2, 0, 0x14);
        func_02058EB8_l(0x14);
    }
    BX->after.spi = BX->lvl[slot].spi;

    AddStat022465E8(&BX->lvl[slot].spd, BX->before.spd);
    LimitStat022465E8(&BX->lvl[slot].spd, 999);
    if (BX->after.spd < BX->lvl[slot].spd) {
        func_02058B9C_l(0x166, 0xD0, 0x80, 2, 0, 0x15);
        func_02058EB8_l(0x15);
    }
    BX->after.spd = BX->lvl[slot].spd;

    func_02058B9C_l(0x167, 0x78, 0x60, 2, 0, 0xF);
    func_02058EB8_l(0xF);

    if (BX->unk71E5 == 0) {
        p1.u0 = BX->unk71E7;
        p1.u2 = 2;
        p1.u4 = 0xA;
        p1.u6 = 2;
        p1.u8 = 6;
        p1.pd = &BX->before;
        p1.u10 = 2;
        p1.u12 = 3;
        p1.u14 = 4;
        p1.u16 = 0xB;
        p1.u22 = p1.u24 = 0;
        p1.u26 = BX->unk174C;
        p1.u28 = 2;
        p1.u2A = 0;
        p1.u2C = 0;
        func_02069768_l(0, &p1);

        p2.u0 = BX->unk71E7;
        p2.u2 = 0x11;
        p2.u4 = 0xA;
        p2.u6 = 0x11;
        p2.u8 = 6;
        p2.pd = &BX->after;
        p2.u10 = 2;
        p2.u12 = 3;
        p2.u14 = 4;
        p2.u16 = 0xB;
        p2.u22 = p2.u24 = 0;
        p2.u26 = BX->unk174C + func_02069DC0_l(1);
        p2.u28 = 2;
        p2.u2A = 0;
        p2.u2C = 0;
        func_02069768_l(1, &p2);
        BX->unk71E5 = 1;
    } else {
        func_0206A030_l(0, &BX->before);
        func_0206A030_l(1, &BX->after);
    }

    if (func_02034604_l(u->unk4) != 0) {
        func_0203D354_l(0);
        msg = func_0203D40C_l(0x39);
        func_0222CB8C_l(&data_0225473C, &txt);
        txt.uA = 0xFA;
        func_02051330_l(&txt);
        func_02052E94_l(&txt, msg);
        func_020525B0_l(&txt, data_02254640.xFC, data_02254640.xFE, BX->unk71E7);
    }

    BX->unk7196[slot] = 0;
    BX->unk7190[slot] = BX->unk7196[slot];
}

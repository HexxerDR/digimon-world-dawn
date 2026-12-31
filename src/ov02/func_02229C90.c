#include "types.h"

typedef struct Slot9C90 {
    s16 id;
    u8 noMp;
    u8 pad3;
    u16 attr;               /* low byte = 0x13, high byte = 0x12 of the move record; bit 7 cleared by flag */
} Slot9C90;

typedef struct Core9C90 {
    s32 species;            /* 0x00 */
    u8 flags;               /* 0x04 */
    u8 unk5;                /* 0x05 */
    u8 level;               /* 0x06 */
    u8 crit;                /* 0x07 */
    u16 exDamage;           /* 0x08 */
    u8 unkA[2];
    s32 hp;                 /* 0x0C */
    s32 maxHp;              /* 0x10 */
    s32 mp;                 /* 0x14 */
    s32 maxMp;              /* 0x18 */
    Slot9C90 moves[7];      /* 0x1C */
    s16 traits[4];          /* 0x46 */
    u8 unk4E[0x58 - 0x4E];
    u8 ailment;             /* 0x58 */
    u8 ailmentTurns;        /* 0x59 */
    u8 unk5A[2];
    u8 buff;                /* 0x5C */
    u8 buffTurns;           /* 0x5D */
    u8 unk5E[2];
    s16 stats[14][3];       /* 0x60 */
    s16 unkB4[6];           /* 0xB4 */
    s16 unkC0;              /* 0xC0 */
    u8 unkC2[2];
    u8 unkC4;               /* 0xC4 */
    u8 unkC5[3];
    s32 startHp;            /* 0xC8 */
    s32 unkCC;              /* 0xCC */
} Core9C90;

typedef struct Unit9C90 {
    u8 unk0[4];
    s32 uid;                /* 0x04 */
    Core9C90 core;          /* 0x08 */
} Unit9C90;

typedef struct Battle9C90 {
    u8 unk0[0x2C70];
    Unit9C90 units[12];     /* 0x2C70 */
    u8 unk3690[0x5755 - 0x3690];
    u8 linkMode;            /* 0x5755 */
} Battle9C90;

typedef struct Party9C90 {
    u8 unk0[4];
    s32 species;            /* 0x04 */
    u8 unk8[0x1A - 0x8];
    u8 unk1A;               /* 0x1A */
    u8 unk1B[0x22 - 0x1B];
    s16 traits[4];          /* 0x22 */
    u8 unk2A[0x3C - 0x2A];
    s32 hp;                 /* 0x3C */
    s32 maxHp;              /* 0x40 */
    s16 mp;                 /* 0x44 */
    s16 maxMp;              /* 0x46 */
    s16 atk;                /* 0x48 */
    s16 def;                /* 0x4A */
    s16 spi;                /* 0x4C */
    s16 spd;                /* 0x4E */
    s16 eva;                /* 0x50 */
    u8 unk52[2];
    u16 moves[7];           /* 0x54 */
    u8 unk62[0x70 - 0x62];
    s16 unk70;              /* 0x70 */
    u8 unk72[0x76 - 0x72];
    s16 level;              /* 0x76 */
    u8 unk78[0x108 - 0x78];
    s16 res[8];             /* 0x108 */
} Party9C90;

typedef struct Base9C90 {
    u8 unk0[0x26];
    u8 unk26;               /* 0x26 */
    u8 unk27[0x2E - 0x27];
    u16 sigMove;            /* 0x2E */
    u8 unk30[0x3D - 0x30];
    u8 learnLv[4];          /* 0x3D */
} Base9C90;

typedef struct Enemy9C90 {
    u16 species;            /* 0x00 */
    s8 level;               /* 0x02 */
    u8 unk3;                /* 0x03 */
    s32 hp;                 /* 0x04 */
    s16 mp;                 /* 0x08 */
    s16 atk;                /* 0x0A */
    s16 def;                /* 0x0C */
    s16 spi;                /* 0x0E */
    s16 spd;                /* 0x10 */
    s16 eva;                /* 0x12 */
    s16 res[8];             /* 0x14 */
    u8 unk24;               /* 0x24 */
    u8 unk25;
    s16 traits[4];          /* 0x26 */
    u16 moves[5];           /* 0x2E */
} Enemy9C90;

typedef struct Move9C90 {
    u8 unk0[2];
    s16 mpCost;             /* 0x02 */
    u8 unk4[0x10 - 0x4];
    union {
        u32 bits;           /* 0x10: bitfield word, bit 31 = clears attr bit 7 */
        struct {
            u8 unk10;
            u8 unk11;
            u8 unk12 : 8;   /* 0x12: bitfield of the packed word; the ROM loads it as one (before the slot's attr) */
            u8 unk13;       /* 0x13 */
        } b;
    } w10;
} Move9C90;

extern Battle9C90 *g_Battle;
extern s32 data_0225457C[];
typedef struct Rec9C90 {
    s32 v;
    u8 pad[8];
} Rec9C90;

extern Rec9C90 data_02256AD8[];
extern Rec9C90 data_02256ADC[];
typedef struct RecB9C90 {
    u8 v;
    u8 pad[11];
} RecB9C90;

extern RecB9C90 data_02256AE0[];

Party9C90 *GetPartyDigimon_l(s32 uid);
Base9C90 *GetBaseDigimonData_l(s32 species);
Enemy9C90 *GetEnemyDigimonData_l(s32 id);
Party9C90 *func_02053E58_l(s32 idx);
s32 func_02054FDC_l(s32 mode, s32 uid);
s32 func_020550A4_l(s32 mode, s32 uid);
s32 func_0205516C_l(s32 mode, s32 uid);
s32 func_02055234_l(s32 mode, s32 uid);
s32 func_020552FC_l(s32 mode, s32 uid);
s32 func_0205534C_l(s32 mode, s32 uid);
u8 func_020553E4_l(s32 mode, s32 uid);
u16 func_020554CC_l(s32 mode, s32 uid);
s32 func_020555BC_l(s32 mode, s32 uid, u8 i);
s16 func_020556C4_l(s32 mode, s32 uid, u8 i);
u8 GetBattleFlags_l(void);
s32 func_02054030_l(s32 a);
Move9C90 *GetMoveData_l(u16 id);
void func_0203315C_l(s32 species);
s32 func_02055D18_l(s32 species);
s32 func_020820CC_l(s32 n);
u16 Rand_l(s32 n);
void func_0222E28C_l(s8 idx, u8 mode);
u16 *func_02059750_l(s8 idx);

static inline BOOL IsFlag40(void)
{
    return (GetBattleFlags_l() & 0x40) ? TRUE : FALSE;
}

static inline BOOL IsNotFlag40(void)
{
    return (GetBattleFlags_l() & 0x40) ? FALSE : TRUE;
}

void func_ov02_02229C90(s32 idx)
{
    Unit9C90 *u;
    Core9C90 *c;
    Party9C90 *pd;
    Base9C90 *base;
    Enemy9C90 *en;
    Move9C90 *md;
    s32 m;
    s32 r;
    s32 sp;
    s32 i;
    u8 n;
    s8 id8;

    u = &g_Battle->units[idx];
    c = &u->core;
    c->flags = 0;

    if ((u32)idx <= 5) {
        pd = GetPartyDigimon_l(u->uid);
        base = GetBaseDigimonData_l(pd->species);
        c->species = pd->species;
        c->unk5 = pd->unk1A;
        c->level = pd->level;
        c->hp = pd->hp;
        c->startHp = pd->hp;
        c->maxHp = pd->maxHp;
        c->mp = pd->mp;
        c->maxMp = pd->maxMp;
        c->stats[0][0] = pd->atk;
        c->stats[0][0] += func_02054FDC_l(0, u->uid);
        c->stats[1][0] = pd->def;
        c->stats[1][0] += func_020550A4_l(0, u->uid);
        c->stats[2][0] = pd->spi;
        c->stats[2][0] += func_0205516C_l(0, u->uid);
        c->stats[3][0] = pd->spd;
        c->stats[3][0] += func_02055234_l(0, u->uid);
        if (IsFlag40()) {
            m = data_0225457C[func_02054030_l(0)];
            c->startHp = c->hp = c->maxHp = c->maxHp * m / 100;
            c->mp = c->maxMp = c->maxMp * m / 100;
            c->stats[0][0] = c->stats[0][0] * m / 100;
            c->stats[1][0] = c->stats[1][0] * m / 100;
            c->stats[2][0] = c->stats[2][0] * m / 100;
            c->stats[3][0] = c->stats[3][0] * m / 100;
        }
        c->stats[4][0] = 0;
        c->stats[4][0] += func_020552FC_l(0, u->uid);
        c->stats[5][0] = pd->eva;
        c->stats[5][0] += func_0205534C_l(0, u->uid);
        if (IsFlag40()) {
            c->unkC0 = 100;
        } else {
            c->unkC0 = pd->unk70;
        }
        c->crit = func_020553E4_l(0, u->uid);
        c->exDamage = func_020554CC_l(0, u->uid);
        for (i = 0; i < 8; i++) {
            c->stats[6 + i][0] = pd->res[i];
            c->stats[6 + i][0] += func_020555BC_l(0, u->uid, i);
        }
        for (i = 0; i < 6; i++) {
            c->unkB4[i] = func_020556C4_l(0, u->uid, i);
        }
        n = 0;
        for (i = 0; i < 7; i++) {
            md = GetMoveData_l(pd->moves[i]);
            if (md != NULL) {
                if ((i < 4 && base->learnLv[i] <= c->level) || i >= 4) {
                    c->moves[n].id = pd->moves[i];
                    if (md->mpCost <= c->mp) {
                        c->moves[n].noMp = 0;
                    } else {
                        c->moves[n].noMp = 1;
                    }
                    c->moves[n].attr = md->w10.b.unk13;
                    c->moves[n].attr |= md->w10.b.unk12 << 8;
                    if ((md->w10.bits >> 31) == 0) {
                        c->moves[n].attr |= 0x80;
                    } else {
                        c->moves[n].attr &= ~0x80;
                    }
                    n++;
                }
            }
        }
        md = GetMoveData_l(base->sigMove);
        if (md != NULL) {
            c->moves[n].id = base->sigMove;
            if (md->mpCost <= c->mp) {
                c->moves[n].noMp = 0;
            } else {
                c->moves[n].noMp = 1;
            }
            c->moves[n].attr = md->w10.b.unk13;
            c->moves[n].attr |= md->w10.b.unk12 << 8;
            if ((md->w10.bits >> 31) == 0) {
                c->moves[n].attr |= 0x80;
            } else {
                c->moves[n].attr &= ~0x80;
            }
            n++;
        }
        for (i = n; i < 7; i++) {
            c->moves[i].noMp = 1;
            c->moves[i].id = -1;
        }
        c->unkCC = base->unk26;
        c->ailment = 0xFF;
        c->ailmentTurns = 0;
        c->buff = 0xFF;
        c->buffTurns = 0;
        for (i = 0; i < 4; i++) {
            c->traits[i] = pd->traits[i];
        }
        c->unkC4 = 0;
    } else if (IsNotFlag40()) {
        en = GetEnemyDigimonData_l(u->uid);
        c->species = en->species;
        if (g_Battle->linkMode == 1) {
            sp = en->species;
            if (sp == func_02055D18_l(sp)) {
                func_0203315C_l(sp);
            }
        } else {
            func_0203315C_l(en->species);
        }
        c->unk5 = en->unk3;
        c->level = en->level;
        c->hp = c->maxHp = en->hp;
        c->mp = c->maxMp = en->mp;
        c->stats[0][0] = en->atk;
        c->stats[0][0] += func_02054FDC_l(1, u->uid);
        c->stats[1][0] = en->def;
        c->stats[1][0] += func_020550A4_l(1, u->uid);
        c->stats[2][0] = en->spi;
        c->stats[2][0] += func_0205516C_l(1, u->uid);
        c->stats[3][0] = en->spd;
        c->stats[3][0] += func_02055234_l(1, u->uid);
        if (c->stats[3][0] < 100) {
            r = func_020820CC_l(11);
        } else {
            r = func_020820CC_l(5);
        }
        c->stats[3][0] += c->stats[3][0] * (r + 100) / 100 - c->stats[3][0];
        if (c->stats[3][0] <= 0) {
            c->stats[3][0] = 1;
        }
        c->stats[4][0] = 0;
        c->stats[4][0] += func_020552FC_l(1, u->uid);
        c->stats[5][0] = en->eva;
        c->stats[5][0] += func_0205534C_l(1, u->uid);
        c->unkC0 = Rand_l(0x28) + 0x32;
        c->crit = func_020553E4_l(1, u->uid);
        c->exDamage = func_020554CC_l(1, u->uid);
        for (i = 0; i < 8; i++) {
            c->stats[6 + i][0] = en->res[i];
            c->stats[6 + i][0] += func_020555BC_l(1, u->uid, i);
        }
        for (i = 0; i < 6; i++) {
            c->unkB4[i] = func_020556C4_l(1, u->uid, i);
        }
        for (i = 0; i <= 4; i++) {
            c->moves[i].noMp = 1;
            if (en->moves[i] != 0xFFFF && en->moves[i] != -1) {
                md = GetMoveData_l(en->moves[i]);
                c->moves[i].id = en->moves[i];
                c->moves[i].noMp = 0;
                c->moves[i].attr = md->w10.b.unk13;
                c->moves[i].attr |= md->w10.b.unk12 << 8;
                if ((md->w10.bits >> 31) == 0) {
                    c->moves[i].attr |= 0x80;
                } else {
                    c->moves[i].attr &= ~0x80;
                }
            }
        }
        c->ailment = 0xFF;
        c->ailmentTurns = 0;
        c->buff = 0xFF;
        c->buffTurns = 0;
        c->unkCC = en->unk24;
        for (i = 0; i < 4; i++) {
            c->traits[i] = en->traits[i];
        }
        c->unkC4 = 0;
    } else {
        pd = func_02053E58_l((s8)(idx - 6));
        base = GetBaseDigimonData_l(pd->species);
        c->species = pd->species;
        c->unk5 = pd->unk1A;
        c->level = pd->level;
        c->hp = pd->hp;
        c->maxHp = pd->maxHp;
        c->mp = pd->mp;
        c->maxMp = pd->maxMp;
        c->stats[0][0] = pd->atk;
        c->stats[0][0] += func_02054FDC_l(2, u->uid);
        c->stats[1][0] = pd->def;
        c->stats[1][0] += func_020550A4_l(2, u->uid);
        c->stats[2][0] = pd->spi;
        c->stats[2][0] += func_0205516C_l(2, u->uid);
        c->stats[3][0] = pd->spd;
        c->stats[3][0] += func_02055234_l(2, u->uid);
        m = data_0225457C[func_02054030_l(1)];
        r = c->maxHp * m / 100;
        c->maxHp = r;
        c->hp = r;
        r = c->maxMp * m / 100;
        c->maxMp = r;
        c->mp = r;
        c->stats[0][0] = c->stats[0][0] * m / 100;
        c->stats[1][0] = c->stats[1][0] * m / 100;
        c->stats[2][0] = c->stats[2][0] * m / 100;
        c->stats[3][0] = c->stats[3][0] * m / 100;
        c->stats[4][0] = 0;
        c->stats[4][0] += func_020552FC_l(2, u->uid);
        c->stats[5][0] = pd->eva;
        c->stats[5][0] += func_0205534C_l(2, u->uid);
        if (IsFlag40()) {
            c->unkC0 = 100;
        } else {
            c->unkC0 = pd->unk70;
        }
        c->crit = func_020553E4_l(2, u->uid);
        c->exDamage = func_020554CC_l(2, u->uid);
        for (i = 0; i < 8; i++) {
            c->stats[6 + i][0] = pd->res[i];
            c->stats[6 + i][0] += func_020555BC_l(2, u->uid, i);
        }
        for (i = 0; i < 6; i++) {
            c->unkB4[i] = func_020556C4_l(2, u->uid, i);
        }
        n = 0;
        for (i = 0; i < 7; i++) {
            md = GetMoveData_l(pd->moves[i]);
            if (md != NULL) {
                if ((i < 4 && base->learnLv[i] <= c->level) || i >= 4) {
                    c->moves[n].id = pd->moves[i];
                    if (md->mpCost <= c->mp) {
                        c->moves[n].noMp = 0;
                    } else {
                        c->moves[n].noMp = 1;
                    }
                    c->moves[n].attr = md->w10.b.unk13;
                    c->moves[n].attr |= md->w10.b.unk12 << 8;
                    if ((md->w10.bits >> 31) == 0) {
                        c->moves[n].attr |= 0x80;
                    } else {
                        c->moves[n].attr &= ~0x80;
                    }
                    n++;
                }
            }
        }
        md = GetMoveData_l(base->sigMove);
        if (md != NULL) {
            c->moves[n].id = base->sigMove;
            if (md->mpCost <= c->mp) {
                c->moves[n].noMp = 0;
            } else {
                c->moves[n].noMp = 1;
            }
            c->moves[n].attr = md->w10.b.unk13;
            c->moves[n].attr |= md->w10.b.unk12 << 8;
            if ((md->w10.bits >> 31) == 0) {
                c->moves[n].attr |= 0x80;
            } else {
                c->moves[n].attr &= ~0x80;
            }
            n++;
        }
        for (i = n; i < 7; i++) {
            c->moves[i].noMp = 1;
            c->moves[i].id = -1;
        }
        c->ailment = 0xFF;
        c->ailmentTurns = 0;
        c->buff = 0xFF;
        c->buffTurns = 0;
        c->unkCC = base->unk26;
        for (i = 0; i < 4; i++) {
            c->traits[i] = pd->traits[i];
        }
        c->unkC4 = 0;
    }

    id8 = idx;
    data_02256AD8[idx].v = g_Battle->units[idx].core.hp;
    data_02256ADC[idx].v = g_Battle->units[idx].core.mp;
    data_02256AE0[idx].v = g_Battle->units[idx].core.ailment;
    func_0222E28C_l(id8, 0);
    func_0222E28C_l(id8, 0);
    *func_02059750_l(id8) = data_02256AD8[idx].v;
}

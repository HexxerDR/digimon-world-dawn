#ifndef OV02_C_H
#define OV02_C_H
#include "types.h"

/* Shared declarations for worker c's ov02 functions (the 13 functions over 2 KB).
   Struct layouts follow include/ov02_a.h / ov02_b.h, extended with the fields the big functions use. */

/* Move table entry (GetMoveData 0x02032E4C, 0x1C bytes). */
typedef struct MoveEffect {
    u8 type;       /* 0x0 */
    u8 isPercent;  /* 0x1 */
    s16 value;     /* 0x2 */
} MoveEffect;

typedef struct MoveData {
    u16 unk0;               /* 0x00 */
    s16 mpCost;             /* 0x02 */
    u8 element;             /* 0x04 */
    u8 kind;                /* 0x05: 0 = attack */
    MoveEffect effects[2];  /* 0x06, 0x0A (effects[0].value = power) */
    u8 unkE[2];
    u32 unk10_0 : 24;       /* 0x10 */
    u32 flag24 : 1;
    u32 flag25 : 1;
    u32 flag26 : 1;
    u32 flag27 : 1;
    u32 flag28 : 1;
    u32 unk10_29 : 3;
    u8 duration;            /* 0x14 */
    u8 accuracy;            /* 0x15 */
    u8 crit;                /* 0x16 */
    u8 unk17;               /* 0x17 */
    u8 unk18[4];
} MoveData;

typedef struct MoveSlot {
    s16 id;        /* 0x0: -1 = none */
    u8 disabled;   /* 0x2: 1 = not enough MP */
    u8 unk3[3];
} MoveSlot;

/* Battle unit: 12 of them at battle+0x2C70, stride 0xD8. */
typedef struct UnitCore {
    s32 species;            /* unit+0x08 */
    u8 unk4[2];
    u8 level;               /* unit+0x0E */
    u8 critBonus;           /* unit+0x0F */
    s16 flatDamage;         /* unit+0x10 */
    u8 unkA[2];
    s32 hp;                 /* unit+0x14 */
    s32 maxHp;              /* unit+0x18 */
    s32 mp;                 /* unit+0x1C */
    s32 maxMp;              /* unit+0x20 */
    MoveSlot moves[7];      /* unit+0x24 */
    s16 traits[4];          /* unit+0x4E */
    u8 unk4E[0x58 - 0x4E];
    u8 ailment;             /* unit+0x60: 0xFF = none, 2 = KO, 4 = sleep */
    u8 ailmentTurns;        /* unit+0x61 */
    u16 unk5A;              /* unit+0x62 */
    u8 buff;                /* unit+0x64: 0xFF = none, 0x1A = counter */
    u8 buffTurns;           /* unit+0x65 */
    s16 buffValue;          /* unit+0x66 */
    s16 stats[14][3];       /* unit+0x68: [ATK,DEF,SPI,SPD,HIT,EVA,res0..res7][base,mod1,mod2] */
    u16 wards[6];           /* unit+0xBC: ailment wards, indexed by ailment id */
    u16 friendship;         /* unit+0xC8 */
    u8 unkC2[0xD0 - 0xC2];
} UnitCore; /* size 0xD0 */

typedef struct BattleUnit {
    s8 unk0;                /* 0x00: slot id, -1 = empty */
    u8 unk1;                /* 0x01: position mask */
    u8 unk2[2];
    s32 unk4;               /* 0x04: party uid / enemy id */
    UnitCore core;          /* 0x08 */
} BattleUnit; /* size 0xD8 */

typedef struct TurnEntry {
    s8 unit;
    u8 unk1[3];
    u32 time;
} TurnEntry;

/* Queued command (battle+0x3EB8, 14 bytes). */
typedef struct BattleCmd {
    s8 unit;        /* 0x0 */
    u8 targets[5];  /* 0x1: position masks, 0 = end */
    u16 move;       /* 0x6: move id, 0x8000 | item id, or 0xFFF7.. special commands */
    u8 unk8[3];
    u8 unkB;        /* 0xB */
    u8 unkC[2];
} BattleCmd;

/* One line of an action's result (0x14 bytes). */
typedef struct BattleHit {
    s8 id;            /* 0x00: unit slot, -1 = unused */
    u8 result;        /* 0x01: 0 hit, 1 critical, 2 miss, 3/4 heal ok/fail, 5/6 effect ok/fail, 7/8 escape */
    s16 hpDelta;      /* 0x02 */
    s16 mpDelta;      /* 0x04 */
    u8 ailment;       /* 0x06: inflicted, 0xFF = none */
    u8 ailmentTurns;  /* 0x07 */
    s16 unk8;         /* 0x08 */
    u8 cured;         /* 0x0A */
    u8 buff;          /* 0x0B */
    s16 buffValue;    /* 0x0C */
    s16 unkE;         /* 0x0E */
    s16 unk10;        /* 0x10 */
    u8 buffTurns;     /* 0x12 */
    u8 unk13;
} BattleHit;

/* Result of the resolved action (battle+0x3EC6). */
typedef struct BattleResult {
    s8 unit;                /* 0x00 */
    u8 unk1;
    u16 move;               /* 0x02 */
    u8 masks[5];            /* 0x04 */
    u8 unk9;
    s16 hpDrain[5];         /* 0x0A */
    s16 mpDrain[5];         /* 0x14 */
    s16 counter[5];         /* 0x1E */
    s8 counterUnits[5][6];  /* 0x28 */
    BattleHit hits[5][12];  /* 0x46 */
} BattleResult;

typedef struct Battle {
    u8 unk0[0x2C70];
    BattleUnit units[12];   /* 0x2C70 */
    u8 unk3690[0x386C - 0x3690];
    s8 formation[2][6];     /* 0x386C: unit index per side and row, -1 = none */
    TurnEntry turns[200];   /* 0x3878 */
    BattleCmd cmd;          /* 0x3EB8 */
    BattleResult res;       /* 0x3EC6 */
    u8 unk43BC[0x5755 - 0x43BC];
    u8 unk5755;             /* 0x5755: 1 = enemy group shares the HP of its lead unit */
    u8 unk5756[0x6876 - 0x5756];
    u8 guard[12];           /* 0x6876 */
    u8 guardUnit[12];       /* 0x6882: 0xFF = free */
} Battle;

/* Party Digimon record (0x164 bytes, GetPartyDigimon 0x02032AE4). */
typedef struct PartyDigimon {
    s32 unk0;
    s32 unk4;
    u8 unk8[0x22 - 0x8];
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
    u8 unk50[0x118 - 0x50];
    u16 ailment;            /* 0x118: 0xFFFF = none */
    u8 unk11A[0x164 - 0x11A];
} PartyDigimon; /* size 0x164 */

typedef struct BaseDigimon {
    u8 unk0[0x26];
    u8 elements;            /* 0x26: bit per element the species gets STAB on */
} BaseDigimon;

extern Battle *g_Battle;                /* 0x02254440 */
extern s32 data_ov02_0225ED04[5];       /* [0] target HP before, [1] counter damage, [2] attack flag, [3], [4] */

/* ARM9 */
MoveData *GetMoveData(u16 moveId);                       /* 0x02032E4C */
BaseDigimon *GetBaseDigimonData(s32 species);            /* 0x02032BA4 */
u8 GetBattleFlags(void);                                 /* 0x0205487C */
s32 func_02055D18(s32 species);                          /* lead species of a multi-unit enemy group */
s16 UseRecoveryMove(u16 move, PartyDigimon *user, PartyDigimon *target);   /* 0x0205498C */
BOOL func_02054B04(u16 item, PartyDigimon *target);
s32 func_02054D10(u16 item);
s16 func_02054DA8(u16 item, s32 max);
s32 SumTraitEffect(s32 type, s32 value, s16 *traits);    /* 0x02054EF0 */

/* ov02 */
s32 BattleRand(s32 n);                                   /* 0x02228C7C */
s32 func_ov02_02248638(Battle *battle, s32 species, s32 a);
BOOL Battle_TryEscape(Battle *battle, s32 idx);          /* 0x0224BAC8 */
BOOL Battle_UnitHasTrait(Battle *battle, s32 idx, s32 type);   /* 0x0224BBB8 */
s16 Battle_MpCostAfterTraits(Battle *battle, s32 idx, s16 cost);   /* 0x0224BC0C */
u8 func_ov02_0224BC48(Battle *battle, s32 idx, u8 value);
s32 Battle_ElementTraitReduction(Battle *battle, s32 idx, s32 element, s32 dmg);   /* 0x0224BC78 */
void func_ov02_0224BD28(UnitCore *core, PartyDigimon *party);
void func_ov02_0224BDE4(UnitCore *core, PartyDigimon *party);
void func_ov02_0224BE38(Battle *battle, u16 id);
void func_ov02_0224BED8(UnitCore *core, BattleHit *hit);

/* Second view of MoveData for the targeting code: the same word at +0x10 read as wider bitfields. */
typedef struct MoveTargeting {
    u16 unk0;
    s16 mpCost;
    u8 element;
    u8 kind;
    MoveEffect effects[2];  /* 0x06 */
    u8 unkE[2];
    union {
        struct {
            u32 scope : 16;
            u32 count : 8;      /* number of target entries written to the command */
            u32 range : 5;
            u32 unk29 : 1;
            u32 enemy : 1;      /* targets the other side (mask | 0x40) */
            u32 fixed : 1;
        } b;
        struct {
            u16 scope;          /* 0x10: 1 = the user's own position */
            u8 count;
            u8 range;           /* 0x13: low 5 bits = position mask, bit 4 = first column */
        } w;
    } t;                    /* 0x10: the ROM reads this word both as bitfields and as plain halves */
    u8 duration;
    u8 accuracy;
    u8 crit;
    u8 unk17;
    u8 unk18[4];
} MoveTargeting;

u16 Rand(s32 n);                                         /* 0x02082090 */
u8 AI_PickTargetByRoll(Battle *battle, s32 n, s8 *cands);   /* 0x0224C3F8 */

/* Inline helpers: the calls below show up in the ROM as materialised bools
   (mov #1 / mov #0 / cmp), which CodeWarrior only does for inlined functions. */
static inline BOOL Battle_Roll(s32 chance, s32 n) {
    return chance > BattleRand(n);
}
static inline BOOL Battle_FlagSet(s32 mask) {
    return (GetBattleFlags() & mask) != 0;
}
static inline BOOL Battle_FlagClear(s32 mask) {
    return (GetBattleFlags() & mask) == 0;
}

#endif

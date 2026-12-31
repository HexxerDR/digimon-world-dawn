#ifndef OV02_B_H
#define OV02_B_H
#include "types.h"

/* Shared declarations for agent b's ov02 functions (0x0223B980-0x022516DC). */

/* BEGIN GENERATED (structs) */
/* 32-bit value whose halves are also written separately (fixed point, integer part in hi). */
typedef union Split32 {
    s32 w;
    struct {
        u16 lo;
        s16 hi;
    } h;
} Split32;

/* BG scroll position (battle+0x6FFC main, +0x701C sub; 4 BGs each). */
typedef struct BgPos {
    Split32 x;
    Split32 y;
} BgPos;

/* BG scroll animation (battle+0x6F80 main, +0x6FB0 sub), handled by 0x02241828. */
typedef struct BgScrollAnim {
    s16 count;   /* 0x0: steps left */
    s16 delay;   /* 0x2 */
    s32 dx;      /* 0x4 */
    s32 dy;      /* 0x8 */
} BgScrollAnim;

/* Palette flash slot (battle+0x6F18, 12 x 4), handled by 0x022414A0. */
typedef struct BattleFlash {
    s8 id;       /* 0x0: -1 = free; >5 = enemy slot */
    u8 timer;    /* 0x1 */
    u16 unk2;    /* 0x2 */
} BattleFlash;

/* BG layer state (battle+0x88C, 9 x 0x21C). */
typedef struct BattleLayer {
    u8 unk0[0x218];
    u16 unk218;  /* 0x218 */
    u8 unk21A[2];
} BattleLayer;

/* Text/sprite object (0x28 bytes): built from a TextTemplate by 0x0224DF88, released by func_02051BC4.
   battle+0x4E94 holds 0x38 of them. */
typedef struct TextObj {
    u32 unk0;    /* 0x00 */
    u16 unk4;    /* 0x04 */
    u8 unk6[4];
    u16 unkA;    /* 0x0A */
    u16 unkC;    /* 0x0C */
    u8 unkE[4];
    s16 unk12;   /* 0x12 */
    s16 unk14;   /* 0x14 */
    u8 unk16[6];
    u32 unk1C;   /* 0x1C */
    u32 unk20;   /* 0x20 */
    u8 unk24[4];
} TextObj;

typedef struct TextTemplate {
    u8 unk0[4];
    u32 unk4;    /* 0x04 */
    u16 unk8;    /* 0x08 */
    u8 unkA[4];
    u16 unkE;    /* 0x0E */
    u16 unk10;   /* 0x10 */
    u8 unk12[4];
    s16 unk16;   /* 0x16 */
    s16 unk18;   /* 0x18 */
    u8 unk1A[6];
    u32 unk20;   /* 0x20 */
    u32 unk24;   /* 0x24 */
} TextTemplate;

/* Effect slot at battle+0x6CA8 (12 x 0x10), handled by 0x022410F8. */
typedef struct BattleFx {
    s8 id;       /* 0x0: -1 = free */
    u8 dir;      /* 0x1 */
    u8 timer;    /* 0x2 */
    u8 unk3;
    u16 obj;     /* 0x4: first of up to 5 objects */
    u8 unk6[6];
    union {
        s32 w;
        struct {
            u16 lo : 16;
            u16 hi : 16;  /* bitfield: read with ldrh, then sign-extended separately (not ldrsh) */
        } h;
    } y;         /* 0xC: fixed point, integer part in hi */
} BattleFx;

typedef struct BattleCounter {
    u16 id;    /* 0x0: 0xFFFF = end */
    u8 count;  /* 0x2 */
    u8 unk3;
} BattleCounter;

typedef struct BattleTurn {
    s8 unit;   /* 0x0 */
    u8 unk1[7];
} BattleTurn;

typedef struct BattleCmd {
    u8 unit;   /* 0x0 */
    u8 unk1[5];
    u16 unk6;  /* 0x6 */
} BattleCmd;

typedef struct BattleSlot4 {
    s8 id;     /* 0x0 */
    u8 unk1;   /* 0x1 */
    u8 unk2;   /* 0x2 */
    u8 timer;  /* 0x3 */
} BattleSlot4;

typedef struct BattleMoveSlot {
    s16 id;      /* 0x0: -1 = empty */
    u8 noMp;     /* 0x2: 1 = not enough MP */
    u8 unk3[3];
} BattleMoveSlot;

/* Battle unit: 12 of them at battle+0x2C70, stride 0xD8. */
typedef struct UnitCore {
    s32 species;            /* unit+0x08 */
    u8 flags;               /* unit+0x0C: bit 0 = friendship already penalised */
    u8 unk5;
    u8 level;               /* unit+0x0E */
    u8 unk7[0xC - 0x7];
    s32 hp;                 /* unit+0x14 */
    s32 maxHp;              /* unit+0x18 */
    s32 mp;                 /* unit+0x1C */
    s32 maxMp;              /* unit+0x20 */
    BattleMoveSlot moves[7];/* unit+0x24 */
    s16 traits[4];          /* unit+0x4E: trait ids, -1 = empty; passed to SumTraitEffect */
    u8 unk4E[2];
    s32 unk50;
    s32 unk54;
    u8 ailment;             /* unit+0x60: 0xFF = none */
    u8 ailmentTurns;        /* unit+0x61 */
    u16 unk5A;              /* unit+0x62 */
    u8 buff;                /* unit+0x64: 0xFF = none */
    u8 buffTurns;           /* unit+0x65 */
    s16 buffValue;          /* unit+0x66 */
    s16 stats[14][3];       /* unit+0x68: [ATK,DEF,SPI,SPD,HIT,EVA,res0..res7][base,mod1,mod2] */
    u8 unkB4[0xC0 - 0xB4];
    u16 friendship;         /* unit+0xC8 */
    u8 unkC2[0xD0 - 0xC2];
} UnitCore; /* size 0xD0 */

typedef struct BattleUnit {
    s8 unk0;                /* 0x00: -1 = empty slot? */
    u8 unk1;                /* 0x01: returned by AI_PickTargetByRoll */
    u8 unk2[0x4 - 0x2];
    s32 unk4;               /* 0x04: party uid / enemy id */
    UnitCore core;          /* 0x08: block copied from/to the party record (see 0x0224BDE4) */
} BattleUnit; /* size 0xD8 */

typedef struct BattleLevelUp {
    s16 hp;
    s16 mp;
    s16 atk;
    s16 def;
    s16 spi;
    s16 spd;
} BattleLevelUp;

typedef struct Battle {
    u8 unk0[0x88C - 0x0];
    BattleLayer layers[9];  /* 0x88C */
    u8 unk1B88[0x2C70 - 0x1B88];
    BattleUnit units[12];   /* 0x2C70 */
    u8 unk3690[0x36A4 - 0x3690];
    BattleCounter counters[57];/* 0x36A4: 0x39 entries, packed, 0xFFFF-terminated */
    BattleCounter counters2[57];/* 0x3788 */
    s8 unk386C[6];          /* 0x386C: unit indices */
    u8 unk3872[0x3878 - 0x3872];
    BattleTurn turns[200];  /* 0x3878 */
    BattleCmd cmd3EB8;      /* 0x3EB8 */
    u8 unk3EC0[0x4860 - 0x3EC0];
    u16 unk4860;            /* 0x4860: x limit */
    u16 unk4862;            /* 0x4862: y limit */
    u8 unk4864[0x4E94 - 0x4864];
    TextObj unk4E94[56];    /* 0x4E94 */
    u8 unk5754[0x5755 - 0x5754];
    u8 unk5755;             /* 0x5755 */
    u8 unk5756[0x575A - 0x5756];
    u8 unk575A;             /* 0x575A */
    u8 unk575B[0x6C96 - 0x575B];
    u8 unk6C96;             /* 0x6C96: countdown, calls 0x0222CD38 when it reaches 0 */
    u8 unk6C97[0x6CA8 - 0x6C97];
    BattleFx fx[12];        /* 0x6CA8 */
    u8 unk6D68[0x6F18 - 0x6D68];
    BattleFlash flash[12];  /* 0x6F18 */
    s8 unk6F48[6];          /* 0x6F48 */
    BattleSlot4 unk6F4E[6]; /* 0x6F4E */
    BattleSlot4 unk6F66[6]; /* 0x6F66 */
    u8 unk6F7E[0x6F80 - 0x6F7E];
    BgScrollAnim bgAnimMain[4];/* 0x6F80 */
    BgScrollAnim bgAnimSub[4];/* 0x6FB0 */
    u8 unk6FE0[0x6FF0 - 0x6FE0];
    s32 unk6FF0;            /* 0x6FF0 */
    s32 unk6FF4;            /* 0x6FF4 */
    u8 unk6FF8;             /* 0x6FF8: frames left */
    u8 unk6FF9[0x6FFC - 0x6FF9];
    BgPos bgPosMain[4];     /* 0x6FFC */
    BgPos bgPosSub[4];      /* 0x701C */
    u8 unk703C;
    u8 unk703D;             /* 0x703D: nonzero = skip status effects */
    u8 unk703E[0x7110 - 0x703E];
    u8 unk7110;             /* 0x7110 */
    u8 unk7111;             /* 0x7111: result UI state */
    s8 unk7112[10];         /* 0x7112: party slot per row, -1 = empty */
    s32 expGain[8];         /* 0x711C: EXP per species slot */
    s16 unk713C;            /* 0x713C */
    u16 unk713E[5];         /* 0x713E: item/skill ids, 0xFFFF = none */
    s32 scanId[5];          /* 0x7148: scanned enemy ids (0xFFFF = none) */
    s32 scanRate[6];        /* 0x715C: scan % per enemy */
    u8 unk7174[0x719C - 0x7174];
    BattleLevelUp lvl[6];   /* 0x719C: new stats on level up, per party slot */
} Battle;

/* Party Digimon record (0x164 bytes, GetPartyDigimon 0x02032AE4). */
typedef struct PartyDigimon {
    s32 unk0;               /* 0x00 */
    s32 unk4;               /* 0x04: species? */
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
    u8 unk50[4];
    u16 moves[7];           /* 0x54: 0xFFFF = empty */
    u8 unk62[0x76 - 0x62];
    s16 level;              /* 0x76 */
    u8 unk78[0x118 - 0x78];
    u16 ailment;            /* 0x118: 0xFFFF = none */
    u8 unk11A[0x164 - 0x11A];
} PartyDigimon; /* size 0x164 */

/* Enemy data record (dat/en), from func_02032C38(species). */
typedef struct EnemyData {
    u8 unk0[0x2E - 0x0];
    u16 moves[7];           /* 0x2E: move ids, 0xFFFF = none */
    s32 exp[8];             /* 0x3C: EXP per species slot */
    s16 unk5C;              /* 0x5C: 1 = may flee at low HP */
    s16 fleeChance;         /* 0x5E: percent */
} EnemyData;

/* Work area of the battle UI tasks around 0x0224DF1C-0x02250120 (layout inferred, may be several structs). */
typedef struct BattleTaskWork {
    u8 unk0[0x1C - 0x0];
    u8 state;               /* 0x1C */
    u8 substate;            /* 0x1D */
    u8 unk1E[0x21 - 0x1E];
    u8 unk21;               /* 0x21 */
    u8 unk22;               /* 0x22 */
    u8 unk23[0x24 - 0x23];
    s32 unk24;              /* 0x24 */
    u8 unk28;               /* 0x28 */
    u8 unk29;               /* 0x29 */
    u8 unk2A[0x3C - 0x2A];
    u8 unk3C;               /* 0x3C */
    u8 unk3D;               /* 0x3D */
    s16 unk3E;              /* 0x3E */
    s32 unk40;              /* 0x40 */
    u8 cursor;              /* 0x44 */
    u8 unk45;               /* 0x45: count, 0xFF = off */
    u8 unk46;               /* 0x46 */
    u8 fade;                /* 0x47: bit 7 = direction */
    s32 unk48[12];          /* 0x48 */
    s32 unk78;              /* 0x78 */
    s32 unk7C;              /* 0x7C */
    s32 unk80;              /* 0x80 */
    s32 unk84;              /* 0x84 */
    s32 timer;              /* 0x88 */
} BattleTaskWork;
/* END GENERATED */

extern Battle *g_Battle;   /* 0x02254440 */

extern u8 data_ov02_0218A478;          /* byte flag toggled by 0x02251444 / 0x02251458 */

typedef struct Unk0218A870 {
    Split32 unk0;
    Split32 unk4;
    Split32 unk8;
    Split32 unkC;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    s32 unk18;
} Unk0218A870;
extern Unk0218A870 data_ov02_0218A870;

typedef struct Unk02180F9C {
    u8 unk0[0x5B];
    u8 unk5B;
} Unk02180F9C;
extern Unk02180F9C *data_02180F9C;

/* Battle UI state block (0x0225ED18). CW addresses some neighbouring variables from a separate base
   (0x0225ED20), so that one is declared on its own below. */
typedef struct Unk0225ED18 {
    u8 unk0;
    u8 unk1[3];
    s32 unk4;       /* 0x04 */
    s32 unk8;       /* 0x08 */
    u8 unkC[8];
    struct {
        u8 unk0[0xC];
        s32 unkC;
    } *unk14;       /* 0x14 */
    s32 unk18;      /* 0x18 */
} Unk0225ED18;
extern Unk0225ED18 data_ov02_0225ED18;

typedef struct Unk0225ED20 {
    u8 unk0[0x14];
    u16 *unk14;     /* 0x14: u16 w, h (pixels), then data */
} Unk0225ED20;
extern Unk0225ED20 data_ov02_0225ED20;

typedef struct Unk0225EF18 {
    u8 unk0[0x20];
    u16 unk20;      /* 0x20 */
} Unk0225EF18;
extern Unk0225EF18 data_ov02_0225EF18;

/* Parameter block for func_0204A3A4 (BG window / text box setup?). */
typedef struct WindowParams {
    u8 unk0;
    u16 unk2;
    u16 unk4;
    u16 x;          /* 0x06 */
    u16 y;          /* 0x08 */
    u16 unkA;
    u16 unkC;
    u16 w;          /* 0x0E */
    u16 h;          /* 0x10 */
    void *data;     /* 0x14 */
    u16 unk18;
    u16 unk1A;
} WindowParams;

/* ARM9 */
u16 Rand(s32 n);                                         /* 0x02082090 */
void *CreateTask(void (*fn)(void), u32 priority);        /* 0x02082320 */
void *GetCurrentTaskWork(void);                          /* 0x0208245C */
u8 GetMoveKind(u16 moveId);                              /* 0x0205497C */
void *GetMoveData(u16 moveId);                           /* 0x02032E4C: +5 = kind */
s32 func_020824B8(void);
void func_0204A8E0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_0204B934(s32 a, u16 b);
s32 GetTraitType(u8 traitId);                            /* 0x02054DF8 */
void func_02069FC8(s32 a);
void func_02069DC8(s32 a);
void func_0204A984(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_021FD258(s32 a, s32 b);
s32 func_020D9A90(void);
void func_020D9A84(s32 a, s32 b, s32 c);
s32 func_021FED14(s32 a, s32 b);
void func_021FD994(s32 a, s32 b, s32 c, s32 d);
s32 func_0204CF78(u8 a);
void func_0204D030(s32 a);
void func_02058EB8(s32 a);
s32 func_020D9AA8(void);
void func_020075BC(s32 a, s32 b, s32 c);
void *func_02032C38(s32 id);                             /* enemy data (dat/en) for a species */
void func_02058F10(s32 a);
void func_0202CC2C(s32 a, s32 b, s32 c);
void func_0202CB34(void);
void func_02081CC4(void);
void func_0202EB88(s32 a);
void func_0204B64C(s32 a, s32 b, s32 c);
void func_0204B62C(s32 a, s16 b, s16 c); /* widths from callers (argtypes.py) */
BOOL func_0208113C(void);
u32 func_0208118C(void);
u32 func_0208119C(void);
s32 func_02055D18(s32 species);                          /* lead species of a multi-unit enemy group */
s32 func_02055CA0(s32 species);                          /* number of units in that group */
void func_0202C1A8(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
u32 func_02080ABC(void);
s32 func_0205547C(s32 a, s32 id);                        /* Flee value of a party/enemy id */
s32 func_0205556C(s32 a, s32 id);                        /* LuckyMedal (trait 0x19) total of a party member */
void *func_02058E64(s32 obj);
void func_02058F3C(u16 obj, s16 x, s16 y);
void func_02058DCC(s32 obj);
void func_0204C8AC(s16 a, s32 b, s16 c);
void func_0204C1FC(void);
u16 func_0204A32C(s32 a, s32 b, s32 c);
u32 func_0207E2E4(s32 a, void *b);
void func_0204CBA0(s32 a, u16 b, s32 c);
void func_0204A3A4(WindowParams *p);
void func_0204C1CC(void);
void func_0204C1E4(void);
s32 func_0204CCA4(s32 a, s32 b, u16 c, s32 d, s16 e); /* returns the fade slot (0x0204CEB4) */
s32 func_0204CD00(s32 a, s32 b, u16 c, s32 d, s16 e);
BOOL func_0204CF24(void);
BOOL func_0204CF34(void);
s32 func_0205B320(void);
void func_0204BECC(s32 a);
void func_0205B30C(s32 a);
void func_0205B328(void);
BOOL func_0205B310(void);
void DestroyTask(void *work);                            /* 0x020823D8 */
s32 func_0204D86C(u16 a);
s32 func_0204D82C(u16 a);
s32 func_0204D85C(u16 a);
s32 func_0204D81C(u16 a);
void func_0204CA6C(u16 a, s32 b, s16 c, s32 d);
void *func_021FD930(s32 a, s32 b);
void func_0204C214(void);
void func_02049D94(s32 a, s32 b, s32 c, s32 d);
void func_0204E82C(s32 a, s32 b);
void func_0204CD5C(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_0204CDB4(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_0205B38C(void);
void func_02049C54(s32 a);
void func_02049CA0(s32 a);
void func_0204B99C(s32 a, u16 b);
void func_021FD070(s32 a);
void func_021FD194(void);
void func_020823E8(s32 task);
void *func_02059764(u8 a);
void func_02059E38(s32 a);
void func_0204F2B0(s32 a);
void func_0207AC0C(void);
void func_0207AC30(void);
void func_02051BC4(TextObj *p);
void func_0203D3DC(void);
void func_0204F4DC(void);
void MemCopy(void *dst, const void *src, u32 size);       /* 0x0201A0E8 */
void *func_0205F190(s32 uid, s32 slot);                  /* equipped item in slot? (+4 = id) */
u32 func_020D99EC(void);
void func_020D9A2C(void);
BOOL func_020D9A74(void);
void func_020592D4(void);
void func_02058908(void);
u16 func_02055D70(void *a, s32 b);
void func_0204BFA4(s32 a);
void func_020590CC(s32 a, u16 b);
void func_02051330(TextObj *t);
s32 func_0203D40C(s32 id);
void func_02052A0C(TextObj *t, s32 a, s32 b, s32 c);
void func_02052474(s32 x, s32 y, TextObj *t);
void func_02069768(s32 a, void *params);
void func_0206A030(s32 a, PartyDigimon *pd);
s32 func_020306DC(s32 species);
void *func_0208020C(u16 id);
void func_021FC7D0(u16 id, s16 x, s16 y, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_021FD8F4(s32 a, s32 b, s32 c);
void func_021FEC18(s32 a, s32 b, s32 c);
BOOL func_02054844(void);
PartyDigimon *GetPartyDigimon(s32 uid);                  /* 0x02032AE4 */
void *GetTraitData(u16 trait);                           /* 0x02032E70: {u16; u16 stack; u8 type; u8 pct; s16 value} */
s32 GetTamerRank(void);                                  /* 0x02033258 */
s32 GetStage(s32 species);                               /* 0x02030714 */
s32 SumTraitEffect(s32 type, s32 value, s16 *traits);    /* 0x02054EF0 */

/* ov02 */
s32 BattleRand(s32 n);                                   /* 0x02228C7C */
void func_ov02_0222CD38(void);
BOOL func_ov02_02248638(Battle *battle, s32 species, s32 a);
s32 func_ov02_0224C4EC(EnemyData *data);
s32 func_ov02_0224C524(Battle *battle, s8 idx, u16 move);
BOOL func_ov02_0224C7E0(Battle *battle, s32 idx);
s32 func_ov02_0224C85C(Battle *battle, s32 idx);
void func_ov02_0224CA48(Battle *battle, s8 idx, u16 move);
void func_ov02_0224CFB0(Battle *battle, s8 idx, u16 move);

/* Percent roll used by the status checks. Must be an inline function: it is what makes the
   compiler materialise the bool (movgt #1 / movle #0 / cmp #0) seen in 0x02248528. */
static inline BOOL Battle_Chance(s32 chance) {
    return chance > BattleRand(101);
}
void func_ov02_0225079C(s32 a);
void func_ov02_02250BE0(void);
void func_ov02_0224DB88(void);
void func_ov02_022513A4(void);
void func_ov02_02251100(void);
void func_ov02_0225136C(void);
void func_ov02_02250EDC(void);
void func_ov02_02250650(void);
void func_ov02_02250758(void);
void func_ov02_022516DC(Split32 x, Split32 y);
void func_ov02_02247174(void);
void func_ov02_02228D14(BattleLayer *layer);
void func_ov02_0222B0F0(void);
void func_ov02_0222E09C(void);
void func_ov02_0222E108(u8 a);
void func_ov02_0222D4D8(void);

/* Battle result UI task (0x0224DCD8) and its per-state handlers. */
s32 func_ov02_0224DEA8(BattleTaskWork *work);
void func_ov02_0224DF1C(BattleTaskWork *work);
void func_ov02_0224DFCC(BattleTaskWork *work);
void func_ov02_0224E72C(BattleTaskWork *work);
void func_ov02_0224E8CC(BattleTaskWork *work);
void func_ov02_0224F07C(BattleTaskWork *work);
void func_ov02_0224F264(BattleTaskWork *work);
void func_ov02_0224F3C4(BattleTaskWork *work);
void func_ov02_0224F444(BattleTaskWork *work);
void func_ov02_0224F4EC(BattleTaskWork *work);
void func_ov02_0224F7BC(BattleTaskWork *work);
void func_ov02_0224FD80(BattleTaskWork *work);
void func_ov02_0224FEC4(BattleTaskWork *work);
void func_ov02_022500A0(BattleTaskWork *work);
void func_ov02_02250120(BattleTaskWork *work);
void func_ov02_022501C8(BattleTaskWork *work);
void func_ov02_02250420(BattleTaskWork *work);

extern u8 data_ov02_0225538C;
void func_ov02_0224DF88(TextTemplate *src, TextObj *dst);
extern u8 data_ov02_0225538E;
extern u8 data_ov02_022553E8;
extern TextTemplate data_ov02_022554B0;
typedef struct Unk0225548C {
    u8 unk0[0x24];
    s16 x;   /* 0x24 */
    s16 y;   /* 0x26 */
} Unk0225548C;
extern Unk0225548C data_ov02_0225548C;

#endif

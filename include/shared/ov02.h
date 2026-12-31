#ifndef SHARED_OV02_H
#define SHARED_OV02_H
/* Overlay 2 (battle): the types that several of its files use, and the functions that another file of the overlay, arm9 or
   another overlay calls (stage A; already complete for 02227E20, so that stage C need not change it).
   Takes the place of include\ov02_a.h, ov02_b.h and ov02_c.h, which describe the same objects three times. Name of a
   function = name of its definition in src. Same words as in arm9_game_b.h.
   Fields: names of ov02_b.h / ov02_c.h first; where ov02_a.h has another name for the field it stands in the comment as
   "a: name". Not here: types that one file alone uses. */
#include "types.h"
#include "shared/structs_b.h"
#include "shared/globals.h" /* DigimonData */

/* Text object, 0x28 bytes (a: Obj28), built by 0224DF88, released by 02051BC4 */
typedef struct TextObj {
    u32 unk0; /* 0x00 */
    u16 unk4; /* 0x04 */
    u16 unk6; /* 0x06 */
    u8 unk8[2];
    u16 unkA; /* 0x0a */
    u16 unkC; /* 0x0c */
    u8 unkE[4];
    s16 unk12; /* 0x12; a: u16 */
    s16 unk14; /* 0x14; a: u16 */
    u8 unk16[6];
    u32 unk1C; /* 0x1c; a: s32 */
    u32 unk20; /* 0x20; a: s32 */
    u16 unk24; /* 0x24 */
    s16 unk26; /* 0x26 */
} TextObj;

/* 0xa4 bytes, handled by 0205335C / 02053444 */
typedef struct ObjA4 {
    u8 unk0; /* 0x00 */
    u8 unk1; /* 0x01 */
    u16 unk2; /* 0x02 */
    u8 unk4; /* 0x04 */
    u8 unk5; /* 0x05 */
    u8 unk6; /* 0x06 */
    u8 unk7;
    s32 unk8; /* 0x08 */
    s32 unkC; /* 0x0c */
    s32 unk10; /* 0x10 */
    u16 unk14; /* 0x14 */
    u16 unk16; /* 0x16 */
    s16 x; /* 0x18 */
    s16 y; /* 0x1a */
    u8 unk1C[0x88];
} ObjA4;

/* Loaded picture: size in tiles and its data */
typedef struct ResHdr {
    u16 w; /* 0x00 */
    u16 h; /* 0x02 */
    u8 unk4[8];
    void *unkC; /* 0x0c */
    s32 unk10; /* 0x10 */
    s32 unk14; /* 0x14 */
} ResHdr;

typedef struct ColorPair {
    u16 a;
    u16 b;
} ColorPair;

/* Resource block of a BG layer, 0x21c bytes (a: BgRes). 02228CD0 fills res and out, 02228D14 releases res */
typedef struct BattleLayer {
    void *res[3]; /* 0x000: the three files of the picture, out = what they unpack to */
    ResHdr *out[3]; /* 0x00c */
    ColorPair colors[0x80]; /* 0x018 */
    u16 unk218; /* 0x218: result of 0204A32C / 0204A368 */
    u16 unk21A;
} BattleLayer;

typedef struct BgPos {
    Split32 x;
    Split32 y;
} BgPos;

/* BG scroll animation, handled by 02241828 */
typedef struct BgScrollAnim {
    s16 count; /* 0x00: steps left */
    s16 delay; /* 0x02 */
    Split32 dx; /* 0x04: 0223DDC4 writes the halves, 02241828 adds the word */
    Split32 dy; /* 0x08 */
} BgScrollAnim;

/* Palette flash slot, handled by 022414A0 */
typedef struct BattleFlash {
    s8 id; /* 0x00: -1 = free */
    u8 timer; /* 0x01 */
    u16 unk2; /* 0x02 */
} BattleFlash;

/* Effect slot, handled by 022410F8 */
typedef struct BattleFx {
    s8 id; /* 0x00: -1 = free */
    u8 dir; /* 0x01 */
    u8 timer; /* 0x02 */
    u8 unk3;
    u16 obj; /* 0x04 */
    u8 unk6[2];
    Split32 x; /* 0x08 */
    Split32 y; /* 0x0c */
} BattleFx;

/* Shake of a unit's sprite, handled by 022411F4 */
typedef struct BattleShake {
    s8 id; /* 0x00: -1 = free, bit 7 = hidden, low 7 = unit */
    u8 timer; /* 0x01 */
    u8 unk2[2];
    Split32 x; /* 0x04 */
    Split32 y; /* 0x08 */
    s32 unkC;
    Split32 objX; /* 0x10 */
    Split32 objY; /* 0x14 */
    s8 unk18;
    u8 unk19[3];
    u32 unk1C;
    u32 unk20;
} BattleShake;

/* a: BattleFx */
typedef struct BattleObjFx {
    u8 active; /* 0x00 */
    u8 id; /* 0x01 */
    u8 kind; /* 0x02 */
    u8 unk3;
    ObjA4 obj; /* 0x04 */
} BattleObjFx;

typedef struct BattlePanel {
    u8 flags; /* 0x000 */
    s8 slot; /* 0x001 */
    u8 unk2[2];
    s32 unk4; /* 0x004 */
    s32 unk8; /* 0x008 */
    TextObj objs[4]; /* 0x00c */
    ObjA4 objAC; /* 0x0ac */
    ObjA4 obj150; /* 0x150 */
    s16 x; /* 0x1f4 */
    s16 y; /* 0x1f6 */
} BattlePanel;

/* Item list entry, 0xffff = end (a: ItemSlot) */
typedef struct BattleCounter {
    u16 id; /* 0x00 */
    u8 count; /* 0x02 */
    u8 unk3;
} BattleCounter;

/* Entry of the action ring (a, c: TurnEntry; a: fighter) */
typedef struct BattleTurn {
    s8 unit; /* 0x00 */
    u8 unk1[3];
    u32 time; /* 0x04 */
} BattleTurn;

/* Queued command, 0x0e bytes */
typedef struct BattleCmd {
    s8 unit; /* 0x00; b: u8, but only written there */
    u8 targets[5]; /* 0x01: position masks, 0 = end; b: unk1 */
    u16 move; /* 0x06; b: unk6 */
    u8 unk8[3];
    u8 unkB; /* 0x0b */
    u8 unkC[2];
} BattleCmd;

/* One line of an action's result */
typedef struct BattleHit {
    s8 id; /* 0x00: -1 = unused */
    u8 result; /* 0x01 */
    s16 hpDelta; /* 0x02 */
    s16 mpDelta; /* 0x04 */
    u8 ailment; /* 0x06: 0xff = none */
    u8 ailmentTurns; /* 0x07 */
    s16 unk8; /* 0x08 */
    u8 cured; /* 0x0a */
    u8 buff; /* 0x0b */
    s16 buffValue; /* 0x0c */
    s16 unkE; /* 0x0e */
    s16 unk10; /* 0x10 */
    u8 buffTurns; /* 0x12 */
    u8 unk13;
} BattleHit;

typedef struct BattleResult {
    s8 unit; /* 0x00 */
    u8 unk1;
    u16 move; /* 0x02 */
    u8 masks[5]; /* 0x04 */
    u8 unk9;
    s16 hpDrain[5]; /* 0x0a */
    s16 mpDrain[5]; /* 0x14 */
    s16 counter[5]; /* 0x1e */
    s8 counterUnits[5][6]; /* 0x28 */
    BattleHit hits[5][12]; /* 0x46 */
} BattleResult;

typedef struct BattleSlot4 {
    s8 id; /* 0x00 */
    u8 unk1; /* 0x01 */
    u8 unk2; /* 0x02 */
    u8 timer; /* 0x03 */
} BattleSlot4;

typedef struct BattleMoveSlot {
    s16 id; /* 0x00: -1 = empty */
    u8 noMp; /* 0x02; c: disabled */
    u8 unk3;
    u16 attr; /* 0x04 */
} BattleMoveSlot;

/* a: FighterCore. Offsets in the comments count from the start of the unit */
typedef struct UnitCore {
    s32 species; /* 0x08 */
    u8 flags; /* 0x0c */
    u8 unk5;
    u8 level; /* 0x0e */
    u8 critBonus; /* 0x0f */
    s16 flatDamage; /* 0x10 */
    u8 unkA[2];
    s32 hp; /* 0x14 */
    s32 maxHp; /* 0x18 */
    s32 mp; /* 0x1c */
    s32 maxMp; /* 0x20 */
    BattleMoveSlot moves[7]; /* 0x24 */
    s16 traits[4]; /* 0x4e: -1 = empty */
    u8 unk4E[2];
    s32 wait; /* 0x58; b: unk50 */
    s32 counter; /* 0x5c; b: unk54 */
    u8 ailment; /* 0x60: 0xff = none */
    u8 ailmentTurns; /* 0x61 */
    s16 unk5A; /* 0x62: tested for below 0 */
    u8 buff; /* 0x64: 0xff = none */
    u8 buffTurns; /* 0x65 */
    s16 buffValue; /* 0x66 */
    s16 stats[14][3]; /* 0x68 */
    u16 wards[6]; /* 0xbc */
    u16 friendship; /* 0xc8 */
    u8 unkC2[2];
    u8 unkC4; /* 0xcc */
    u8 unkC5[3];
    s32 startHp; /* 0xd0 */
    s32 unkCC; /* 0xd4 */
} UnitCore;

/* a: BattleFighter (slot, posMask, uid). The object that ov02_a.h calls BattleUnit (0x220 bytes) is another one */
typedef struct BattleUnit {
    s8 unk0; /* 0x00: -1 = empty */
    u8 unk1; /* 0x01: position mask */
    u8 unk2[2];
    s32 unk4; /* 0x04: party uid or enemy id */
    UnitCore core; /* 0x08 */
} BattleUnit;

typedef struct BattleLevelUp {
    s16 hp;
    s16 mp;
    s16 atk;
    s16 def;
    s16 spi;
    s16 spd;
} BattleLevelUp;

typedef struct BattlePair {
    s16 a;
    u16 b;
} BattlePair;

typedef struct Pair8 {
    s32 a;
    s32 b;
} Pair8;

typedef struct CmdIcon {
    u8 id;
    u8 unk1;
} CmdIcon;

typedef struct FadeSlot {
    u8 id; /* 0x00 */
    u8 mode; /* 0x01 */
    u8 count; /* 0x02 */
} FadeSlot;

typedef struct Battle {
    u8 unk0[4];
    s32 unk4[5]; /* 0x0004 */
    BattleLayer bgMain[4]; /* 0x0018 */
    u8 unk888[4];
    BattleLayer layers[9]; /* 0x088c; a: bg */
    u8 unk1B88[4]; /* 0x1b88 */
    BattleLayer layersA[4]; /* 0x1b8c */
    u8 unk23FC[4]; /* 0x23fc */
    BattleLayer layersB[4]; /* 0x2400 */
    BattleUnit units[12]; /* 0x2c70; a: fighters */
    CmdIcon icons[5][2]; /* 0x3690 */
    BattleCounter counters[57]; /* 0x36a4; a: items */
    BattleCounter counters2[57]; /* 0x3788; a: itemsSaved */
    /* Unit index per side and row, -1 = none. a and c read it as two rows, b as one list of twelve */
    union {
        s8 formation[2][6];
        s8 unk386C[12];
    }; /* 0x386c */
    BattleTurn turns[200]; /* 0x3878 */
    BattleCmd cmd; /* 0x3eb8; b: cmd3EB8 */
    BattleResult res; /* 0x3ec6 */
    u8 unk43BC[4];
    u8 randIdx; /* 0x43c0 */
    u8 unk43C1;
    u16 randTbl[30]; /* 0x43c2 */
    s16 script[500]; /* 0x43fe: command list, written by 0223B980, run by 0223DDC4 */
    u8 unk47E6[6][3]; /* 0x47e6 */
    Pair8 unk47F8[6]; /* 0x47f8 */
    s32 unk4828; /* 0x4828 */
    u8 unk482C[2];
    u8 unk482E; /* 0x482e */
    u8 unk482F; /* 0x482f */
    s32 blend0[4]; /* 0x4830 */
    s32 blend1[4]; /* 0x4840 */
    u8 unk4850[0xE];
    u8 unk485E; /* 0x485e */
    u8 unk485F; /* 0x485f */
    u16 unk4860; /* 0x4860 */
    u16 unk4862; /* 0x4862 */
    Split32 unk4864; /* 0x4864 */
    Split32 unk4868; /* 0x4868 */
    u16 unk486C; /* 0x486c */
    u8 unk486E; /* 0x486e */
    u8 unk486F; /* 0x486f */
    Split32 unk4870; /* 0x4870 */
    Split32 unk4874; /* 0x4874 */
    BattlePair pairs[10]; /* 0x4878 */
    u8 unk48A0; /* 0x48a0: bits 0 and 1 = the two window graphics are loaded */
    u8 unk48A1; /* 0x48a1: 1 = windows open, 2 = close */
    u8 unk48A2; /* 0x48a2: which windows */
    u8 unk48A3; /* 0x48a3: step */
    BattlePanel panels[3]; /* 0x48a4 */
    u8 unk4E8C; /* 0x4e8c */
    u8 unk4E8D; /* 0x4e8d */
    u8 unk4E8E[6];
    /* a: objs4E94. The attribute comes from ov02_a.h, where 0222CBD0 needs it (see there). UNDECIDABLE
       whether the original had it: it changes no offset, only the code of 0222CBD0 */
    TextObj unk4E94[56] __attribute__((aligned(4))); /* 0x4e94 */
    u8 unk5754; /* 0x5754 */
    u8 unk5755; /* 0x5755 */
    u8 unk5756; /* 0x5756 */
    u8 unk5757; /* 0x5757 */
    s8 unk5758; /* 0x5758 */
    s8 unk5759; /* 0x5759 */
    u8 unk575A; /* 0x575a */
    u8 unk575B; /* 0x575b */
    s32 unk575C; /* 0x575c */
    u8 unk5760[0x6869 - 0x5760];
    u8 unk6869; /* 0x6869 */
    u8 unk686A; /* 0x686a */
    u8 unk686B; /* 0x686b */
    s8 unk686C; /* 0x686c: frames left */
    u8 unk686D[3];
    s32 unk6870; /* 0x6870 */
    u8 unk6874; /* 0x6874 */
    u8 unk6875; /* 0x6875 */
    u8 guard[12]; /* 0x6876; a: unk6876 */
    u8 guardUnit[12]; /* 0x6882; a: unk6882 */
    u8 unk688E[8];
    u8 unk6896; /* 0x6896 */
    u8 unk6897;
    BattleObjFx objFx[6]; /* 0x6898; a: fx */
    s32 unk6C88; /* 0x6c88 */
    FadeSlot fades[2]; /* 0x6c8c */
    u8 unk6C92; /* 0x6c92 */
    u8 unk6C93; /* 0x6c93 */
    s8 unk6C94; /* 0x6c94: unit that acts */
    s8 unk6C95; /* 0x6c95 */
    u8 unk6C96; /* 0x6c96 */
    u8 unk6C97;
    u8 unk6C98; /* 0x6c98 */
    u8 unk6C99;
    u8 slotInit[12]; /* 0x6c9a */
    u8 unk6CA6[2];
    BattleFx fx[12]; /* 0x6ca8 */
    BattleShake shakes[12]; /* 0x6d68 */
    BattleFlash flash[12]; /* 0x6f18 */
    s8 unk6F48[6]; /* 0x6f48 */
    BattleSlot4 unk6F4E[6]; /* 0x6f4e */
    BattleSlot4 unk6F66[6]; /* 0x6f66 */
    u8 unk6F7E[2];
    BgScrollAnim bgAnimMain[4]; /* 0x6f80 */
    BgScrollAnim bgAnimSub[4]; /* 0x6fb0 */
    u8 unk6FE0[4]; /* 0x6fe0: palette slots, main screen */
    u8 unk6FE4[4]; /* 0x6fe4: the same, sub screen */
    u8 unk6FE8[4]; /* 0x6fe8: fade slots, main screen */
    u8 unk6FEC[4]; /* 0x6fec: the same, sub screen */
    s32 unk6FF0; /* 0x6ff0 */
    s32 unk6FF4; /* 0x6ff4 */
    u8 unk6FF8; /* 0x6ff8 */
    u8 unk6FF9[3];
    BgPos bgPosMain[4]; /* 0x6ffc */
    BgPos bgPosSub[4]; /* 0x701c */
    u8 unk703C;
    u8 unk703D; /* 0x703d */
    s8 unk703E; /* 0x703e: first unit picked */
    s8 unk703F; /* 0x703f: second unit picked */
    u8 unk7040; /* 0x7040: column */
    u8 unk7041; /* 0x7041 */
    s8 unk7042; /* 0x7042 */
    u8 unk7043[0x710C - 0x7043];
    s32 unk710C; /* 0x710c */
    u8 unk7110; /* 0x7110 */
    u8 unk7111; /* 0x7111 */
    s8 unk7112[10]; /* 0x7112 */
    s32 expGain[8]; /* 0x711c */
    s16 unk713C; /* 0x713c */
    u16 unk713E[5]; /* 0x713e */
    s32 scanId[5]; /* 0x7148 */
    s32 scanRate[6]; /* 0x715c */
    s32 unk7174; /* 0x7174 */
    s32 unk7178[6]; /* 0x7178 */
    u8 unk7190[6]; /* 0x7190 */
    s8 unk7196[6]; /* 0x7196 */
    BattleLevelUp lvl[6]; /* 0x719c */
    u8 unk71E4; /* 0x71e4 */
    u8 unk71E5; /* 0x71e5 */
    s8 unk71E6; /* 0x71e6 */
    u8 unk71E7; /* 0x71e7 */
    s32 unk71E8[3]; /* 0x71e8 */
    s8 unk71F4[3]; /* 0x71f4 */
    u8 unk71F7;
    DigimonData before; /* 0x71f8: a Digimon before its level-up, the record of 02032AE4 */
    DigimonData after; /* 0x735c: and after it */
    u8 linkChild; /* 0x74c0 */
    u8 unk74C1[5];
    u8 unk74C6; /* 0x74c6 */
    u8 unk74C7; /* 0x74c7 */
    u8 unk74C8; /* 0x74c8 */
    u8 unk74C9; /* 0x74c9 */
    u16 unk74CA; /* 0x74ca */
    u16 unk74CC; /* 0x74cc */
    u8 unk74CE[2];
    u8 phase; /* 0x74d0: step of a boss, 02248638 */
    u8 unk74D1[3];
} Battle; /* 0x74d4: 0222F540 clears that many bytes */

extern Battle *g_Battle; /* 0x02254440 */

/* The record of 0x164 bytes that 02032AE4 returns is DigimonData (globals.h); PartyDigimon was a second description of it
   */

/* Record that 02032C38 returns. The fields in front of the moves: 02229C90 copies them into a UnitCore */
typedef struct EnemyData {
    u16 species; /* 0x00 */
    s8 level; /* 0x02 */
    u8 unk3;
    s32 hp; /* 0x04 */
    s16 mp; /* 0x08 */
    s16 atk; /* 0x0a */
    s16 def; /* 0x0c */
    s16 spi; /* 0x0e */
    s16 spd; /* 0x10 */
    s16 eva; /* 0x12 */
    s16 res[8]; /* 0x14 */
    u8 elements; /* 0x24 */
    u8 unk25;
    s16 traits[4]; /* 0x26 */
    u16 moves[7]; /* 0x2e: 0xffff = none */
    s32 exp[8]; /* 0x3c */
    s16 unk5C; /* 0x5c */
    s16 fleeChance; /* 0x5e */
} EnemyData;

/* Record that 02032BA4 returns; size not known */
typedef struct BaseDigimon {
    u8 unk0[0x26];
    u8 elements; /* 0x26 */
    u8 unk27[7];
    u16 move; /* 0x2e: the move of the species */
    u16 learnMoves[4]; /* 0x30: moves it learns, 02246D8C */
    u8 unk38[5];
    u8 learnLv[4]; /* 0x3d: levels for them */
} BaseDigimon;

/* Record that 02032E4C returns, 0x1c bytes. The ROM reads the word at 0x10 as single bits (MoveData), as wider fields and
   as plain halves (MoveTargeting): two types, because one union would change the names in every body */
typedef struct MoveEffect {
    u8 type;
    u8 isPercent;
    s16 value;
} MoveEffect;
typedef struct MoveData {
    u16 unk0; /* 0x00 */
    s16 mpCost; /* 0x02 */
    u8 element; /* 0x04 */
    u8 kind; /* 0x05 */
    MoveEffect effects[2]; /* 0x06 */
    u8 unkE[2];
    u32 unk10_0 : 24; /* 0x10 */
    u32 flag24 : 1;
    u32 flag25 : 1;
    u32 flag26 : 1;
    u32 flag27 : 1;
    u32 flag28 : 1;
    u32 unk10_29 : 3;
    u8 duration; /* 0x14 */
    u8 accuracy; /* 0x15 */
    u8 crit; /* 0x16 */
    u8 unk17; /* 0x17 */
    u8 unk18[4];
} MoveData;
typedef struct MoveTargeting {
    u16 unk0;
    s16 mpCost;
    u8 element;
    u8 kind;
    MoveEffect effects[2]; /* 0x06 */
    u8 unkE[2];
    union {
        struct {
            u32 scope : 16;
            u32 count : 8;
            u32 range : 5;
            u32 unk29 : 1;
            u32 enemy : 1;
            u32 fixed : 1;
        } b;
        struct {
            u16 scope;
            u8 count;
            u8 range;
        } w;
    } t; /* 0x10 */
    u8 duration;
    u8 accuracy;
    u8 crit;
    u8 unk17;
    u8 unk18[4];
} MoveTargeting;

/* file 02227E20 */
void func_ov02_02227E20(s32 a, s32 v); /* only its address is used outside */
void func_ov02_02227E30(u8 arg);
void *func_ov02_02228C70(void);
s32 BattleRand(s32 n); /* 0x02228C7C */
void func_ov02_02228CD0(s32 id, void *res); /* res: the first 0x18 bytes of a BattleLayer or the like */
void func_ov02_02228D14(void *res);
/* Jumps to arm9 02058908, 02058B74, 020592D4, 0205967C, 02059724 */
void func_ov02_0222928C(void);
void func_ov02_02229298(void);
void func_ov02_022292A4(void);
void func_ov02_022292B0(void);
void func_ov02_022292BC(void);
/* Jumps to arm9 02059914, 02059940, 02059E38, 02059E9C, 0205A1D4, 0205A238, with the parameters of the target. Their callers
   extend the first one to s8 */
void func_ov02_022292C8(s8 i);
void func_ov02_022292D4(s8 i, s16 x, s16 y);
void func_ov02_022292E0(s8 i);
void func_ov02_022292EC(s8 i, s16 x, s16 y); /* x, y: 02074164+6c extends both to s16, the other 2 callers load them with ldrsh */
void func_ov02_022292F8(s8 i, u16 v);
void func_ov02_02229304(s8 i, s32 id, s16 a, s16 b);

/* file 022483E0 */
u8 Battle_TickBuff(Battle *battle, s32 idx); /* 0x022483E0 */
u8 Battle_TickAilment(Battle *battle, s32 idx); /* 0x022484DC */
s32 Battle_StatusActionOverride(Battle *battle, s32 idx); /* 0x02248528 */
s32 func_ov02_022485D4(Battle *battle, s32 idx);
s32 Battle_CheckDisobey(Battle *battle, s32 idx); /* 0x022485F4 */
s32 func_ov02_02248638(Battle *battle, s32 species, s32 peek);
void Battle_ResolveAction(Battle *battle, s8 idx); /* 0x02248DDC */
s32 func_ov02_0224B470(Battle *battle, s8 idx, s32 delta); /* idx of these two: definition s32; ROM narrow 1 of 1 */
s32 func_ov02_0224B520(Battle *battle, s8 idx, s32 delta);
s32 Battle_ComputeExpReward(Battle *battle); /* 0x0224B5C8 */
void func_ov02_0224B6D4(Battle *battle);
void Battle_ComputeScanRates(Battle *battle); /* 0x0224B93C */

/* file 0224C298 */
void AI_ChooseAction(Battle *battle, s8 idx); /* 0x0224C298 */

/* file 0224D8F8 */
void func_ov02_0224D8F8(void);
u8 func_ov02_0224D928(void);
void func_ov02_0224D938(void);
u8 func_ov02_0224DB78(void);

/* file 02250650 */
void func_ov02_02250650(void);
void func_ov02_02250690(void);
void func_ov02_0225072C(s32 a, s16 b, s16 c);
void func_ov02_02251444(void);
void func_ov02_02251458(void);
void func_ov02_022516C8(s16 a, s16 b);

#endif

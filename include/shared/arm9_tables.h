/* The game tables of arm9_data_020ef194: growth, items, traits, moves, links of the species, texts.
 * Widths are proven by the loads of the readers named at each table; names of fields come from the files that read them, unkNN = no
 * reader found. */
#ifndef SHARED_ARM9_TABLES_H
#define SHARED_ARM9_TABLES_H
#include "types.h"

/* Percentages by growth type */
typedef struct GrowthRate {
    s16 stat[4];
    s16 hp;
    s16 mp;
} GrowthRate;
typedef struct GrowthBonus {
    s16 stat[4];
    s16 hp;
    s16 mp;
    s16 unkC;           /* for Digimon.unk52 */
} GrowthBonus;

/* Whom a move or an item can be used on (last word of ItemRow, word 0x10 of MoveRow); read as single bits, as these fields
   (MoveTargeting in ov02.h) and as bytes */
typedef struct UseBits {
    u32 scope : 16;
    u32 count : 8;
    u32 range : 5;
    u32 unk29 : 1;
    u32 enemy : 1;
    u32 fixed : 1;
} UseBits;

/* Row of 020EF3A8 (02032D88) */
typedef struct ItemRow {
    u16 id;             /* 0x00: number of the row + 0x56 */
    s16 unk2;           /* 0x02: 10 in all rows, no reader found */
    s16 price;          /* 0x04 */
    s16 unk6;           /* 0x06 */
    u16 script;         /* 0x08: number of the animation script, halved */
    u8 kind;            /* 0x0a */
    u8 mode;            /* 0x0b */
    s16 value;          /* 0x0c */
    u8 unkE[2];
    UseBits use;        /* 0x10 */
} ItemRow;

/* Row of 020F01F0 (02032E70) */
typedef struct TraitRow {
    u16 id;             /* 0x00: number of the row */
    u16 stack;          /* 0x02: 0 = only the largest value counts */
    u8 effect;          /* 0x04 */
    u8 mode;            /* 0x05: 0 = plain value, else percent */
    s16 value;          /* 0x06 */
} TraitRow;

/* Row of 020F547C (02032E4C) */
typedef struct MoveRowEffect {
    u8 type;
    u8 isPercent;
    s16 value;
} MoveRowEffect;
typedef struct MoveRow {
    u16 id;             /* 0x00: number of the row */
    s16 mpCost;         /* 0x02 */
    u8 element;         /* 0x04 */
    u8 kind;            /* 0x05 */
    MoveRowEffect effects[2];   /* 0x06 */
    u8 unkE[2];
    UseBits use;        /* 0x10 */
    u8 duration;        /* 0x14 */
    u8 accuracy;        /* 0x15 */
    u8 crit;            /* 0x16 */
    u8 unk17;
    u8 unk18;
    u8 unk19[3];
} MoveRow;

/* Row of 020F8D08 */
typedef struct SpeciesLink {
    s32 unk0;           /* 0x00: number of the row */
    s32 unk4;
    s32 unk8;
    u16 unkC;
    u16 unkE;
} SpeciesLink;

extern const s8 D_020EF194[5][5];       /* change of Digimon.unk52, by old and new stage: 0203154C, 02031DCC */
extern const GrowthRate D_020EF1B0[7];  /* by growth type, normal change: 0203109C, 02031A14 */
extern const GrowthRate D_020EF204[7];  /* the same: 0203154C, 02031DCC */
extern const GrowthBonus D_020EF2B8[7]; /* 02032220 */
extern const ItemRow D_020EF3A8[57];    /* 02032D88 */
extern const TraitRow D_020F01F0[177];  /* 02032E70 */
extern const s32 D_020F0778[397];       /* 02032E88: numbers of species, ov07 022A2C18 and ov11 make their lists from it */
extern const MoveRow D_020F547C[517];   /* 02032E4C */
extern const SpeciesLink D_020F8D08[932];       /* 02030698 to 02030700 */

/* Text tables for 0203D714: distances from the start of the table, then the texts as numbers of letters (0x20 = A, 0x3a = a, 0 = space,
   0xfffd = new line, 0xfff0 to 0xfff3 = inserted text), each ends with 0xffff */
typedef struct EncounterTexts {
    u32 offset[1];
    u16 text[45];
} EncounterTexts;
extern const EncounterTexts g_020EF258; /* ov07 022A34EC */
typedef struct GroundTexts {
    u32 offset[7];
    u16 text[56];
} GroundTexts;
extern const GroundTexts g_020EF31C;    /* ov07 022A3744: kinds of ground */
typedef struct StateTexts {
    u32 offset[62];
    u16 text[451];
} StateTexts;
extern const StateTexts D_020EF81C;     /* 0203DC60, 0203DCD4, 0203DD40, 0203DDB4, 0203DE28 */
typedef struct ItemTexts {
    u32 offset[57];
    u16 text[567];
} ItemTexts;
extern const ItemTexts D_020EFC9C;      /* 0203D528: items 0x56 to 0x8e */
typedef struct PlaceTexts {
    u32 offset[76];
    u16 text[927];
} PlaceTexts;
extern const PlaceTexts g_020F0DAC;     /* 0203DE9C, 020CA5F8, ov07 022A3744: places */
typedef struct EggTexts {
    u32 offset[131];
    u16 text[1394];
} EggTexts;
extern const EggTexts D_020F161C;       /* 0203D528: items 0x121 to 0x1a3 */
typedef struct EquipTexts {
    u32 offset[146];
    u16 text[1629];
} EquipTexts;
extern const EquipTexts D_020F230C;     /* 0203D528: items 0x8f to 0x120 */
typedef struct HelpTexts {
    u32 offset[86];
    u16 text[1936];
} HelpTexts;
extern const HelpTexts D_020F3210;      /* 0203DF2C: help lines of the menus */
typedef struct TraitTexts {
    u32 offset[177];
    u16 text[1943];
} TraitTexts;
extern const TraitTexts D_020F4288;     /* 0203D800: names of the traits (020F01F0 has as many rows) */

#endif

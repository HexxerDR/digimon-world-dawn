/* The tables of the game (items_moves_traits.c): growth, items, traits, moves, links of the species, texts. */
#ifndef SHARED_DIGIMON_TABLES_H
#define SHARED_DIGIMON_TABLES_H
#include "types.h"

/* ---- constants ---- */

/* Rows of gMoves and gTraits */
enum {
    MOVE_COUNT = 517,
    TRAIT_COUNT = 177
};

/* EvoCond.kind, conditions for a digivolution; the value is what is needed */
enum {
    EVO_NOTHING = 0,
    EVO_LEVEL = 1,
    EVO_EXP_DRAGON = 2,
    EVO_EXP_BEAST = 3,
    EVO_EXP_AQUAN = 4,
    EVO_EXP_BIRD = 5,
    EVO_EXP_INSECT_PLANT = 6,
    EVO_EXP_MACHINE = 7,
    EVO_EXP_DARK = 8,
    EVO_EXP_HOLY = 9,
    EVO_EXP_ALL = 10,           /* sum of the eight */
    EVO_ATTACK = 11,
    EVO_DEFENSE = 12,
    EVO_SPEED = 13,
    EVO_SPIRIT = 14,
    EVO_APTITUDE = 15,
    EVO_STRESS_A = 16,          /* always met; the menus call both STRESS, but DigimonData.stress is not compared */
    EVO_STRESS_B = 17,
    EVO_FRIENDSHIP = 18,        /* at least the value */
    EVO_FRIENDSHIP_MAX = 19,    /* at most the value */
    EVO_ITEM = 20,              /* the item is in the bag */
    EVO_OWNS_SPECIES = 21,      /* it is among the Digimon now */
    EVO_OWNED_SPECIES = 22,     /* it was at some time */
    EVO_ALWAYS = 23,            /* always met */
    EVO_PLAY_TIME = 24          /* hours */
};

/* ---- types ---- */

/* Percentages for the values of a Digimon that changes, by growth type */
typedef struct GrowthRate {
    s16 stat[4];
    s16 hp;
    s16 mp;
} GrowthRate;

/* What a Digimon out of scan data gets on top, by growth type */
typedef struct GrowthBonus {
    s16 stat[4];
    s16 hp;
    s16 mp;
    s16 aptitude;           /* added to DigimonData.aptitude */
} GrowthBonus;

/* Whom a move or an item can be used on. battle_work.h has types of its own for the rows of the moves (MoveData, MoveTargeting), because
   the battle reads this word in other ways */
typedef struct UseBits {
    u32 scope : 16;
    u32 count : 8;
    u32 range : 5;
    u32 unusedBit : 1;
    u32 ownSide : 1;
    u32 fixed : 1;
} UseBits;

typedef struct ItemRow {
    u16 id;             /* 0x00: number of the row + 0x56 */
    s16 alwaysTen;      /* 0x02: 10 in all rows, nothing reads it */
    s16 price;          /* 0x04 */
    s16 usePlace;       /* 0x06: 2 = only in battle, the bag refuses it; 0 = what heals, 1 = items 0x83 to 0x8e, gate disk and shell among them */
    u16 script;         /* 0x08: number of the animation script, halved */
    u8 kind;            /* 0x0a: ITEM_KIND_... */
    u8 mode;            /* 0x0b */
    s16 value;          /* 0x0c */
    u8 pad[2];
    UseBits use;        /* 0x10 */
} ItemRow;

typedef struct TraitRow {
    u16 id;             /* 0x00: number of the row */
    u16 stack;          /* 0x02: 0 = only the largest value counts */
    u8 effect;          /* 0x04: TRAIT_... */
    u8 mode;            /* 0x05: 0 = plain value, else percent */
    s16 value;          /* 0x06 */
} TraitRow;

typedef struct MoveRowEffect {
    u8 type;
    u8 isPercent;
    s16 value;
} MoveRowEffect;

typedef struct MoveRow {
    u16 id;             /* 0x00: number of the row */
    s16 mpCost;         /* 0x02 */
    u8 element;         /* 0x04: ELEMENT_... */
    u8 kind;            /* 0x05: MOVE_ATTACK, ... */
    MoveRowEffect effects[2];   /* 0x06 */
    u8 pad[2];
    UseBits use;        /* 0x10 */
    u8 duration;        /* 0x14 */
    u8 accuracy;        /* 0x15 */
    u8 crit;            /* 0x16 */
    u8 stunChance;      /* 0x17: percent for AILMENT_STUN, only against units that still have a turn */
    u8 level;           /* 0x18: the menus show it with LV beside the move */
    u8 unused[3];       /* 0 in all rows */
} MoveRow;

/* The pictures of a species */
typedef struct SpeciesLink {
    s32 id;             /* 0x00: number of the row */
    s32 character;      /* kind of the map character */
    s32 battleSprite;   /* number of the battle picture */
    u16 face;           /* sprite number of the face, drawn beside a name or a status */
    u16 battleIcon;     /* sprite number of the small figure in the row of icons of the battle */
} SpeciesLink;

/* Text tables for Text_Get and its sisters: distances from the start of the table, then the texts as numbers of letters (0x20 = A,
   0x3a = a, 0 = space, 0xfffd = new line, 0xfff0 to 0xfff3 = inserted text); each ends with 0xffff */
typedef struct EncounterTexts {
    u32 offset[1];
    u16 text[45];
} EncounterTexts;

typedef struct GroundTexts {
    u32 offset[7];
    u16 text[56];
} GroundTexts;

typedef struct StateTexts {
    u32 offset[62];
    u16 text[451];
} StateTexts;

typedef struct ItemTexts {
    u32 offset[57];
    u16 text[567];
} ItemTexts;

typedef struct PlaceTexts {
    u32 offset[76];
    u16 text[927];
} PlaceTexts;

/* The names of the items 0x121 to 0x1a3: the key items, and the DigiEggs among them */
typedef struct KeyItemTexts {
    u32 offset[131];
    u16 text[1394];
} KeyItemTexts;

typedef struct EquipTexts {
    u32 offset[146];
    u16 text[1629];
} EquipTexts;

typedef struct HelpTexts {
    u32 offset[86];
    u16 text[1936];
} HelpTexts;

typedef struct TraitTexts {
    u32 offset[177];
    u16 text[1943];
} TraitTexts;

/* ---- variables ---- */

extern const s8 gDegenerateAptitudeBonus[5][5]; /* rise of DigimonData.aptitude in a degeneration, by old and new stage */
extern const GrowthRate gDigivolveRates[7];     /* by growth type */
extern const GrowthRate gDegenerateRates[7];
extern const GrowthBonus gScanDataGrowth[7];
extern const ItemRow gItems[57];                /* items 0x56 to 0x8e */
extern const TraitRow gTraits[177];
extern const s32 gSpeciesList[397];             /* numbers of the species that stand in the DigimonGallery */
extern const MoveRow gMoves[517];
extern const SpeciesLink gSpeciesLinks[932];
extern const EncounterTexts gEncounterTexts;
extern const GroundTexts gGroundTexts;          /* kinds of ground */
extern const StateTexts gStateTexts;            /* words for families, personalities, growth types, tamer ranks ... */
extern const ItemTexts gItemNames;              /* items 0x56 to 0x8e */
extern const PlaceTexts gPlaceNames;
extern const KeyItemTexts gKeyItemNames;        /* items 0x121 to 0x1a3 */
extern const EquipTexts gEquipNames;            /* items 0x8f to 0x120 */
extern const HelpTexts gHelpTexts;              /* help lines of the menus */
extern const TraitTexts gTraitNames;

#endif

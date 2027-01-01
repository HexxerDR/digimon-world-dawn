/* The save data and its records: Digimon, farms, bag, quests, the place on the map; and the names for their values. */
#ifndef SHARED_SAVE_DATA_H
#define SHARED_SAVE_DATA_H
#include "types.h"
#include "shared/common.h"

/* ---- constants ---- */

/* Numbers of species: below SPECIES_FIRST are people and things */
enum {
    SPECIES_FIRST = 0x41,
    SPECIES_END = 0x1f5,
    SPECIES_NONE = -1,
    SPECIES_LIST_COUNT = 397    /* entries of gSpeciesList: the species that stand in the DigimonGallery */
};

/* DigimonData.stage, Species_GetStage. The words are the game's */
enum {
    STAGE_IN_TRAINING = 0,
    STAGE_ROOKIE = 1,
    STAGE_CHAMPION = 2,
    STAGE_ULTIMATE = 3,
    STAGE_MEGA = 4
};

/* DigimonData.family, Species.family and the places of DigimonData.exp and farmExp */
enum {
    FAMILY_HOLY = 0,
    FAMILY_DARK = 1,
    FAMILY_DRAGON = 2,
    FAMILY_BEAST = 3,
    FAMILY_BIRD = 4,
    FAMILY_MACHINE = 5,
    FAMILY_AQUAN = 6,
    FAMILY_INSECT_PLANT = 7,
    FAMILY_UNKNOWN = 8
};

/* Elements of the moves, and places of DigimonData.resist and Species.resist. The word lists of the game have Energy for Steel */
enum {
    ELEMENT_HOLY = 0,
    ELEMENT_DARK = 1,
    ELEMENT_FIRE = 2,
    ELEMENT_EARTH = 3,
    ELEMENT_WIND = 4,
    ELEMENT_STEEL = 5,
    ELEMENT_WATER = 6,
    ELEMENT_THUNDER = 7
};

/* DigimonData.growth, Species.growth: rows of gDigivolveRates, gDegenerateRates, gScanDataGrowth */
enum {
    GROWTH_BALANCE = 0,
    GROWTH_ATTACKER = 1,
    GROWTH_TANK = 2,
    GROWTH_TECHNICAL = 3,
    GROWTH_SPEED = 4,
    GROWTH_HP = 5,
    GROWTH_MP = 6
};

/* SaveData.tamerRank */
enum {
    TAMER_NORMAL = 0,
    TAMER_BRONZE = 1,
    TAMER_SILVER = 2,
    TAMER_GOLD = 3,
    TAMER_PLATINUM = 4,
    TAMER_LEGEND = 5
};

/* DigimonData.personality; Species.personalities has one bit for each */
enum {
    PERSONALITY_LAZY = 0,
    PERSONALITY_ENERGETIC = 1,
    PERSONALITY_SCARED = 2,
    PERSONALITY_WILD = 3,
    PERSONALITY_COOL = 4,
    PERSONALITY_PRISSY = 5,
    PERSONALITY_OBEDIENT = 6,
    PERSONALITY_GRACEFUL = 7
};

/* Places of DigimonData.stat, Species.stat, GrowthRate.stat */
enum {
    STAT_ATTACK = 0,
    STAT_DEFENSE = 1,
    STAT_SPIRIT = 2,
    STAT_SPEED = 3
};

/* Largest values that a Digimon can have */
enum {
    MAX_STAT = 999,
    MAX_HP_MP = 9999,
    MAX_LEVEL = 99,             /* of the aptitude too, which is the highest level a Digimon can reach */
    MAX_FRIENDSHIP = 100
};

/* DigimonData.stress: one more with every training by hand; a Digimon with the most of it is refused */
enum {
    MAX_STRESS = 5
};

/* DigimonData.resist, for Digimon_ChangeResist */
enum {
    MIN_RESIST = -500,
    MAX_RESIST = 1400
};

/* Status ailments, in battle and in DigimonData. Item_UseOnDigimon cures 0, 1, 3 and 4 with the items for them */
enum {
    AILMENT_POISON = 0,
    AILMENT_CONFUSION = 1,
    AILMENT_DEATH = 2,              /* only as a resistance */
    AILMENT_PARALYSIS = 3,
    AILMENT_SLEEP = 4,
    AILMENT_STUN = 5                /* costs the unit its turn, as the help text says of "Stunned"; the panels show no icon for it */
};

/* DigimonData.flags and Digimon_GetFlags */
enum {
    DIGIMON_GUEST = 2,              /* a friend's Digimon that is here for Wireless Training */
    DIGIMON_AWAY = 4,               /* own Digimon that is at a friend's for Wireless Training */
    DIGIMON_QUEST_CLIENT = 8,       /* asks for the quest that is running */
    DIGIMON_MATCHING_EGG = 0x10,    /* DigiEgg out of Matching */
    DIGIMON_NOT_FREE = 0x1e,        /* the four above: with any of them a Digimon can do nothing on the DigiLab PC */
    DIGIMON_FROM_SCAN_DATA = 0x40,
    DIGIMON_TRADED = 0x80,          /* its Trade Bonus is given */
    DIGIMON_NOT_IN_LIST = 0x100     /* the list leaves it out. The DigiLab PC sets it for those that do not fit */
};

/* DigimonData.farmEvents: what a Digimon will talk about on the farm */
enum {
    FARM_TALK_INTRODUCTION = 1,
    FARM_TALK_MOVED_IN = 2,
    FARM_TALK_DISCONTENT = 4,       /* friendship below 20 */
    FARM_TALK_ANGER = 8,            /* friendship below 10 */
    FARM_TALK_DISPLEASED = 0xc,     /* the two together */
    FARM_TALK_NEW_FARM = 0x10,      /* guess */
    FARM_TALK_NEW_MEMBER = 0x20,
    FARM_TALK_NEW_GOODS = 0x40,
    FARM_TALK_GIFT = 0x80,          /* set after TALK_GIFT */
    FARM_TALK_QUIZ = 0x100,
    FARM_TALK_QUESTION = 0x200,
    FARM_TALK_TALKED = 0x400,       /* somebody talked to it; stays when a farm takes it in */
    FARM_TALK_TRAINED = 0x800,      /* trained by hand */
    FARM_TALK_ANY_TALKED = 0xc00,   /* the two together: somebody looked after it in this round */
    FARM_TALK_USED = 0x1000,        /* used in this round of training */
    FARM_TALK_SILENT_ROUND = 0x4000,        /* added for every round in which nobody talked to it */
    FARM_TALK_SILENT_ROUNDS = 0xc000        /* the counter: at three the friendship rises by 2 */
};

/* Sizes of the save data's lists, and what stands in a free place of them */
enum {
    MAX_DIGIMON = 40,
    SAVE_FARM_COUNT = 4,
    PARTY_ACTIVE = 5,           /* places 0 to 4 */
    PARTY_RESERVE_END = 8,      /* places 5 to 7 */
    PARTY_SIZE = 10,
    TRAITS_PER_DIGIMON = 4,
    MOVES_PER_DIGIMON = 7,      /* the menus show five of them and the move of the species */
    NO_MOVE = 0xffff,
    NO_TRAIT = -1,              /* DigimonData.traits */
    NO_SPECIES_TRAIT = 0xff     /* Species.traits, bytes */
};

/* Rows of gEggKinds and of SaveData.eggRecords; entries of SaveData.farmActions */
enum {
    EGG_KINDS = 64,
    FARM_ACTION_COUNT = 8
};

/* Places of SaveData.wirelessRecord and of the partner's copy of it; nothing uses the others */
enum {
    LINK_RECORD_WINS = 2,
    LINK_RECORD_LOSSES = 3,
    LINK_RECORD_MATCHINGS = 4,
    LINK_RECORD_MAX = 999
};

/* Steps of SaveData.playTime */
enum {
    PLAY_TIME_SECOND = 64,
    PLAY_TIME_MINUTE = 3840,
    PLAY_TIME_HOUR = 230400
};

/* ---- types ---- */

/* A farm of the player */
typedef struct SaveFarm {
    s32 id;             /* 0x00: 0 = none */
    s32 ownerId;        /* 0x04: copy of SaveData.playerId */
    u16 name[10];       /* 0x08: 0xffff = end */
    s8 terrain;         /* 0x1c: the terrain board in use, 0 to 16 */
    s8 bgmBoard;        /* 0x1d: the BGM board in use, 0 to 8 */
    u8 unusedA[5];
    s8 maxMembers;      /* 0x23: how many members fit */
    s8 maxSpace;        /* 0x24: space for farm goods */
    u8 unusedB[3];
    u32 terrainBoards;  /* 0x28: the boards that the farm owns, bits 0 to 16 */
    u32 bgmBoards;      /* 0x2c: the same, bits 0 to 8 */
    s32 goods[8];       /* 0x30: ids of SaveItem, 0 = end */
    s32 members[8];     /* 0x50: ids of Digimon, 0 = end */
    s32 newMember;      /* 0x70: the member that came last, the others talk about it; or 0 */
    s32 newGoods;       /* 0x74: id of new farm goods that the members talk about; or 0 */
} SaveFarm; /* 0x78 */

/* A piece of farm goods that the player owns */
typedef struct SaveItem {
    s32 id;
    u16 kind;
    u8 unused[0xe];
} SaveItem; /* 0x14 */

/* What a Digimon did with goods on a farm */
typedef struct FarmAction {
    s32 farm;           /* 0 to 3, -1 = none */
    s32 digimonId;      /* 0 = free entry */
    s32 goodsKind;      /* kind of goods, for Goods_GetEffect and Goods_GetName */
    s8 result;          /* of Goods_DrawResult, TRAINING_...; -1 = goods that play an event, or none */
} FarmAction; /* 0x10 */

/* A piece of equipment in the bag */
typedef struct ItemSlot {
    s32 id;             /* 0 or -1 = empty */
    u16 kind;
    u16 pad;
    s32 owner;          /* id of the Digimon that wears it */
} ItemSlot;

/* Items of one kind in the bag */
typedef struct BagStack {
    s32 instanceId;     /* a number of its own, 0 = empty */
    u16 id;             /* 0xffff = empty */
    s16 count;
} BagStack;

/* What the player has done with one species; each goes up to 999 */
typedef struct SpeciesCount {
    u32 met : 10;
    u32 defeated : 10;
    u32 scanData : 10;  /* percent */
    u32 unusedBits : 2;
} SpeciesCount;

/* What the player knows of one kind of DigiEgg out of Matching (row of gEggKinds) */
typedef struct EggRecord {
    u8 hatched;         /* bit n = species n of the kind has come out of an egg */
    s8 count;           /* eggs of this kind so far, up to 99 */
    s16 parentSpeciesA; /* the parents of the largest egg */
    s16 parentSpeciesB;
    s16 bestSize;       /* size of the largest egg in millimetres */
} EggRecord;

/* The species that a Digimon has been */
typedef struct EvoLine {
    s32 stages;         /* 0x00: bits of the stages that are still open */
    s32 species[5];     /* 0x04: one for each stage, -1 = none */
    u16 seen[0x1f];     /* 0x18: one bit for each species; 496 to 500 lie in seenLast */
    u8 seenLast;
    u8 stage;           /* 0x57: STAGE_... */
} EvoLine; /* 0x58 */

/* A species, record of the files /dat/dm/ (Species_GetRecord): the values a new Digimon of it has. Eight records to a file */
typedef struct Species {
    u16 id;             /* 0x00: 0 to 415, the place in the files of dat/dm. The record of an enemy has its species there */
    s8 level;           /* 0x02: 0 = the species is not in the game */
    u8 family;          /* 0x03: FAMILY_... */
    s32 hp;             /* 0x04 */
    s16 mp;             /* 0x08 */
    s16 stat[4];        /* 0x0A: STAT_... */
    s16 evasion;        /* 0x12 */
    s8 aptitude;        /* 0x14 */
    u8 padA;            /* nobody reads it */
    s16 resist[8];      /* 0x16: ELEMENT_... */
    u8 elements;        /* 0x26: the battle's word for it */
    u8 personalities;   /* 0x27: one bit per PERSONALITY_..., Personality_Choose picks one */
    u8 traits[4];       /* 0x28: NO_SPECIES_TRAIT = none */
    u8 ownTrait;        /* 0x2C: the fifth trait, which every Digimon of the species has */
    u8 growth;          /* 0x2D: GROWTH_..., row of gDigivolveRates, gDegenerateRates and gScanDataGrowth */
    u16 ownMove;        /* 0x2E: the sixth move, which every Digimon of the species has */
    u16 learnMoves[4];  /* 0x30: a new Digimon has only the first */
    u8 unusedA;         /* nobody reads it */
    u8 habitat;         /* 0x39: number of its text in gPlaceNames; only the gallery (gallery.c) reads it */
    u8 unusedB;         /* nobody reads it */
    u8 inGallery;       /* 0x3B: 0 or 1 in the files (once 3), only compared with 0; 0 = the species is not in the gallery */
    u8 expCurve;        /* 0x3C */
    u8 learnLevels[7];  /* 0x3D: the first four are the levels for learnMoves */
} Species; /* 0x44 */

/* A condition for a digivolution, EvoCond_Check */
typedef struct EvoCond {
    u32 kind;           /* EVO_... */
    s32 value;
} EvoCond;

/* What a species comes from and can change into, record of the files /dat/sk/. All three conditions of a change must be met. */
typedef struct EvoData {
    s32 from;           /* 0x00: SPECIES_NONE = none */
    s32 to[3];          /* 0x04: SPECIES_NONE = none */
    EvoCond fromCond[3];    /* 0x10: for degenerating */
    EvoCond toCond[3][3];   /* 0x28: [number in to][condition] */
} EvoData;

/* Parent or partner as other records keep it: a species and the owner's name in bytes */
typedef struct LinkName {
    s16 species;        /* -1 = none */
    u8 name[6];         /* 0xff = end */
} LinkName;

/* Last part of DigimonData: where a Digimon out of Matching comes from */
typedef struct Lineage {
    LinkName ancestors[6];  /* 0 and 1 the parents, 2 to 5 their parents */
    u8 owner[8];            /* 0x30: name of the player */
} Lineage; /* 0x38 */

/* A Digimon of the player */
typedef struct DigimonData {
    s32 id;             /* 0x00: 0 = free */
    s32 species;        /* 0x04 */
    s16 name[9];        /* 0x08: -1 = end */
    u8 family;          /* 0x1a: FAMILY_..., 0 to 7, from the species */
    u8 expCurve;        /* row of the table of experience for each level, from the species */
    u8 growth;          /* 0x1c: GROWTH_... */
    u8 personality;     /* PERSONALITY_... */
    u8 stage;           /* 0x1e: STAGE_... */
    u8 eggData[3];      /* of a DigiEgg out of Matching: s8 its kind (row of gEggKinds), then s16 its size in millimetres */
    s16 traits[4];      /* 0x22: rows of gTraits, -1 = none */
    u8 padA[2];
    s32 traitSpecies[4];    /* 0x2c: what species it was when it got the trait; the first is the species it started as */
    s32 hp;             /* 0x3c */
    s32 hpMax;          /* 0x40 */
    s16 mp;             /* 0x44 */
    s16 mpMax;          /* 0x46 */
    s16 stat[4];        /* 0x48: by STAT_... */
    s16 evasion;        /* 0x50 */
    s16 aptitude;       /* 0x52: 1 to 99, the highest level it can reach */
    u16 moves[7];       /* 0x54: rows of gMoves, 0xffff = none */
    u16 learnedMoves[7];    /* 0x62: guess, always 0xffff = none; a menu shows a move without its level if it is another value */
    s16 friendship;     /* 0x70: 0 to 100 */
    s16 stress;         /* 0x72: 0 to MAX_STRESS */
    u8 padB[2];
    s16 level;          /* 0x76 */
    s32 exp[9];         /* 0x78: by FAMILY_...; the ninth is never used */
    s32 expToNextLevel; /* 0x9c */
    u16 farmExp[8];     /* 0xa0: by FAMILY_..., experience out of farm training that waits to be given */
    EvoLine line;       /* 0xb0 */
    s16 resist[8];      /* 0x108: by ELEMENT_... */
    u16 ailment;        /* 0x118: AILMENT_..., 0xffff = none */
    u8 padC[2];
    u32 farmEvents;     /* 0x11c: bits FARM_TALK_... */
    u16 flags;          /* 0x120: bits DIGIMON_... */
    u8 elements;        /* from the species */
    u8 padD;
    s32 ownerPlayerId;  /* 0x124: SaveData.playerId of the friend it belongs to, 0 = own */
    u8 ownerDigimonId[4];   /* 0x128: its id in the game of that friend, a word */
    Lineage lineage;    /* 0x12c */
} DigimonData; /* 0x164 */

/* The characters of the sub screen as Character_SaveAll saves them; Character_RestoreAll and Character_RestoreTrail read them back.
   SavedCharacterAct is what a character does, one block of MapCharacter. Its pointers mean nothing after loading */
typedef struct SavedCharacterAct {
    s32 action;         /* ACTION_..., 0 to 6 */
    void *owner;        /* the character */
    void *trail;
    s32 rest[14];       /* what else belongs to the action */
} SavedCharacterAct;

typedef struct SavedCharacter {
    s16 x;
    s16 y;
    u16 kind;           /* 0xffff = none */
    u8 pad6[2];
    s32 slot;
    u32 flags;          /* CHARACTER_... */
    s16 pose;
    u16 priority;
    u16 order;
    u16 palette;
    u8 layer;
    u8 pad19[3];
    SavedCharacterAct act;
} SavedCharacter; /* 0x60 */

typedef struct SavedCharacters {
    SavedCharacter characters[0x30];
    u8 trail[0x32c];    /* copy of sPlayerTrail */
    u8 paths[0x1000];   /* copy of sPaths */
} SavedCharacters; /* 0x252c */

/* How far a map is scrolled, one for each screen; the save data holds a copy of that of the sub screen */
typedef struct MapScroll {
    u16 map;            /* 0x00: number of the map */
    u16 unused2;
    Split32 x;          /* 0x04 */
    Split32 y;          /* 0x08 */
    u16 w;              /* 0x0c: tiles */
    u16 h;              /* 0x0e */
    Split32 baseX;      /* 0x10: where the view stands when no character has the camera */
    Split32 baseY;      /* 0x14 */
    Split32 layerX[3];  /* 0x18 */
    Split32 layerY[3];  /* 0x24 */
    u16 layerW[3];      /* 0x30 */
    u16 layerH[3];      /* 0x36 */
    Split32 remainX;    /* 0x3c: the rest of the way of Map_ScrollToSub */
    Split32 remainY;    /* 0x40 */
    s32 stepX;          /* 0x44: its part for a frame */
    s32 stepY;          /* 0x48 */
    s16 dirX;           /* 0x4c: its direction, -1, 0 or 1 */
    s16 dirY;           /* 0x4e */
    u16 encounterTable; /* 0x50: 0xffff = none */
    u16 battleBackground;   /* 0x52 */
    u32 encounterSum;   /* 0x54: grows with every step until a battle begins */
    u16 encounterSteps; /* 0x58: 0 to 99, then a new encounterGain is drawn */
    u16 encounterGain;  /* 0x5a */
    u16 backColor;      /* 0x5c: color */
    s16 battleMusic;    /* 0x5e */
    s32 task;           /* 0x60: -1 = none */
} MapScroll; /* 0x64 */

/* The place on the map, last part of the save data */
typedef struct SaveMap {
    u16 map;            /* the map that the script belongs to */
    u16 unused2;
    SavedCharacters characters; /* 0x04 */
    MapScroll scroll;   /* 0x2530: copy of that of the sub screen */
    u8 areas[0x140];    /* 0x2594: copy of the map's 32 areas (MapArea) */
} SaveMap; /* 0x26d4 */

/* The save data, one object of 0x7b2c bytes: gSaveData in save_data.c, which is written as it is into the backup memory */
typedef struct SaveData {
    u8 header[0x20];            /* 0x0000: a text of up to 7 bytes stands at 0x10 */
    u8 friendRoster[0x210];     /* 0x0020: a FriendRoster (friend_codes.c) */
    s32 version;                /* 0x0230: 1000, a save with another value is not accepted */
    s32 playerId;               /* 0x0234: random number of a new game, by which friends and farms know the player */
    s16 name[6];                /* 0x0238: text, -1 = end */
    u32 money;                  /* 0x0244 */
    s32 unusedA;
    u32 playTime;               /* 0x024c: in steps of PLAY_TIME_SECOND */
    u32 trainingProgress;       /* 0x0250: of the farm training, 0 again after a round */
    u8 unusedB[4];
    s16 trainingRound;          /* 0x0258: 1 in a new game, one more after each farm training, 0 to 999 */
    u8 padA[2];
    u32 lastId;                 /* 0x025c: number of the last record (Digimon, farm, item) */
    s32 party[10];              /* 0x0260: ids, 0 = none; 0 to 4 active, 5 to 7 reserve */
    DigimonData digimon[0x28];  /* 0x0288 */
    u8 tamerRank;               /* 0x3a28: TAMER_... */
    u8 padB[3];
    s32 tamerPoints;            /* 0x3a2c: 0 to 999999 */
    u8 unusedC[4];
    SaveFarm farms[4];          /* 0x3a34 */
    SaveItem farmGoods[50];     /* 0x3c14 */
    FarmAction farmActions[8];  /* 0x3ffc: goods that Digimon on the farms have used, shown after the training */
    u8 unusedD[4];
    s32 questClientId;          /* 0x4080: Digimon that has asked for the quest, or 0 */
    s16 questId;                /* 0x4084: the running quest, -1 = none */
    s16 highestLevel;           /* 0x4086 */
    s16 mostDigimon;            /* 0x4088: the most Digimon the player has had at once */
    s16 highestDamage;          /* 0x408a: 0 to 9999 */
    ItemSlot equipment[99];     /* 0x408c: items 0x8f to 0x120, each with the Digimon that wears it */
    BagStack itemStacks[57];    /* 0x4530: items 0x56 to 0x8e */
    u16 keyItems[0x84];         /* 0x46f8: items 0x121 to 0x1a3, 0xffff = free; the last place is never used */
    u16 flags[0x13A];           /* 0x4800: bits 0 to 0x1387, FLAG_... */
    SpeciesCount speciesCounts[501];    /* 0x4a74: by species */
    u16 wirelessRecord[8];      /* 0x5248: by LINK_RECORD_... */
    EggRecord eggRecords[64];   /* 0x5258: one for each kind of DigiEgg out of Matching */
    SaveMap map;                /* 0x5458 */
} SaveData;
#endif

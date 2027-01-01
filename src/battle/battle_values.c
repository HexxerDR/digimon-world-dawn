/* What a battle is started with (enemies, place, music, flags), the random encounters, moves and items that heal, the traits, and the sums
 * over traits and equipment for every value of a Digimon; experience and level-ups.
 *
 * 84 functions, arm9 0x020540A4-0x02056C7C. Compiler flag: -str noreuse (the text "/dat/btchr/chrsize.bin" stands in the ROM twice).
 * Not -ipa file: that would sort the three texts in front of the tables.
 * Why this is a file of its own and not one with battle_scene.c: from here on every variable is reached from 0x0216C5A8, the start of
 * this file's "= 0" variables; the variables in front of that address are each loaded by their own, and in one file such variables
 * would stand behind the "= 0" ones; the .rodata and .data belong to this part only. */
#include "types.h"
#include "shared/battle.h"
#include "shared/battle_work.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/maps.h"
#include "shared/menu.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_data.h"

/* the condition of an encounter that is always true */
enum {
    NO_CONDITION = 0xc80
};

enum {
    ENCOUNTER_MEMORY = 0x46000,     /* bytes for the pictures of the chosen species */
    ENCOUNTER_WIDTH = 0x5a0,        /* sum of the widths of the line-up */
    ENCOUNTER_SPECIES = 3,          /* different species in one line-up */
    ENCOUNTER_DROPS = 0x30,
    PICTURE_FILE_MEMORY = 0xc28     /* bytes for each of the two files with the sizes of the battle pictures */
};

enum {
    EQUIP_CACHE_SIZE = 27,          /* three pieces each for nine Digimon */
    CACHE_FREE = 0xffff
};

enum {
    UNKNOWN_SPECIES = 0xffff,       /* end of chrsize.bin; answer of BattlePicture_GetWidth */
    DIGIMON_NO_AILMENT = 0xffff,    /* DigimonData.ailment; a unit in battle has AILMENT_NONE, 0xff */
    NO_DROP_TABLE = 0xffff,
    MULTI_ENEMIES = 17,             /* gMultiEnemyParts */
    MULTI_ENEMY_PARTS = 5,
    EXP_FAMILIES = 8,
    MAX_FAMILY_EXP = 99999
};

/* The parts of the records that this file reads. enemy record (02032C38) */
typedef struct EnemyRec {
    u8 unread00[0xa];
    s16 attack;
    s16 defense;
    s16 spirit;
    s16 speed;
    s16 evade;
    s16 resist[8];      /* 0x14: by element, see StatBonus_GetElementResist */
    u8 unread24[2];
    s16 traits[4];      /* 0x26: -1 = none */
} EnemyRec;

/* trait record (02032E70) */
typedef struct TraitRec {
    u16 unread0;
    u16 isAdded;        /* 0x02: 0 = of several traits with the effect only the largest value counts */
    u8 effect;          /* 0x04: TRAIT_... */
    u8 isPercent;       /* 0x05 */
    s16 value;          /* 0x06 */
} TraitRec;

/* item record (02032D88) */
typedef struct ItemRec {
    u8 unread0[0xa];
    u8 kind;            /* 0x0a: ITEM_KIND_... */
    u8 isPercent;       /* 0x0b */
    s16 value;          /* 0x0c */
} ItemRec;

/* equipment record, 0x48 bytes (02032CCC): what a piece adds */
typedef struct EquipRec {
    u8 unread0[0x16];
    s16 attack;
    s16 defense;
    s16 spirit;
    s16 speed;
    s16 elementResist[8];
    s16 ailmentResist[5];   /* overlay 2 asks for six: the sixth is then the accuracy */
    s16 accuracy;
    s16 evade;
    s16 critical;
    s16 flee;
    s16 damage;
    s16 money;
    s16 exp;
    u8 unread46[2];
} EquipRec;

typedef struct {
    u16 kind;           /* 0xffff = free */
    u16 pad;
    EquipRec record;
} EquipCacheEntry; /* 0x4c */

/* what the enemies of the last random encounter can drop */
typedef struct {
    s32 species;        /* 0 = end */
    u16 dropTable;
    u16 rareDrop;       /* item */
} EncounterDrop;

/* chrsize.bin: battle pictures; btchrsize.bin has the memory sizes in the same order */
typedef struct {
    u16 species;
    u16 pad;
} PictureId;

typedef struct {
    u16 species;
    u16 width;
} PictureWidth;

/* gFixedRewards */
typedef struct {
    s32 species;        /* -1 = end */
    u16 item;
    s32 money;
} FixedReward;

/* an enemy that could come */
typedef struct {
    u32 memory;
    s16 species;
    s16 rate;
    s16 dropTable;
    s16 rareDrop;
    s32 isAllowed;
} EncounterCandidate;

typedef struct {
    u8 kind;            /* MOVE_EFFECT_... */
    u8 isPercent;
    s16 value;
} MoveRecEffect;

/* move record (02032E4C) */
typedef struct {
    u8 unread0[2];
    s16 mpCost;
    u8 unread4;
    u8 kind;
    MoveRecEffect effects[2];
} MoveRec;

/* own functions that are used before their definition */
void Trait_LoadFrom(s32 owner, s32 id, void *digimon, s16 *traits);
s32 Digimon_AddExp(DigimonData *digimon, s32 *expByFamily);
s32 EquipBonus_ReturnZero(void);
s32 EquipBonus_GetAttack(s32 owner, s32 digimonId);
s32 EquipBonus_GetDefense(s32 owner, s32 digimonId);
s32 EquipBonus_GetSpirit(s32 owner, s32 digimonId);
s32 EquipBonus_GetSpeed(s32 owner, s32 digimonId);
s32 EquipBonus_GetAccuracy(s32 owner, s32 digimonId);
s32 EquipBonus_GetEvade(s32 owner, s32 digimonId);
s32 EquipBonus_GetCritical(s32 owner, s32 digimonId);
s32 EquipBonus_GetFlee(s32 owner, s32 digimonId);
s32 EquipBonus_GetDamage(s32 owner, s32 digimonId);
s32 EquipBonus_GetMoney(s32 owner, s32 digimonId);
s32 EquipBonus_GetExp(s32 owner, s32 digimonId);
s32 EquipBonus_GetElementResist(s32 owner, s32 digimonId, s32 element);
s32 EquipBonus_GetAilmentResist(s32 owner, s32 digimonId, s32 ailment);
EquipRec *EquipCache_Get(u16 kind);
void EquipCache_Prepare(void);
s32 Touch_IsInsideRect(u32 left, u32 top, u32 right, u32 bottom);

/* .data */
/* 0x0211E298 by DigimonData.growth: range and minimum of the gain, in tenths, of HP, MP, attack, defense, spirit and speed */
u8 gLevelUpGains[7][12] = {
    { 60, 90, 45, 75, 12, 14, 12, 14, 12, 14, 11, 16 },
    { 75, 85, 55, 65, 14, 20, 12, 15, 10, 14, 14, 13 },
    { 55, 125, 30, 85, 11, 15, 13, 21, 12, 10, 14, 14 },
    { 45, 100, 40, 100, 11, 13, 11, 13, 12, 21, 11, 17 },
    { 50, 90, 40, 75, 10, 12, 10, 15, 12, 18, 12, 22 },
    { 60, 150, 45, 65, 9, 17, 15, 15, 10, 15, 13, 15 },
    { 50, 95, 55, 120, 10, 14, 9, 14, 11, 20, 8, 18 }
};
/* 0x0211E2EC the species that are the parts of one enemy; -1 = no more parts */
s32 gMultiEnemyParts[MULTI_ENEMIES][MULTI_ENEMY_PARTS] = {
    { 502, 503, 504, -1, -1 },
    { 505, 506, 507, -1, -1 },
    { 508, 509, 510, -1, -1 },
    { 511, 512, 513, -1, -1 },
    { 514, 515, 516, -1, -1 },
    { 518, 519, 520, -1, -1 },
    { 521, 522, 523, -1, -1 },
    { 524, 525, 526, -1, -1 },
    { 527, 528, 529, -1, -1 },
    { 530, 531, 532, -1, -1 },
    { 533, 534, 535, -1, -1 },
    { 536, 537, -1, -1, -1 },
    { 538, 539, -1, -1, -1 },
    { 555, 556, 557, -1, -1 },
    { 558, 559, 560, -1, -1 },
    { 691, 692, 693, -1, -1 },
    { 697, 698, 699, -1, -1 }
};
/* 0x0211E440 by DigimonData.expCurve and level: experience to the next level */
s32 gLevelExp[3][99] = {
    {
    0, 2, 4, 6, 15, 28, 46, 68, 96, 128, 169,
    201, 256, 297, 335, 366, 429, 466, 517, 559, 646, 696,
    765, 821, 940, 1006, 1099, 1174, 1334, 1421, 1544, 1658, 1853,
    1986, 2212, 2344, 2627, 2779, 3046, 3279, 3584, 3850, 4198, 4462,
    4852, 5103, 5537, 5869, 6353, 6665, 7200, 8337, 8133, 8513, 9159,
    9576, 10284, 10741, 11514, 12013, 12857, 12857, 12949, 13273, 13597, 13920,
    14244, 14568, 14892, 15215, 15539, 15572, 15890, 16207, 16525, 16843, 17161,
    17478, 17796, 17945, 18260, 18224, 18533, 19151, 19768, 20386, 21004, 21622,
    22548, 23475, 24402, 25391, 26614, 27838, 30285, 33956, 37627, 41910, 48028
    },
    {
    0, 2, 5, 7, 20, 38, 61, 90, 125, 166, 215,
    255, 316, 367, 403, 441, 505, 548, 594, 642, 726, 782,
    841, 902, 1011, 1082, 1157, 1235, 1375, 1465, 1559, 1658, 1835,
    1947, 2148, 2276, 2502, 2647, 2901, 3064, 3350, 3533, 3851, 4056,
    4411, 4639, 5034, 5287, 5724, 6005, 6487, 7510, 7327, 7669, 8252,
    8627, 9265, 9676, 10373, 10823, 11583, 11583, 11880, 12177, 12474, 12771,
    13068, 13365, 13662, 13959, 14256, 14553, 14850, 15147, 15444, 15741, 16038,
    16335, 16632, 16929, 17226, 17523, 17820, 18414, 19008, 19602, 20196, 20790,
    21681, 22572, 23463, 24651, 25839, 27027, 29403, 32967, 36531, 40689, 46629
    },
    {
    0, 3, 6, 9, 25, 47, 76, 113, 156, 208, 264,
    313, 382, 444, 480, 525, 590, 641, 683, 739, 820, 883,
    933, 1001, 1102, 1180, 1238, 1297, 1416, 1509, 1575, 1658, 1835,
    1928, 2126, 2230, 2452, 2567, 2814, 2942, 3216, 3321, 3620, 3813,
    4058, 4268, 4631, 4811, 5209, 5464, 5838, 6759, 6595, 6825, 7344,
    7678, 8153, 8515, 9129, 9416, 10077, 10077, 10217, 10472, 10728, 10855,
    11108, 11360, 11476, 11726, 12118, 12370, 12771, 13026, 13282, 13537, 13953,
    14211, 14470, 14728, 15159, 15420, 15860, 16388, 17107, 17642, 18176, 18711,
    19730, 20766, 21821, 23172, 24547, 25946, 28227, 31978, 35800, 40282, 46629
    }
};
/* 0x0211E8E4 species, item (0xffff = NO_ITEM) and money, see Enemy_GetFixedReward */
FixedReward gFixedRewards[256] = {
    { 502, 92, 1000 }, { 503, 0xffff, 0 }, { 504, 0xffff, 0 }, { 505, 115, 5000 },
    { 506, 0xffff, 0 }, { 507, 0xffff, 0 }, { 508, 115, 5000 }, { 509, 0xffff, 0 },
    { 510, 0xffff, 0 }, { 511, 0xffff, 0 }, { 512, 0xffff, 0 }, { 513, 0xffff, 0 },
    { 514, 0xffff, 10000 }, { 515, 0xffff, 0 }, { 516, 0xffff, 0 }, { 517, 101, 300 },
    { 518, 125, 1200 }, { 519, 0xffff, 0 }, { 520, 0xffff, 0 }, { 521, 125, 1200 },
    { 522, 0xffff, 0 }, { 523, 0xffff, 0 }, { 524, 107, 1500 }, { 525, 0xffff, 0 },
    { 526, 0xffff, 0 }, { 527, 107, 1500 }, { 528, 0xffff, 0 }, { 529, 0xffff, 0 },
    { 530, 95, 2000 }, { 531, 0xffff, 0 }, { 532, 0xffff, 0 }, { 533, 130, 4000 },
    { 534, 0xffff, 0 }, { 535, 0xffff, 0 }, { 536, 0xffff, 0 }, { 537, 0xffff, 0 },
    { 538, 0xffff, 0 }, { 539, 0xffff, 0 }, { 540, 113, 400 }, { 541, 113, 400 },
    { 542, 0xffff, 0 }, { 543, 0xffff, 0 }, { 544, 0xffff, 0 }, { 545, 0xffff, 0 },
    { 546, 0xffff, 0 }, { 547, 0xffff, 0 }, { 548, 0xffff, 0 }, { 549, 0xffff, 0 },
    { 550, 0xffff, 0 }, { 551, 0xffff, 0 }, { 552, 0xffff, 0 }, { 553, 0xffff, 0 },
    { 554, 0xffff, 0 }, { 555, 92, 1000 }, { 556, 0xffff, 0 }, { 557, 0xffff, 0 },
    { 558, 92, 1000 }, { 559, 0xffff, 0 }, { 560, 0xffff, 0 }, { 561, 0xffff, 0 },
    { 562, 0xffff, 0 }, { 563, 0xffff, 0 }, { 564, 0xffff, 0 }, { 565, 0xffff, 0 },
    { 566, 0xffff, 0 }, { 567, 0xffff, 0 }, { 568, 0xffff, 0 }, { 569, 0xffff, 0 },
    { 570, 0xffff, 0 }, { 571, 127, 3000 }, { 572, 127, 3000 }, { 573, 114, 0 },
    { 574, 114, 0 }, { 575, 127, 0 }, { 576, 130, 0 }, { 577, 109, 0 },
    { 578, 115, 0 }, { 579, 115, 0 }, { 580, 97, 0 }, { 581, 130, 9000 },
    { 582, 114, 0 }, { 583, 114, 0 }, { 584, 127, 0 }, { 585, 130, 0 },
    { 586, 109, 0 }, { 587, 115, 0 }, { 588, 115, 0 }, { 589, 97, 0 },
    { 590, 130, 9000 }, { 591, 0xffff, 100 }, { 592, 0xffff, 200 }, { 593, 0xffff, 100 },
    { 594, 0xffff, 250 }, { 595, 0xffff, 300 }, { 596, 0xffff, 300 }, { 597, 0xffff, 350 },
    { 598, 0xffff, 350 }, { 599, 0xffff, 400 }, { 600, 0xffff, 300 }, { 601, 0xffff, 300 },
    { 602, 0xffff, 300 }, { 603, 0xffff, 100 }, { 604, 0xffff, 150 }, { 605, 0xffff, 100 },
    { 606, 0xffff, 200 }, { 607, 0xffff, 250 }, { 608, 0xffff, 300 }, { 609, 0xffff, 350 },
    { 610, 0xffff, 400 }, { 611, 0xffff, 500 }, { 612, 0xffff, 100 }, { 613, 0xffff, 150 },
    { 614, 0xffff, 200 }, { 615, 0xffff, 250 }, { 616, 0xffff, 300 }, { 617, 0xffff, 350 },
    { 618, 0xffff, 200 }, { 619, 0xffff, 400 }, { 620, 0xffff, 500 }, { 621, 0xffff, 70 },
    { 622, 0xffff, 100 }, { 623, 0xffff, 150 }, { 624, 0xffff, 200 }, { 625, 0xffff, 100 },
    { 626, 0xffff, 250 }, { 627, 0xffff, 250 }, { 628, 0xffff, 300 }, { 629, 0xffff, 350 },
    { 630, 0xffff, 200 }, { 631, 0xffff, 400 }, { 632, 0xffff, 500 }, { 633, 0xffff, 100 },
    { 634, 0xffff, 150 }, { 635, 0xffff, 200 }, { 636, 0xffff, 200 }, { 637, 0xffff, 250 },
    { 638, 0xffff, 300 }, { 639, 0xffff, 300 }, { 640, 0xffff, 350 }, { 641, 0xffff, 350 },
    { 642, 0xffff, 400 }, { 643, 0xffff, 400 }, { 644, 0xffff, 500 }, { 645, 0xffff, 100 },
    { 646, 0xffff, 150 }, { 647, 0xffff, 150 }, { 648, 0xffff, 200 }, { 649, 0xffff, 200 },
    { 650, 0xffff, 250 }, { 651, 0xffff, 250 }, { 652, 0xffff, 300 }, { 653, 0xffff, 350 },
    { 654, 0xffff, 400 }, { 655, 0xffff, 400 }, { 656, 0xffff, 500 }, { 657, 0xffff, 100 },
    { 658, 0xffff, 200 }, { 659, 0xffff, 100 }, { 660, 0xffff, 200 }, { 661, 0xffff, 350 },
    { 662, 0xffff, 300 }, { 663, 0xffff, 100 }, { 664, 0xffff, 350 }, { 665, 0xffff, 250 },
    { 666, 0xffff, 500 }, { 667, 0xffff, 70 }, { 668, 0xffff, 100 }, { 669, 0xffff, 150 },
    { 670, 0xffff, 200 }, { 671, 0xffff, 100 }, { 672, 0xffff, 250 }, { 673, 0xffff, 300 },
    { 674, 0xffff, 350 }, { 675, 0xffff, 400 }, { 676, 0xffff, 300 }, { 677, 0xffff, 300 },
    { 678, 0xffff, 300 }, { 679, 88, 100 }, { 680, 88, 100 }, { 681, 0xffff, 0 },
    { 682, 0xffff, 0 }, { 683, 0xffff, 0 }, { 684, 0xffff, 0 }, { 685, 0xffff, 0 },
    { 686, 0xffff, 0 }, { 687, 91, 200 }, { 688, 91, 200 }, { 689, 89, 150 },
    { 690, 89, 150 }, { 691, 94, 2000 }, { 692, 0xffff, 0 }, { 693, 0xffff, 0 },
    { 694, 0xffff, 100 }, { 695, 0xffff, 350 }, { 696, 0xffff, 500 }, { 697, 130, 4000 },
    { 698, 0xffff, 0 }, { 699, 0xffff, 0 }, { 700, 0xffff, 400 }, { 701, 0xffff, 400 },
    { 702, 0xffff, 400 }, { 703, 0xffff, 400 }, { 704, 0xffff, 400 }, { 705, 0xffff, 400 },
    { 706, 0xffff, 200 }, { 707, 0xffff, 200 }, { 708, 0xffff, 200 }, { 709, 0xffff, 400 },
    { 710, 0xffff, 200 }, { 711, 0xffff, 200 }, { 712, 0xffff, 200 }, { 713, 0xffff, 250 },
    { 714, 0xffff, 250 }, { 715, 0xffff, 250 }, { 716, 0xffff, 250 }, { 717, 0xffff, 350 },
    { 718, 0xffff, 500 }, { 719, 0xffff, 300 }, { 720, 0xffff, 400 }, { 721, 0xffff, 300 },
    { 722, 0xffff, 400 }, { 723, 0xffff, 300 }, { 724, 0xffff, 400 }, { 725, 0xffff, 70 },
    { 726, 0xffff, 0 }, { 727, 0xffff, 0 }, { 728, 0xffff, 0 }, { 729, 0xffff, 0 },
    { 730, 0xffff, 0 }, { 731, 0xffff, 0 }, { 732, 0xffff, 0 }, { 733, 0xffff, 0 },
    { 734, 0xffff, 0 }, { 735, 0xffff, 0 }, { 736, 0xffff, 0 }, { 737, 0xffff, 0 },
    { 738, 0xffff, 0 }, { 739, 0xffff, 0 }, { 740, 0xffff, 0 }, { 741, 0xffff, 0 },
    { 742, 0xffff, 0 }, { 743, 0xffff, 0 }, { 744, 0xffff, 0 }, { 745, 130, 15000 },
    { 746, 0xffff, 125 }, { 747, 0xffff, 125 }, { 748, 0xffff, 300 }, { 749, 0xffff, 400 },
    { 750, 0xffff, 300 }, { 751, 0xffff, 1000 }, { 752, 0xffff, 1000 }, { 753, 0xffff, 1000 },
    { 754, 0xffff, 2000 }, { 755, 0xffff, 2000 }, { 756, 0xffff, 2000 }, { -1, 0xffff, 0 }
};

/* .bss: variables with "= 0" stand in one section, and the functions reach them from its start, 0216C5A8. ov02 loads 0216C5AA and
 * 0216C5C4 by their own addresses, so they are variables of their own, not fields of one struct. The compiler sorts them by size;
 * among equal sizes it does not keep the order of the lines, and only this order of the six bytes gives the ROM's. */
/* 0x0216C5A9 */
u8 gFriendshipCounter = 0;                  /* battles since the last rise of the friendship; counts 0, 1, 2 */
/* 0x0216C5AA */
u8 gLockedBattleCommands = 0;               /* bits */
/* 0x0216C5AB */
u8 gBattleFlags = 0;                        /* BATTLE_FLAG_... */
/* 0x0216C5A8 */
u8 gEquipCacheReady = 0;                    /* 1 = the equipment cache is set up */
/* 0x0216C5AD */
u8 gIsRandomEncounter = 0;                  /* 1 = a line-up was drawn (Encounter_ChooseEnemies) */
/* 0x0216C5AC */
u8 gBattleBackground = 0;
/* 0x0216C5AE */
s16 gBattleMusic = 0;
/* 0x0216C5B0 species by position, -1 = empty */
s32 gBattleEnemies[5] = { 0 };
/* 0x0216C5C4 the same; overlay 2 clears a position when its enemy is gone, so that it drops nothing */
s32 gBattleEnemiesForDrops[5] = { 0 };
/* 0x0216C5D8 */
EncounterDrop gEncounterDrops[ENCOUNTER_DROPS] = { 0 };
/* 0x0216C758 */
EquipCacheEntry gEquipCache[EQUIP_CACHE_SIZE] = { 0 };

/* 0x020540A4 at the start of the game */
void BattleSetup_Init(void)
{
    gIsRandomEncounter = 0;
    gFriendshipCounter = 0;
    gLockedBattleCommands = 0;
}

/* 0x020540C0 how many bytes the battle picture of each species takes (the draw of an encounter has a budget for the sum); 0 for
   an unknown species */
void BattlePicture_GetMemorySizes(s32 *species, u32 count, s32 *sizes)
{
    s32 *allSizes;
    PictureId *ids;
    u32 fileSize;
    u32 i;
    u32 j;

    allSizes = Video_AllocForFrame(PICTURE_FILE_MEMORY);
    ids = Video_AllocForFrame(PICTURE_FILE_MEMORY);
    File_Read("/dat/btchr/btchrsize.bin", allSizes);
    fileSize = File_Read("/dat/btchr/chrsize.bin", ids);
    for (i = 0; i < count; i++) {
        if (species[i] != -1) {
            sizes[i] = 0;
            for (j = 0; j < fileSize / sizeof(PictureId); j++) {
                if (ids[j].species == UNKNOWN_SPECIES) {
                    break;
                }
                if (species[i] == ids[j].species) {
                    sizes[i] = allSizes[j];
                    break;
                }
            }
        } else {
            sizes[i] = 0;
        }
    }
}

/* 0x02054194 width of the battle picture of a species or UNKNOWN_SPECIES (an encounter has a limit for the sum) */
u32 BattlePicture_GetWidth(u32 species)
{
    PictureWidth *widths = Video_AllocForFrame(PICTURE_FILE_MEMORY);
    s32 i;

    File_Read("/dat/btchr/chrsize.bin", widths);
    for (i = 0;; i++) {
        u32 entrySpecies = widths[i].species;

        if (entrySpecies == UNKNOWN_SPECIES) {
            break;
        }
        if (species == entrySpecies) {
            return widths[i].width;
        }
    }
    return UNKNOWN_SPECIES;
}

/* 0x020541F8 tests two event flags against the values they must have; a flag number NO_CONDITION is always right */
s32 Encounter_CheckFlags(s16 flag1, s32 wanted1, s16 flag2, s32 wanted2) {
    if (flag1 == NO_CONDITION && flag2 == NO_CONDITION) {
        return 1;
    }
    if (flag2 == NO_CONDITION && flag1 != NO_CONDITION) {
        if (wanted1 == Flag_Test(flag1)) {
            return 1;
        }
    } else if (flag1 == NO_CONDITION && flag2 != NO_CONDITION) {
        if (wanted2 == Flag_Test(flag2)) {
            return 1;
        }
    } else if (wanted1 == Flag_Test(flag1) && wanted2 == Flag_Test(flag2)) {
        return 1;
    }
    return 0;
}

/* 0x0205428C item and money for beating an enemy of a battle that was not random; NO_ITEM and 0 when it gives nothing */
void Enemy_GetFixedReward(s32 species, u16 *item, s32 *money)
{
    u16 i;

    *item = NO_ITEM;
    *money = 0;
    for (i = 0;; i++) {
        s32 entrySpecies = gFixedRewards[i].species;

        if (entrySpecies == -1) {
            return;
        }
        if (species == entrySpecies) {
            *item = gFixedRewards[i].item;
            *money = gFixedRewards[i].money;
            return;
        }
    }
}

/* 0x02054304 draws a random encounter from the table of the place: first up to three species whose conditions hold and whose pictures fit
   into the memory, then from these the line-up of up to five; also sets background and music. unusedA, unusedB: set by both callers, not
   used here. */
void Encounter_ChooseEnemies(u16 unusedA, s32 unusedB)
{
    u8 okA;
    u8 okB;
    u8 freeA;
    u8 freeB;
    EncounterTable *table = &gEncounterTable;
    EncounterCandidate candidates[16];
    s32 species[16];
    s32 sizes[16];
    s32 lineup[5];
    s32 picked[5];
    s16 i;
    s32 enemy;
    s16 current;
    s16 tries;
    u32 memoryLeft;
    u8 numPicked;
    u8 count;
    u16 totalWidth;
    s16 numPlaced;
    u8 numWanted;

    gIsRandomEncounter = 1;
    BattleSetup_SetFlags(0);
    BattleSetup_SetBackground(Map_GetBattleBackground());
    BattleSetup_SetMusic(Map_GetBattleMusic());
    __clear(gEncounterDrops, sizeof(gEncounterDrops));

    for (i = 0; i < table->count; i++) {
        s16 id = table->entries[i].species;
        s16 dropTable;
        s16 rareDrop;

        gEncounterDrops[i].species = id;
        candidates[i].species = id;
        candidates[i].rate = table->entries[i].rate;
        dropTable = table->entries[i].dropTable;
        rareDrop = table->entries[i].rareDrop;
        candidates[i].dropTable = dropTable;
        gEncounterDrops[i].dropTable = dropTable;
        gEncounterDrops[i].rareDrop = rareDrop;
        candidates[i].rareDrop = rareDrop;
        candidates[i].memory = 0;
        candidates[i].isAllowed = 0;
        okB = 0;
        okA = 0;
        freeB = 0;
        freeA = 0;
        if (Encounter_CheckFlags(table->entries[i].groupA1.eventFlag, table->entries[i].groupA1.wanted,
                         table->entries[i].groupA2.eventFlag, table->entries[i].groupA2.wanted)) {
            okA = 1;
        }
        if (Encounter_CheckFlags(table->entries[i].groupB1.eventFlag, table->entries[i].groupB1.wanted,
                         table->entries[i].groupB2.eventFlag, table->entries[i].groupB2.wanted)) {
            okB = 1;
        }
        if (table->entries[i].groupA1.eventFlag == NO_CONDITION && table->entries[i].groupA2.eventFlag == NO_CONDITION) {
            freeA = 1;
        }
        if (table->entries[i].groupB1.eventFlag == NO_CONDITION && table->entries[i].groupB2.eventFlag == NO_CONDITION) {
            freeB = 1;
        }
        /* a group without a condition counts only when the other one has none either */
        if (freeA && freeB) {
            candidates[i].isAllowed = 1;
        }
        if (!freeA && freeB && okA) {
            candidates[i].isAllowed = 1;
        }
        if (freeA && !freeB && okB) {
            candidates[i].isAllowed = 1;
        }
        if (!freeA && !freeB && (okA || okB)) {
            candidates[i].isAllowed = 1;
        }
    }

    for (i = 0; i < table->count; i++) {
        species[i] = table->entries[i].species;
    }
    BattlePicture_GetMemorySizes(species, table->count, sizes);
    for (i = 0; i < table->count; i++) {
        candidates[i].memory = sizes[i];
    }
    count = table->count;

    for (i = 0; i < 5; i++) {
        lineup[i] = -1;
        picked[i] = -1;
    }

    memoryLeft = ENCOUNTER_MEMORY;
    current = Random_Below(0xff) % count;
    numPicked = 0;
    for (tries = 0; tries < 0x80; tries++) {
        if (Random_Below(100) < (u8)candidates[current].rate && memoryLeft > candidates[current].memory && candidates[current].isAllowed) {
            s16 k;
            s32 isPicked = 0;

            for (k = 0; k < 5; k++) {
                if (picked[k] == candidates[current].species) {
                    isPicked = 1;
                }
            }
            if (!isPicked) {
                memoryLeft -= candidates[current].memory;
                picked[numPicked++] = candidates[current].species;
            }
        }
        if (numPicked >= ENCOUNTER_SPECIES) {
            break;
        }
        current++;
        if (count <= current) {
            current = 0;
        }
    }

    numWanted = Encounter_GetWantedCount();
    totalWidth = 0;
    numPlaced = 0;
    do {
        s16 position;

        do {
            enemy = picked[Random_Below(0x100) % 5];
        } while (enemy == -1 || enemy == 0);
        totalWidth += BattlePicture_GetWidth(enemy);
        if (totalWidth > ENCOUNTER_WIDTH) {
            break;
        }
        for (i = 0; i < 100; i++) {
            position = Random_Below(0xff) % 5;
            if (lineup[position] == -1) {
                break;
            }
        }
        if (i == 100) {
            break;
        }
        lineup[position] = enemy;
        numPlaced++;
    } while (numPlaced != numWanted);

    BattleSetup_SetEnemies(lineup[0], lineup[1], lineup[2], lineup[3], lineup[4]);
}

/* 0x02054834 */
void BattleSetup_SetRandomEncounter(u8 isRandom)
{
    gIsRandomEncounter = isRandom;
}

/* 0x02054844 1 = the enemies were drawn; then they drop what the table of the place says */
u8 BattleSetup_IsRandomEncounter(void)
{
    return gIsRandomEncounter;
}

/* 0x02054854 flags: BATTLE_FLAG_... */
void BattleSetup_SetFlags(u8 flags)
{
    gBattleFlags = flags;
}

/* 0x02054864 */
void BattleSetup_AddFlags(u8 flags)
{
    gBattleFlags |= flags;
}

/* 0x0205487C */
u8 BattleSetup_GetFlags(void)
{
    return gBattleFlags;
}

/* 0x0205488C number of the picture behind the battle */
void BattleSetup_SetBackground(u8 background)
{
    gBattleBackground = background;
}

/* 0x0205489C */
u8 BattleSetup_GetBackground(void)
{
    return gBattleBackground;
}

/* 0x020548AC */
void BattleSetup_SetMusic(s16 music)
{
    gBattleMusic = music;
}

/* 0x020548BC */
s16 BattleSetup_GetMusic(void)
{
    return gBattleMusic;
}

/* 0x020548CC sets the enemies by position; -1 = empty */
void BattleSetup_SetEnemies(s32 species0, s32 species1, s32 species2, s32 species3, s32 species4)
{
    gBattleEnemies[0] = species0;
    gBattleEnemies[1] = species1;
    gBattleEnemies[2] = species2;
    gBattleEnemies[3] = species3;
    gBattleEnemies[4] = species4;
    gBattleEnemiesForDrops[0] = species0;
    gBattleEnemiesForDrops[1] = species1;
    gBattleEnemiesForDrops[2] = species2;
    gBattleEnemiesForDrops[3] = species3;
    gBattleEnemiesForDrops[4] = species4;
}

/* 0x02054908 the five species by position */
void *BattleSetup_GetEnemies(void)
{
    return gBattleEnemies;
}

/* 0x02054914 commands of the battle menu that the player cannot use, one bit each */
void BattleSetup_SetLockedCommands(u8 commands)
{
    gLockedBattleCommands = commands;
}

/* 0x02054924 */
u8 BattleSetup_GetLockedCommands(void)
{
    return gLockedBattleCommands;
}

/* 0x02054934 true every third time; overlay 2 then raises the friendship of the party */
s32 Battle_IsFriendshipDue(void)
{
    gFriendshipCounter++;
    if (gFriendshipCounter % 3 == 0) {
        gFriendshipCounter = 0;
        return 1;
    }
    return 0;
}

/* 0x0205497C */
u8 Move_GetKind(u16 move)
{
    MoveRec *record = Move_GetRecord(move);
    return record->kind;
}

/* 0x0205498C uses a healing move from the menu: takes the MP from user and gives target HP or MP, without a check of target's maximum.
   Returns what it gave, or -1 when the move heals nothing or the MP are not enough. */
s16 Move_Heal(u16 move, DigimonData *user, DigimonData *target)
{
    MoveRec *record;
    s32 i;
    s16 amount;

    record = Move_GetRecord(move);
    if (record->kind != MOVE_SUPPORT) {
        return -1;
    }
    if (user->mpMax > 0) {
        if (user->mp < record->mpCost) {
            return -1;
        }
        user->mp -= Trait_SumEffect(TRAIT_MP_COST, record->mpCost, user->traits);
    }
    for (i = 0; i < 2; i++) {
        if (record->effects[i].kind == MOVE_EFFECT_HEAL_HP) {
            if (record->effects[i].isPercent == 0) {
                amount = record->effects[i].value;
            } else {
                amount = target->hpMax * record->effects[i].value / 100;
            }
            amount += Trait_SumEffect(TRAIT_HEALING, amount, user->traits);
            target->hp += amount;
            if (target->hp > MAX_HP_MP) {
                target->hp = MAX_HP_MP;
            }
            return amount;
        } else if (record->effects[i].kind == MOVE_EFFECT_GIVE_MP) {
            if (record->effects[i].isPercent == 0) {
                amount = record->effects[i].value;
            } else {
                amount = target->mpMax * record->effects[i].value / 100;
            }
            amount += Trait_SumEffect(TRAIT_HEALING, amount, user->traits);
            target->mp += amount;
            if (target->mp > MAX_HP_MP) {
                target->mp = MAX_HP_MP;
            }
            return amount;
        }
    }
    return -1;
}

/* 0x02054B04 uses an item on a Digimon of the player; 0 = it would have no effect (fallen, or not the ailment it cures) */
s32 Item_UseOnDigimon(u16 item, void *target)
{
    DigimonData *digimon = target;
    ItemRec *record = Item_GetRecord(item);

    if (record->kind != ITEM_KIND_REVIVE && digimon->hp <= 0) {
        return 0;
    }
    switch (record->kind) {
    case ITEM_KIND_HP:
        digimon->hp += Item_GetAmount(item, digimon->hpMax);
        if (digimon->hpMax < digimon->hp) {
            digimon->hp = digimon->hpMax;
        }
        break;
    case ITEM_KIND_MP:
        digimon->mp += Item_GetAmount(item, digimon->mpMax);
        if (digimon->mpMax < digimon->mp) {
            digimon->mp = digimon->mpMax;
        }
        break;
    case ITEM_KIND_CURE_CONFUSION:
        if (digimon->ailment != AILMENT_CONFUSION) {
            return 0;
        }
        digimon->ailment = DIGIMON_NO_AILMENT;
        break;
    case ITEM_KIND_REVIVE:
        if (digimon->hp > 0) {
            return 0;
        }
        digimon->hp = Item_GetAmount(item, digimon->hpMax);
        break;
    case ITEM_KIND_CURE_PARALYSIS:
        if (digimon->ailment != AILMENT_PARALYSIS) {
            return 0;
        }
        digimon->ailment = DIGIMON_NO_AILMENT;
        break;
    case ITEM_KIND_CURE_POISON:
        if (digimon->ailment != AILMENT_POISON) {
            return 0;
        }
        digimon->ailment = DIGIMON_NO_AILMENT;
        break;
    case ITEM_KIND_CURE_SLEEP:
        if (digimon->ailment != AILMENT_SLEEP) {
            return 0;
        }
        digimon->ailment = DIGIMON_NO_AILMENT;
        break;
    case ITEM_KIND_CURE_ALL_AND_HP:
        if (digimon->ailment == DIGIMON_NO_AILMENT) {
            return 0;
        }
        digimon->ailment = DIGIMON_NO_AILMENT;
        digimon->hp += Item_GetAmount(item, digimon->hpMax);
        if (digimon->hpMax < digimon->hp) {
            digimon->hp = digimon->hpMax;
        }
        break;
    case ITEM_KIND_FULL:
        digimon->ailment = DIGIMON_NO_AILMENT;
        digimon->hp += Item_GetAmount(item, digimon->hpMax);
        if (digimon->hpMax < digimon->hp) {
            digimon->hp = digimon->hpMax;
        }
        digimon->mp += Item_GetAmount(item, digimon->mpMax);
        if (digimon->mpMax < digimon->mp) {
            digimon->mp = digimon->mpMax;
        }
        break;
    case ITEM_KIND_NONE:
    case 10:
    case 11:
    case 12:
        break;
    }
    return 1;
}

/* 0x02054D10 what an item does, as ITEM_EFFECT_ bits (0x10, 0x20 and 0x40 for the kinds 10 to 12); not set for kind 0 */
s32 Item_GetEffectFlags(u16 item)
{
    s32 flags;

    switch (((ItemRec *)Item_GetRecord(item))->kind) {
    case ITEM_KIND_HP:
        flags = ITEM_EFFECT_HP;
        break;
    case ITEM_KIND_MP:
        flags = ITEM_EFFECT_MP;
        break;
    case ITEM_KIND_REVIVE:
        flags = ITEM_EFFECT_REVIVE;
        break;
    case ITEM_KIND_CURE_CONFUSION:
    case ITEM_KIND_CURE_PARALYSIS:
    case ITEM_KIND_CURE_POISON:
    case ITEM_KIND_CURE_SLEEP:
        flags = ITEM_EFFECT_CURE;
        break;
    case ITEM_KIND_CURE_ALL_AND_HP:
        flags = ITEM_EFFECT_CURE;
        break;
    case ITEM_KIND_FULL:
        flags = ITEM_EFFECT_HP | ITEM_EFFECT_MP | ITEM_EFFECT_CURE;
        break;
    case 10:
        flags = 0x10;
        break;
    case 11:
        flags = 0x20;
        break;
    case 12:
        flags = 0x40;
        break;
    }
    return flags;
}

/* 0x02054DA8 how many points an item gives a Digimon with this maximum: a fixed number or a percentage */
s16 Item_GetAmount(u16 item, s32 max)
{
    ItemRec *record = Item_GetRecord(item);
    s16 amount;

    if (record->isPercent == 0) {
        amount = record->value;
    } else if (record->isPercent == 1) {
        amount = (max * record->value) / 100;
    }
    return amount;
}

/* 0x02054DF8 TRAIT_... */
u8 Trait_GetEffect(u8 trait)
{
    TraitRec *record = Trait_GetRecord(trait);
    return record->effect;
}

/* 0x02054E08 how much a trait adds to the value base: a fixed number or a percentage of it */
s32 Trait_GetValue(u8 trait, s32 base)
{
    TraitRec *record = Trait_GetRecord(trait);

    if (record->isPercent == 0) {
        return record->value;
    }
    return base * record->value / 100;
}

/* 0x02054E40 gets the four traits of a Digimon by its owner (OWNER_...) and id */
void Trait_LoadOf(s32 owner, s32 id, s16 *traits)
{
    void *digimon;

    if (owner == OWNER_PLAYER) {
        digimon = Digimon_Find(id);
    } else if (owner == OWNER_OPPONENT) {
        digimon = LinkOpponent_FindDigimon(id);
    }
    /* for OWNER_ENEMY digimon is not set; Trait_LoadFrom does not read it then */
    Trait_LoadFrom(owner, id, digimon, traits);
}

/* 0x02054E8C the same with the DigimonData at hand; for an enemy id is the species */
void Trait_LoadFrom(s32 owner, s32 id, void *digimon, s16 *traits)
{
    s32 i;

    if (owner != OWNER_ENEMY) {
        for (i = 0; i < 4; i++) {
            traits[i] = ((DigimonData *)digimon)->traits[i];
        }
        return;
    }
    if (owner == OWNER_ENEMY) {
        EnemyRec *enemy = Enemy_GetRecord(id);

        for (i = 0; i < 4; i++) {
            traits[i] = enemy->traits[i];
        }
    }
}

/* 0x02054EF0 what the four traits add to a value by this effect (TRAIT_...). If one of them does not add up, the result is the largest
   of those alone. */
s32 Trait_SumEffect(u8 effect, s32 base, s16 *traits)
{
    s32 i;
    s16 largest;
    s32 sum;
    s8 hasLargest;

    hasLargest = 0;
    largest = 0;
    sum = 0;

    for (i = 0; i < 4; i++) {
        TraitRec *record;
        s32 value;

        if (traits[i] == -1) {
            continue;
        }
        record = Trait_GetRecord(traits[i]);
        if (record == NULL || record->effect != effect) {
            continue;
        }
        value = Trait_GetValue(traits[i], base);
        if (record->isAdded == 0) {
            if (largest < value) {
                largest = value;
            }
            hasLargest = 1;
        } else {
            sum += value;
        }
    }
    if (hasLargest == 1) {
        sum = largest;
    }
    return sum;
}

/* 0x02054FA4 */
void EquipCache_Clear(void)
{
    s32 i;

    for (i = 0; i < EQUIP_CACHE_SIZE; i++) {
        gEquipCache[i].kind = CACHE_FREE;
    }
    gEquipCacheReady = 0;
}

/* 0x02054FDC what traits and equipment add to the attack; owner OWNER_PLAYER or OWNER_OPPONENT (for an enemy take
   StatBonus_GetAttackOf) */
s32 StatBonus_GetAttack(s32 owner, s32 id)
{
    DigimonData *digimon;

    if (owner == OWNER_PLAYER) {
        digimon = Digimon_Find(id);
    } else if (owner == OWNER_OPPONENT) {
        digimon = LinkOpponent_FindDigimon(id);
    }
    return StatBonus_GetAttackOf(owner, id, digimon);
}

/* 0x02055020 the same with the DigimonData at hand (not used for OWNER_ENEMY) */
s32 StatBonus_GetAttackOf(s32 owner, s32 id, DigimonData *digimon)
{
    s16 traits[4];
    s32 bonus;
    s32 base;

    if (owner != OWNER_ENEMY) {
        base = digimon->stat[0];
    } else {
        base = ((EnemyRec *)Enemy_GetRecord(id))->attack;
    }
    Trait_LoadFrom(owner, id, digimon, traits);
    bonus = Trait_SumEffect(TRAIT_ATTACK, base, traits);
    if (owner != OWNER_ENEMY && digimon->id != 0 && digimon->id != -1) {
        bonus += EquipBonus_GetAttack(owner, digimon->id);
    }
    return bonus;
}

/* 0x020550A4 */
s32 StatBonus_GetDefense(s32 owner, s32 id)
{
    DigimonData *digimon;

    if (owner == OWNER_PLAYER) {
        digimon = Digimon_Find(id);
    } else if (owner == OWNER_OPPONENT) {
        digimon = LinkOpponent_FindDigimon(id);
    }
    return StatBonus_GetDefenseOf(owner, id, digimon);
}

/* 0x020550E8 */
s32 StatBonus_GetDefenseOf(s32 owner, s32 id, DigimonData *digimon)
{
    s16 traits[4];
    s32 bonus;
    s32 base;

    if (owner != OWNER_ENEMY) {
        base = digimon->stat[1];
    } else {
        base = ((EnemyRec *)Enemy_GetRecord(id))->defense;
    }
    Trait_LoadFrom(owner, id, digimon, traits);
    bonus = Trait_SumEffect(TRAIT_DEFENSE, base, traits);
    if (owner != OWNER_ENEMY && digimon->id != 0 && digimon->id != -1) {
        bonus += EquipBonus_GetDefense(owner, digimon->id);
    }
    return bonus;
}

/* 0x0205516C */
s32 StatBonus_GetSpirit(s32 owner, s32 id)
{
    DigimonData *digimon;

    if (owner == OWNER_PLAYER) {
        digimon = Digimon_Find(id);
    } else if (owner == OWNER_OPPONENT) {
        digimon = LinkOpponent_FindDigimon(id);
    }
    return StatBonus_GetSpiritOf(owner, id, digimon);
}

/* 0x020551B0 */
s32 StatBonus_GetSpiritOf(s32 owner, s32 id, DigimonData *digimon)
{
    s16 traits[4];
    s32 bonus;
    s32 base;

    if (owner != OWNER_ENEMY) {
        base = digimon->stat[2];
    } else {
        base = ((EnemyRec *)Enemy_GetRecord(id))->spirit;
    }
    Trait_LoadFrom(owner, id, digimon, traits);
    bonus = Trait_SumEffect(TRAIT_SPIRIT, base, traits);
    if (owner != OWNER_ENEMY && digimon->id != 0 && digimon->id != -1) {
        bonus += EquipBonus_GetSpirit(owner, digimon->id);
    }
    return bonus;
}

/* 0x02055234 */
s32 StatBonus_GetSpeed(s32 owner, s32 id)
{
    DigimonData *digimon;

    if (owner == OWNER_PLAYER) {
        digimon = Digimon_Find(id);
    } else if (owner == OWNER_OPPONENT) {
        digimon = LinkOpponent_FindDigimon(id);
    }
    return StatBonus_GetSpeedOf(owner, id, digimon);
}

/* 0x02055278 */
s32 StatBonus_GetSpeedOf(s32 owner, s32 id, DigimonData *digimon)
{
    s16 traits[4];
    s32 bonus;
    s32 base;

    if (owner != OWNER_ENEMY) {
        base = digimon->stat[3];
    } else {
        base = ((EnemyRec *)Enemy_GetRecord(id))->speed;
    }
    Trait_LoadFrom(owner, id, digimon, traits);
    bonus = Trait_SumEffect(TRAIT_SPEED, base, traits);
    if (owner != OWNER_ENEMY && digimon->id != 0 && digimon->id != -1) {
        bonus += EquipBonus_GetSpeed(owner, digimon->id);
    }
    return bonus;
}

/* 0x020552FC from here on any OWNER_ */
s32 StatBonus_GetAccuracy(s32 owner, s32 id)
{
    s16 traits[4];
    s32 bonus;

    Trait_LoadOf(owner, id, traits);
    bonus = Trait_SumEffect(TRAIT_ACCURACY, 0, traits);
    if (owner != OWNER_ENEMY) {
        bonus += EquipBonus_GetAccuracy(owner, id);
    }
    return bonus;
}

/* 0x0205534C */
s32 StatBonus_GetEvade(s32 owner, s32 id)
{
    s16 base;
    DigimonData *digimon;
    s32 bonus;
    s16 traits[4];

    if (owner == OWNER_PLAYER) {
        digimon = Digimon_Find(id);
        base = digimon->evasion;
    } else if (owner == OWNER_ENEMY) {
        base = ((EnemyRec *)Enemy_GetRecord(id))->evade;
    } else {
        digimon = LinkOpponent_FindDigimon(id);
        base = digimon->evasion;
    }
    Trait_LoadFrom(owner, id, digimon, traits);
    bonus = Trait_SumEffect(TRAIT_EVADE, base, traits);
    if (owner != OWNER_ENEMY) {
        bonus += EquipBonus_GetEvade(owner, digimon->id);
    }
    return bonus;
}

/* 0x020553E4 a Digimon with full friendship gets 5 more */
s32 StatBonus_GetCritical(s32 owner, s32 id)
{
    s32 bonus;
    DigimonData *digimon;
    s16 traits[4];

    if (owner == OWNER_PLAYER) {
        digimon = Digimon_Find(id);
    } else if (owner == OWNER_ENEMY) {
        Enemy_GetRecord(id);
    } else {
        digimon = LinkOpponent_FindDigimon(id);
    }
    Trait_LoadFrom(owner, id, digimon, traits);
    bonus = Trait_SumEffect(TRAIT_CRITICAL, 0, traits);
    if (owner != OWNER_ENEMY) {
        if (digimon->friendship >= 100) {
            bonus += 5;
        }
        bonus += EquipBonus_GetCritical(owner, digimon->id);
    }
    return bonus;
}

/* 0x0205547C */
s32 StatBonus_GetFlee(s32 owner, s32 id)
{
    s16 traits[4];
    s32 bonus;

    Trait_LoadOf(owner, id, traits);
    bonus = Trait_SumEffect(TRAIT_FLEE, 0, traits);
    if (owner != OWNER_ENEMY) {
        bonus += EquipBonus_GetFlee(owner, id);
    }
    return bonus;
}

/* 0x020554CC */
s32 StatBonus_GetDamage(s32 owner, s32 id)
{
    s16 traits[4];
    s32 bonus;

    Trait_LoadOf(owner, id, traits);
    bonus = Trait_SumEffect(TRAIT_DAMAGE, 0, traits);
    if (owner != OWNER_ENEMY) {
        bonus += EquipBonus_GetDamage(owner, id);
    }
    return bonus;
}

/* 0x0205551C */
s32 StatBonus_GetMoney(s32 owner, s32 id)
{
    s16 traits[4];
    s32 bonus;

    Trait_LoadOf(owner, id, traits);
    bonus = Trait_SumEffect(TRAIT_MONEY, 0, traits);
    if (owner != OWNER_ENEMY) {
        bonus += EquipBonus_GetMoney(owner, id);
    }
    return bonus;
}

/* 0x0205556C */
s32 StatBonus_GetExp(s32 owner, s32 id)
{
    s16 traits[4];
    s32 bonus;

    Trait_LoadOf(owner, id, traits);
    bonus = Trait_SumEffect(TRAIT_EXP, 0, traits);
    if (owner != OWNER_ENEMY) {
        bonus += EquipBonus_GetExp(owner, id);
    }
    return bonus;
}

/* 0x020555BC element: 0 holy, 1 dark, 2 fire, 3 earth, 4 wind, 5 steel, 6 water, 7 thunder */
s32 StatBonus_GetElementResist(s32 owner, s32 id, u8 element)
{
    u16 traitEffects[8] = { 6, 5, 8, 50, 11, 7, 10, 9 };
    s16 traits[4];
    s16 base;
    DigimonData *digimon;
    s32 bonus;

    if (owner == OWNER_PLAYER) {
        digimon = Digimon_Find(id);
        base = digimon->resist[element];
    } else if (owner == OWNER_ENEMY) {
        base = ((EnemyRec *)Enemy_GetRecord(id))->resist[element];
    } else {
        digimon = LinkOpponent_FindDigimon(id);
        base = digimon->resist[element];
    }
    Trait_LoadFrom(owner, id, digimon, traits);
    bonus = Trait_SumEffect(traitEffects[element], base, traits);
    bonus += Trait_SumEffect(TRAIT_RESIST_ALL_ELEMENTS, base, traits);
    if (owner != OWNER_ENEMY) {
        bonus += EquipBonus_GetElementResist(owner, digimon->id, element);
    }
    return bonus;
}

/* 0x020556C4 ailment: AILMENT_... */
s32 StatBonus_GetAilmentResist(s32 owner, s32 id, u8 ailment)
{
    s16 traits[4];
    s32 bonus;

    Trait_LoadOf(owner, id, traits);
    bonus = Trait_SumEffect(ailment + TRAIT_RESIST_AILMENT, 0, traits);
    bonus += Trait_SumEffect(TRAIT_RESIST_ALL_AILMENTS, 0, traits);
    if (owner != OWNER_ENEMY) {
        bonus += EquipBonus_GetAilmentResist(owner, id, ailment);
    }
    return bonus;
}

/* 0x02055734 adds the experience got from each of the eight families and raises the level, but not the values (Digimon_GainExp does
   both); returns the sum */
s32 Digimon_AddExp(DigimonData *digimon, s32 *expByFamily)
{
    s32 i;
    s32 isMaxLevel = 0;
    s16 level = digimon->level;
    s32 left;
    s32 total = 0;
    s32 expToNext = digimon->expToNextLevel;

    if (expToNext == 0) {
        isMaxLevel = 1;
    }
    for (i = 0; i < EXP_FAMILIES; i++) {
        left = expByFamily[i];

        total += left;
        digimon->exp[i] += left;
        if (digimon->exp[i] > MAX_FAMILY_EXP) {
            digimon->exp[i] = MAX_FAMILY_EXP;
        }
        if (isMaxLevel == 0) {
            for (;;) {
                if (expToNext <= left) {
                    left -= expToNext;
                    level++;
                    NewMoves_AddForLevel(digimon->id, level);
                    expToNext = Digimon_GetLevelExp(digimon, level);
                    if (expToNext == 0) {
                        isMaxLevel = 1;
                        break;
                    }
                } else {
                    expToNext -= left;
                    break;
                }
            }
        }
    }
    digimon->expToNextLevel = expToNext;
    return total;
}

/* 0x020557E8 */
s32 Digimon_AddExpById(s32 id, s32 *expByFamily)
{
    DigimonData *digimon = Digimon_Find(id);
    return Digimon_AddExp(digimon, expByFamily);
}

/* 0x02055800 experience that is missing for the next level, 0 = highest level */
u32 Digimon_GetExpToNextById(s32 id)
{
    DigimonData *digimon = Digimon_Find(id);
    return digimon->expToNextLevel;
}

/* 0x02055810 experience from this level to the next; 0 when level is the Digimon's highest */
s32 Digimon_GetLevelExp(DigimonData *digimon, s16 level)
{
    if (level >= 99) {
        return 0;
    }
    if (digimon->aptitude <= level) {
        return 0;
    }
    return gLevelExp[digimon->expCurve][level];
}

/* 0x02055848 */
s32 Digimon_GetLevelExpById(s32 id, s16 level)
{
    DigimonData *digimon = Digimon_Find(id);
    return Digimon_GetLevelExp(digimon, level);
}

/* 0x02055860 how many levels a Digimon rises with this experience; changes nothing */
s32 Digimon_CountLevelUps(DigimonData *digimon, u32 exp)
{
    s32 level = digimon->level;
    u32 expToNext = digimon->expToNextLevel;
    s32 count = 0;

    if (digimon->aptitude <= level) {
        return 0;
    }
    while (level < 99) {
        if (exp < expToNext) {
            break;
        }
        exp -= expToNext;
        count++;
        expToNext = Digimon_GetLevelExp(digimon, level + 1);
        if (expToNext == 0) {
            break;
        }
        level++;
    }
    return count;
}

/* 0x020558D0 */
s32 Digimon_CountLevelUpsById(s32 id, u32 exp)
{
    DigimonData *digimon = Digimon_Find(id);
    return Digimon_CountLevelUps(digimon, exp);
}

/* 0x020558E8 draws the values after one level-up: maximum of HP and MP (at most 9999), attack, defense, spirit, speed (at most 999). The
   gain is (minimum + random below the range) / 10, by the growth type. */
void Digimon_RollLevelUp(DigimonData *digimon, s16 *values)
{
    u8 *gains;
    s32 gain;

    gains = gLevelUpGains[(s16)digimon->growth];
    gain = (gains[1] + Random_Below(gains[0])) / 10;
    gain = (s16)gain;
    if (gain < 0) {
        gain = 0;
    }
    values[0] = digimon->hpMax + gain;
    if (values[0] > MAX_HP_MP) {
        values[0] = MAX_HP_MP;
    }

    gains = gLevelUpGains[digimon->growth];
    gain = (gains[3] + Random_Below(gains[2])) / 10;
    gain = (s16)gain;
    if (gain < 0) {
        gain = 0;
    }
    values[1] = digimon->mpMax + gain;
    if (values[1] > MAX_HP_MP) {
        values[1] = MAX_HP_MP;
    }

    gains = gLevelUpGains[digimon->growth];
    gain = (gains[5] + Random_Below(gains[4])) / 10;
    gain = (s16)gain;
    if (gain < 0) {
        gain = 0;
    }
    values[2] = digimon->stat[0] + gain;
    if (values[2] > MAX_STAT) {
        values[2] = MAX_STAT;
    }

    gains = gLevelUpGains[digimon->growth];
    gain = (gains[7] + Random_Below(gains[6])) / 10;
    gain = (s16)gain;
    if (gain < 0) {
        gain = 0;
    }
    values[3] = digimon->stat[1] + gain;
    if (values[3] > MAX_STAT) {
        values[3] = MAX_STAT;
    }

    gains = gLevelUpGains[digimon->growth];
    gain = (gains[9] + Random_Below(gains[8])) / 10;
    gain = (s16)gain;
    if (gain < 0) {
        gain = 0;
    }
    values[4] = digimon->stat[2] + gain;
    if (values[4] > MAX_STAT) {
        values[4] = MAX_STAT;
    }

    gains = gLevelUpGains[digimon->growth];
    gain = (gains[11] + Random_Below(gains[10])) / 10;
    gain = (s16)gain;
    if (gain < 0) {
        gain = 0;
    }
    values[5] = digimon->stat[3] + gain;
    if (values[5] > MAX_STAT) {
        values[5] = MAX_STAT;
    }
}

/* 0x02055B1C adds the gains of one more level-up to six sums; the Digimon stays as it is */
void Digimon_AddLevelUpGains(s32 id, s16 *sums)
{
    s16 values[6];
    DigimonData *digimon = Digimon_Find(id);

    Digimon_RollLevelUp(digimon, values);
    sums[0] += values[0] - digimon->hpMax;
    sums[1] += values[1] - digimon->mpMax;
    sums[2] += values[2] - digimon->stat[0];
    sums[3] += values[3] - digimon->stat[1];
    sums[4] += values[4] - digimon->stat[2];
    sums[5] += values[5] - digimon->stat[3];
}

/* 0x02055BD0 adds experience with everything that follows: level, values, full HP and MP. Returns the number of levels. */
s32 Digimon_GainExp(DigimonData *digimon, s32 *expByFamily)
{
    s16 values[6];
    s32 total = 0;
    s32 i;
    s32 levels;

    for (i = 0; i < EXP_FAMILIES; i++) {
        total += expByFamily[i];
    }
    levels = Digimon_CountLevelUps(digimon, total);
    Digimon_AddExp(digimon, expByFamily);
    if (levels > 0) {
        for (i = 0; i < levels; i++) {
            Digimon_RollLevelUp(digimon, values);
            digimon->hp = digimon->hpMax = values[0];
            digimon->mp = digimon->mpMax = values[1];
            digimon->stat[0] = values[2];
            digimon->stat[1] = values[3];
            digimon->stat[2] = values[4];
            digimon->stat[3] = values[5];
        }
    }
    return levels;
}

/* 0x02055C88 tamer points for a level-up, always 0; its only caller gives the number to TamerPoints_Add */
s32 LevelUp_GetTamerPoints(void)
{
    return 0;
}

/* 0x02055C90 adds the tamer points for a level-up: none. oldLevel, newLevel: set by both callers, not used here. */
void LevelUp_AddTamerPoints(s16 oldLevel, s32 newLevel)
{
    TamerPoints_Add(LevelUp_GetTamerPoints());
}

/* 0x02055CA0 number of parts of an enemy that is made of several, by the species of any part; -1 = an ordinary enemy */
s32 MultiEnemy_CountParts(s32 species)
{
    u32 i;
    s32 j;
    s32 count;

    for (i = 0; i < MULTI_ENEMIES; i++) {
        for (j = 0; j < MULTI_ENEMY_PARTS; j++) {
            if (species == gMultiEnemyParts[i][j]) {
                for (count = 0; count < MULTI_ENEMY_PARTS; count++) {
                    if (gMultiEnemyParts[i][count] == -1) {
                        return count;
                    }
                }
                return count;
            }
        }
    }
    return -1;
}

/* 0x02055D18 the first part of an enemy that is made of several; an ordinary enemy gives itself */
s32 MultiEnemy_GetFirstPart(s32 species)
{
    /* .rodata 0x0211830C: nobody reads this table. It stands behind the constants of StatBonus_GetElementResist, so the original had it
     * inside a function behind that one (outside the functions it lands in front), most likely one that the linker dropped. Guess: it
     * stands in this function only because its ids are like the rows of gMultiEnemyParts. */
    static const s32 sUnusedParts[5] = { -1, 363, 361, 362, -1 };
    u32 i;
    s32 j;

    for (i = 0; i < MULTI_ENEMIES; i++) {
        for (j = 0; j < MULTI_ENEMY_PARTS; j++) {
            if (species == gMultiEnemyParts[i][j]) {
                return gMultiEnemyParts[i][0];
            }
        }
    }
    return species;
}

/* 0x02055D70 finds the touch area under the pen, in a list of count TouchAreas. Low byte: the area the pen is on, high byte: the area that
   was tapped (this uses the tap up); each is TOUCH_NONE without a touch. */
u16 TouchArea_Check(void *list, s32 count)
{
    TouchArea *areas = list;
    s32 i;
    u16 held = TOUCH_NONE;
    u16 tapped = TOUCH_NONE;

    for (i = 0; i < count; i++) {
        if (Touch_IsHeld() && Touch_IsInsideRect(areas[i].left, areas[i].top, areas[i].right, areas[i].bottom) == 1) {
            held = i;
        }
        if (Touch_IsTapped() && Touch_IsInsideRect(areas[i].left, areas[i].top, areas[i].right, areas[i].bottom) == 1) {
            Touch_Reset();
            tapped = i;
        }
    }
    return held | (tapped << 8);
}

/* 0x02055E1C does nothing; EquipBonus_GetAttack calls it */
s32 EquipBonus_ReturnZero(void)
{
    return 0;
}

/* 0x02055E24 what the three pieces of equipment add to the attack; owner OWNER_PLAYER or OWNER_OPPONENT, as in all functions here */
s32 EquipBonus_GetAttack(s32 owner, s32 digimonId)
{
    s32 sum;
    u16 kind;
    ItemSlot *equip;

    EquipBonus_ReturnZero();
    sum = 0;
    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 0);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip1(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->attack;
    }
    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 1);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip2(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->attack;
    }
    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 2);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip3(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->attack;
    }
    return sum;
}

/* 0x02055F1C */
s32 EquipBonus_GetDefense(s32 owner, s32 digimonId)
{
    s32 sum = 0;
    u16 kind = NO_ITEM;
    ItemSlot *equip;

    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 0);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip1(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->defense;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 1);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip2(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->defense;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 2);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip3(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->defense;
    }

    return sum;
}

/* 0x0205600C */
s32 EquipBonus_GetSpirit(s32 owner, s32 digimonId)
{
    s32 sum = 0;
    u16 kind = NO_ITEM;
    ItemSlot *equip;

    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 0);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip1(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->spirit;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 1);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip2(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->spirit;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 2);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip3(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->spirit;
    }

    return sum;
}

/* 0x020560FC */
s32 EquipBonus_GetSpeed(s32 owner, s32 digimonId)
{
    s32 sum = 0;
    u16 kind = NO_ITEM;
    ItemSlot *equip;

    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 0);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip1(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->speed;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 1);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip2(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->speed;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 2);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip3(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->speed;
    }

    return sum;
}

/* 0x020561EC */
s32 EquipBonus_GetAccuracy(s32 owner, s32 digimonId)
{
    s32 sum = 0;
    u16 kind = NO_ITEM;
    ItemSlot *equip;

    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 0);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip1(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->accuracy;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 1);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip2(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->accuracy;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 2);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip3(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->accuracy;
    }

    return sum;
}

/* 0x020562DC */
s32 EquipBonus_GetEvade(s32 owner, s32 digimonId)
{
    s32 sum = 0;
    u16 kind = NO_ITEM;
    ItemSlot *equip;

    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 0);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip1(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->evade;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 1);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip2(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->evade;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 2);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip3(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->evade;
    }

    return sum;
}

/* 0x020563CC */
s32 EquipBonus_GetCritical(s32 owner, s32 digimonId)
{
    s32 sum = 0;
    u16 kind = NO_ITEM;
    ItemSlot *equip;

    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 0);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip1(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->critical;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 1);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip2(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->critical;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 2);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip3(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->critical;
    }

    return sum;
}

/* 0x020564BC */
s32 EquipBonus_GetFlee(s32 owner, s32 digimonId)
{
    s32 sum = 0;
    u16 kind = NO_ITEM;
    ItemSlot *equip;

    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 0);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip1(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->flee;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 1);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip2(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->flee;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 2);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip3(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->flee;
    }

    return sum;
}

/* 0x020565AC */
s32 EquipBonus_GetDamage(s32 owner, s32 digimonId)
{
    s32 sum = 0;
    u16 kind = NO_ITEM;
    ItemSlot *equip;

    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 0);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip1(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->damage;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 1);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip2(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->damage;
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 2);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip3(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->damage;
    }

    return sum;
}

/* 0x0205669C here only the best piece counts, not the sum */
s32 EquipBonus_GetMoney(s32 owner, s32 digimonId)
{
    s32 largest;
    u16 kind;
    ItemSlot *equip;
    s32 percent;

    largest = 0;
    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 0);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip1(digimonId);
    }
    if (kind != NO_ITEM) {
        percent = EquipCache_Get(kind)->money;
        if (percent > 0) {
            largest = percent;
        }
    }
    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 1);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip2(digimonId);
    }
    if (kind != NO_ITEM) {
        percent = EquipCache_Get(kind)->money;
        if (largest < percent) {
            largest = percent;
        }
    }
    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 2);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip3(digimonId);
    }
    if (kind != NO_ITEM) {
        percent = EquipCache_Get(kind)->money;
        if (largest < percent) {
            largest = percent;
        }
    }
    return largest;
}

/* 0x02056798 the best piece counts */
s32 EquipBonus_GetExp(s32 owner, s32 digimonId)
{
    s32 largest;
    u16 kind;
    ItemSlot *equip;
    s32 percent;

    largest = 0;
    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 0);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip1(digimonId);
    }
    if (kind != NO_ITEM) {
        percent = EquipCache_Get(kind)->exp;
        if (percent > 0) {
            largest = percent;
        }
    }
    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 1);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip2(digimonId);
    }
    if (kind != NO_ITEM) {
        percent = EquipCache_Get(kind)->exp;
        if (largest < percent) {
            largest = percent;
        }
    }
    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 2);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip3(digimonId);
    }
    if (kind != NO_ITEM) {
        percent = EquipCache_Get(kind)->exp;
        if (largest < percent) {
            largest = percent;
        }
    }
    return largest;
}

/* 0x02056894 element: see StatBonus_GetElementResist */
s32 EquipBonus_GetElementResist(s32 owner, s32 digimonId, s32 element)
{
    s32 sum = 0;
    u16 kind = NO_ITEM;
    ItemSlot *equip;

    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 0);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip1(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->elementResist[element];
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 1);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip2(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->elementResist[element];
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 2);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip3(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->elementResist[element];
    }
    return sum;
}

/* 0x02056994 ailment: AILMENT_POISON to AILMENT_SLEEP; overlay 2 also asks for 5 and gets the accuracy */
s32 EquipBonus_GetAilmentResist(s32 owner, s32 digimonId, s32 ailment)
{
    s32 sum = 0;
    u16 kind = NO_ITEM;
    ItemSlot *equip;

    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 0);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip1(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->ailmentResist[ailment];
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 1);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip2(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->ailmentResist[ailment];
    }

    kind = NO_ITEM;
    if (owner == OWNER_PLAYER) {
        equip = Bag_GetEquipOf(digimonId, 2);
        if (equip != NULL) {
            kind = equip->kind;
        }
    } else {
        kind = LinkOpponent_GetEquip3(digimonId);
    }
    if (kind != NO_ITEM) {
        sum += EquipCache_Get(kind)->ailmentResist[ailment];
    }
    return sum;
}

/* 0x02056A94 record of a piece of equipment; the cache keeps the records until the next vertical blank. There is no check for a full
   table: a 28th kind would be written behind it. */
EquipRec *EquipCache_Get(u16 kind)
{
    s32 i;
    EquipCacheEntry *entry;

    EquipCache_Prepare();
    for (i = 0, entry = gEquipCache; i < EQUIP_CACHE_SIZE; i++, entry++) {
        if (entry->kind == kind) {
            return &entry->record;
        }
    }
    for (i = 0, entry = gEquipCache; i < EQUIP_CACHE_SIZE; i++, entry++) {
        if (entry->kind == CACHE_FREE) {
            break;
        }
    }
    memcpy(&entry->record, Equip_GetRecord(kind), sizeof(EquipRec));
    entry->kind = kind;
    return &entry->record;
}

/* 0x02056B1C hands EquipCache_Clear to the next vertical blank, once until that has run */
void EquipCache_Prepare(void)
{
    if (gEquipCacheReady != 0) {
        return;
    }
    VBlank_Call(EquipCache_Clear);
    gEquipCacheReady = 1;
}

/* 0x02056B50 is the pen in this rectangle? The borders belong to it. */
s32 Touch_IsInsideRect(u32 left, u32 top, u32 right, u32 bottom)
{
    u32 x = Touch_GetX();
    u32 y = Touch_GetY();

    return left <= x && x <= right && top <= y && y <= bottom;
}

/* 0x02056B8C number of the drop table of an enemy of the last random encounter or NO_DROP_TABLE */
u32 Encounter_GetDropTable(s32 species)
{
    u16 i;

    for (i = 0; i < ENCOUNTER_DROPS; i++) {
        s32 entrySpecies = gEncounterDrops[i].species;

        if (entrySpecies == 0) {
            break;
        }
        if (species == entrySpecies) {
            return gEncounterDrops[i].dropTable;
        }
    }
    return NO_DROP_TABLE;
}

/* 0x02056BDC its rare item, NO_ITEM = none */
u32 Encounter_GetRareDrop(s32 species)
{
    u16 i;

    for (i = 0; i < ENCOUNTER_DROPS; i++) {
        s32 entrySpecies = gEncounterDrops[i].species;

        if (entrySpecies == 0) {
            break;
        }
        if (species == entrySpecies) {
            return gEncounterDrops[i].rareDrop;
        }
    }
    return NO_ITEM;
}

/* 0x02056C2C Encounter_GetDropTable for the enemy at a battle position */
s32 Encounter_GetDropTableAt(u8 position)
{
    s32 species = gBattleEnemiesForDrops[position];

    if (species != -1) {
        return Encounter_GetDropTable(species);
    }
    return NO_DROP_TABLE;
}

/* 0x02056C54 Encounter_GetRareDrop for the enemy at a battle position */
s32 Encounter_GetRareDropAt(u8 position)
{
    s32 species = gBattleEnemiesForDrops[position];

    if (species != -1) {
        return Encounter_GetRareDrop(species);
    }
    return NO_ITEM;
}

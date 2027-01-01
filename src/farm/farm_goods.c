/* arm9 0x020CE934-0x020CF2E0, 23 functions. Tables at 0x0212D54C-0x0212EAAC.
 * Goods_, Training_, Digimon_Change...: the tables of the farm goods and of the trainings, and what changes the values of a Digimon.
 *
 * Where the original file began and ended is not certain. The strings of 0x020CE7EC to 0x020CE888 stand in front of these two tables,
 * and the strings of a file stand behind its variables: so they belong to the file before. 0x020CE924 uses no data and could be on
 * either side. This file and sprite_groups.c could also have been one: the end stands here because the subject changes. */
#include "types.h"
#include "shared/battle.h"
#include "shared/farm.h"
#include "shared/loading.h"
#include "shared/save_data.h"

/* ---- types ---- */

/* Chances in percent, 6 bytes */
typedef struct TrainingChances {
    u16 happens;            /* that goods do something at all when a Digimon is at them: ov06 0x022878A8 */
    u8 failedBadly;         /* 0x02: the four results, by TRAINING_FAILED_BADLY and the next ones */
    s8 failed;
    s8 success;
    s8 greatSuccess;
} TrainingChances;

/* A training with a tool (Training Pen), 0x1c bytes */
typedef struct TrainingData {
    s16 name;               /* 0x00: row of the names of Training_GetName */
    s16 picture;            /* 0x02: sprite */
    FarmEffect effect;      /* 0x04 */
    TrainingChances chances;        /* 0x10 */
    struct {
        s16 sprite;
        s16 sound;
        s16 place;          /* 0 = at the feet, 1 = in the middle, 2 = at the top of the Digimon: ov06 0x0229453C */
    } success;              /* 0x16: what is shown when it succeeds */
} TrainingData;

/* Goods of a farm, 0x30 bytes. The last eight rows are the events FARM_EVENT_... */
typedef struct GoodsData {
    s16 name;               /* 0x00: row of gGoodsNames */
    s8 space;               /* 0x02: what it takes on the farm */
    s8 rank;                /* 0x03: 0 to 4, the shop writes S, A, B, C, D */
    s16 training;           /* 0x04: the training that comes with it, NO_TRAINING (47) */
    FarmEffect effect;      /* 0x06 */
    TrainingChances chances;        /* 0x12 */
    s16 pictures[2];        /* 0x18: kinds of characters, -1 = none */
    struct {
        s32 buy;
        s32 sell;
        s16 unreadA;        /* nobody reads the two; 1 to 6 and 5 to 9 for goods that are sold */
        s16 unreadB;
    } price;                /* 0x1c */
    s16 x;                  /* 0x28: moves the pictures in the shop */
    s16 y;
    struct {
        s16 script;         /* the script that plays it on the farm: ov06 0x02288650 */
        s16 opening;        /* 0 to 3: which of four scripts runs before it */
    } scripts;              /* 0x2c */
} GoodsData;

/* ---- tables ---- */

/* 0x0212D54C */
static TrainingData sTrainings[TRAINING_KINDS] = {
    { 0, 293, {EFFECT_RESIST_WATER, -1, 0, 1, 2, 950}, {100, 1, 34, 64, 1}, {253, 115, 1} },
    { 1, 294, {EFFECT_RESIST_WATER, -1, 0, 2, 4, 1100}, {100, 2, 28, 68, 2}, {254, 116, 0} },
    { 2, 295, {EFFECT_RESIST_FIRE, -1, 0, 1, 2, 950}, {100, 1, 34, 64, 1}, {255, 117, 0} },
    { 3, 296, {EFFECT_RESIST_FIRE, -1, 0, 2, 4, 1100}, {100, 2, 28, 68, 2}, {256, 118, 0} },
    { 4, 297, {EFFECT_RESIST_WIND, -1, 0, 1, 2, 950}, {100, 1, 34, 64, 1}, {257, 119, 1} },
    { 5, 298, {EFFECT_RESIST_WIND, -1, 0, 2, 4, 1100}, {100, 2, 28, 68, 2}, {258, 120, 1} },
    { 6, 299, {EFFECT_RESIST_THUNDER, -1, 0, 1, 2, 950}, {100, 1, 34, 64, 1}, {259, 121, 1} },
    { 7, 300, {EFFECT_RESIST_THUNDER, -1, 0, 2, 4, 1100}, {100, 2, 28, 68, 2}, {260, 122, 1} },
    { 8, 301, {EFFECT_RESIST_STEEL, -1, 0, 1, 2, 950}, {100, 1, 34, 64, 1}, {261, 123, 1} },
    { 9, 302, {EFFECT_RESIST_STEEL, -1, 0, 2, 4, 1100}, {100, 2, 28, 68, 2}, {262, 124, 0} },
    { 10, 303, {EFFECT_RESIST_HOLY, -1, 0, 1, 2, 950}, {100, 1, 34, 64, 1}, {263, 125, 1} },
    { 11, 304, {EFFECT_RESIST_HOLY, -1, 0, 2, 4, 1100}, {100, 2, 28, 68, 2}, {264, 124, 1} },
    { 12, 305, {EFFECT_RESIST_DARK, -1, 0, 1, 2, 950}, {100, 1, 34, 64, 1}, {265, 126, 2} },
    { 13, 306, {EFFECT_RESIST_DARK, -1, 0, 2, 4, 1100}, {100, 2, 28, 68, 2}, {266, 127, 0} },
    { 14, 307, {EFFECT_ATTACK, -1, 0, 1, 2, 900}, {100, 2, 38, 59, 1}, {267, 128, 1} },
    { 15, 308, {EFFECT_ATTACK, -1, 0, 2, 4, 999}, {100, 3, 32, 63, 2}, {268, 128, 1} },
    { 16, 309, {EFFECT_DEFENSE, -1, 0, 1, 2, 900}, {100, 1, 39, 59, 1}, {269, 129, 2} },
    { 17, 310, {EFFECT_DEFENSE, -1, 0, 2, 4, 999}, {100, 2, 33, 63, 2}, {270, 130, 1} },
    { 18, 311, {EFFECT_SPIRIT, -1, 0, 1, 2, 900}, {100, 1, 39, 59, 1}, {271, 125, 2} },
    { 19, 313, {EFFECT_SPIRIT, -1, 0, 2, 4, 999}, {100, 2, 33, 63, 2}, {273, 124, 2} },
    { 20, 315, {EFFECT_SPEED, -1, 0, 1, 2, 900}, {100, 1, 39, 59, 1}, {275, 137, 2} },
    { 21, 316, {EFFECT_SPEED, -1, 0, 2, 4, 999}, {100, 2, 33, 63, 2}, {276, 132, 0} },
    { 22, 320, {EFFECT_FRIENDSHIP, -1, 0, 1, 2, 100}, {100, 1, 39, 59, 1}, {280, 136, 2} },
    { 23, 321, {EFFECT_FRIENDSHIP, -1, 0, 2, 4, 100}, {100, 2, 33, 63, 2}, {281, 135, 1} },
    { 24, 322, {EFFECT_MAX_HP, -1, 0, 3, 6, 8000}, {100, 1, 34, 64, 1}, {282, 135, 1} },
    { 25, 323, {EFFECT_MAX_HP, -3, 0, 5, 10, 9999}, {100, 2, 23, 73, 2}, {282, 135, 1} },
    { 26, 324, {EFFECT_MAX_MP, -1, 0, 3, 6, 8000}, {100, 1, 34, 64, 1}, {283, 135, 1} },
    { 27, 325, {EFFECT_MAX_MP, -3, 0, 5, 10, 9999}, {100, 2, 23, 73, 2}, {283, 135, 1} },
    { 28, 326, {EFFECT_EXP_DRAGON, 0, 0, 4, 6, -1}, {100, 0, 40, 59, 1}, {284, 135, 1} },
    { 29, 327, {EFFECT_EXP_DRAGON, 0, 0, 18, 24, -1}, {100, 0, 30, 68, 2}, {284, 135, 1} },
    { 30, 328, {EFFECT_EXP_BEAST, 0, 0, 4, 6, -1}, {100, 0, 40, 59, 1}, {285, 135, 1} },
    { 31, 329, {EFFECT_EXP_BEAST, 0, 0, 18, 24, -1}, {100, 0, 30, 68, 2}, {285, 135, 1} },
    { 32, 330, {EFFECT_EXP_AQUAN, 0, 0, 4, 6, -1}, {100, 0, 40, 59, 1}, {286, 135, 1} },
    { 33, 331, {EFFECT_EXP_AQUAN, 0, 0, 18, 24, -1}, {100, 0, 30, 68, 2}, {286, 135, 1} },
    { 34, 332, {EFFECT_EXP_BIRD, 0, 0, 4, 6, -1}, {100, 0, 40, 59, 1}, {287, 135, 1} },
    { 35, 333, {EFFECT_EXP_BIRD, 0, 0, 18, 24, -1}, {100, 0, 30, 68, 2}, {287, 135, 1} },
    { 36, 334, {EFFECT_EXP_INSECT_PLANT, 0, 0, 4, 6, -1}, {100, 0, 40, 59, 1}, {288, 135, 1} },
    { 37, 335, {EFFECT_EXP_INSECT_PLANT, 0, 0, 18, 24, -1}, {100, 0, 30, 68, 2}, {288, 135, 1} },
    { 38, 336, {EFFECT_EXP_MACHINE, 0, 0, 4, 6, -1}, {100, 0, 40, 59, 1}, {289, 135, 1} },
    { 39, 337, {EFFECT_EXP_MACHINE, 0, 0, 18, 24, -1}, {100, 0, 30, 68, 2}, {289, 135, 1} },
    { 40, 338, {EFFECT_EXP_DARK, 0, 0, 4, 6, -1}, {100, 0, 40, 59, 1}, {290, 135, 1} },
    { 41, 339, {EFFECT_EXP_DARK, 0, 0, 18, 24, -1}, {100, 0, 30, 68, 2}, {290, 135, 1} },
    { 42, 340, {EFFECT_EXP_HOLY, 0, 0, 4, 6, -1}, {100, 0, 40, 59, 1}, {291, 135, 1} },
    { 43, 341, {EFFECT_EXP_HOLY, 0, 0, 18, 24, -1}, {100, 0, 30, 68, 2}, {291, 135, 1} },
    { 44, 342, {EFFECT_APTITUDE, 0, 0, 1, 0, 99}, {100, 0, 98, 2, 0}, {292, 135, 1} },
    { 45, 343, {EFFECT_RESIST_EARTH, -1, 0, 1, 2, 950}, {100, 1, 34, 64, 1}, {277, 135, 1} },
    { 46, 344, {EFFECT_RESIST_EARTH, -1, 0, 2, 4, 1100}, {100, 2, 28, 68, 2}, {277, 135, 1} },
    { 47, 345, {0, 0, 0, 0, 0, 0}, {100, 0, 0, 100, 0}, {253, 135, 0} },
};

/* 0x0212DA8C */
static GoodsData sGoods[GOODS_KINDS] = {
    { 0, 8, 3, 24, {EFFECT_MAX_HP, -1, 0, 3, 6, 4000}, {60, 3, 32, 63, 2}, {772, -1}, {2720, 1360, 1, 5}, -2, 2, {15, 0} },
    { 1, 16, 1, 24, {EFFECT_MAX_HP, -3, 0, 5, 10, 8000}, {75, 2, 23, 72, 3}, {774, -1}, {6800, 3400, 4, 8}, 8, 0, {16, 0} },
    { 2, 12, 0, 25, {EFFECT_MAX_HP, -5, 0, 7, 14, 9999}, {80, 10, 10, 70, 10}, {776, -1}, {2, 1, 0, 0}, -2, -4, {17, 0} },
    { 3, 8, 3, 26, {EFFECT_MAX_MP, -1, 0, 3, 6, 4000}, {60, 3, 32, 63, 2}, {777, -1}, {2720, 1360, 2, 6}, 0, -4, {18, 0} },
    { 4, 16, 1, 27, {EFFECT_MAX_MP, -3, 0, 5, 10, 8000}, {75, 2, 23, 72, 3}, {778, -1}, {6800, 3400, 4, 8}, 0, -10, {19, 0} },
    { 5, 12, 0, 27, {EFFECT_MAX_MP, -5, 0, 7, 14, 9999}, {80, 10, 10, 70, 10}, {779, -1}, {2, 1, 0, 0}, 0, 0, {20, 1} },
    { 6, 8, 3, 2, {EFFECT_RESIST_FIRE, -1, 0, 1, 2, 780}, {60, 3, 32, 63, 2}, {780, -1}, {2720, 1360, 2, 6}, 0, -4, {21, 1} },
    { 7, 12, 2, 2, {EFFECT_RESIST_FIRE, -1, 0, 2, 4, 950}, {65, 5, 25, 65, 5}, {781, -1}, {4080, 2040, 3, 7}, 0, -4, {22, 0} },
    { 8, 16, 1, 3, {EFFECT_RESIST_FIRE, -2, 0, 3, 5, 1100}, {75, 2, 23, 72, 3}, {782, -1}, {6800, 3400, 4, 8}, 0, -4, {23, 0} },
    { 9, 8, 3, 45, {EFFECT_RESIST_EARTH, -1, 0, 1, 2, 780}, {60, 3, 32, 63, 2}, {783, -1}, {2720, 1360, 2, 6}, 0, -4, {24, 1} },
    { 10, 12, 2, 45, {EFFECT_RESIST_EARTH, -1, 0, 2, 4, 950}, {65, 5, 25, 65, 5}, {784, -1}, {4080, 2040, 3, 7}, 0, -8, {25, 0} },
    { 11, 16, 1, 46, {EFFECT_RESIST_EARTH, -2, 0, 3, 5, 1100}, {75, 2, 23, 72, 3}, {785, 786}, {6800, 3400, 4, 8}, 0, -8, {26, 0} },
    { 12, 8, 3, 0, {EFFECT_RESIST_WATER, -1, 0, 1, 2, 780}, {60, 3, 32, 63, 2}, {787, -1}, {2720, 1360, 2, 6}, -4, -8, {27, 0} },
    { 13, 12, 2, 0, {EFFECT_RESIST_WATER, -1, 0, 2, 4, 950}, {65, 5, 25, 65, 5}, {788, -1}, {4080, 2040, 3, 7}, 0, -8, {28, 1} },
    { 14, 16, 1, 1, {EFFECT_RESIST_WATER, -2, 0, 3, 5, 1100}, {75, 2, 23, 72, 3}, {789, 790}, {6800, 3400, 4, 8}, 0, 0, {29, 0} },
    { 15, 8, 3, 6, {EFFECT_RESIST_THUNDER, -1, 0, 1, 2, 780}, {60, 3, 32, 63, 2}, {791, -1}, {2720, 1360, 2, 6}, 0, -10, {30, 0} },
    { 16, 12, 2, 6, {EFFECT_RESIST_THUNDER, -1, 0, 2, 4, 950}, {65, 5, 25, 65, 5}, {792, 793}, {4080, 2040, 3, 7}, 0, -12, {31, 1} },
    { 17, 16, 1, 7, {EFFECT_RESIST_THUNDER, -2, 0, 3, 5, 1100}, {75, 2, 23, 72, 3}, {794, 795}, {6800, 3400, 4, 8}, 0, -8, {32, 1} },
    { 18, 8, 3, 8, {EFFECT_RESIST_STEEL, -1, 0, 1, 2, 780}, {60, 3, 32, 63, 2}, {796, -1}, {2720, 1360, 2, 6}, 0, -8, {33, 1} },
    { 19, 12, 2, 8, {EFFECT_RESIST_STEEL, -1, 0, 2, 4, 950}, {65, 5, 25, 65, 5}, {797, 798}, {4080, 2040, 3, 7}, 0, -2, {34, 0} },
    { 20, 16, 1, 9, {EFFECT_RESIST_STEEL, -2, 0, 3, 5, 1100}, {75, 2, 23, 72, 3}, {799, 800}, {6800, 3400, 4, 8}, 0, -4, {35, 0} },
    { 21, 8, 3, 4, {EFFECT_RESIST_WIND, -1, 0, 1, 2, 780}, {60, 3, 32, 63, 2}, {801, -1}, {2720, 1360, 2, 6}, 0, -12, {36, 0} },
    { 22, 12, 2, 4, {EFFECT_RESIST_WIND, -1, 0, 2, 4, 950}, {65, 5, 25, 65, 5}, {802, -1}, {4080, 2040, 3, 7}, 4, -4, {37, 0} },
    { 23, 16, 1, 5, {EFFECT_RESIST_WIND, -2, 0, 3, 5, 1100}, {75, 2, 23, 72, 3}, {803, 804}, {6800, 3400, 4, 8}, -4, -2, {38, 1} },
    { 24, 8, 3, 10, {EFFECT_RESIST_HOLY, -1, 0, 1, 2, 780}, {60, 3, 32, 63, 2}, {805, -1}, {2720, 1360, 2, 6}, -4, -4, {39, 1} },
    { 25, 12, 2, 10, {EFFECT_RESIST_HOLY, -1, 0, 2, 4, 950}, {65, 5, 25, 65, 5}, {806, 807}, {4080, 2040, 3, 7}, 0, 0, {40, 1} },
    { 26, 16, 1, 11, {EFFECT_RESIST_HOLY, -2, 0, 3, 5, 1100}, {75, 2, 23, 72, 3}, {808, 809}, {6800, 3400, 4, 8}, 0, 0, {41, 1} },
    { 27, 8, 3, 12, {EFFECT_RESIST_DARK, -1, 0, 1, 2, 780}, {60, 3, 32, 63, 2}, {810, -1}, {2720, 1360, 2, 6}, 6, -8, {42, 1} },
    { 28, 12, 2, 12, {EFFECT_RESIST_DARK, -1, 0, 2, 4, 950}, {65, 5, 25, 65, 5}, {811, 812}, {4080, 2040, 3, 7}, 0, 0, {43, 1} },
    { 29, 16, 1, 13, {EFFECT_RESIST_DARK, -2, 0, 3, 5, 1100}, {75, 2, 23, 72, 3}, {813, 814}, {6800, 3400, 4, 8}, -2, -2, {44, 1} },
    { 30, 12, 2, 47, {EFFECT_RESIST_ALL, -1, 0, 1, 2, 780}, {65, 5, 25, 65, 5}, {815, -1}, {8160, 4080, 3, 7}, 0, -12, {45, 0} },
    { 31, 16, 1, 47, {EFFECT_RESIST_ALL, -1, 0, 2, 4, 950}, {75, 2, 23, 72, 3}, {816, -1}, {16320, 8160, 4, 8}, 0, -12, {46, 0} },
    { 32, 12, 0, 47, {EFFECT_RESIST_ALL, -2, 0, 3, 5, 1100}, {80, 10, 10, 70, 10}, {817, 818}, {2, 1, 0, 0}, 0, -8, {47, 0} },
    { 33, 4, 4, 14, {EFFECT_ATTACK, -1, 0, 1, 2, 800}, {55, 2, 38, 59, 1}, {819, -1}, {1800, 900, 1, 5}, 0, -12, {48, 0} },
    { 34, 8, 3, 14, {EFFECT_ATTACK, -1, 0, 2, 3, 900}, {60, 3, 32, 63, 2}, {820, -1}, {3600, 1800, 2, 6}, 0, -4, {49, 1} },
    { 35, 16, 1, 15, {EFFECT_ATTACK, -3, 0, 3, 4, 999}, {75, 2, 23, 72, 3}, {821, 823}, {5400, 2700, 4, 8}, 2, 0, {50, 1} },
    { 36, 4, 4, 16, {EFFECT_DEFENSE, -1, 0, 1, 2, 800}, {55, 2, 38, 59, 1}, {825, -1}, {1800, 900, 1, 5}, -2, 0, {51, 1} },
    { 37, 8, 3, 16, {EFFECT_DEFENSE, -1, 0, 2, 3, 900}, {60, 3, 32, 63, 2}, {826, -1}, {3600, 1800, 2, 6}, 4, -8, {52, 1} },
    { 38, 16, 1, 17, {EFFECT_DEFENSE, -3, 0, 3, 4, 999}, {75, 2, 23, 72, 3}, {828, 829}, {5400, 2700, 4, 8}, 10, 2, {53, 1} },
    { 39, 4, 4, 18, {EFFECT_SPIRIT, -1, 0, 1, 2, 800}, {55, 2, 38, 59, 1}, {830, -1}, {1800, 900, 1, 5}, 6, -6, {54, 1} },
    { 40, 8, 3, 18, {EFFECT_SPIRIT, -1, 0, 2, 3, 900}, {60, 3, 32, 63, 2}, {831, -1}, {3600, 1800, 2, 6}, 0, -8, {55, 0} },
    { 41, 16, 1, 19, {EFFECT_SPIRIT, -3, 0, 3, 4, 999}, {75, 2, 23, 72, 3}, {832, -1}, {5400, 2700, 4, 8}, 0, 0, {56, 0} },
    { 42, 4, 4, 20, {EFFECT_SPEED, -1, 0, 1, 2, 800}, {55, 2, 38, 59, 1}, {833, -1}, {1800, 900, 1, 5}, 2, -2, {60, 1} },
    { 43, 8, 3, 20, {EFFECT_SPEED, -1, 0, 2, 3, 900}, {60, 3, 32, 63, 2}, {834, -1}, {3600, 1800, 2, 6}, 0, 0, {61, 1} },
    { 44, 16, 1, 21, {EFFECT_SPEED, -3, 0, 3, 4, 999}, {75, 2, 23, 72, 3}, {835, 837}, {5400, 2700, 4, 8}, 0, 0, {62, 0} },
    { 45, 4, 4, 23, {EFFECT_FRIENDSHIP, -1, 0, 1, 2, 100}, {55, 2, 38, 59, 1}, {843, -1}, {1500, 750, 1, 5}, 0, 2, {66, 1} },
    { 46, 8, 3, 23, {EFFECT_FRIENDSHIP, -1, 0, 2, 3, 100}, {60, 3, 32, 63, 2}, {844, -1}, {6000, 3000, 2, 6}, 0, 0, {67, 1} },
    { 47, 12, 2, 22, {EFFECT_FRIENDSHIP, -3, 0, 3, 4, 100}, {65, 5, 25, 65, 5}, {845, -1}, {9000, 4500, 3, 7}, -2, 2, {68, 0} },
    { 48, 4, 4, 28, {EFFECT_EXP_DRAGON, 0, 0, 4, 6, -1}, {55, 0, 40, 59, 1}, {857, -1}, {1600, 800, 1, 5}, 0, 0, {75, 0} },
    { 49, 12, 2, 28, {EFFECT_EXP_DRAGON, 0, 0, 18, 24, -1}, {65, 0, 30, 65, 5}, {853, 855}, {4000, 2000, 3, 7}, 0, -8, {74, 1} },
    { 50, 16, 1, 29, {EFFECT_EXP_DRAGON, 0, 0, 32, 48, -1}, {75, 0, 25, 72, 3}, {859, -1}, {5600, 2800, 4, 8}, 0, -8, {76, 1} },
    { 51, 4, 4, 30, {EFFECT_EXP_BEAST, 0, 0, 4, 6, -1}, {55, 0, 40, 59, 1}, {861, -1}, {1600, 800, 1, 5}, 0, -8, {77, 0} },
    { 52, 12, 2, 30, {EFFECT_EXP_BEAST, 0, 0, 18, 24, -1}, {65, 0, 30, 65, 5}, {862, -1}, {4000, 2000, 3, 7}, 0, -6, {78, 0} },
    { 53, 16, 1, 31, {EFFECT_EXP_BEAST, 0, 0, 32, 48, -1}, {75, 0, 25, 72, 3}, {863, -1}, {5600, 2800, 4, 8}, 0, 0, {79, 1} },
    { 54, 4, 4, 32, {EFFECT_EXP_AQUAN, 0, 0, 4, 6, -1}, {55, 0, 40, 59, 1}, {864, -1}, {1600, 800, 1, 5}, -12, -4, {80, 1} },
    { 55, 12, 2, 32, {EFFECT_EXP_AQUAN, 0, 0, 18, 24, -1}, {65, 0, 30, 65, 5}, {865, -1}, {4000, 2000, 3, 7}, -4, -2, {81, 0} },
    { 56, 16, 1, 33, {EFFECT_EXP_AQUAN, 0, 0, 32, 48, -1}, {75, 0, 25, 72, 3}, {867, 868}, {5600, 2800, 4, 8}, 0, 0, {82, 1} },
    { 57, 4, 4, 36, {EFFECT_EXP_INSECT_PLANT, 0, 0, 4, 6, -1}, {55, 0, 40, 59, 1}, {869, -1}, {1600, 800, 1, 5}, 0, -8, {83, 0} },
    { 58, 12, 2, 36, {EFFECT_EXP_INSECT_PLANT, 0, 0, 18, 24, -1}, {65, 0, 30, 65, 5}, {870, -1}, {4000, 2000, 3, 7}, -2, -2, {84, 0} },
    { 59, 16, 1, 37, {EFFECT_EXP_INSECT_PLANT, 0, 0, 32, 48, -1}, {75, 0, 25, 72, 3}, {871, 872}, {5600, 2800, 4, 8}, 0, -4, {85, 1} },
    { 60, 4, 4, 38, {EFFECT_EXP_MACHINE, 0, 0, 4, 6, -1}, {55, 0, 40, 59, 1}, {873, -1}, {1600, 800, 1, 5}, 0, -4, {86, 0} },
    { 61, 12, 2, 38, {EFFECT_EXP_MACHINE, 0, 0, 18, 24, -1}, {65, 0, 30, 65, 5}, {874, -1}, {4000, 2000, 3, 7}, 0, 0, {87, 1} },
    { 62, 16, 1, 39, {EFFECT_EXP_MACHINE, 0, 0, 32, 48, -1}, {75, 0, 25, 72, 3}, {875, -1}, {5600, 2800, 4, 8}, 0, 0, {88, 1} },
    { 63, 4, 4, 34, {EFFECT_EXP_BIRD, 0, 0, 4, 6, -1}, {55, 0, 40, 59, 1}, {877, -1}, {1600, 800, 1, 5}, 0, -4, {89, 1} },
    { 64, 12, 2, 34, {EFFECT_EXP_BIRD, 0, 0, 18, 24, -1}, {65, 0, 30, 65, 5}, {878, -1}, {4000, 2000, 3, 7}, 2, 2, {90, 1} },
    { 65, 16, 1, 35, {EFFECT_EXP_BIRD, 0, 0, 32, 48, -1}, {75, 0, 25, 72, 3}, {880, 882}, {5600, 2800, 4, 8}, 0, 0, {91, 1} },
    { 66, 4, 4, 42, {EFFECT_EXP_HOLY, 0, 0, 4, 6, -1}, {55, 0, 40, 59, 1}, {884, -1}, {1600, 800, 1, 5}, 16, -4, {92, 0} },
    { 67, 12, 2, 42, {EFFECT_EXP_HOLY, 0, 0, 18, 24, -1}, {65, 0, 30, 65, 5}, {885, -1}, {4000, 2000, 3, 7}, 0, 0, {93, 1} },
    { 68, 16, 1, 43, {EFFECT_EXP_HOLY, 0, 0, 32, 48, -1}, {75, 0, 25, 72, 3}, {886, -1}, {5600, 2800, 4, 8}, 0, 0, {94, 1} },
    { 69, 4, 4, 40, {EFFECT_EXP_DARK, 0, 0, 4, 6, -1}, {55, 0, 40, 59, 1}, {888, -1}, {1600, 800, 1, 5}, 0, -6, {95, 0} },
    { 70, 12, 2, 40, {EFFECT_EXP_DARK, 0, 0, 18, 24, -1}, {65, 0, 30, 65, 5}, {889, -1}, {4000, 2000, 3, 7}, -2, -8, {96, 0} },
    { 71, 16, 1, 41, {EFFECT_EXP_DARK, 0, 0, 32, 48, -1}, {75, 0, 25, 72, 3}, {890, 891}, {5600, 2800, 4, 8}, 0, -6, {97, 1} },
    { 72, 12, 2, 44, {EFFECT_EXP_ALL, 0, 0, 18, 24, -1}, {65, 0, 30, 65, 5}, {892, -1}, {8000, 4000, 3, 7}, 0, -4, {98, 1} },
    { 73, 16, 1, 44, {EFFECT_EXP_ALL, 0, 0, 32, 48, -1}, {75, 0, 25, 72, 3}, {894, -1}, {16000, 8000, 4, 8}, 0, 0, {99, 1} },
    { 74, 12, 0, 44, {EFFECT_EXP_ALL, 0, 0, 56, 72, -1}, {75, 0, 20, 77, 3}, {896, -1}, {2, 1, 0, 0}, -2, 0, {100, 1} },
    { 75, 4, 4, 47, {EFFECT_FOOD, 0, 0, 20, 0, -1}, {55, 0, 40, 60, 0}, {846, -1}, {1200, 600, 1, 5}, 0, -4, {69, 0} },
    { 76, 8, 3, 47, {EFFECT_FOOD, 0, 0, 40, 0, -1}, {60, 0, 35, 65, 0}, {847, -1}, {2400, 1200, 2, 6}, 0, -4, {70, 0} },
    { 77, 12, 2, 47, {EFFECT_FOOD, 0, 0, 80, 0, -1}, {65, 0, 30, 70, 0}, {848, -1}, {4800, 2400, 3, 7}, 0, -4, {71, 0} },
    { 78, 0, 4, 47, {EFFECT_FRIENDSHIP, 0, 0, 5, 0, 100}, {0, 0, 0, 100, 0}, {-1, -1}, {0, 0, 0, 0}, 0, 0, {7, 2} },
    { 79, 0, 4, 47, {EFFECT_FRIENDSHIP, 0, 0, 10, 0, 100}, {0, 0, 0, 100, 0}, {-1, -1}, {0, 0, 0, 0}, 0, 0, {8, 2} },
    { 80, 0, 4, 47, {EFFECT_MONEY, 0, 0, 100, 0, -1}, {0, 0, 0, 100, 0}, {-1, -1}, {0, 0, 0, 0}, 0, 0, {3, 3} },
    { 81, 0, 4, 47, {EFFECT_MONEY, 0, 0, 500, 0, -1}, {0, 0, 0, 100, 0}, {-1, -1}, {0, 0, 0, 0}, 0, 0, {2, 3} },
    { 82, 0, 4, 47, {EFFECT_MONEY, 0, 0, 1000, 0, -1}, {0, 0, 0, 100, 0}, {-1, -1}, {0, 0, 0, 0}, 0, 0, {1, 3} },
    { 83, 0, 4, 47, {EFFECT_FOOD_ALARM, 0, 0, 0, 0, 0}, {0, 0, 0, 100, 0}, {-1, -1}, {0, 0, 0, 0}, 0, 0, {9, 2} },
    { 84, 0, 4, 47, {EFFECT_DISCONTENT, 0, 0, 0, 0, 0}, {0, 0, 0, 100, 0}, {-1, -1}, {0, 0, 0, 0}, 0, 0, {4, 2} },
    { 85, 0, 4, 47, {EFFECT_ANGER, 0, 0, 0, 0, 0}, {0, 0, 40, 60, 0}, {-1, -1}, {0, 0, 0, 0}, 0, 0, {5, 2} },
};

/* ---- functions ---- */

/* 0x020CE934 row of gGoodsNames, -1 = no such goods */
s32 Goods_GetNameNumber(s32 kind)
{
    if (kind < 0 || kind >= GOODS_KINDS) {
        return -1;
    }
    return sGoods[kind].name;
}

/* 0x020CE964 the space they take on a farm; the screens call it data size */
s32 Goods_GetSpace(s32 kind)
{
    GoodsData *goods;

    if (kind < 0 || kind >= GOODS_KINDS) {
        return -1;
    }
    goods = &sGoods[kind];
    return goods->space;
}

/* 0x020CE994 rank, 0 (S) to 4 (D) */
s32 Goods_GetRank(s32 kind)
{
    GoodsData *goods;

    if (kind < 0 || kind >= GOODS_KINDS) {
        return -1;
    }
    goods = &sGoods[kind];
    return goods->rank;
}

/* 0x020CE9C4 number of the training that comes with them, or NO_TRAINING */
s32 Goods_GetTraining(s32 kind)
{
    GoodsData *goods;

    if (kind < 0 || kind >= GOODS_KINDS) {
        return -1;
    }
    goods = &sGoods[kind];
    return goods->training;
}

/* 0x020CE9F4 what they do: a FarmEffect */
void *Goods_GetEffect(s32 kind)
{
    if (kind < 0 || kind >= GOODS_KINDS) {
        return 0;
    }
    return &sGoods[kind].effect;
}

/* 0x020CEA24 their chances: a TrainingChances */
void *Goods_GetChances(s32 kind)
{
    if (kind < 0 || kind >= GOODS_KINDS) {
        return 0;
    }
    return &sGoods[kind].chances;
}

/* 0x020CEA54 GoodsData.price: buying and selling price */
void *Goods_GetPrice(s32 kind)
{
    if (kind < 0 || kind >= GOODS_KINDS) {
        return 0;
    }
    return &sGoods[kind].price;
}

/* 0x020CEA84 the kinds of the two characters that show them, two s16 */
void *Goods_GetPictures(s32 kind)
{
    if (kind < 0 || kind >= GOODS_KINDS) {
        return 0;
    }
    return sGoods[kind].pictures;
}

/* 0x020CEAB4 writes how far the shop moves the pictures in x and y; 0 = no such goods */
s32 Goods_GetPicturePos(s32 kind, s16 *pos)
{
    GoodsData *goods;

    if (pos == 0) {
        return 0;
    }
    if (kind < 0 || kind >= GOODS_KINDS) {
        return 0;
    }
    goods = &sGoods[kind];
    pos[0] = goods->x;
    pos[1] = goods->y;
    return 1;
}

/* 0x020CEB00 GoodsData.scripts: the scripts that play them on the farm */
void *Goods_GetScripts(s32 kind)
{
    if (kind < 0 || kind >= GOODS_KINDS) {
        return 0;
    }
    return &sGoods[kind].scripts;
}

/* 0x020CEB30 number of the name for Training_GetName, -1 = no such training */
s32 Training_GetNameNumber(s32 kind)
{
    if (kind < 0 || kind >= TRAINING_KINDS) {
        return -1;
    }
    return sTrainings[kind].name;
}

/* 0x020CEB60 sprite of a training */
s32 Training_GetPicture(s32 kind)
{
    TrainingData *training;

    if (kind < 0 || kind >= TRAINING_KINDS) {
        return -1;
    }
    training = &sTrainings[kind];
    return training->picture;
}

/* 0x020CEB90 what it does: a FarmEffect */
void *Training_GetEffect(s32 kind)
{
    if (kind < 0 || kind >= TRAINING_KINDS) {
        return 0;
    }
    return &sTrainings[kind].effect;
}

/* 0x020CEBC0 its chances: a TrainingChances */
void *Training_GetChances(s32 kind)
{
    if (kind < 0 || kind >= TRAINING_KINDS) {
        return 0;
    }
    return &sTrainings[kind].chances;
}

/* 0x020CEBF0 TrainingData.success: sprite, sound and place of what is shown when it succeeds */
void *Training_GetSuccessShow(s32 kind)
{
    if (kind < 0 || kind >= TRAINING_KINDS) {
        return 0;
    }
    return &sTrainings[kind].success;
}

/* 0x020CEC20 EFFECT_GROUP_... of a FarmEffect.kind, -1 = no such effect */
s32 Effect_GetGroup(s32 effect)
{
    if (effect < 0 || effect >= EFFECT_KINDS_END) {
        return -1;
    }
    return (effect & 0xff00) >> 8;
}

/* 0x020CEC44 draws one of the four results, TRAINING_FAILED_BADLY to TRAINING_GREAT_SUCCESS, by the chances of the goods */
s32 Goods_DrawResult(s32 kind)
{
    TrainingChances *chances = Goods_GetChances(kind);
    u8 badlyEnd, failedEnd, successEnd, greatEnd;
    s32 draw;

    if (chances == 0) {
        return TRAINING_FAILED;
    }
    badlyEnd = chances->failedBadly;
    failedEnd = badlyEnd + chances->failed;
    successEnd = failedEnd + chances->success;
    greatEnd = successEnd + chances->greatSuccess;
    draw = Random_Below(10000) % 100;
    if (draw < badlyEnd) {
        return TRAINING_FAILED_BADLY;
    }
    if (draw < failedEnd) {
        return TRAINING_FAILED;
    }
    if (draw < successEnd) {
        return TRAINING_SUCCESS;
    }
    if (draw < greatEnd) {
        return TRAINING_GREAT_SUCCESS;
    }
    return TRAINING_FAILED;
}

/* 0x020CECE0 the same by the chances of a training */
s32 Training_DrawResult(s32 kind)
{
    TrainingChances *chances = Training_GetChances(kind);
    u8 badlyEnd, failedEnd, successEnd, greatEnd;
    s32 draw;

    if (chances == 0) {
        return TRAINING_FAILED;
    }
    badlyEnd = chances->failedBadly;
    failedEnd = badlyEnd + chances->failed;
    successEnd = failedEnd + chances->success;
    greatEnd = successEnd + chances->greatSuccess;
    draw = Random_Below(10000) % 100;
    if (draw < badlyEnd) {
        return TRAINING_FAILED_BADLY;
    }
    if (draw < failedEnd) {
        return TRAINING_FAILED;
    }
    if (draw < successEnd) {
        return TRAINING_SUCCESS;
    }
    if (draw < greatEnd) {
        return TRAINING_GREAT_SUCCESS;
    }
    return TRAINING_FAILED;
}

/* 0x020CED7C adds to the most HP a Digimon can have and fills the HP up. A rise ends at max (negative = MAX_HP_MP). before and after
 * get the values if they are not 0. */
void Digimon_ChangeMaxHp(DigimonData *digimon, s32 change, s32 max, s32 *before, s32 *after)
{
    s32 old;
    s32 hp;

    if (digimon == 0) {
        return;
    }
    if (max < 0 || max >= MAX_HP_MP) {
        max = MAX_HP_MP;
    }
    if (change == 0) {
        digimon->hp = digimon->hpMax;
        if (before != 0) {
            *before = digimon->hpMax;
        }
        if (after != 0) {
            *after = digimon->hpMax;
        }
        return;
    }
    if (change > 0) {
        old = digimon->hpMax;
        if (old >= max) {
            digimon->hp = old;
            if (before != 0) {
                *before = digimon->hpMax;
            }
            if (after != 0) {
                *after = digimon->hpMax;
            }
            return;
        }
    }
    old = digimon->hpMax;
    hp = old + change;
    if (change > 0) {
        if (hp <= 1) {
            hp = 1;
        } else if (hp >= max) {
            hp = max;
        }
    } else if (hp <= 1) {
        hp = 1;
    }
    digimon->hpMax = hp;
    digimon->hp = hp;
    if (before != 0) {
        *before = old;
    }
    if (after != 0) {
        *after = hp;
    }
}

/* 0x020CEE50 the same with the MP */
void Digimon_ChangeMaxMp(DigimonData *digimon, s32 change, s32 max, s32 *before, s32 *after)
{
    s32 mp;
    s32 old;

    if (digimon == 0) {
        return;
    }
    if (max < 0 || max >= MAX_HP_MP) {
        max = MAX_HP_MP;
    }
    if (change == 0) {
        digimon->mp = digimon->mpMax;
        if (before != 0) {
            *before = digimon->mpMax;
        }
        if (after != 0) {
            *after = digimon->mpMax;
        }
        return;
    }
    if (change > 0 && digimon->mpMax >= max) {
        digimon->mp = digimon->mpMax;
        if (before != 0) {
            *before = digimon->mpMax;
        }
        if (after != 0) {
            *after = digimon->mpMax;
        }
        return;
    }
    old = digimon->mpMax;
    mp = (s16)(old + change);
    if (change > 0) {
        if (mp <= 1) {
            mp = 1;
        } else if (mp >= max) {
            mp = (s16)max;
        }
    } else {
        if (mp <= 1) {
            mp = 1;
        }
    }
    digimon->mpMax = mp;
    digimon->mp = digimon->mpMax;
    if (before != 0) {
        *before = old;
    }
    if (after != 0) {
        *after = mp;
    }
}

/* 0x020CEF34 adds to one value of a Digimon, VALUE_ATTACK to VALUE_FRIENDSHIP. A rise ends at max (negative = the largest the value
 * can have). With more aptitude a Digimon at its highest level can gain levels again; the friendship sets the farm events of anger. */
void Digimon_ChangeValue(s32 which, DigimonData *digimon, s32 change, s32 max, s32 *before, s32 *after)
{
    s16 *field;
    s32 min;
    s32 value;
    s16 oldAptitude;
    s32 old;

    oldAptitude = MAX_LEVEL;
    if (digimon == 0) {
        return;
    }
    switch (which) {
    case VALUE_ATTACK:
        field = &digimon->stat[STAT_ATTACK];
        min = 1;
        if (max < 0 || max >= MAX_STAT) {
            max = MAX_STAT;
        }
        break;
    case VALUE_DEFENSE:
        field = &digimon->stat[STAT_DEFENSE];
        min = 1;
        if (max < 0 || max >= MAX_STAT) {
            max = MAX_STAT;
        }
        break;
    case VALUE_SPIRIT:
        field = &digimon->stat[STAT_SPIRIT];
        min = 1;
        if (max < 0 || max >= MAX_STAT) {
            max = MAX_STAT;
        }
        break;
    case VALUE_APTITUDE:
        field = &digimon->aptitude;
        min = 1;
        if (max < 0 || max >= MAX_LEVEL) {
            max = MAX_LEVEL;
        }
        oldAptitude = digimon->aptitude;
        break;
    case VALUE_SPEED:
        field = &digimon->stat[STAT_SPEED];
        min = 1;
        if (max < 0 || max >= MAX_STAT) {
            max = MAX_STAT;
        }
        break;
    case VALUE_FRIENDSHIP:
        field = &digimon->friendship;
        min = 0;
        if (max < 0 || max >= MAX_FRIENDSHIP) {
            max = MAX_FRIENDSHIP;
        }
        break;
    default:
        return;
    }
    if (change == 0) {
        if (before != 0) {
            *before = *field;
        }
        if (after != 0) {
            *after = *field;
        }
        return;
    }
    if (change > 0 && *field >= max) {
        if (before != 0) {
            *before = *field;
        }
        if (after != 0) {
            *after = *field;
        }
        return;
    }
    old = *field;
    value = (s16)(old + change);
    if (change > 0) {
        if (value <= min) {
            value = min;
        } else if (value >= max) {
            value = (s16)max;
        }
    } else {
        if (value <= min) {
            value = min;
        }
    }
    *field = value;
    if (before != 0) {
        *before = old;
    }
    if (after != 0) {
        *after = value;
    }
    if (which == VALUE_APTITUDE && change > 0 && digimon->level < MAX_LEVEL && digimon->level == oldAptitude) {
        digimon->expToNextLevel = Digimon_GetLevelExp(digimon, digimon->level);
    }
    if (which == VALUE_FRIENDSHIP) {
        digimon->farmEvents &= ~FARM_TALK_DISPLEASED;
        if (digimon->friendship < 10) {
            digimon->farmEvents |= FARM_TALK_ANGER;
        } else if (digimon->friendship < 20) {
            digimon->farmEvents |= FARM_TALK_DISCONTENT;
        }
    }
}

/* 0x020CF160 adds to one resistance, ELEMENT_..., within -500 to 1400. A rise ends at max (negative = 1400). */
void Digimon_ChangeResist(s32 element, DigimonData *digimon, s32 change, s32 max, s32 *before, s32 *after)
{
    s32 old;
    s32 value;

    if (digimon == 0) {
        return;
    }
    if (element < 0 || element >= 8) {
        return;
    }
    if (max < 0 || max >= MAX_RESIST) {
        max = MAX_RESIST;
    }
    if (change == 0) {
        if (before != 0) {
            *before = digimon->resist[element];
        }
        if (after != 0) {
            *after = digimon->resist[element];
        }
        return;
    }
    if (change > 0) {
        old = digimon->resist[element];
        if (old >= max) {
            if (before != 0) {
                *before = old;
            }
            if (after != 0) {
                *after = digimon->resist[element];
            }
            return;
        }
    }
    old = digimon->resist[element];
    value = (s16)(old + change);
    if (change > 0) {
        if (value <= MIN_RESIST) {
            value = MIN_RESIST;
        } else if (value >= max) {
            value = (s16)max;
        }
    } else {
        if (value <= MIN_RESIST) {
            value = MIN_RESIST;
        }
    }
    digimon->resist[element] = value;
    if (before != 0) {
        *before = old;
    }
    if (after != 0) {
        *after = value;
    }
}

/* 0x020CF284 adds to the farm experience of one FAMILY_..., up to 0xffff */
void Digimon_AddFarmExp(s32 family, DigimonData *digimon, s32 exp)
{
    if (digimon == 0) {
        return;
    }
    if (family < 0 || family >= 8) {
        return;
    }
    if (exp < 0) {
        return;
    }
    if (exp + digimon->farmExp[family] >= 0xffff) {
        digimon->farmExp[family] = 0xffff;
    } else {
        digimon->farmExp[family] += exp;
    }
}

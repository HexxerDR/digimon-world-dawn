/* ov06 0x02283DE0-0x02286BD8, 33 functions. Tables at 0x02296514-0x02297DDC and 0x02297EE0, variables at 0x02298A20-0x02298A58.
 * What a Digimon says when the player talks to it on the farm, the window with the data of a Digimon, and the comparison of a Digimon
 * before and after a training.
 *   DigimonTalk_     chooses a talk (TALK_) by what has happened on the farm or by chance, and plays it in a message box
 *   DigimonInfo_     window with status and profile of one Digimon, at most one on each screen; ..Main and ..Sub are the two screens
 *   DigimonCompare_  two status windows side by side, with arrows at the values that have gone up */
#include "types.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

extern u8 gMixedTexts[]; /* text table of digieggs.c, which needs a declaration of its own: so no shared header has it */

/* ---- constants ---- */

/* DigimonTalkTask.state */
enum {
    TALK_START = 0,
    TALK_OPEN_BOX = 1,
    TALK_NEXT_LINE = 200,
    TALK_TYPING = 300,
    TALK_ASK = 500,                     /* 500 to 505: a talk with a question */
    TALK_ASKING = 501,
    TALK_SHOW_ANSWERS = 502,
    TALK_ANSWERING = 503,
    TALK_REPLY = 504,
    TALK_REPLYING = 505,
    TALK_EGG = 600,                     /* 600 to 606: a DigiEgg */
    TALK_EGG_ANSWER = 601,
    TALK_EGG_HATCH = 602,
    TALK_EGG_WAIT_A = 603,
    TALK_EGG_WAIT_B = 604,
    TALK_EGG_WAIT_C = 605,
    TALK_EGG_END = 606,
    TALK_END = 10000
};

/* DigimonTalkTask.flags */
enum {
    TALK_HAS_QUESTION = 1
};

/* What DigimonTalk_ChooseTopic draws, places of sTopicChances */
enum {
    TOPIC_SMALL_TALK = 0,
    TOPIC_FRIENDSHIP = 1,
    TOPIC_STRESS = 2,
    TOPIC_FOOD = 3,
    TOPIC_SMALL_TALK_TOO = 4,           /* its chance is 0 */
    TOPIC_PLAY_TIME = 5,
    TOPIC_DIGIMON_COUNT = 6,
    TOPIC_GIFT = 7,                     /* 7 to 9 only once until the next training */
    TOPIC_QUIZ = 8,
    TOPIC_QUESTION = 9,
    TOPIC_DIGIVOLUTION = 10,
    TOPIC_COUNT = 11
};

/* Places of sTalkEventBits */
enum {
    EVENT_MOVED_IN = 0,
    EVENT_DISCONTENT = 1,
    EVENT_ANGER = 2,
    EVENT_NEW_FARM = 3,
    EVENT_NEW_MEMBER = 4,
    EVENT_NEW_GOODS = 5,
    EVENT_GIFT = 6,
    EVENT_QUIZ = 7,
    EVENT_QUESTION = 8,
    EVENT_COUNT = 9
};

/* A row of the lines of a personality, and the places in it for a talk with a question */
enum {
    LINES_PER_TALK = 5,
    LINE_QUESTION = 0,
    LINE_RIGHT_ANSWER = 1,
    LINE_WRONG_ANSWER = 2,
    LINE_REPLY_RIGHT = 3,
    LINE_REPLY_WRONG = 4,
    NO_LINE = 0xffff
};

/* DigimonInfoTask.state, DigimonCompareTask.state */
enum {
    INFO_START = 0,
    INFO_OPEN = 200,
    INFO_FIRST = 201,                   /* only the comparison */
    INFO_SHOWN = 300,
    INFO_EMPTY = 600,
    INFO_CLEAR = 700,                   /* nobody sets it */
    INFO_CLOSE = 10000                  /* the same */
};

/* InfoCharacterTask.state */
enum {
    INFO_CHARACTER_START = 0,
    INFO_CHARACTER_WAIT = 300,
    INFO_CHARACTER_CHANGE = 500,
    INFO_CHARACTER_END = 10000          /* nobody sets it */
};

/* Sprites of the windows of the comparison, places of InfoWindow.sprites */
enum {
    COMPARE_SPRITE_MIDDLE = 0,          /* between the two windows */
    COMPARE_SPRITE_STATS = 1,           /* 1 to 4: plus STAT_... */
    COMPARE_SPRITE_APTITUDE = 5,
    COMPARE_SPRITE_HP = 6,
    COMPARE_SPRITE_MP = 7,
    COMPARE_SPRITE_LEVEL = 8
};

enum {
    TALK_TASK_PRIORITY = 0x113,
    TASK_PRIORITY = 0x110,

    PERSONALITY_COUNT = 8,
    OWN_INTRODUCTIONS = 12,             /* species of a personality that introduce themselves with words of their own */

    TEXT_ERROR = 5,                     /* system text "Error": what an insert shows that nobody fills */
    TEXT_FILE_FIRST_TALK = 1,           /* plus PERSONALITY_... */
    TEXT_FILE_EGG_LINES = 0x10,         /* one text for each kind of DigiEgg out of Matching */

    GRAPHIC_TALK_BOX = 0xab,
    GRAPHIC_INFO = 0x9b,
    IMAGE_TALK_BOX_PARTS = 0x15b,       /* animations 0 and 1: arrow from the lower or upper edge, 2: plate behind the name */
    IMAGE_HATCHING_CONDITIONS = 0x221,  /* "Hatching Conditions", shown in place of the profile of a DigiEgg */
    IMAGE_COMPARE_ARROW = 0x167,        /* arrow from the left window to the right one */

    SOUND_TALK_BOX = 5,

    NO_SPRITE = 0xffff,
    NO_CHARACTER = 0xffff,

    ANSWER_FRIENDSHIP = 5,              /* what the answer to TALK_QUESTION changes */
    TALK_FRIENDSHIP = 4                 /* the first talk after a training raises it by this */
};

/* ---- types ---- */

/* What the Digimon of one personality say */
typedef struct {
    const u16 *lines;           /* LINES_PER_TALK text numbers for each talk */
    const u16 *topicChances;    /* the limits of the draw of a topic */
    const u16 *gifts;           /* the items of the four quizzes and of the gift */
    const s16 *species;         /* those that introduce themselves with words of their own */
} PersonalityTalks;

/* The task of the talk */
typedef struct {
    u8 pad0[0x1c];
    s32 state;                  /* 0x1c: TALK_... */
    s16 wait;                   /* 0x20: frames to wait */
    u8 pad22[2];
    s32 farmId;                 /* 0x24 */
    s32 digimonId;              /* 0x28 */
    s16 talk;                   /* 0x2c: TALK_... */
    u16 character;              /* 0x2e: slot on the sub screen */
    u8 window;                  /* 0x30 */
    u8 pad31;
    u16 arrow;                  /* 0x32: sprites */
    u16 namePlate;
    u16 face;
    s32 name;                   /* 0x38: sprite text */
    s32 typedText;              /* 0x3c */
    s32 line;                   /* 0x40: the next one */
    const u16 *lines;           /* 0x44: of this talk */
    s8 graphic;                 /* 0x48 */
    u8 pad49;
    u16 flags;                  /* 0x4a: TALK_HAS_QUESTION */
    s16 rightAnswer;            /* 0x4c: which of the two rows it is, drawn */
} DigimonTalkTask;

/* The part of a MapCharacter that this file uses */
typedef struct {
    u8 pad0[0x78];
    u16 animTime;
    u16 pose;                   /* 0x7a */
} CharacterPose;

/* As MessageBox_GetPlaceSub fills it (BoxPlace of script_commands.c) */
typedef struct {
    s16 x;                      /* place of the box in tiles */
    s16 y;
    s16 targetX;                /* pixels: the character that speaks */
    s16 targetY;
} BoxPlace;

/* A window of windows.c */
typedef struct {
    u8 pad0[2];
    s8 textBg;                  /* 0x02 */
    u8 pad3[5];
    u16 textTile;               /* 0x08 */
    u8 padA[4];
    s16 x;                      /* 0x0e: tiles */
    s16 y;                      /* 0x10 */
    u8 pad12[0x1c];
    u8 sprites[9];              /* 0x2e */
} InfoWindow;

/* The tasks of the data window (DigimonInfo_TaskMain, DigimonInfo_TaskSub) */
typedef struct {
    u8 pad0[0x1c];
    s32 state;                  /* 0x1c: INFO_... */
    s16 wait;                   /* 0x20: only set to 0 */
    u8 pad22[2];
    void *shown;                /* 0x24: DigimonData that the window shows, 0 = none */
    void *digimon;              /* 0x28: the one that it shall show */
    s8 graphic;                 /* 0x2c */
    s8 palette;                 /* 0x2d */
    u8 window;                  /* 0x2e */
    u8 pad2f;
    s16 layout;                 /* 0x30: DIGIMON_INFO_... */
    u8 pad32[2];
    s32 characterTask;          /* 0x34: id, only main screen */
    s8 profileOpen;             /* 0x38 */
    s8 statusOpen;              /* 0x39 */
} DigimonInfoTask;

/* The second task, which shows the character of the Digimon */
typedef struct {
    u8 pad0[0x1c];
    s32 state;                  /* 0x1c: INFO_CHARACTER_... */
    s16 wait;                   /* 0x20: only set to 0 */
    s16 pad22;
    s16 layout;                 /* 0x24: there is a character only with DIGIMON_INFO_FULL */
    s16 unread26;               /* 0x26: 0, then 4; nobody reads it */
    void *shown;                /* 0x28: DigimonData */
    void *digimon;              /* 0x2c: the one that it shall show */
    u16 kind;                   /* 0x30: kind of the character */
    u16 unread32;               /* 0x32: only set to 0xffff */
    u16 slot;                   /* 0x34 */
    s16 x;                      /* 0x36 */
    s16 y;
} InfoCharacterTask;

/* Both tasks as DigimonInfo_ReloadMain sees them: the word 0x24 belongs to the window, 0x28 to the character */
typedef struct {
    u8 pad0[0x24];
    s32 windowShown;            /* 0x24: DigimonInfoTask.shown */
    s32 characterShown;         /* 0x28: InfoCharacterTask.shown */
    u8 pad2c[8];
    s32 characterTask;          /* 0x34: DigimonInfoTask.characterTask */
} ShownDigimon;

/* A DigimonData: its byte 0x1f with sign */
typedef struct {
    u8 pad0[0x1f];
    s8 eggKind;
} EggView;

/* The task of the comparison */
typedef struct {
    u8 pad0[0x1c];
    s32 state;                  /* 0x1c: INFO_... */
    s16 wait;                   /* 0x20: only set to 0 */
    u8 pad22[2];
    s32 digimonId;              /* 0x24 */
    s32 shownId;                /* 0x28 */
    u8 palette;                 /* 0x2c: background palettes */
    u8 iconPalette;             /* 0x2d: sprite palettes */
    s16 unread2e;               /* 0x2e: only stored, always 0 */
    u8 leftWindow;              /* 0x30: before */
    u8 rightWindow;             /* 0x31: now */
    s8 graphic;                 /* 0x32 */
    u8 pad33;
    s32 before;                 /* 0x34: DigimonData[MAX_DIGIMON], a copy from before the training */
} DigimonCompareTask;

/* ---- functions of this file (the others stand in the shared headers) ---- */

s32 DigimonTalk_ChooseTopic(s32 farmId, s32 digimonId);
s32 DigimonTalk_ChooseEvent(s32 farmId, s32 digimonId);
void DigimonTalk_OpenBox(DigimonTalkTask *task);
void DigimonTalk_CloseBox(DigimonTalkTask *task);
void DigimonTalk_AddArrow(DigimonTalkTask *task);
void DigimonTalk_AddFace(DigimonTalkTask *task);
void DigimonTalk_AddName(DigimonTalkTask *task);
void DigimonInfo_ShowStatusMain(DigimonInfoTask *task, void *digimon);
void DigimonInfo_ShowStatusSub(DigimonInfoTask *task, void *digimon);
void DigimonInfo_ShowProfileMain(DigimonInfoTask *task, void *digimon);
void DigimonInfo_ShowProfileSub(DigimonInfoTask *task, void *digimon);
void DigimonInfo_EndCharacter(InfoCharacterTask *task);
void DigimonInfo_ShowByIdSub(s32 digimonId);
void DigimonInfo_ShowSub(void *digimon);

/* ---- variables and tables ---- */

/* 0x02297EE0 bits of DigimonData.farmEvents in the order in which they are asked for (EVENT_...); the tenth entry is not used */
u16 sTalkEventBits[EVENT_COUNT + 1] = {
    FARM_TALK_MOVED_IN,
    FARM_TALK_DISCONTENT,
    FARM_TALK_ANGER,
    FARM_TALK_NEW_FARM,
    FARM_TALK_NEW_MEMBER,
    FARM_TALK_NEW_GOODS,
    FARM_TALK_GIFT,
    FARM_TALK_QUIZ,
    FARM_TALK_QUESTION
};

/* 0x02298A54 the record that Digimon_Find gives for the id -2; never written, in the sister game (0x022A1D14) neither */
void *gExtraDigimon;

/* Nobody reads the next two lists in this game. In the sister game two functions (0x022856F8, 0x022857D0) that stand directly in front
 * of the twin of DigimonTalk_Choose look up which of these sprites is touched, in lists of 0x20 and 0x10 bytes (0x022A1D5C,
 * 0x022A1D3C). Here the functions are gone and the lists are left. Their types come from there; their order fits the ROM by size, it is
 * not proven to be the original's. */

/* 0x02298A34 sprites, two per row, 0xffff = none */
u16 sUnusedSpritePairs[8][2];

/* 0x02298A24 sprites, 0xffff = none */
u16 sUnusedSprites[8];

/* 0x02298A20 id of the task of the talk, 0 = no talk */
s32 sDigimonTalkTaskId;

/* 0x02296514-0x02297DDC what the personalities say: sPersonalityTalks and its tables */
#include "../src/farm/digimon_talk_tables.inc"

/* ---- functions ---- */

/* 0x02283DE0 chooses what a Digimon says: about something that has happened, else by chance. Answer: TALK_. The texts with
 * inserts find them filled */
s32 DigimonTalk_Choose(s32 digimonId, s32 farmId)
{
    s32 talk;
    DigimonData *digimon = Digimon_Find(digimonId);
    s32 i;

    Farm_Find(farmId);          /* the farm is not used */
    for (i = 0; i < 8; i++) {
        TextInsert_SetText(i, Dialog_GetSystemText(TEXT_ERROR));
    }
    TextInsert_SetText(0, Family_GetName(digimon->family));
    TextInsert_SetText(1, Species_GetName(digimon->species));
    TextInsert_SetText(2, Digimon_GetNameById(digimonId));
    talk = DigimonTalk_ChooseEvent(farmId, digimonId);
    if (talk == TALK_NONE) {
        talk = DigimonTalk_ChooseTopic(farmId, digimonId);
    }
    return talk;
}

/* 0x02283E94 draws a topic by the chances of the personality and chooses the talk that fits the values of the Digimon and the farm.
 * Gift, quiz and question become small talk if somebody has already talked to the Digimon */
s32 DigimonTalk_ChooseTopic(s32 farmId, s32 digimonId)
{
    void *farm;
    DigimonData *digimon;
    const PersonalityTalks *talks;
    u32 draw;
    s32 topic;
    s32 talk;                   /* for a moment also the food or a species */
    s32 need;
    s32 hours;
    s32 minutes;
    s32 counts[5];              /* by STAGE_... */
    s32 needs[5];

    farm = Farm_Find(farmId);
    digimon = Digimon_Find(digimonId);
    talks = &sPersonalityTalks[digimon->personality];
    draw = (u16)(Random_Below(talks->topicChances[TOPIC_COUNT - 1] * 100) / 100);
    for (topic = 0; ; topic++) {
        if (draw < talks->topicChances[topic]) {
            break;
        }
    }
    /* TOPIC_GIFT to TOPIC_QUESTION; the ROM has one comparison */
    if ((u32)(topic - TOPIC_GIFT) <= TOPIC_QUESTION - TOPIC_GIFT && (digimon->farmEvents & FARM_TALK_TALKED) != 0) {
        topic = TOPIC_SMALL_TALK;
    }
    switch (topic) {
    case TOPIC_FRIENDSHIP:
        if (digimon->friendship < 50) {
            talk = TALK_FRIENDSHIP_LOW;
        } else if (digimon->friendship < 90) {
            talk = TALK_FRIENDSHIP_MIDDLE;
        } else {
            talk = TALK_FRIENDSHIP_HIGH;
        }
        break;
    case TOPIC_STRESS:
        if (digimon->stress == 0) {
            talk = TALK_STRESS_NONE;
        } else if (digimon->stress == 1 || digimon->stress == 2) {
            talk = TALK_STRESS_LITTLE;
        } else if (digimon->stress == 3 || digimon->stress == 4) {
            talk = TALK_STRESS_MUCH;
        } else {
            talk = TALK_STRESS_FULL;
        }
        break;
    case TOPIC_FOOD:
        talk = Farm_GetFood(farm, gSaveData.farmGoods);
        need = Farm_GetFoodNeed(farm, gSaveData.digimon, counts, needs);
        if (need == 0) {
            talk = (s16)(Random_Below(TALK_SMALL_TALK_COUNT * 100) / 100);
        } else if (talk == need) {
            talk = TALK_FOOD_ENOUGH;
        } else if (talk <= need / 2) {
            talk = TALK_HUNGRY;
        } else if (talk >= need * 2) {
            talk = TALK_FOOD_PLENTY;
        } else {
            talk = (s16)(Random_Below(TALK_SMALL_TALK_COUNT * 100) / 100);
        }
        break;
    case TOPIC_SMALL_TALK_TOO:
        talk = (s16)(Random_Below(TALK_SMALL_TALK_COUNT * 100) / 100);
        break;
    case TOPIC_PLAY_TIME:
        talk = TALK_PLAY_TIME;
        PlayTime_Get(&hours, &minutes, 0);
        TextInsert_SetNumber(0, hours, 3);
        TextInsert_SetNumber(1, minutes, 2);
        break;
    case TOPIC_DIGIMON_COUNT:
        talk = TALK_DIGIMON_COUNT;
        TextInsert_SetNumber(0, Species_CountOwned(), 3);
        break;
    case TOPIC_GIFT:
        talk = TALK_GIFT;
        break;
    case TOPIC_QUIZ:
        switch (digimon->stage) {
        case STAGE_CHAMPION:
            talk = TALK_QUIZ_CHAMPION;
            break;
        case STAGE_ULTIMATE:
        case 5:                 /* counts as Ultimate; which stage it is, is not known */
            talk = TALK_QUIZ_ULTIMATE;
            break;
        case STAGE_MEGA:
            talk = TALK_QUIZ_MEGA;
            break;
        default:
            talk = TALK_QUIZ_ROOKIE;
            break;
        }
        break;
    case TOPIC_QUESTION:
        talk = TALK_QUESTION;
        break;
    case TOPIC_DIGIVOLUTION:
        talk = Digimon_FindDigivolution(digimon);
        if (talk == DIGIVOLVE_NO_FORM) {
            talk = (s16)(Random_Below(TALK_SMALL_TALK_COUNT * 100) / 100);
        } else if (talk == DIGIVOLVE_NOT_YET) {
            talk = TALK_CANNOT_DIGIVOLVE;
        } else {
            TextInsert_SetText(0, Species_GetName(talk));
            talk = TALK_CAN_DIGIVOLVE;
        }
        break;
    default:
        talk = (s16)(Random_Below(TALK_SMALL_TALK_COUNT * 100) / 100);
        break;
    }
    return talk;
}

/* 0x022841D8 looks for something that has happened on the farm (DigimonData.farmEvents) and that the Digimon has not talked about yet,
 * and clears the bits it has looked at. TALK_NONE = nothing. A DigiEgg only says whether it can hatch */
s32 DigimonTalk_ChooseEvent(s32 farmId, s32 digimonId)
{
    SaveFarm *farm = Farm_Find(farmId);
    DigimonData *digimon = Digimon_Find(digimonId);
    u32 i;
    u32 bit;
    s32 talk = TALK_NONE;

    if ((Digimon_GetFlags(digimon) & DIGIMON_MATCHING_EGG) != 0) {
        if (Egg_CanHatch(digimon) == 1) {
            return TALK_EGG_READY;
        }
        return TALK_EGG_NOT_READY;
    }
    for (i = 0; i < EVENT_COUNT && talk == TALK_NONE; i++) {
        bit = sTalkEventBits[i];
        if ((digimon->farmEvents & bit) == 0) {
            continue;
        }
        switch (i) {
        case EVENT_MOVED_IN:
            if ((digimon->farmEvents & FARM_TALK_INTRODUCTION) == 0) {
                s32 k;
                const s16 *species = sPersonalityTalks[digimon->personality].species;

                talk = TALK_INTRODUCTION;
                for (k = 0; k < OWN_INTRODUCTIONS; k++) {
                    if (digimon->species == species[k]) {
                        talk = (s16)(k + TALK_OWN_INTRODUCTION);
                        break;
                    }
                }
                TextInsert_SetText(0, Family_GetName(digimon->family));
                TextInsert_SetText(1, Species_GetName(digimon->species));
                TextInsert_SetText(2, Digimon_GetNameById(digimonId));
            }
            break;
        case EVENT_DISCONTENT:
            if (digimon->friendship <= 19) {
                talk = TALK_DISCONTENT;
            }
            break;
        case EVENT_ANGER:
            if (digimon->friendship <= 9) {
                talk = TALK_ANGER;
            }
            break;
        case EVENT_NEW_FARM:
            break;
        case EVENT_NEW_MEMBER:
            if (farm->newMember != 0) {
                DigimonData *newMember = Digimon_Find(farm->newMember);

                if (digimon->family == newMember->family) {
                    talk = TALK_NEW_MEMBER_SAME_FAMILY;
                } else {
                    talk = TALK_NEW_MEMBER;
                }
                TextInsert_SetText(0, Digimon_GetNameById(farm->newMember));
            }
            break;
        case EVENT_NEW_GOODS:
            if (farm->newGoods != 0) {
                SaveItem *goods = Goods_Find(gSaveData.farmGoods, farm->newGoods);

                if (goods != 0) {
                    FarmEffect *effect = Goods_GetEffect(goods->kind);

                    if (effect != 0) {
                        switch (effect->kind) {
                        case EFFECT_FOOD:
                            talk = TALK_GOODS_FOOD;
                            break;
                        case EFFECT_MAX_HP:
                        case EFFECT_MAX_MP:
                            talk = TALK_GOODS_HP_MP;
                            break;
                        case EFFECT_EXP_DRAGON:
                            if (digimon->family == FAMILY_DRAGON) {
                                talk = TALK_GOODS_EXP;
                            }
                            break;
                        case EFFECT_EXP_BEAST:
                            if (digimon->family == FAMILY_BEAST) {
                                talk = TALK_GOODS_EXP;
                            }
                            break;
                        case EFFECT_EXP_AQUAN:
                            if (digimon->family == FAMILY_AQUAN) {
                                talk = TALK_GOODS_EXP;
                            }
                            break;
                        case EFFECT_EXP_BIRD:
                            if (digimon->family == FAMILY_BIRD) {
                                talk = TALK_GOODS_EXP;
                            }
                            break;
                        case EFFECT_EXP_INSECT_PLANT:
                            if (digimon->family == FAMILY_INSECT_PLANT) {
                                talk = TALK_GOODS_EXP;
                            }
                            break;
                        case EFFECT_EXP_MACHINE:
                            if (digimon->family == FAMILY_MACHINE) {
                                talk = TALK_GOODS_EXP;
                            }
                            break;
                        case EFFECT_EXP_DARK:
                            if (digimon->family == FAMILY_DARK) {
                                talk = TALK_GOODS_EXP;
                            }
                            break;
                        case EFFECT_EXP_HOLY:
                            if (digimon->family == FAMILY_HOLY) {
                                talk = TALK_GOODS_EXP;
                            }
                            break;
                        case EFFECT_EXP_ALL:
                            talk = TALK_GOODS_EXP;
                            break;
                        case EFFECT_ATTACK:
                            talk = TALK_GOODS_ATTACK;
                            break;
                        case EFFECT_DEFENSE:
                            talk = TALK_GOODS_DEFENSE;
                            break;
                        case EFFECT_SPEED:
                            talk = TALK_GOODS_SPEED;
                            break;
                        case EFFECT_FRIENDSHIP:
                            talk = TALK_GOODS_FRIENDSHIP;
                            break;
                        }
                        if (talk != TALK_NONE) {
                            TextInsert_SetText(0, Family_GetName(digimon->family));
                        } else {
                            talk = (s16)(Random_Below(TALK_SMALL_TALK_COUNT * 100) / 100);
                        }
                    }
                }
            }
            break;
        case EVENT_GIFT:
        case EVENT_QUIZ:
        case EVENT_QUESTION:
            talk = (s16)(Random_Below(TALK_SMALL_TALK_COUNT * 100) / 100);
            break;
        }
        Digimon_ClearFarmEvents(digimonId, bit);
    }
    return talk;
}

/* 0x022845AC 1 as long as a talk goes on */
s32 DigimonTalk_IsRunning(void)
{
    return sDigimonTalkTaskId != 0;
}

/* 0x022845C8 starts a talk. character: slot of the Digimon on the sub screen, the box stands near it; talk: what DigimonTalk_Choose
 * gave */
void DigimonTalk_Start(u16 character, s32 digimonId, s32 farmId, s16 talk)
{
    DigimonTalkTask *task = Task_Create(DigimonTalk_Task, TALK_TASK_PRIORITY);

    sDigimonTalkTaskId = Task_GetId(task);
    task->state = TALK_START;
    task->wait = 0;
    task->farmId = farmId;
    task->digimonId = digimonId;
    task->talk = talk;
    task->character = character;
    task->flags = 0;
}

/* 0x02284628 the talk. The usual one types up to five lines; a quiz or question types the first, lets the player choose between the
 * next two and answers with the fourth or fifth; a DigiEgg has only a dialog. The first talk after a training raises the friendship */
void DigimonTalk_Task(void)
{
    DigimonTalkTask *task = Task_GetCurrent();
    DigimonData *digimon;
    const PersonalityTalks *talks;
    const u16 *lines;
    u16 textNumber;
    u16 *upperAnswer;
    u16 *lowerAnswer;
    s32 answer;
    s32 line;
    u16 *text;
    CharacterPose *character;

    digimon = Digimon_Find(task->digimonId);
    talks = &sPersonalityTalks[digimon->personality];
    if (task->wait > 0) {
        task->wait--;
        return;
    }

    switch (task->state) {
    case TALK_START:
        task->window = NO_WINDOW;
        task->graphic = -1;
        if (task->talk == TALK_EGG_NOT_READY || task->talk == TALK_EGG_READY) {
            task->state = TALK_EGG;
            return;
        }
        lines = talks->lines;
        TextFile_OpenAndLoad(digimon->personality + TEXT_FILE_FIRST_TALK);
        task->lines = &lines[task->talk * LINES_PER_TALK];
        task->line = 0;
        switch (task->talk) {
        case TALK_QUIZ_ROOKIE:
        case TALK_QUIZ_CHAMPION:
        case TALK_QUIZ_ULTIMATE:
        case TALK_QUIZ_MEGA:
        case TALK_QUESTION:
            task->flags |= TALK_HAS_QUESTION;
            task->rightAnswer = Random_Below(9000) / 4500;
            break;
        }
        task->state++;
        break;

    case TALK_OPEN_BOX:
        gScriptBoxState |= SCRIPT_BOX_OPENING_SUB;
        DigimonTalk_OpenBox(task);
        character = Character_GetSub(task->character);
        character->animTime = 0;
        character->pose = POSE_FRONT;
        if (task->flags & TALK_HAS_QUESTION) {
            task->state = TALK_ASK;
        } else {
            task->state = TALK_NEXT_LINE;
        }
        break;

    case TALK_NEXT_LINE:
        line = task->line;
        task->line = line + 1;
        textNumber = task->lines[line];
        if (line + 1 > LINES_PER_TALK || textNumber == NO_LINE) {
            if (task->talk == TALK_GIFT) {
                Bag_AddItems(talks->gifts[4], 1);
            }
            task->state = TALK_END;
            return;
        }
        task->typedText = TypedText_Start(TextFile_GetText(textNumber), task->window, 5, 2, 16, 4, FONT_00, TYPED_ON_FRAME);
        task->state = TALK_TYPING;
        break;

    case TALK_TYPING:
        if (TypedText_IsRunning(task->typedText) != 1) {
            task->state = TALK_NEXT_LINE;
        }
        break;

    case TALK_ASK:
        text = TextFile_GetText(task->lines[LINE_QUESTION]);
        task->typedText = TypedText_Start(text, task->window, 5, 2, 16, 4, FONT_00, TYPED_ON_FRAME);
        task->state++;
        break;

    case TALK_ASKING:
        if (TypedText_IsRunning(task->typedText) == 1) {
            return;
        }
        DigimonTalk_CloseBox(task);
        task->wait = 16;
        task->state++;
        break;

    case TALK_SHOW_ANSWERS:
        if (task->rightAnswer != 0) {
            upperAnswer = TextFile_GetText(task->lines[LINE_WRONG_ANSWER]);
            lowerAnswer = TextFile_GetText(task->lines[LINE_RIGHT_ANSWER]);
        } else {
            upperAnswer = TextFile_GetText(task->lines[LINE_RIGHT_ANSWER]);
            lowerAnswer = TextFile_GetText(task->lines[LINE_WRONG_ANSWER]);
        }
        ChoiceBox_OpenOnSub(CHOICE_NO_CANCEL | CHOICE_START_SECOND, upperAnswer, lowerAnswer);
        task->state++;
        break;

    case TALK_ANSWERING:
        if (ChoiceBox_GetResult() == ANSWER_WAITING) {
            return;
        }
        DigimonTalk_OpenBox(task);
        task->state++;
        break;

    case TALK_REPLY:
        answer = ChoiceBox_GetResult();
        if (task->talk == TALK_QUESTION) {
            if (answer == task->rightAnswer) {
                Digimon_AddFriendship(task->digimonId, ANSWER_FRIENDSHIP);
            } else {
                Digimon_LowerFriendship(task->digimonId, ANSWER_FRIENDSHIP);
            }
        } else if (answer == task->rightAnswer) {
            Bag_AddItems(talks->gifts[task->talk - TALK_QUIZ_ROOKIE], 1);
        }
        if (answer == task->rightAnswer) {
            text = TextFile_GetText(task->lines[LINE_REPLY_RIGHT]);
        } else {
            text = TextFile_GetText(task->lines[LINE_REPLY_WRONG]);
        }
        task->typedText = TypedText_Start(text, task->window, 5, 2, 16, 4, FONT_00, TYPED_ON_FRAME);
        task->state++;
        break;

    case TALK_REPLYING:
        if (TypedText_IsRunning(task->typedText) != 1) {
            task->state = TALK_END;
        }
        break;

    case TALK_EGG:
        if (task->talk == TALK_EGG_READY) {
            text = Text_Get(gMixedTexts, MIXED_TEXT_READY);
        } else {
            text = Text_Get(gMixedTexts, MIXED_TEXT_NOT_READY);
        }
        Dialog_Open(text, 0, 13, 9, DIALOG_NO_QUESTION);
        task->state++;
        break;

    case TALK_EGG_ANSWER:
        if (Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        if (task->talk != TALK_EGG_READY) {
            task->state = TALK_END;
            return;
        }
        task->state++;
        break;

    case TALK_EGG_HATCH:
        Flag_Set(FLAG_EGG_HATCHES);
        task->state++;
        break;

    case TALK_EGG_WAIT_A:
        task->state++;
        break;

    case TALK_EGG_WAIT_B:
        task->wait = 2;
        task->state++;
        break;

    case TALK_EGG_WAIT_C:
        task->state++;
        break;

    case TALK_EGG_END:
        gScriptBoxState &= ~SCRIPT_BOX_OPENING_SUB;
        Task_EndById(sDigimonTalkTaskId);
        sDigimonTalkTaskId = 0;
        break;

    case TALK_END:
        if (!(digimon->farmEvents & FARM_TALK_TALKED)) {
            Digimon_AddFriendship(task->digimonId, TALK_FRIENDSHIP);
            Digimon_AddFarmEvents(task->digimonId, FARM_TALK_TALKED);
            Digimon_ClearFarmEvents(task->digimonId, FARM_TALK_SILENT_ROUNDS);
            DigimonInfo_ReloadMain(task->digimonId);
        }
        DigimonTalk_CloseBox(task);
        TextFile_Close();
        gScriptBoxState &= ~SCRIPT_BOX_OPENING_SUB;
        Task_EndById(sDigimonTalkTaskId);
        sDigimonTalkTaskId = 0;
        break;
    }
}

/* 0x02284D08 opens the message box on the sub screen near the Digimon, with arrow, face and name */
void DigimonTalk_OpenBox(DigimonTalkTask *task)
{
    WindowDesc desc;
    BoxPlace place;

    task->graphic = WindowGraphic_LoadSub(GRAPHIC_TALK_BOX, -1, 14);
    MessageBox_GetPlaceSub(&place, task->character, BOX_AUTO);
    desc.flags = WINDOW_SUB | WINDOW_NO_TEXT;
    desc.x = place.x;
    desc.y = place.y;
    desc.graphic = task->graphic;
    desc.graphicX = 0;
    desc.graphicY = 0;
    desc.width = 23;
    desc.height = 8;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->window = Window_Open(&desc);
    task->arrow = NO_SPRITE;
    task->namePlate = NO_SPRITE;
    task->face = NO_SPRITE;
    task->name = 0;
    DigimonTalk_AddArrow(task);
    DigimonTalk_AddFace(task);
    DigimonTalk_AddName(task);
    Sound_PlayEffect(SOUND_TALK_BOX);
}

/* 0x02284DE0 takes the box and everything on it away */
void DigimonTalk_CloseBox(DigimonTalkTask *task)
{
    if (task->face != NO_SPRITE) {
        Sprite_DeleteSub(task->face);
    }
    if (task->namePlate != NO_SPRITE) {
        Sprite_DeleteSub(task->namePlate);
    }
    if (task->arrow != NO_SPRITE) {
        Sprite_DeleteSub(task->arrow);
    }
    if (task->name != 0) {
        SpriteText_DeleteSub(task->name);
    }
    if (task->window != NO_WINDOW) {
        Window_Close(task->window);
    }
    if (task->graphic != -1) {
        Graphic_Release(task->graphic);
    }
}

/* 0x02284E60 puts the arrow on the edge of the box that is nearer to the Digimon, at its height or as near as the box allows */
void DigimonTalk_AddArrow(DigimonTalkTask *task)
{
    InfoWindow *window;
    BoxPlace place;
    s16 boxY;
    s16 boxX;
    s32 row;
    s16 arrowY;
    s16 arrowX;
    s32 anim;

    window = Window_Get(task->window);
    MessageBox_GetPlaceSub(&place, task->character, BOX_AUTO);
    boxY = place.y * 8;
    boxX = place.x * 8;
    row = window->y;
    if (place.targetY < boxY) {
        anim = 0;
    } else {
        row += 6;
        anim = 1;
    }
    arrowY = row * 8;
    if (place.targetX - boxX < 64) {
        arrowX = window->x * 8 + 41;
    } else if (place.targetX - boxX > 119) {
        arrowX = window->x * 8 + 111;
    } else {
        arrowX = place.targetX - 8;
    }
    task->arrow = Sprite_CreateSub(IMAGE_TALK_BOX_PARTS, arrowX, arrowY, 11, 0);
    Sprite_SetAnimSub(task->arrow, anim, ANIM_FOREVER);
    Sprite_SetPrioritySub(task->arrow, 0);
    Sprite_SetOrderSub(task->arrow, 128);
}

/* 0x02284F54 puts the face of the species on the box */
void DigimonTalk_AddFace(DigimonTalkTask *task)
{
    InfoWindow *window = Window_Get(task->window);
    DigimonData *digimon = Digimon_Find(task->digimonId);
    u16 image = Species_GetFace(digimon->species);

    task->face = Sprite_CreateSub(image, (window->x + 1) * 8, (window->y + 2) * 8, 12, 0);
    Sprite_SetPrioritySub(task->face, 0);
}

/* 0x02284FB4 puts the name of the Digimon and the plate behind it on the upper edge of the box */
void DigimonTalk_AddName(DigimonTalkTask *task)
{
    InfoWindow *window = Window_Get(task->window);
    DigimonData *digimon = Digimon_Find(task->digimonId);

    task->name = SpriteText_CreateSub(digimon->name, (s16)((window->x + 3) * 8 - 8), (s16)(window->y * 8), 13, 0, 0, FONT_DG,
                                      DRAW_NORMAL);
    task->namePlate = Sprite_CreateSub(IMAGE_TALK_BOX_PARTS, (window->x + 2) * 8 - 8, window->y * 8 - 2, 11, 0);
    Sprite_SetAnimSub(task->namePlate, 2, ANIM_FOREVER);
    Sprite_SetPrioritySub(task->namePlate, 0);
    Sprite_SetOrderSub(task->namePlate, 126);
}

/* 0x02285088 opens the data window of a Digimon on the main screen; if it is open already, it only shows this Digimon. palette: of the
 * background; layout: DIGIMON_INFO_... */
void DigimonInfo_OpenMain(void *digimon, u8 palette, s16 layout)
{
    s32 *record = digimon;      /* its first word is DigimonData.id */
    DigimonInfoTask *task;

    if (Menu_IsOpen(MENU_DIGIMON_INFO_MAIN) != 0) {
        DigimonInfo_ShowByIdMain(*record);
        return;
    }
    task = Task_Create(DigimonInfo_TaskMain, TASK_PRIORITY);
    gDigimonInfoTaskIdMain = Task_GetId(task);
    task->state = INFO_START;
    task->wait = 0;
    task->shown = record;
    task->digimon = record;
    task->palette = palette;
    task->layout = layout;
    Menu_SetOpen(MENU_DIGIMON_INFO_MAIN);
}

/* 0x022850FC the same on the sub screen */
void DigimonInfo_OpenSub(void *digimon, u8 palette, s16 layout)
{
    s32 *record = digimon;
    DigimonInfoTask *task;

    if (Menu_IsOpen(MENU_DIGIMON_INFO_SUB) != 0) {
        DigimonInfo_ShowByIdSub(*record);
        return;
    }
    task = Task_Create(DigimonInfo_TaskSub, TASK_PRIORITY);
    gDigimonInfoTaskIdSub = Task_GetId(task);
    task->state = INFO_START;
    task->wait = 0;
    task->shown = record;
    task->digimon = record;
    task->palette = palette;
    task->layout = layout;
    Menu_SetOpen(MENU_DIGIMON_INFO_SUB);
}

/* 0x02285174 DigimonInfo_OpenMain with the id of the Digimon; 0 = the window stays empty until DigimonInfo_ShowMain */
void DigimonInfo_OpenByIdMain(s32 digimonId, u8 palette, s16 layout)
{
    DigimonInfoTask *task;

    if (Menu_IsOpen(MENU_DIGIMON_INFO_MAIN) == 1) {
        DigimonInfo_ShowByIdMain(digimonId);
        return;
    }
    task = Task_Create(DigimonInfo_TaskMain, TASK_PRIORITY);
    gDigimonInfoTaskIdMain = Task_GetId(task);
    task->state = INFO_START;
    task->wait = 0;
    task->shown = Digimon_Find(digimonId);
    task->digimon = task->shown;
    task->palette = palette;
    task->layout = layout;
    Menu_SetOpen(MENU_DIGIMON_INFO_MAIN);
}

/* 0x022851F4 the data window on the main screen: opens it with the second task for the character, then draws it anew whenever another
 * Digimon shall be shown */
void DigimonInfo_TaskMain(void)
{
    DigimonInfoTask *task = Task_GetCurrent();
    WindowDesc desc;
    InfoWindow *window;
    InfoCharacterTask *character;
    void *digimon;

    switch (task->state) {
    case INFO_START:
        task->profileOpen = 0;
        task->statusOpen = 0;
        task->graphic = WindowGraphic_LoadMain(GRAPHIC_INFO, -1, task->palette);
        MenuPanels_Start();
        task->state = INFO_OPEN;
        break;

    case INFO_OPEN:
        character = Task_Create(DigimonInfo_CharacterTask, TASK_PRIORITY);
        character->state = INFO_CHARACTER_START;
        character->wait = 0;
        character->layout = task->layout;
        character->digimon = task->shown;
        task->characterTask = Task_GetId(character);
        switch (task->layout) {
        case DIGIMON_INFO_FULL:
            desc.x = 0;
            desc.y = 4;
            desc.graphicX = 32;
            desc.graphicY = 42;
            desc.width = 32;
            desc.height = 19;
            desc.textTiles = StatusPanel_GetTileCount(0) + 64 + ProfilePanel_GetTileCount();
            break;
        case DIGIMON_INFO_STATUS_ONLY:
            desc.x = 0;
            desc.y = 4;
            desc.graphicX = 15;
            desc.graphicY = 21;
            desc.width = 17;
            desc.height = 18;
            desc.textTiles = StatusPanel_GetTileCount(0);
            break;
        case DIGIMON_INFO_UNUSED:
            break;
        }
        desc.flags = 0;
        desc.graphic = task->graphic;
        desc.textFill = 0;
        desc.frameFill = 0;
        desc.frameTiles = NO_TILES;
        desc.objTiles = NO_TILES;
        desc.callback = 0;
        task->window = Window_Open(&desc);
        window = Window_Get(task->window);
        digimon = task->shown;
        Window_AddSprite(IMAGE_HATCHING_CONDITIONS, window->x * 8 + 128, window->y * 8 + 1023, 11, 0, 0, 0, 0, task->window, 0);
        if (task->layout == DIGIMON_INFO_FULL) {
            DigimonInfo_ShowProfileMain(task, digimon);
        }
        DigimonInfo_ShowStatusMain(task, digimon);
        task->state = INFO_SHOWN;
        break;

    case INFO_SHOWN:
        digimon = task->digimon;
        if (digimon == task->shown) {
            return;
        }
        character = Task_GetById(task->characterTask);
        character->digimon = digimon;
        Window_FillText(task->window, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        Window_Redraw(task->window);
        DigimonInfo_ShowStatusMain(task, digimon);
        if (task->layout == DIGIMON_INFO_FULL) {
            DigimonInfo_ShowProfileMain(task, digimon);
        }
        task->shown = task->digimon;
        break;

    case INFO_EMPTY:
        break;

    case INFO_CLEAR:
        Window_FillText(task->window, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        DigimonInfo_ShowProfileMain(task, 0);
        DigimonInfo_ShowStatusMain(task, 0);
        task->state = INFO_EMPTY;
        break;

    case INFO_CLOSE:
        DigimonInfo_CloseMain();
        break;
    }
}

/* 0x02285504 the same on the sub screen, three tiles higher and without the character */
void DigimonInfo_TaskSub(void)
{
    DigimonInfoTask *task = Task_GetCurrent();
    WindowDesc desc;
    InfoWindow *window;
    void *digimon;

    switch (task->state) {
    case INFO_START:
        task->profileOpen = 0;
        task->statusOpen = 0;
        task->graphic = WindowGraphic_LoadSub(GRAPHIC_INFO, -1, task->palette);
        MenuPanels_Start();
        task->state = INFO_OPEN;
        break;

    case INFO_OPEN:
        switch (task->layout) {
        case DIGIMON_INFO_FULL:
            desc.x = 0;
            desc.y = 1;
            desc.graphicX = 32;
            desc.graphicY = 42;
            desc.width = 32;
            desc.height = 19;
            desc.textTiles = StatusPanel_GetTileCount(1) + 64 + ProfilePanel_GetTileCount();
            break;
        case DIGIMON_INFO_STATUS_ONLY:
            desc.x = 0;
            desc.y = 1;
            desc.graphicX = 15;
            desc.graphicY = 21;
            desc.width = 17;
            desc.height = 18;
            desc.textTiles = StatusPanel_GetTileCount(1);
            break;
        case DIGIMON_INFO_UNUSED:
            break;
        }
        desc.flags = WINDOW_SUB;
        desc.graphic = task->graphic;
        desc.textFill = 0;
        desc.frameFill = 0;
        desc.frameTiles = NO_TILES;
        desc.objTiles = NO_TILES;
        desc.callback = 0;
        task->window = Window_Open(&desc);
        window = Window_Get(task->window);
        digimon = task->shown;
        Window_AddSprite(IMAGE_HATCHING_CONDITIONS, window->x * 8 + 128, window->y * 8 + 1023, 11, 0, 0, 0, 0, task->window, 0);
        if (task->layout == DIGIMON_INFO_FULL) {
            DigimonInfo_ShowProfileSub(task, digimon);
        }
        DigimonInfo_ShowStatusSub(task, digimon);
        task->state = INFO_SHOWN;
        break;

    case INFO_SHOWN:
        digimon = task->digimon;
        if (digimon == task->shown) {
            return;
        }
        Window_FillText(task->window, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        Window_Redraw(task->window);
        DigimonInfo_ShowStatusSub(task, digimon);
        if (task->layout == DIGIMON_INFO_FULL) {
            DigimonInfo_ShowProfileSub(task, digimon);
        }
        task->shown = task->digimon;
        break;

    case INFO_EMPTY:
        break;

    case INFO_CLEAR:
        Window_FillText(task->window, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        DigimonInfo_ShowProfileSub(task, 0);
        DigimonInfo_ShowStatusSub(task, 0);
        task->state = INFO_EMPTY;
        break;

    case INFO_CLOSE:
        DigimonInfo_CloseSub();
        break;
    }
}

/* 0x022857D4 shows the status of a Digimon in the left half: opens status panel 0 or gives it the Digimon; 0 closes the panel */
void DigimonInfo_ShowStatusMain(DigimonInfoTask *task, void *digimon)
{
    InfoWindow *window;
    StatusPanelSetup setup;

    window = Window_Get(task->window);
    if (digimon == 0) {
        if (task->statusOpen != 0) {
            StatusPanel_DeleteSprites(0);
            StatusPanel_Close(0);
            task->statusOpen = 0;
        }
    } else if (task->statusOpen != 0) {
        StatusPanel_SetDigimon(0, digimon);
    } else {
        if (task->layout == DIGIMON_INFO_FULL) {
            setup.y = 7;
            setup.nameY = 3;
        } else {
            setup.y = 6;
            setup.nameY = 2;
        }
        setup.window = task->window;
        setup.x = 2;
        setup.nameX = 2;
        setup.digimon = digimon;
        setup.labelPalette = 3;
        setup.hpLabelPalette = 4;
        setup.iconPalette = 5;
        setup.gaugePalette = 5;
        setup.textColors[0] = 0;
        setup.textColors[1] = 0;
        setup.textColors[2] = 0;
        setup.textColors[3] = 0;
        setup.textColors[4] = 0;
        setup.priority = 0;
        setup.bg = window->textBg;
        setup.tile = window->textTile;
        setup.font = FONT_00;
        setup.flags = DRAW_NORMAL;
        setup.showBonuses = 1;
        StatusPanel_Open(0, &setup);
        task->statusOpen = 1;
    }
}

/* 0x02285900 the same with status panel 1 on the sub screen */
void DigimonInfo_ShowStatusSub(DigimonInfoTask *task, void *digimon)
{
    InfoWindow *window;
    StatusPanelSetup setup;

    window = Window_Get(task->window);
    if (digimon == 0) {
        if (task->statusOpen != 0) {
            StatusPanel_DeleteSprites(1);
            StatusPanel_Close(1);
            task->statusOpen = 0;
        }
    } else if (task->statusOpen != 0) {
        StatusPanel_SetDigimon(1, digimon);
    } else {
        if (task->layout == DIGIMON_INFO_FULL) {
            setup.y = 7;
            setup.nameY = 3;
        } else {
            setup.y = 6;
            setup.nameY = 2;
        }
        setup.window = task->window;
        setup.x = 2;
        setup.nameX = 2;
        setup.digimon = digimon;
        setup.labelPalette = 3;
        setup.hpLabelPalette = 4;
        setup.iconPalette = 5;
        setup.gaugePalette = 5;
        setup.textColors[0] = 0;
        setup.textColors[1] = 0;
        setup.textColors[2] = 0;
        setup.textColors[3] = 0;
        setup.textColors[4] = 0;
        setup.priority = 1;
        setup.bg = window->textBg;
        setup.tile = window->textTile;
        setup.font = FONT_00;
        setup.flags = DRAW_SUB;
        setup.showBonuses = 1;
        StatusPanel_Open(1, &setup);
        task->statusOpen = 1;
    }
}

/* 0x02285A2C shows the profile of a Digimon in the right half: opens profile panel 0 or gives it the Digimon; 0 closes the panel. A
 * DigiEgg has no profile but a picture and the text of its kind */
void DigimonInfo_ShowProfileMain(DigimonInfoTask *task, void *digimon)
{
    InfoWindow *window = Window_Get(task->window);
    ProfilePanelSetup setup;

    if (digimon == 0) {
        if (task->profileOpen != 0) {
            ProfilePanel_DeleteSprites(0);
            ProfilePanel_Close(0);
            task->profileOpen = 0;
        }
        Window_SetSpritePosition(task->window, 0, OFF_SCREEN, OFF_SCREEN);
        return;
    }
    if ((Digimon_GetFlags(digimon) & DIGIMON_MATCHING_EGG) != 0) {
        Window_SetSpritePosition(task->window, 0, window->x * 8 + 128, window->y * 8 + 24);
        if (task->profileOpen != 0) {
            ProfilePanel_DeleteSprites(0);
            ProfilePanel_Close(0);
            task->profileOpen = 0;
        }
        TextFile_OpenAndLoad(TEXT_FILE_EGG_LINES);
        Window_DrawText(task->window, 17, 5, 12, 12, TextFile_GetText(((EggView *)digimon)->eggKind), StatusPanel_GetTileCount(1),
                        FONT_00, DRAW_WHITE);
        TextFile_Close();
        return;
    }
    Window_SetSpritePosition(task->window, 0, OFF_SCREEN, OFF_SCREEN);
    if (task->profileOpen != 0) {
        ProfilePanel_SetDigimon(0, digimon);
        return;
    }
    Window_SetSpritePosition(task->window, 0, OFF_SCREEN, OFF_SCREEN);
    setup.window = task->window;
    setup.x = 17;
    setup.y = 3;
    setup.digimon = digimon;
    setup.labelPalette = 6;
    setup.elementPalette = 7;
    setup.friendshipPalette = 8;
    setup.unreadPalette = 8;
    setup.textColors[0] = 0;
    setup.textColors[1] = 0;
    setup.textColors[2] = 0;
    setup.textColors[3] = 0;
    setup.textColors[4] = 0;
    setup.priority = 0;
    setup.bg = window->textBg;
    setup.tile = window->textTile + StatusPanel_GetTileCount(1);
    setup.font = FONT_00;
    setup.flags = DRAW_RIGHT;
    ProfilePanel_Open(0, &setup);
    task->profileOpen = 1;
}

/* 0x02285C24 the same with profile panel 1 on the sub screen */
void DigimonInfo_ShowProfileSub(DigimonInfoTask *task, void *digimon)
{
    InfoWindow *window = Window_Get(task->window);
    ProfilePanelSetup setup;

    if (digimon == 0) {
        if (task->profileOpen != 0) {
            ProfilePanel_DeleteSprites(1);
            ProfilePanel_Close(1);
            task->profileOpen = 0;
        }
        Window_SetSpritePosition(task->window, 0, OFF_SCREEN, OFF_SCREEN);
        return;
    }
    if ((Digimon_GetFlags(digimon) & DIGIMON_MATCHING_EGG) != 0) {
        Window_SetSpritePosition(task->window, 0, window->x * 8 + 128, window->y * 8 + 24);
        if (task->profileOpen != 0) {
            ProfilePanel_DeleteSprites(1);
            ProfilePanel_Close(1);
            task->profileOpen = 0;
        }
        TextFile_OpenAndLoad(TEXT_FILE_EGG_LINES);
        Window_DrawText(task->window, 17, 5, 12, 12, TextFile_GetText(((EggView *)digimon)->eggKind), StatusPanel_GetTileCount(1),
                        FONT_00, DRAW_WHITE);
        TextFile_Close();
        return;
    }
    Window_SetSpritePosition(task->window, 0, OFF_SCREEN, OFF_SCREEN);
    if (task->profileOpen != 0) {
        ProfilePanel_SetDigimon(1, digimon);
        return;
    }
    Window_SetSpritePosition(task->window, 0, OFF_SCREEN, OFF_SCREEN);
    setup.window = task->window;
    setup.x = 17;
    setup.y = 3;
    setup.digimon = digimon;
    setup.labelPalette = 6;
    setup.elementPalette = 7;
    setup.friendshipPalette = 8;
    setup.unreadPalette = 8;
    setup.textColors[0] = 0;
    setup.textColors[1] = 0;
    setup.textColors[2] = 0;
    setup.textColors[3] = 0;
    setup.textColors[4] = 0;
    setup.priority = 0;
    setup.bg = window->textBg;
    setup.tile = window->textTile + StatusPanel_GetTileCount(1);
    setup.font = FONT_00;
    setup.flags = DRAW_SUB | DRAW_RIGHT;
    ProfilePanel_Open(1, &setup);
    task->profileOpen = 1;
}

/* 0x02285E1C second task of the window on the main screen: shows the species as the character that walks on the maps, and changes it
 * when the window shows another Digimon */
void DigimonInfo_CharacterTask(void)
{
    InfoCharacterTask *task = Task_GetCurrent();
    DigimonData *digimon;

    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case INFO_CHARACTER_START:
        task->unread26 = 0;
        task->kind = 0xffff;
        task->unread32 = 0xffff;
        task->slot = NO_CHARACTER;
        task->shown = 0;
        task->x = 120;
        task->y = 48;
        task->state = INFO_CHARACTER_WAIT;
        break;

    case INFO_CHARACTER_WAIT:
        if (task->digimon != task->shown) {
            task->unread26 = 4;
            task->state = INFO_CHARACTER_CHANGE;
        }
        break;

    case INFO_CHARACTER_CHANGE:
        digimon = task->digimon;
        if (task->layout == DIGIMON_INFO_FULL) {
            if (digimon == 0) {
                if (task->slot != NO_CHARACTER) {
                    Character_RemoveMain(task->slot);
                    task->slot = NO_CHARACTER;
                    task->kind = 0xffff;
                }
            } else {
                u16 kind = Species_GetCharacter(digimon->species);

                if (task->kind != kind) {
                    if (task->slot != NO_CHARACTER) {
                        Character_RemoveMain(task->slot);
                    }
                    task->slot = Character_CreateMain(kind, task->x, task->y, 16);
                    Character_SetMapPriorityMain(task->slot, 0);
                    task->kind = kind;
                }
            }
        }
        task->shown = task->digimon;
        task->state = INFO_CHARACTER_WAIT;
        break;

    case INFO_CHARACTER_END:
        DigimonInfo_EndCharacter(task);
        break;
    }
}

/* 0x02285F8C removes the character and ends its task */
void DigimonInfo_EndCharacter(InfoCharacterTask *task)
{
    if (task->layout == DIGIMON_INFO_FULL && task->slot != NO_CHARACTER) {
        Character_RemoveMain(task->slot);
    }
    Task_End(task);
}

/* 0x02285FC4 DigimonInfo_ShowMain with the id of the Digimon, 0 = none */
void DigimonInfo_ShowByIdMain(s32 digimonId)
{
    DigimonInfo_ShowMain(Digimon_Find(digimonId));
}

/* 0x02285FD4 DigimonInfo_ShowSub with the id of the Digimon */
void DigimonInfo_ShowByIdSub(s32 digimonId)
{
    DigimonInfo_ShowSub(Digimon_Find(digimonId));
}

/* 0x02285FE4 draws the window on the main screen anew, also if it shows this Digimon already: its values may have changed */
void DigimonInfo_ReloadMain(s32 digimonId)
{
    ShownDigimon *task;

    if (Menu_IsOpen(MENU_DIGIMON_INFO_MAIN) == 0) {
        return;
    }
    task = Task_GetById(gDigimonInfoTaskIdMain);
    task->windowShown = 0;
    task = Task_GetById(task->characterTask);
    task->characterShown = 0;
    DigimonInfo_ShowByIdMain(digimonId);
}

/* 0x02286030 shows a Digimon in the window on the main screen; 0 = none. Nothing happens if there is no window */
void DigimonInfo_ShowMain(void *digimon)
{
    DigimonInfoTask *task;

    if (Menu_IsOpen(MENU_DIGIMON_INFO_MAIN) == 0) {
        return;
    }
    task = Task_GetById(gDigimonInfoTaskIdMain);
    task->digimon = digimon;
}

/* 0x02286060 the same on the sub screen */
void DigimonInfo_ShowSub(void *digimon)
{
    DigimonInfoTask *task;

    if (Menu_IsOpen(MENU_DIGIMON_INFO_SUB) == 0) {
        return;
    }
    task = Task_GetById(gDigimonInfoTaskIdSub);
    task->digimon = digimon;
}

/* 0x02286090 closes the window on the main screen at once */
void DigimonInfo_CloseMain(void)
{
    DigimonInfoTask *task;

    if (Menu_IsOpen(MENU_DIGIMON_INFO_MAIN) == 0) {
        return;
    }
    task = Task_GetById(gDigimonInfoTaskIdMain);
    DigimonInfo_EndCharacter(Task_GetById(task->characterTask));
    if (task->statusOpen != 0) {
        StatusPanel_DeleteSprites(0);
        StatusPanel_Close(0);
    }
    if (task->profileOpen != 0) {
        ProfilePanel_DeleteSprites(0);
        ProfilePanel_Close(0);
    }
    Window_CloseAndClear(&task->window);
    MenuPanels_Stop();
    Graphic_Release(task->graphic);
    Task_EndById(gDigimonInfoTaskIdMain);
    gDigimonInfoTaskIdMain = 0;
    TextFile_Close();
    Menu_SetClosed(MENU_DIGIMON_INFO_MAIN);
}

/* 0x02286138 closes the one on the sub screen */
void DigimonInfo_CloseSub(void)
{
    DigimonInfoTask *task;

    if (Menu_IsOpen(MENU_DIGIMON_INFO_SUB) == 0) {
        return;
    }
    task = Task_GetById(gDigimonInfoTaskIdSub);
    if (task->statusOpen != 0) {
        StatusPanel_DeleteSprites(1);
        StatusPanel_Close(1);
    }
    if (task->profileOpen != 0) {
        ProfilePanel_DeleteSprites(1);
        ProfilePanel_Close(1);
    }
    Window_CloseAndClear(&task->window);
    MenuPanels_Stop();
    Graphic_Release(task->graphic);
    Task_EndById(gDigimonInfoTaskIdSub);
    gDigimonInfoTaskIdSub = 0;
    TextFile_Close();
    Menu_SetClosed(MENU_DIGIMON_INFO_SUB);
}

/* 0x022861D4 opens the comparison on the main screen; if it is open already, it only shows this Digimon.
 * before: DigimonData[MAX_DIGIMON], a copy of the Digimon from before the training (ov14 0x022A4F78) */
void DigimonCompare_Open(s32 digimonId, u8 palette, u8 iconPalette, s16 unread, s32 before)
{
    DigimonCompareTask *task;

    if (Menu_IsOpen(MENU_DIGIMON_COMPARE) != 0) {
        DigimonCompare_Show(digimonId);
        return;
    }
    task = Task_Create(DigimonCompare_Task, TASK_PRIORITY);
    gDigimonInfoTaskIdMain = Task_GetId(task);
    task->state = INFO_START;
    task->wait = 0;
    task->digimonId = digimonId;
    task->shownId = 0;
    task->palette = palette;
    task->iconPalette = iconPalette;
    task->unread2e = unread;
    task->before = before;
    Menu_SetOpen(MENU_DIGIMON_COMPARE);
}

/* 0x0228625C opens the two windows with their status panels and makes the arrows; after that it only waits */
void DigimonCompare_Task(void)
{
    DigimonCompareTask *task = Task_GetCurrent();

    switch (task->state) {
    case INFO_START:
        task->graphic = WindowGraphic_LoadMain(GRAPHIC_INFO, -1, task->palette);
        MenuPanels_Start();
        task->state = INFO_OPEN;
        break;

    case INFO_OPEN: {
        StatusPanelSetup setup;
        WindowDesc desc;
        InfoWindow *window;

        desc.x = 0;
        desc.y = 5;
        desc.graphicX = 15;
        desc.graphicY = 21;
        desc.width = 16;
        desc.height = 18;
        desc.textTiles = StatusPanel_GetTileCount(0) + 64;
        desc.flags = 0;
        desc.graphic = task->graphic;
        desc.textFill = 0;
        desc.frameFill = 0;
        desc.frameTiles = NO_TILES;
        desc.objTiles = NO_TILES;
        desc.callback = 0;
        task->leftWindow = Window_Open(&desc);
        desc.x += 16;
        desc.graphicX = 16;
        task->rightWindow = Window_Open(&desc);

        window = Window_Get(task->leftWindow);
        setup.window = task->leftWindow;
        setup.x = 2;
        setup.y = 6;
        setup.nameX = 2;
        setup.nameY = 2;
        setup.digimon = Digimon_FindInList((void *)task->before, task->digimonId);
        setup.labelPalette = task->iconPalette;
        setup.hpLabelPalette = task->iconPalette + 1;
        setup.iconPalette = task->iconPalette + 2;
        setup.gaugePalette = task->palette + 4;
        setup.priority = 0;
        setup.textColors[0] = 0;
        setup.textColors[1] = 0;
        setup.textColors[2] = 0;
        setup.textColors[3] = 0;
        setup.textColors[4] = 0;
        setup.bg = window->textBg;
        setup.tile = window->textTile;
        setup.font = FONT_00;
        setup.flags = DRAW_NORMAL;
        setup.showBonuses = 1;
        StatusPanel_Open(0, &setup);

        window = Window_Get(task->rightWindow);
        setup.window = task->rightWindow;
        setup.x = 1;
        setup.y = 6;
        setup.nameX = 1;
        setup.nameY = 2;
        setup.digimon = Digimon_FindInList(gSaveData.digimon, task->digimonId);
        setup.labelPalette = task->iconPalette;
        setup.hpLabelPalette = task->iconPalette + 1;
        setup.iconPalette = task->iconPalette + 2;
        setup.gaugePalette = task->palette + 4;
        setup.textColors[0] = 0;
        setup.textColors[1] = 0;
        setup.textColors[2] = 0;
        setup.textColors[3] = 0;
        setup.textColors[4] = 0;
        setup.priority = 0;
        setup.bg = window->textBg;
        setup.tile = window->textTile;
        setup.font = FONT_00;
        setup.flags = DRAW_NORMAL;
        setup.showBonuses = 1;
        StatusPanel_Open(1, &setup);

        /* the arrows at the values are about 256 pixels too low, out of sight, until DigimonCompare_Show places them */
        window->sprites[COMPARE_SPRITE_MIDDLE] =
            Sprite_CreateWithAnimMain(IMAGE_COMPARE_ARROW, (s16)((window->x - 1) * 8), (s16)((window->y + 8) * 8), 9, 0, 0, 0, 0);
        window->sprites[COMPARE_SPRITE_STATS + STAT_ATTACK] = Sprite_CreateWithAnimMain(
            IMAGE_VALUE_ARROW, (s16)((window->x + 9) * 8), (s16)((window->y + 6) * 8 + 254), 9, 0, 0, 0, 0);
        window->sprites[COMPARE_SPRITE_STATS + STAT_DEFENSE] = Sprite_CreateWithAnimMain(
            IMAGE_VALUE_ARROW, (s16)((window->x + 9) * 8), (s16)((window->y + 8) * 8 + 254), 9, 0, 0, 0, 0);
        window->sprites[COMPARE_SPRITE_STATS + STAT_SPIRIT] = Sprite_CreateWithAnimMain(
            IMAGE_VALUE_ARROW, (s16)((window->x + 9) * 8), (s16)((window->y + 10) * 8 + 254), 9, 0, 0, 0, 0);
        window->sprites[COMPARE_SPRITE_STATS + STAT_SPEED] = Sprite_CreateWithAnimMain(
            IMAGE_VALUE_ARROW, (s16)((window->x + 9) * 8), (s16)((window->y + 12) * 8 + 254), 9, 0, 0, 0, 0);
        window->sprites[COMPARE_SPRITE_APTITUDE] = Sprite_CreateWithAnimMain(
            IMAGE_VALUE_ARROW, (s16)((window->x + 9) * 8), (s16)((window->y + 14) * 8 + 254), 9, 0, 0, 0, 0);
        window->sprites[COMPARE_SPRITE_HP] = Sprite_CreateWithAnimMain(
            IMAGE_VALUE_ARROW, (s16)(window->x * 8), (s16)(window->y * 8 + 256), 9, 0, 0, 0, 0);
        window->sprites[COMPARE_SPRITE_MP] = Sprite_CreateWithAnimMain(
            IMAGE_VALUE_ARROW, (s16)(window->x * 8), (s16)(window->y * 8 + 256), 9, 0, 0, 0, 0);
        window->sprites[COMPARE_SPRITE_LEVEL] = Sprite_CreateWithAnimMain(
            IMAGE_VALUE_ARROW, (s16)(window->x * 8), (s16)(window->y * 8 + 256), 9, 0, 0, 0, 0);
        task->state++;
        break;
    }

    case INFO_FIRST:
        DigimonCompare_Show(task->digimonId);
        task->state = INFO_SHOWN;
        break;

    case INFO_SHOWN:
        break;

    case INFO_CLOSE:
        DigimonCompare_Close();
        break;
    }
}

/* 0x022867B8 closes both windows at once */
void DigimonCompare_Close(void)
{
    DigimonCompareTask *task = Task_GetById(gDigimonInfoTaskIdMain);

    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
    StatusPanel_DeleteSprites(1);
    StatusPanel_Close(1);
    MenuPanels_Stop();
    Window_CloseAndClear(&task->leftWindow);
    Window_CloseAndClear(&task->rightWindow);
    Graphic_Release(task->graphic);
    Task_EndById(gDigimonInfoTaskIdMain);
    gDigimonInfoTaskIdMain = 0;
    TextFile_Close();
    Menu_SetClosed(MENU_DIGIMON_COMPARE);
}

/* 0x02286834 shows a Digimon in both windows, 0 = none, and an arrow at every value that is higher now than before */
void DigimonCompare_Show(s32 digimonId)
{
    DigimonCompareTask *task = Task_GetById(gDigimonInfoTaskIdMain);
    InfoWindow *window = Window_Get(task->rightWindow);
    DigimonData *now;
    DigimonData *before;

    if (Menu_IsOpen(MENU_DIGIMON_COMPARE) == 0 || digimonId == task->shownId) {
        return;
    }
    task->shownId = digimonId;
    task->digimonId = digimonId;
    before = Digimon_FindInList((void *)task->before, digimonId);
    now = Digimon_FindInList(gSaveData.digimon, task->digimonId);
    StatusPanel_SetDigimon(0, before);
    StatusPanel_SetDigimon(1, now);
    if (before == 0 || now == 0) {
        Window_FillText(task->rightWindow, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
        Window_SetSpritePosition(task->rightWindow, COMPARE_SPRITE_STATS + STAT_ATTACK, OFF_SCREEN, OFF_SCREEN);
        Window_SetSpritePosition(task->rightWindow, COMPARE_SPRITE_STATS + STAT_DEFENSE, OFF_SCREEN, OFF_SCREEN);
        Window_SetSpritePosition(task->rightWindow, COMPARE_SPRITE_STATS + STAT_SPIRIT, OFF_SCREEN, OFF_SCREEN);
        Window_SetSpritePosition(task->rightWindow, COMPARE_SPRITE_STATS + STAT_SPEED, OFF_SCREEN, OFF_SCREEN);
        Window_SetSpritePosition(task->rightWindow, COMPARE_SPRITE_APTITUDE, OFF_SCREEN, OFF_SCREEN);
        Window_SetSpritePosition(task->rightWindow, COMPARE_SPRITE_HP, OFF_SCREEN, OFF_SCREEN);
        Window_SetSpritePosition(task->rightWindow, COMPARE_SPRITE_MP, OFF_SCREEN, OFF_SCREEN);
        Window_SetSpritePosition(task->rightWindow, COMPARE_SPRITE_LEVEL, OFF_SCREEN, OFF_SCREEN);
        return;
    }
    if (now->stat[STAT_ATTACK] > before->stat[STAT_ATTACK]) {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_STATS + STAT_ATTACK], (window->x + 10) * 8, (window->y + 6) * 8 - 2);
    } else {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_STATS + STAT_ATTACK], OFF_SCREEN, OFF_SCREEN);
    }
    if (now->stat[STAT_DEFENSE] > before->stat[STAT_DEFENSE]) {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_STATS + STAT_DEFENSE], (window->x + 10) * 8, (window->y + 8) * 8 - 2);
    } else {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_STATS + STAT_DEFENSE], OFF_SCREEN, OFF_SCREEN);
    }
    if (now->stat[STAT_SPIRIT] > before->stat[STAT_SPIRIT]) {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_STATS + STAT_SPIRIT], (window->x + 10) * 8, (window->y + 10) * 8 - 2);
    } else {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_STATS + STAT_SPIRIT], OFF_SCREEN, OFF_SCREEN);
    }
    if (now->stat[STAT_SPEED] > before->stat[STAT_SPEED]) {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_STATS + STAT_SPEED], (window->x + 10) * 8, (window->y + 12) * 8 - 2);
    } else {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_STATS + STAT_SPEED], OFF_SCREEN, OFF_SCREEN);
    }
    if (now->aptitude > before->aptitude) {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_APTITUDE], (window->x + 10) * 8, (window->y + 14) * 8 - 2);
    } else {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_APTITUDE], OFF_SCREEN, OFF_SCREEN);
    }
    if (now->hpMax > before->hpMax) {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_HP], window->x * 8 + 52, window->y * 8 + 32);
    } else {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_HP], OFF_SCREEN, OFF_SCREEN);
    }
    if (now->mpMax > before->mpMax) {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_MP], window->x * 8 + 108, window->y * 8 + 32);
    } else {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_MP], OFF_SCREEN, OFF_SCREEN);
    }
    if (now->level > before->level) {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_LEVEL], window->x * 8 + 115, window->y * 8 + 18);
    } else {
        Sprite_SetPosMain(window->sprites[COMPARE_SPRITE_LEVEL], OFF_SCREEN, OFF_SCREEN);
    }
}

/* The quests: their records, screens and state. */
#ifndef SHARED_QUEST_H
#define SHARED_QUEST_H
#include "types.h"

/* ---- constants ---- */

/* Numbers of the quests (Quest_Get, Quest_Begin, SaveData.questId, SCRIPT_VAR_QUEST) */
enum {
    NO_QUEST = -1,
    QUEST_COUNT = 0x60
};

/* Quest.kind, the parameter of QuestScreen_Open. The titles are the texts 9147 on in this order. */
enum {
    QUEST_KIND_UNION = 0,
    QUEST_KIND_HOLY = 1,
    QUEST_KIND_DRAGON = 2,
    QUEST_KIND_BIRD = 3,
    QUEST_KIND_AQUAN = 4,
    QUEST_KINDS_COUNTED = 5,    /* only the kinds below this count as done; guess: those from here on belong to Digimon World Dusk */
    QUEST_KIND_UNION_2 = 5,     /* the same title once more */
    QUEST_KIND_DARK = 6,
    QUEST_KIND_BEAST = 7,
    QUEST_KIND_MACHINE = 8,
    QUEST_KIND_INSECT_PLANT = 9,
    QUEST_SCREEN_LOOK = 10      /* instead of a kind: show the running quest, nothing can be taken (the main menu) */
};

/* ---- types ---- */

/* A step of a quest, a line of the info window */
typedef struct QuestStep {
    s16 part;           /* 0x00: steps with the same number appear together */
    s16 text;           /* 0x02: number of its text */
    s16 flag;           /* 0x04: set when it is done */
} QuestStep;

/* A flag of the ways that are blocked, see WayBlocks_SetForQuest */
typedef struct WayBlockChange {
    s16 flag;
    s16 on;
} WayBlockChange;

/* The quest records: QUEST_COUNT of them (Quest_Get) */
typedef struct Quest {
    s16 map;            /* 0x00: where its destination leads */
    s8 area;            /* 0x02: the area of arrival there */
    s8 destination;     /* 0x03: place on the map of destinations, -1 = none */
    s8 difficulty;      /* 0x04: 1 to 6, chooses the small sign beside the quest in the list */
    s8 kind;            /* 0x05: QUEST_KIND_; Quest_CountDone and Quest_CountAll read it without sign */
    s8 oneEnemyChance;  /* 0x06: percent of the random battles that have only one enemy */
    s8 maxEnemies;      /* 0x07: the others have 1 to this number */
    s16 stepCount;      /* 0x08 */
    s16 unusedA;        /* always 0 */
    const QuestStep *steps;     /* 0x0C */
    const WayBlockChange *wayBlocks; /* 0x10: ends with -1 */
    const s16 *clearFlags;      /* 0x14: more flags that belong to its progress, ends with -1; no quest has any */
    const s16 *keyItems;        /* 0x18: items that belong to its progress, ends with -1 */
    s32 rewardMoney;    /* 0x1C */
    u16 rewardItem;     /* 0x20: NO_ITEM = none */
    u16 unused22;       /* always 0 */
    s32 rewardPoints;   /* 0x24: Tamer Points */
    s16 flagAccepted;   /* 0x28 to 0x30: numbers of flags, 1462 = none. The scripts of the quest set them one after the other */
    s16 flagStep1;
    s16 flagStep2;
    s16 flagStep3;      /* 0x2E: the reward is due */
    s16 flagDone;
    s16 client;         /* 0x32: species of the Digimon that can ask for it, 9999 = any */
    s16 ownedKind;      /* 0x34: the player has to own Digimon of this kind */
    s8 ownedCount;      /* 0x36: so many, -1 = none */
    s8 neededLevel;     /* 0x37: highest level that one of the player's Digimon has reached */
    s8 neededDone;      /* 0x38: number of quests done */
    u8 pad39;
    s16 neededFlagA;    /* 0x3A: flags that must be set, -1 = none */
    s16 neededFlagB;
    s16 neededLink;     /* 0x3E: QUEST_LINK_ of quests.c */
    u16 personalities;  /* 0x40: of the Digimon that can ask for it, one bit for each */
    u16 unused42;       /* always 0 */
} Quest;                /* 0x44 */

/* ---- variables ---- */

extern const u16 gMapBackColors[10];

/* ---- functions, by the file that defines them ---- */

/* quest/quests.c */
s32 Quest_ChooseEnemyCount(void);
Quest *Quest_Get(s32 number); /* or 0 */
Quest *Quest_GetRunningRecord(void); /* or 0 */
void Quest_Begin(s32 number, s32 clientId); /* clientId: of the Digimon that asks for the quest */
void Quest_Finish(void);
s32 Quest_IsRewardDue(void);
void Quest_SetRunning(s16 number); /* NO_QUEST = none */
s32 Quest_GetRunning(void);
s32 Quest_CountDone(void);
s32 Quest_CountAll(void);
void QuestMenu_Task(void);
void QuestInfo_Task(void);
void QuestScreen_Open(s16 kind); /* QUEST_KIND_... or QUEST_SCREEN_LOOK */
void QuestScreen_Task(void);
s32 QuestScreen_IsOpen(void);

#endif

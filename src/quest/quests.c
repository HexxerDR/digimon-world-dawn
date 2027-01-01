/* ov00 0x021FA900-0x021FE6C8: the quests: their records, the quest menu (list, info window) and the screen around both.
 * .rodata 0x022066DC, .bss 0x022141E0. A name that is not proven has "guess" in its comment. */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/maps.h"
#include "shared/menu.h"
#include "shared/quest.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

enum {
    NO_QUEST_FLAG = 0x5b6,              /* Quest.flagAccepted to flagDone: the quest has no such flag */
    NO_DESTINATION = -1,

    /* Quest.client and Quest.ownedKind: below 2000 a species, then a personality, a family, a stage */
    ANY_DIGIMON = 9999,
    KIND_PERSONALITY = 2000,
    KIND_FAMILY = 2102,
    KIND_STAGE = 2200,
    /* gSpeciesNames 778 to 930 are people (Glare, Litton, Gideon ...); their quests need no Digimon of the player's */
    FIRST_STORY_CLIENT = 778,
    STORY_CLIENTS = 153,

    OWNS_NONE = -1,                     /* Quest.ownedCount */

    MAX_QUESTS_IN_LIST = 20,
    VISIBLE_QUESTS = 3,
    VISIBLE_STEPS = 4
};

/* sQuestTasks */
enum {
    QUEST_TASK_MENU = 0,
    QUEST_TASK_INFO = 1,
    QUEST_TASK_SCREEN = 2
};

/* Quest.neededLink: what the player has done with another player */
enum {
    QUEST_LINK_NONE = 0,
    QUEST_LINK_ANY = 1,
    QUEST_LINK_OTHER_VERSION = 2
};

/* QuestMenuTask.page */
enum {
    QUEST_PAGE_RUNNING = 0,             /* the running quest, nothing to choose */
    QUEST_PAGE_CHOICE = 1,              /* take on a new quest, cancel quest */
    QUEST_PAGE_LIST = 2,
    QUEST_PAGE_EMPTY = 3
};

/* QuestMenuTask.flags */
enum {
    QUEST_MENU_SCROLLS = 1              /* there are more quests than lines */
};

/* QuestInfoTask.page */
enum {
    QUEST_INFO_KIND = 0,
    QUEST_INFO_STEPS = 1,
    QUEST_INFO_REQUIREMENTS = 2
};

/* QuestMenuTask.state */
enum {
    MENU_STATE_LOAD = 0,
    MENU_STATE_OPEN = 1,
    MENU_STATE_DRAW = 2,
    MENU_STATE_READY = 500,             /* waits for QuestMenu_Activate */
    MENU_STATE_START_INPUT = 600,
    MENU_STATE_INPUT = 601,
    MENU_STATE_LEFT = 700,              /* the player has gone back; the screen closes the menu */
    MENU_STATE_TAKE = 800,
    MENU_STATE_TAKE_MUST_CANCEL = 801,
    MENU_STATE_TAKE_ASK_CANCEL = 802,
    MENU_STATE_TAKE_ANSWER_CANCEL = 803,
    MENU_STATE_ASK_TAKE = 810,
    MENU_STATE_ANSWER_TAKE = 811,
    MENU_STATE_CANCEL = 900,
    MENU_STATE_ASK_CANCEL = 901,
    MENU_STATE_ANSWER_CANCEL = 902,
    MENU_STATE_REDRAW = 1000,
    MENU_STATE_BEGIN = 1100,
    MENU_STATE_ASK_SURE = 1200,
    MENU_STATE_ANSWER_SURE = 1201,
    MENU_STATE_CLOSE = 10000
};

/* QuestInfoTask.state */
enum {
    INFO_STATE_LOAD = 0,
    INFO_STATE_OPEN = 1,
    INFO_STATE_DRAW = 2,
    INFO_STATE_READY = 500,
    INFO_STATE_CLOSE = 10000
};

/* QuestScreenTask.state */
enum {
    SCREEN_STATE_OPEN = 0,
    SCREEN_STATE_LOOK_OPEN = 500,       /* 500 to 600: QUEST_SCREEN_LOOK */
    SCREEN_STATE_LOOK_FADE_IN = 501,
    SCREEN_STATE_LOOK_FADING = 502,
    SCREEN_STATE_LOOK = 600,
    SCREEN_STATE_MENU_OPEN = 900,
    SCREEN_STATE_MENU_FADE_IN = 901,
    SCREEN_STATE_MENU_FADING = 902,
    SCREEN_STATE_MENU = 1000,
    SCREEN_STATE_REWARD = 1100,
    SCREEN_STATE_REWARD_POINTS = 1101,
    SCREEN_STATE_REWARD_MONEY = 1102,
    SCREEN_STATE_REWARD_ITEM = 1103,
    SCREEN_STATE_FINISH = 1104,
    SCREEN_STATE_REWARD_END = 1105,
    SCREEN_STATE_FADE_OUT = 10000,
    SCREEN_STATE_CLOSE = 10001
};

/* Texts of MSG.PAK for Text_GetByNumber */
enum {
    TEXT_NO_QUEST = 9126,               /* You haven't taken on a quest. */
    TEXT_ASK_TAKE = 9127,
    TEXT_TAKE_YES = 9128,
    TEXT_TAKE_NO = 9129,
    TEXT_ASK_CANCEL_CURRENT = 9130,
    TEXT_YES = 9131,
    TEXT_NO = 9132,
    TEXT_ASK_SURE = 9133,
    TEXT_ASK_CANCEL = 9134,
    TEXT_ACCEPTED = 9135,
    TEXT_CANCELED = 9136,
    TEXT_ACCEPTED_NEW = 9137,           /* You have taken on a new quest! */
    TEXT_THIS_IS_RUNNING = 9138,        /* The quest you are currently on. */
    TEXT_ALREADY_ON_QUEST = 9139,
    TEXT_MUST_CANCEL_FIRST = 9140,
    TEXT_CANCEL_RESETS = 9141,          /* Canceling this quest will cause all events in this quest to be reset. */
    TEXT_CHOOSE_MENU = 9142,
    TEXT_REQUIREMENTS = 9145,           /* Requirements for quest to occur */
    TEXT_FIRST_KIND = 9147,             /* plus QUEST_KIND_ */
    TEXT_UNION_STAYS = 9157,            /* You can't cancel a Union quest */
    TEXT_CHOOSE_QUEST = 9158,
    TEXT_REWARD_POINTS = 9159,
    TEXT_REWARD_ITEM = 9160,
    TEXT_REWARD_MONEY = 9161,
    TEXT_QUEST_COMPLETE = 9162,
    TEXT_WELL_DONE = 9163,
    TEXT_ALL_DONE = 9164                /* Because of you, many Digimon are happy! */
};

/* Files of MSG.PAK with one text for each quest */
enum {
    TEXT_FILE_QUEST_NAMES = 0x15,
    TEXT_FILE_QUEST_TITLES = 0x16,      /* the head line of the info window */
    TEXT_FILE_QUEST_REQUIREMENTS = 0x17
};

enum {
    IMAGE_LIST_FRAME = 0x160,           /* the two ends of the frame around the chosen line */
    IMAGE_SWITCH = 0x175,               /* button "Switch", a tap does the same as Y */
    IMAGE_TITLE_QUESTS = 0x1e7,         /* the title "Quests"; stands at the corner of the pages with steps and description */
    IMAGE_QUEST_BUTTONS = 0x25c,        /* take on a new quest, cancel quest */
    IMAGE_QUEST_KIND = 0x25d,
    IMAGE_QUEST_MARKS = 0x25e,

    GRAPHIC_QUEST_WINDOW = 0x73,
    GRAPHIC_QUEST_BACK = 0x75
};

/* Animations of IMAGE_QUEST_BUTTONS */
enum {
    BUTTON_TAKE = 0,
    BUTTON_TAKE_CHOSEN = 1,
    BUTTON_CANCEL = 2,
    BUTTON_CANCEL_CHOSEN = 3,
    BUTTON_CANCEL_GREY = 4              /* no quest runs */
};

/* Animations of IMAGE_QUEST_MARKS */
enum {
    MARK_RUNNING = 0,
    MARK_DONE = 1,
    MARK_STEP_DONE = 2,
    MARK_DIFFICULTY = 2,                /* plus Quest.difficulty */
    MARK_STEP_OPEN = 9
};

/* Sprites of the menu window */
enum {
    MENU_SPRITE_KIND = 0,
    MENU_SPRITE_TAKE = 1,
    MENU_SPRITE_CANCEL = 2,
    MENU_SPRITE_OK = 3,
    MENU_SPRITE_BACK = 4,
    MENU_SPRITE_TURN_PAGE = 5,
    MENU_SPRITE_DONE = 6,               /* 6 to 8: one for each line */
    MENU_SPRITE_DIFFICULTY = 9,         /* 9 to 11 */
    MENU_SPRITE_FRAME_LEFT = 12,
    MENU_SPRITE_FRAME_RIGHT = 13,
    MENU_SPRITE_BAR = 14,
    MENU_SPRITES = 15
};

/* Sprites of the info window */
enum {
    INFO_SPRITE_KIND = 0,
    INFO_SPRITE_TITLE = 1,
    INFO_SPRITE_STEP = 2                /* 2 to 5: one for each line */
};

/* The scroll bar of the list, pixels */
enum {
    BAR_X = 232,
    BAR_TOP = 48,
    BAR_HEIGHT = 96,
    BAR_BOTTOM = 144
};

/* The lines of the list and the frame around the chosen one, pixels */
enum {
    LIST_TOP = 56,
    LIST_LINE_HEIGHT = 32,
    FRAME_WIDTH = 208
};

enum {
    SOUND_QUEST_ACCEPTED = 9,
    /* SOUND_SORT here: another page of the info window */
    SOUND_QUEST_CANCELED = 0x82,
    SOUND_WELL_DONE = 0x85,
    SOUND_REWARD = 0x8a,
    SOUND_ALL_DONE = 0x9f,
    SOUND_QUEST_COMPLETE = 0xa1
};

/* ---- types ---- */

/* The task of the menu */
typedef struct QuestMenuTask {
    u8 pad0[0x1c];
    s16 state;          /* 0x1c: MENU_STATE_ */
    s16 wait;           /* 0x1e: frames */
    u16 flags;          /* 0x20: QUEST_MENU_SCROLLS */
    s16 answer;         /* 0x22: -1 = the player still chooses, ANSWER_CANCELLED = the player goes back */
    s16 choice;         /* 0x24: the same for one page, or the place that was chosen */
    s8 palette;         /* 0x26: of the graphic, behind it those of the fonts */
    s8 spritePalette;
    s8 graphic;         /* 0x28: its slot */
    u8 window;          /* 0x29 */
    s16 page;           /* 0x2a: QUEST_PAGE_ */
    s16 top;            /* 0x2c: first quest that is shown */
    s16 row;            /* 0x2e: line of the cursor */
    s16 kind;           /* 0x30: QUEST_KIND_ */
    u8 pad32[2];
    s32 count;          /* 0x34 */
    s16 quests[22];     /* 0x38: NO_QUEST at the end; 21 are used */
    u32 clients[21];    /* 0x64: id of the Digimon that asks for each of them, 0 = it is done */
    s32 barGoal;        /* 0xb8: the sign of the scroll bar moves there */
    s32 barY;           /* 0xbc */
    s32 cursorX;        /* 0xc0: the frame around the chosen line */
    s32 cursorY;        /* 0xc4 */
    s16 infoPage;       /* 0xc8: QUEST_INFO_ */
    u8 padca[2];
    s32 cursor;         /* 0xcc: id of the cursor */
    s32 box;            /* 0xd0: id of the question box */
    s32 takesNew;       /* 0xd4: 1 = a quest is cancelled to take another one */
} QuestMenuTask;

/* The task of the info window. QuestMenu_UpdateRunning and QuestInfo_SetPage need page with a sign: QuestInfoPage */
typedef struct QuestInfoTask {
    u8 pad0[0x1c];
    s16 state;          /* 0x1c: INFO_STATE_ */
    s16 wait;
    u16 page;           /* 0x20: QUEST_INFO_ */
    s8 palette;         /* 0x22 */
    s8 spritePalette;
    s16 quest;          /* 0x24: NO_QUEST */
    s16 kind;           /* 0x26: QUEST_KIND_ */
    s8 graphic;         /* 0x28: its slot */
    u8 window;          /* 0x29 */
} QuestInfoTask;

typedef struct QuestInfoPage {
    u8 pad0[0x20];
    s16 page;
} QuestInfoPage;

/* The task of the screen */
typedef struct QuestScreenTask {
    u8 pad0[0x1c];
    s16 state;          /* 0x1c: SCREEN_STATE_ */
    s16 wait;
    s16 kind;           /* 0x20: QUEST_KIND_, QUEST_SCREEN_LOOK */
    u8 pad22[4];
    u8 tilesMain;       /* 0x26: tiles of the background picture */
    u8 tilesSub;
    u8 effectMain;      /* 0x28: palette effects */
    u8 effectSub;
    u8 pad2a[0xa6];
    s32 box;            /* 0xd0: id of the question box */
} QuestScreenTask;

/* ---- the functions of this file ---- */

void Quest_ClearProgress(s32 number);
void Quest_Cancel(void);
void QuestMenu_Open(s32 page, s32 kind, s32 palette, s32 spritePalette);
s32 QuestMenu_CollectQuests(s16 *quests, u32 *clients, s32 kind);
s32 Quest_FindClients(s32 number, s32 *clients);
s32 Quest_CanBeClient(s32 number, DigimonData *digimon);
s32 Quest_CheckLink(s32 link);
BOOL Quest_HasDoneEnough(s32 count);
s32 Quest_MatchesClient(s32 kind, DigimonData *digimon);
s32 Quest_OwnsEnough(s32 kind, s32 count);
s32 Quest_MatchesPersonality(u32 personalities, DigimonData *digimon);
void QuestMenu_UpdateRunning(void);
void QuestMenu_UpdateChoice(s32 touched, s32 chosen);
void QuestMenu_UpdateList(s32 touched);
void QuestMenu_DrawPage(u8 window, s32 page, s32 top, s32 row, s16 *quests, s32 kind, u32 *clients);
void QuestMenu_DrawList(u8 window, s32 top, s16 *quests, u32 *clients);
void QuestMenu_Activate(void);
s32 QuestMenu_GetAnswer(void);
void QuestMenu_Close(void);
void QuestMenu_SetPage(s32 page);
void QuestInfo_Open(s32 page, s32 number, s32 palette, s32 spritePalette, s32 kind);
void QuestInfo_Draw(u8 window, s16 number, u16 page, s16 kind);
void QuestMenu_DrawRunning(u8 window, s16 number);
void QuestInfo_DrawKind(u8 window, s32 kind);
void QuestInfo_DrawSteps(u8 window, s16 number);
void QuestInfo_DrawRequirements(u8 window, s16 number);
s32 Quest_WriteTamerPoints(u16 *text);
s32 Quest_WritePercentDone(u16 *text);
void QuestInfo_SetPage(s32 page, s32 number);
void QuestInfo_Close(void);
s32 QuestScreen_ShowText(s32 text, u16 flags);
void QuestScreen_Close(void);

/* ---- tables and variables ---- */

/* The records, defined in quest_records.c and const there (.rodata). Here, in the results of Quest_Get and Quest_GetRunningRecord and
 * in Quest.steps they stand without const, an exception for this file only: with const Quest_ClearProgress loads clearFlags and
 * keyItems again inside the loop, and QuestInfo_DrawSteps gets four words in another order. */
extern Quest gQuests[QUEST_COUNT];

/* 0x022141E0 ids of the three tasks, QUEST_TASK_ */
s32 sQuestTasks[3];

/* .rodata 0x022066DC-0x02206790. The rectangles (x, y, w, h in tiles) are parts of GRAPHIC_QUEST_WINDOW. UNDECIDABLE: the order of
 * these definitions; the ROM's order is the compiler's sort of it, and others give the same */
/* 0x022066E4 upper part of the page with the description */
static const Rect16 sQuestRequirementsArea = { 0, 24, 32, 7 };
/* 0x022066EC upper part of the page with the steps */
static const Rect16 sQuestStepsArea = { 0, 24, 32, 7 };
/* 0x022066DC a line of the steps */
static const Rect16 sQuestStepLineArea = { 4, 31, 24, 4 };
/* 0x02206714 frame of the description */
static const Rect16 sQuestTextFrameArea = { 4, 36, 24, 16 };
/* 0x0220670C head of the page with the two choices */
static const Rect16 sQuestListHeadArea = { 32, 0, 32, 6 };
/* 0x02206704 the page with the list */
static const Rect16 sQuestListArea = { 32, 0, 32, 24 };
/* 0x022066FC the page with the kind of the quests */
static const Rect16 sQuestInfoScreenArea = { 0, 0, 32, 24 };
/* 0x022066F4 the page with the running quest */
static const Rect16 sQuestRunningScreenArea = { 0, 0, 32, 24 };
/* 0x0220671C animation of IMAGE_QUEST_KIND for each kind of quest */
const s16 sQuestKindAnims[10] = { 8, 0, 2, 4, 6, 9, 1, 3, 5, 7 };
/* 0x02206730 the info window */
static const WindowDesc sQuestInfoWindow = {
    0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, 32, 24, 0, 0, 0x160, NO_TILES, NO_TILES, 0, 0
};
/* 0x02206760 the window of the menu; the task puts it on the sub screen */
static const WindowDesc sQuestMenuWindow = {
    WINDOW_NO_TEXT, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, 32, 24, 0, 0, NO_TILES, 0x170, NO_TILES, 0, 0
};

/* ---- functions ---- */

/* the mark of one step, done or open, and its place */
static inline void SetStepMark(u8 window, const s32 sprite, s32 done, s32 y)
{
    if (done != 0) {
        Window_SetSpriteAnim(window, sprite, MARK_STEP_DONE);
    } else {
        Window_SetSpriteAnim(window, sprite, MARK_STEP_OPEN);
    }
    Window_SetSpritePosition(window, sprite, 48, y);
}

/* 0x021FA900 draws the number of enemies of a random battle; a running quest has its own numbers */
s32 Quest_ChooseEnemyCount(void)
{
    Quest *quest = Quest_Get(Quest_GetRunning());

    if (quest == 0) {
        return Random_Below(*Encounter_GetTable(Map_GetEncounterTableSub())) + 1;
    }
    if (Random_Below(100) < quest->oneEnemyChance) {
        return 1;
    }
    return Random_Below(quest->maxEnemies) + 1;
}

/* 0x021FA95C the record of a quest, 0 if there is none with this number */
Quest *Quest_Get(s32 number)
{
    if (number < 0 || number >= QUEST_COUNT) {
        return NULL;
    }
    return &gQuests[number];
}

/* 0x021FA988 the record of the running quest or 0 */
Quest *Quest_GetRunningRecord(void)
{
    s32 number = Quest_GetRunning();

    if (number == NO_QUEST) {
        return 0;
    }
    return Quest_Get(number);
}

/* 0x021FA9A8 the player takes a quest; clientId: the Digimon that asks for it */
void Quest_Begin(s32 number, s32 clientId)
{
    Quest *quest = Quest_Get(number);

    QuestClient_Set(clientId);
    Quest_SetRunning(number);
    WayBlocks_SetForQuest(number);
    Quest_ClearProgress(number);
    if (quest->flagAccepted != NO_QUEST_FLAG) {
        Flag_Set(quest->flagAccepted);
    }
    Digimon_AddFlagsById(clientId, DIGIMON_QUEST_CLIENT);
}

/* 0x021FAA08 clears all flags of a quest and takes its items out of the bag. The kinds without a story also lose the ten flags from
 * the first one on */
void Quest_ClearProgress(s32 number)
{
    Quest *quest;
    s32 i;

    if (number == NO_QUEST) {
        return;
    }
    quest = Quest_Get(number);
    if (quest->kind != QUEST_KIND_UNION && quest->kind != QUEST_KIND_UNION_2) {
        for (i = 0; i < 10; i++) {
            Flag_Clear(quest->flagAccepted + i);
        }
    }
    if (quest->flagAccepted != NO_QUEST_FLAG) {
        Flag_Clear(quest->flagAccepted);
    }
    if (quest->flagStep1 != NO_QUEST_FLAG) {
        Flag_Clear(quest->flagStep1);
    }
    if (quest->flagStep2 != NO_QUEST_FLAG) {
        Flag_Clear(quest->flagStep2);
    }
    if (quest->flagStep3 != NO_QUEST_FLAG) {
        Flag_Clear(quest->flagStep3);
    }
    if (quest->flagDone != NO_QUEST_FLAG) {
        Flag_Clear(quest->flagDone);
    }
    if (quest->keyItems != 0) {
        for (i = 0; quest->keyItems[i] != -1; i++) {
            Bag_AddItems(quest->keyItems[i], -1);
        }
    }
    if (quest->clearFlags != 0) {
        for (i = 0; quest->clearFlags[i] != -1; i++) {
            Flag_Clear(quest->clearFlags[i]);
        }
    }
}

/* 0x021FAB4C the player gives the running quest up: everything is as before it */
void Quest_Cancel(void)
{
    s32 number = Quest_GetRunning();
    Quest *quest;

    if (number == NO_QUEST) {
        return;
    }
    quest = Quest_Get(number);
    if (quest->destination != NO_DESTINATION) {
        Flag_Clear(quest->destination + FLAG_DESTINATION_OPEN);
    }
    WayBlocks_Restore();
    Quest_ClearProgress(number);
    Digimon_ClearFlagsById(QuestClient_Get(), DIGIMON_QUEST_CLIENT);
    QuestClient_Clear();
    Quest_SetRunning(NO_QUEST);
}

/* 0x021FABAC the running quest is done: its destination stays open, no quest runs */
void Quest_Finish(void)
{
    Quest *quest;

    if (Quest_GetRunning() == NO_QUEST) {
        return;
    }
    quest = Quest_Get(Quest_GetRunning());
    if (quest->destination != NO_DESTINATION) {
        Flag_Set(quest->destination + FLAG_DESTINATION_STAYS);
    }
    Flag_Set(quest->flagDone);
    WayBlocks_KeepOfQuest();
    WayBlocks_Restore();
    Digimon_ClearFlagsById(QuestClient_Get(), DIGIMON_QUEST_CLIENT);
    QuestClient_Clear();
    Quest_SetRunning(NO_QUEST);
}

/* 0x021FAC14 has the running quest come to its last step, so that the quest screen gives the reward? */
s32 Quest_IsRewardDue(void)
{
    Quest *quest;

    if (Quest_GetRunning() == NO_QUEST) {
        return 0;
    }
    quest = Quest_Get(Quest_GetRunning());
    if (Flag_Test(quest->flagStep3) != 0 && Flag_Test(quest->flagDone) == 0) {
        return 1;
    }
    return 0;
}

/* 0x021FAC64 keeps the number of the running quest in the save and for the scripts */
void Quest_SetRunning(s16 number)
{
    gSaveData.questId = number;
    Script_SetVar(SCRIPT_VAR_QUEST, number);
}

/* 0x021FAC88 the number of the running quest, NO_QUEST */
s32 Quest_GetRunning(void)
{
    return gSaveData.questId;
}

/* 0x021FAC98 how many quests are done; only those of the first five kinds count */
s32 Quest_CountDone(void)
{
    s32 i;
    s32 count = 0;

    for (i = 0; i < QUEST_COUNT; i++) {
        Quest *quest = Quest_Get(i);
        if ((u8)quest->kind <= QUEST_KINDS_COUNTED - 1 && Flag_Test(quest->flagDone) != 0) {
            count++;
        }
    }
    return count;
}

/* 0x021FACDC how many of them there are */
s32 Quest_CountAll(void)
{
    s32 i;
    s32 count = 0;

    for (i = 0; i < QUEST_COUNT; i++) {
        Quest *quest = Quest_Get(i);
        if ((u8)quest->kind <= QUEST_KINDS_COUNTED - 1) {
            count++;
        }
    }
    return count;
}

/* ---- the menu on the sub screen ---- */

/* 0x021FAD10 opens it with one of the pages QUEST_PAGE_; it takes no input before QuestMenu_Activate */
void QuestMenu_Open(s32 page, s32 kind, s32 palette, s32 spritePalette)
{
    QuestMenuTask *task;

    if (Menu_IsOpen(MENU_QUEST_MENU) != 0) {
        return;
    }
    task = Task_Create(QuestMenu_Task, 0x116);
    sQuestTasks[QUEST_TASK_MENU] = Task_GetId(task);
    task->state = MENU_STATE_LOAD;
    task->wait = 0;
    task->page = page;
    task->kind = kind;
    task->palette = palette;
    task->spritePalette = spritePalette;
    Menu_SetOpen(MENU_QUEST_MENU);
}

/* 0x021FAD84 its task: opens the window, waits for a choice on each page and asks before a quest is taken or cancelled */
void QuestMenu_Task(void)
{
    QuestMenuTask *task;
    s32 value;  /* what the state just needs: the place of the bar, the running quest, its kind, an answer */
    u16 *question;
    u16 *yes;
    u16 *no;
    s32 i;
    s32 y;

    task = Task_GetCurrent();
    if (ChoiceBox_GetAnswer() == ANSWER_WAITING) {
        return;
    }
    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case MENU_STATE_LOAD:
        task->top = 0;
        task->row = 0;
        task->flags = 0;
        TextFile_BeginNothing();
        task->graphic = WindowGraphic_LoadSub(GRAPHIC_QUEST_WINDOW, NEW_TILES, task->palette);
        Font_LoadSub(FONT_DG, -1, task->palette + 3);
        Font_LoadSub(FONT_00, -1, task->palette + 3);
        Font_LoadSub(FONT_B00, -1, task->palette + 4);
        task->count = QuestMenu_CollectQuests(task->quests, task->clients, task->kind);
        task->state++;
        break;
    case MENU_STATE_OPEN: {
        WindowDesc desc = sQuestMenuWindow;
        desc.flags = WINDOW_SUB;
        desc.graphic = task->graphic;
        task->window = Window_Open(&desc);
        Window_AddSprite(IMAGE_QUEST_BUTTONS, OFF_SCREEN, OFF_SCREEN, task->spritePalette, 0, 10, 1, 0,
                         task->window, MENU_SPRITE_TAKE);
        Window_AddSprite(IMAGE_QUEST_BUTTONS, OFF_SCREEN, OFF_SCREEN, task->spritePalette, 0, 10, 1, 0,
                         task->window, MENU_SPRITE_CANCEL);
        Window_AddSprite(IMAGE_CONFIRM, OFF_SCREEN, OFF_SCREEN, (u16)(task->spritePalette + 3), 0, 10, 1, 0,
                         task->window, MENU_SPRITE_OK);
        Window_AddSprite(IMAGE_BACK, OFF_SCREEN, OFF_SCREEN, (u16)(task->spritePalette + 3), 0, 10, 1, 0,
                         task->window, MENU_SPRITE_BACK);
        Window_AddSprite(IMAGE_SWITCH, OFF_SCREEN, OFF_SCREEN, (u16)(task->spritePalette + 3), 0, 10, 1, 0,
                         task->window, MENU_SPRITE_TURN_PAGE);
        Window_AddSprite(IMAGE_QUEST_MARKS, OFF_SCREEN, OFF_SCREEN, (u16)(task->spritePalette + 4), 0, 10, 1, 0,
                         task->window, MENU_SPRITE_DONE);
        Window_AddSprite(IMAGE_QUEST_MARKS, OFF_SCREEN, OFF_SCREEN, (u16)(task->spritePalette + 4), 0, 10, 1, 0,
                         task->window, MENU_SPRITE_DONE + 1);
        Window_AddSprite(IMAGE_QUEST_MARKS, OFF_SCREEN, OFF_SCREEN, (u16)(task->spritePalette + 4), 0, 10, 1, 0,
                         task->window, MENU_SPRITE_DONE + 2);
        Window_AddSprite(IMAGE_QUEST_MARKS, OFF_SCREEN, OFF_SCREEN, (u16)(task->spritePalette + 4), 0, 10, 1, 0,
                         task->window, MENU_SPRITE_DIFFICULTY);
        Window_AddSprite(IMAGE_QUEST_MARKS, OFF_SCREEN, OFF_SCREEN, (u16)(task->spritePalette + 4), 0, 10, 1, 0,
                         task->window, MENU_SPRITE_DIFFICULTY + 1);
        Window_AddSprite(IMAGE_QUEST_MARKS, OFF_SCREEN, OFF_SCREEN, (u16)(task->spritePalette + 4), 0, 10, 1, 0,
                         task->window, MENU_SPRITE_DIFFICULTY + 2);
        Window_AddSprite(IMAGE_LIST_FRAME, OFF_SCREEN, OFF_SCREEN, (u16)(task->spritePalette + 3), 0, 9, 1, 0,
                         task->window, MENU_SPRITE_FRAME_LEFT);
        Window_AddSprite(IMAGE_LIST_FRAME, OFF_SCREEN, OFF_SCREEN, (u16)(task->spritePalette + 3), 0, 9, 1, 2,
                         task->window, MENU_SPRITE_FRAME_RIGHT);
        Window_AddSprite(IMAGE_QUEST_KIND, OFF_SCREEN, OFF_SCREEN, (u16)(task->spritePalette + 5), 0, 10, 1, 0,
                         task->window, MENU_SPRITE_KIND);
        Window_AddSprite(IMAGE_SCROLL_KNOB, OFF_SCREEN, OFF_SCREEN, (u16)(task->spritePalette + 6), 0, 10, 1, 0,
                         task->window, MENU_SPRITE_BAR);
        task->state++;
        break;
    }
    case MENU_STATE_DRAW:
        QuestMenu_DrawPage(task->window, task->page, task->top, task->row, task->quests, task->kind, task->clients);
        task->state = MENU_STATE_READY;
        break;
    case MENU_STATE_READY:
        break;
    case MENU_STATE_START_INPUT:
        task->answer = -1;
        task->choice = -1;
        switch (task->page) {
        case QUEST_PAGE_RUNNING:
            task->cursor = Cursor_Create(0, 0, QuestMenu_UpdateRunning);
            Cursor_AddSprite(Window_GetSprite(task->window, MENU_SPRITE_BACK), SPOT_PEN_ONLY, task->cursor);
            Cursor_AddSprite(Window_GetSprite(task->window, MENU_SPRITE_TURN_PAGE), SPOT_PEN_ONLY, task->cursor);
            break;
        case QUEST_PAGE_CHOICE:
            task->cursor = Cursor_Create(CURSOR_NO_WRAP, 2, QuestMenu_UpdateChoice);
            Cursor_AddSprite(Window_GetSprite(task->window, MENU_SPRITE_OK), SPOT_PEN_ONLY, task->cursor);
            Cursor_AddSprite(Window_GetSprite(task->window, MENU_SPRITE_BACK), SPOT_PEN_ONLY, task->cursor);
            Cursor_AddSprite(Window_GetSprite(task->window, MENU_SPRITE_TAKE), 0, task->cursor);
            if (Quest_GetRunning() != NO_QUEST) {
                Cursor_AddSprite(Window_GetSprite(task->window, MENU_SPRITE_CANCEL), 0, task->cursor);
            }
            task->row = 0;
            break;
        case QUEST_PAGE_LIST:
            if (task->count > VISIBLE_QUESTS) {
                task->flags |= QUEST_MENU_SCROLLS;
            } else {
                task->flags &= ~QUEST_MENU_SCROLLS;
            }
            Window_Get(task->window);
            value = task->top * BAR_HEIGHT / (task->count - VISIBLE_QUESTS) + BAR_TOP;
            task->barGoal = value;
            task->barY = value;
            task->cursor = Cursor_Create(CURSOR_NO_WRAP | CURSOR_SILENT, 3, QuestMenu_UpdateList);
            Cursor_AddSprite(Window_GetSprite(task->window, MENU_SPRITE_OK), SPOT_PEN_ONLY, task->cursor);
            Cursor_AddSprite(Window_GetSprite(task->window, MENU_SPRITE_BACK), SPOT_PEN_ONLY, task->cursor);
            Cursor_AddSprite(Window_GetSprite(task->window, MENU_SPRITE_TURN_PAGE), SPOT_PEN_ONLY, task->cursor);
            for (i = 0, y = LIST_TOP; i < VISIBLE_QUESTS && task->quests[task->top + i] != NO_QUEST; i++) {
                Cursor_AddRect(8, y, 224, LIST_LINE_HEIGHT, 0, task->cursor);
                y += LIST_LINE_HEIGHT;
            }
            task->infoPage = QUEST_INFO_STEPS;
            QuestInfo_SetPage(QUEST_INFO_STEPS, task->quests[task->top + task->row]);
            task->cursorX = 16;
            task->cursorY = task->row * LIST_LINE_HEIGHT + LIST_TOP;
            Window_SetSpritePosition(task->window, MENU_SPRITE_FRAME_LEFT, task->cursorX, task->cursorY);
            Window_SetSpritePosition(task->window, MENU_SPRITE_FRAME_RIGHT, task->cursorX + FRAME_WIDTH, task->cursorY);
            break;
        }
        task->state++;
        break;
    case MENU_STATE_INPUT:
        if (task->choice == -1) {
            break;
        }
        Cursor_End(task->cursor);
        task->takesNew = 0;
        if (task->choice == ANSWER_CANCELLED) {
            if (task->page == QUEST_PAGE_LIST) {
                QuestMenu_SetPage(QUEST_PAGE_CHOICE);
                QuestInfo_SetPage(QUEST_INFO_KIND, Quest_GetRunning());
                task->state = MENU_STATE_START_INPUT;
                break;
            }
            task->answer = task->choice;
            task->state = MENU_STATE_LEFT;
            break;
        }
        switch (task->page) {
        case QUEST_PAGE_CHOICE:
            switch (task->choice) {
            case 0:
                QuestMenu_SetPage(QUEST_PAGE_LIST);
                task->state = MENU_STATE_START_INPUT;
                break;
            case 1:
                QuestMenu_DrawPage(task->window, QUEST_PAGE_EMPTY, 0, 0, 0, 0, 0);
                task->state = MENU_STATE_CANCEL;
                break;
            }
            Window_SetSpritePosition(task->window, MENU_SPRITE_TAKE, OFF_SCREEN, OFF_SCREEN);
            Window_SetSpritePosition(task->window, MENU_SPRITE_CANCEL, OFF_SCREEN, OFF_SCREEN);
            break;
        case QUEST_PAGE_LIST:
            QuestMenu_DrawPage(task->window, QUEST_PAGE_EMPTY, 0, 0, 0, 0, 0);
            task->state = MENU_STATE_TAKE;
            break;
        }
        break;
    case MENU_STATE_LEFT:
        break;
    case MENU_STATE_TAKE:
        value = Quest_GetRunning();
        if (value == NO_QUEST) {
            task->state = MENU_STATE_ASK_TAKE;
            break;
        }
        if (value == task->quests[task->choice]) {
            task->box = QuestScreen_ShowText(TEXT_THIS_IS_RUNNING,
                                             CHOICE_NO_CANCEL | CHOICE_SUB | CHOICE_SILENT | CHOICE_OTHER_SOUND);
            task->state = MENU_STATE_REDRAW;
            break;
        }
        task->box = QuestScreen_ShowText(TEXT_ALREADY_ON_QUEST, CHOICE_NO_CANCEL | CHOICE_SUB);
        task->state++;
        break;
    case MENU_STATE_TAKE_MUST_CANCEL:
        task->box = QuestScreen_ShowText(TEXT_MUST_CANCEL_FIRST, CHOICE_NO_CANCEL | CHOICE_SUB);
        task->state++;
        break;
    case MENU_STATE_TAKE_ASK_CANCEL:
        value = Quest_Get(Quest_GetRunning())->kind;
        if (value == QUEST_KIND_UNION || value == QUEST_KIND_UNION_2) {
            task->box = QuestScreen_ShowText(TEXT_UNION_STAYS,
                                             CHOICE_NO_CANCEL | CHOICE_SUB | CHOICE_SILENT | CHOICE_OTHER_SOUND);
            task->state = MENU_STATE_REDRAW;
            break;
        }
        TextInsert_SetText(0, TextFile_GetCopy(TEXT_FILE_QUEST_NAMES, Quest_GetRunning()));
        question = Text_GetByNumber(TEXT_ASK_CANCEL_CURRENT);
        yes = Text_GetByNumber(TEXT_YES);
        no = Text_GetByNumber(TEXT_NO);
        task->box = ChoiceBox_Open(CHOICE_NO_CANCEL | CHOICE_START_SECOND | CHOICE_SUB, question, yes, no, 10, 15, 7);
        task->state++;
        break;
    case MENU_STATE_TAKE_ANSWER_CANCEL:
        value = ChoiceBox_GetAnswer();
        if (value != ANSWER_YES) {
            if (value == ANSWER_NO) {
                task->state = MENU_STATE_REDRAW;
            }
            break;
        }
        task->takesNew = 1;
        task->state = MENU_STATE_ASK_SURE;
        break;
    case MENU_STATE_ASK_TAKE:
        question = Text_GetByNumber(TEXT_ASK_TAKE);
        yes = Text_GetByNumber(TEXT_TAKE_YES);
        no = Text_GetByNumber(TEXT_TAKE_NO);
        task->box = ChoiceBox_Open(CHOICE_NO_CANCEL | CHOICE_START_SECOND | CHOICE_SUB, question, yes, no, 10, 15, 7);
        task->state++;
        break;
    case MENU_STATE_ANSWER_TAKE:
        value = ChoiceBox_GetAnswer();
        if (value != ANSWER_YES) {
            if (value == ANSWER_NO) {
                task->state = MENU_STATE_REDRAW;
            }
            break;
        }
        task->state = MENU_STATE_BEGIN;
        break;
    case MENU_STATE_CANCEL:
        value = Quest_Get(Quest_GetRunning())->kind;
        if (value == QUEST_KIND_UNION || value == QUEST_KIND_UNION_2) {
            task->box = QuestScreen_ShowText(TEXT_UNION_STAYS,
                                             CHOICE_NO_CANCEL | CHOICE_SUB | CHOICE_SILENT | CHOICE_OTHER_SOUND);
            Sound_PlayEffect(SOUND_ERROR);
            task->state = MENU_STATE_REDRAW;
            break;
        }
        task->box = QuestScreen_ShowText(TEXT_CANCEL_RESETS, CHOICE_NO_CANCEL | CHOICE_SUB);
        task->state++;
        break;
    case MENU_STATE_ASK_CANCEL:
        TextInsert_SetText(0, TextFile_GetCopy(TEXT_FILE_QUEST_NAMES, Quest_GetRunning()));
        question = Text_GetByNumber(TEXT_ASK_CANCEL);
        yes = Text_GetByNumber(TEXT_YES);
        no = Text_GetByNumber(TEXT_NO);
        task->box = ChoiceBox_Open(CHOICE_NO_CANCEL | CHOICE_START_SECOND | CHOICE_SUB, question, yes, no, 10, 15, 7);
        task->state++;
        break;
    case MENU_STATE_ANSWER_CANCEL:
        value = ChoiceBox_GetAnswer();
        if (value != ANSWER_YES) {
            if (value == ANSWER_NO) {
                task->state = MENU_STATE_REDRAW;
            }
            break;
        }
        task->takesNew = 0;
        task->state = MENU_STATE_ASK_SURE;
        break;
    case MENU_STATE_REDRAW:
        QuestMenu_DrawPage(task->window, task->page, task->top, task->row, task->quests, task->kind, task->clients);
        task->state = MENU_STATE_START_INPUT;
        break;
    case MENU_STATE_BEGIN:
        Quest_Begin(task->quests[task->choice], task->clients[task->choice]);
        Flag_Set(FLAG_QUEST_TAKEN);
        Sound_PlayEffect(SOUND_QUEST_ACCEPTED);
        TextInsert_SetText(0, TextFile_GetCopy(TEXT_FILE_QUEST_NAMES, Quest_GetRunning()));
        task->box = QuestScreen_ShowText(task->takesNew != 0 ? TEXT_ACCEPTED_NEW : TEXT_ACCEPTED,
                                         CHOICE_NO_CANCEL | CHOICE_SUB | CHOICE_SILENT);
        task->state = MENU_STATE_REDRAW;
        break;
    case MENU_STATE_ASK_SURE:
        question = Text_GetByNumber(TEXT_ASK_SURE);
        yes = Text_GetByNumber(TEXT_YES);
        no = Text_GetByNumber(TEXT_NO);
        task->box = ChoiceBox_Open(CHOICE_NO_CANCEL | CHOICE_START_SECOND | CHOICE_SUB, question, yes, no, 10, 15, 7);
        task->state++;
        break;
    case MENU_STATE_ANSWER_SURE:
        value = ChoiceBox_GetAnswer();
        if (value != ANSWER_YES) {
            if (value == ANSWER_NO) {
                task->state = MENU_STATE_REDRAW;
            }
            break;
        }
        Quest_Cancel();
        Flag_Clear(FLAG_QUEST_TAKEN);
        Sound_PlayEffect(SOUND_QUEST_CANCELED);
        task->box = QuestScreen_ShowText(TEXT_CANCELED, CHOICE_NO_CANCEL | CHOICE_SUB | CHOICE_SILENT);
        if (task->takesNew != 0) {
            task->state = MENU_STATE_BEGIN;
        } else {
            task->state = MENU_STATE_REDRAW;
        }
        break;
    case MENU_STATE_CLOSE:
        QuestMenu_Close();
        break;
    }
}

/* 0x021FBD64 fills the list with the quests of a kind that are done or can be taken now, for each one the Digimon that asks for it,
 * drawn from all that could. Answers their number */
s32 QuestMenu_CollectQuests(s16 *quests, u32 *clients, s32 kind)
{
    s32 found[MAX_QUESTS_IN_LIST + 1];  /* Quest_FindClients writes up to MAX_DIGIMON ids: more than there is room for */
    s32 count;
    s32 i;
    s32 j;

    for (j = 0; j < MAX_QUESTS_IN_LIST + 1; j++) {
        quests[j] = NO_QUEST;
        clients[j] = 0;
    }
    count = 0;
    for (i = 0; i < QUEST_COUNT && count < MAX_QUESTS_IN_LIST; i++) {
        Quest *quest = Quest_Get(i);
        if (quest->kind == kind) {
            if (Flag_Test(quest->flagDone) != 0) {
                quests[count] = i;
                clients[count] = 0;
                count++;
            } else {
                s32 foundCount = Quest_FindClients(i, found);
                if (foundCount != 0) {
                    quests[count] = i;
                    clients[count] = found[Random_Below(foundCount)];
                    count++;
                }
            }
        }
    }
    return count;
}

/* 0x021FBE2C writes the ids of all Digimon that could ask for a quest and answers their number; 0 = the quest cannot be taken.
 * A client of the story has no id: its number - 0xffff stands there */
s32 Quest_FindClients(s32 number, s32 *clients)
{
    Quest *quest = Quest_Get(number);
    SaveData *save = &gSaveData;
    s32 count = 0;
    s32 i;

    if (quest->client >= FIRST_STORY_CLIENT && quest->client < FIRST_STORY_CLIENT + STORY_CLIENTS) {
        if (Flag_Test(quest->flagDone) == 0 &&
            Flag_Test(quest->neededFlagA) != 0 &&
            Flag_Test(quest->neededFlagB) != 0 &&
            Quest_OwnsEnough(quest->ownedKind, quest->ownedCount) != 0 &&
            save->highestLevel >= quest->neededLevel &&
            Quest_HasDoneEnough(quest->neededDone) != 0 &&
            Quest_CheckLink(quest->neededLink) != 0) {
            count++;
            *clients = quest->client + 0xffff0001u;
        }
    } else {
        for (i = 0; i < MAX_DIGIMON; i++) {
            DigimonData *digimon = Digimon_GetByIndex(i);
            if (Quest_CanBeClient(number, digimon) != 0) {
                clients[count] = digimon->id;
                count++;
            }
        }
    }
    return count;
}

/* 0x021FBF40 can this Digimon ask for this quest, and can the player take the quest? It has to be on a farm */
s32 Quest_CanBeClient(s32 number, DigimonData *digimon)
{
    s32 result = 0;
    SaveData *save = &gSaveData;
    Quest *quest = Quest_Get(number);

    if (digimon == 0 || digimon->id == 0) {
        return 0;
    }
    if ((digimon->flags & (DIGIMON_GUEST | DIGIMON_AWAY | DIGIMON_MATCHING_EGG)) == 0 &&
        Farm_FindByMember(digimon->id) != 0 &&
        Flag_Test(quest->flagDone) == 0 &&
        Flag_Test(quest->neededFlagA) != 0 &&
        Flag_Test(quest->neededFlagB) != 0 &&
        Quest_MatchesClient(quest->client, digimon) != 0 &&
        Quest_OwnsEnough(quest->ownedKind, quest->ownedCount) != 0 &&
        save->highestLevel >= quest->neededLevel &&
        Quest_HasDoneEnough(quest->neededDone) != 0 &&
        Quest_MatchesPersonality(quest->personalities, digimon) != 0 &&
        Quest_CheckLink(quest->neededLink) != 0) {
        result = 1;
    }
    return result;
}

/* 0x021FC034 has the player been connected with another one as QUEST_LINK_ asks? */
s32 Quest_CheckLink(s32 link)
{
    s32 result = 0;

    switch (link) {
    case QUEST_LINK_NONE:
        result = 1;
        break;
    case QUEST_LINK_ANY:
        if (Flag_Test(FLAG_LINKED_NEARBY) != 0 || Flag_Test(FLAG_LINKED_WIFI) != 0) {
            result = 1;
        }
        break;
    case QUEST_LINK_OTHER_VERSION:
        if (Flag_Test(FLAG_LINKED_OTHER_VERSION) != 0) {
            result = 1;
        }
        break;
    }
    return result;
}

/* 0x021FC0A0 are so many quests done? */
BOOL Quest_HasDoneEnough(s32 count)
{
    return Quest_CountDone() >= count;
}

/* 0x021FC0BC is the Digimon of this kind (ANY_DIGIMON, a species, KIND_)? */
s32 Quest_MatchesClient(s32 kind, DigimonData *digimon)
{
    if (kind == ANY_DIGIMON) {
        return 1;
    }
    if (kind < KIND_PERSONALITY) {
        return digimon->species == kind;
    }
    if (kind < KIND_FAMILY) {
        return digimon->personality == kind - KIND_PERSONALITY;
    }
    if (kind < KIND_STAGE) {
        return digimon->family == kind - KIND_FAMILY;
    }
    return digimon->stage == kind - KIND_STAGE;
}

/* 0x021FC15C does the player own so many Digimon of this kind, or none with OWNS_NONE? */
s32 Quest_OwnsEnough(s32 kind, s32 count)
{
    s32 owned;

    if (kind == ANY_DIGIMON) {
        owned = Digimon_CountOwned();
    } else if (kind < KIND_PERSONALITY) {
        owned = Digimon_CountSpecies(kind);
    } else if (kind < KIND_FAMILY) {
        owned = Digimon_CountPersonality(kind - KIND_PERSONALITY);
    } else if (kind < KIND_STAGE) {
        owned = Digimon_CountFamily(kind - KIND_FAMILY);
    } else {
        owned = Digimon_CountStage(kind - KIND_STAGE);
    }
    if (count == OWNS_NONE) {
        return owned == 0;
    }
    return owned >= count;
}

/* 0x021FC20C does the Digimon have one of these personalities? */
s32 Quest_MatchesPersonality(u32 personalities, DigimonData *digimon)
{
    if (((personalities & (1 << PERSONALITY_LAZY)) && digimon->personality == PERSONALITY_LAZY) ||
        ((personalities & (1 << PERSONALITY_ENERGETIC)) && digimon->personality == PERSONALITY_ENERGETIC) ||
        ((personalities & (1 << PERSONALITY_SCARED)) && digimon->personality == PERSONALITY_SCARED) ||
        ((personalities & (1 << PERSONALITY_WILD)) && digimon->personality == PERSONALITY_WILD) ||
        ((personalities & (1 << PERSONALITY_COOL)) && digimon->personality == PERSONALITY_COOL) ||
        ((personalities & (1 << PERSONALITY_PRISSY)) && digimon->personality == PERSONALITY_PRISSY) ||
        ((personalities & (1 << PERSONALITY_OBEDIENT)) && digimon->personality == PERSONALITY_OBEDIENT) ||
        ((personalities & (1 << PERSONALITY_GRACEFUL)) && digimon->personality == PERSONALITY_GRACEFUL)) {
        return 1;
    }
    return 0;
}

/* 0x021FC2BC input on the page with the running quest: B goes back, Y turns the page of the info window. The cursor calls this and the
 * next two in every frame */
void QuestMenu_UpdateRunning(void)
{
    QuestMenuTask *menu = Task_GetById(sQuestTasks[QUEST_TASK_MENU]);
    QuestInfoPage *info = Task_GetById(sQuestTasks[QUEST_TASK_INFO]);
    u32 pressed;
    s32 page;

    Window_Get(menu->window);
    Keys_Repeated();
    pressed = Keys_Pressed();
    page = info->page;
    if ((pressed & KEY_B) != 0 || Sprite_IsTapped(Window_GetSprite(menu->window, MENU_SPRITE_BACK)) != 0) {
        Sound_PlayEffect(SOUND_CANCEL);
        menu->choice = ANSWER_CANCELLED;
    } else if ((pressed & KEY_Y) != 0 ||
               Sprite_IsTapped(Window_GetSprite(menu->window, MENU_SPRITE_TURN_PAGE)) != 0) {
        if (page == QUEST_INFO_STEPS) {
            page = QUEST_INFO_REQUIREMENTS;
        } else {
            page = QUEST_INFO_STEPS;
        }
        Sound_PlayEffect(SOUND_TURN_PAGE);
    }
    if (page != info->page) {
        QuestInfo_SetPage(page, Quest_GetRunning());
    }
}

/* 0x021FC388 input on the page with the two choices. The places 0 and 1 of the cursor are the buttons for A and B */
void QuestMenu_UpdateChoice(s32 touched, s32 chosen)
{
    QuestMenuTask *menu;
    u32 pressed;

    Keys_Repeated();
    pressed = Keys_Pressed();
    menu = Task_GetById(sQuestTasks[QUEST_TASK_MENU]);
    if (menu->choice != -1) {
        return;
    }
    if ((pressed & KEY_A) != 0 || Sprite_IsTapped(Window_GetSprite(menu->window, MENU_SPRITE_OK)) != 0 ||
        (Touch_IsTapped() != 0 && touched > 1)) {
        Sound_PlayEffect(SOUND_CONFIRM);
        menu->choice = chosen - 2;
    } else if ((pressed & KEY_B) != 0 || Sprite_IsTapped(Window_GetSprite(menu->window, MENU_SPRITE_BACK)) != 0) {
        Sound_PlayEffect(SOUND_CANCEL);
        menu->choice = ANSWER_CANCELLED;
    }
    Window_SetSpriteAnim(menu->window, MENU_SPRITE_TAKE, BUTTON_TAKE);
    if (Quest_GetRunning() != NO_QUEST) {
        Window_SetSpriteAnim(menu->window, MENU_SPRITE_CANCEL, BUTTON_CANCEL);
    } else {
        Window_SetSpriteAnim(menu->window, MENU_SPRITE_CANCEL, BUTTON_CANCEL_GREY);
    }
    switch (chosen) {
    case 2:
        Window_SetSpriteAnim(menu->window, MENU_SPRITE_TAKE, BUTTON_TAKE_CHOSEN);
        break;
    case 3:
        Window_SetSpriteAnim(menu->window, MENU_SPRITE_CANCEL, BUTTON_CANCEL_CHOSEN);
        break;
    }
}

/* 0x021FC4B8 input on the page with the list: A takes a quest that is not done yet, B goes back, Y turns the page of the info window,
 * the directions and the pen (lines, scroll bar) move through the list. The places 0 to 2 of the cursor are the buttons */
void QuestMenu_UpdateList(s32 touched)
{
    QuestMenuTask *menu;
    s16 top;
    s16 row;
    s16 infoPage;
    u32 repeated;
    u32 pressed;
    s32 penX;
    s32 penY;
    s32 percent;

    menu = Task_GetById(sQuestTasks[QUEST_TASK_MENU]);
    top = menu->top;
    row = menu->row;
    infoPage = menu->infoPage;
    repeated = Keys_Repeated();
    pressed = Keys_Pressed();
    Window_Get(menu->window);

    if ((pressed & KEY_A) || Sprite_IsTapped(Window_GetSprite(menu->window, MENU_SPRITE_OK)) ||
        (Touch_IsTapped() && touched > 2)) {
        if (Flag_Test(Quest_Get(menu->quests[top + row])->flagDone)) {
            Sound_PlayEffect(SOUND_ERROR);
        } else {
            Sound_PlayEffect(SOUND_CONFIRM);
            menu->choice = menu->top + menu->row;
        }
    } else if ((pressed & KEY_B) || Sprite_IsTapped(Window_GetSprite(menu->window, MENU_SPRITE_BACK))) {
        Sound_PlayEffect(SOUND_CANCEL);
        menu->choice = ANSWER_CANCELLED;
    } else if ((pressed & KEY_Y) || Sprite_IsTapped(Window_GetSprite(menu->window, MENU_SPRITE_TURN_PAGE))) {
        if (infoPage == QUEST_INFO_STEPS) {
            infoPage = QUEST_INFO_REQUIREMENTS;
        } else {
            infoPage = QUEST_INFO_STEPS;
        }
    } else if (repeated & KEY_UP) {
        row--;
        if (row < 0) {
            top--;
            row = 0;
            if (top < 0) {
                top = 0;
            }
        }
    } else if (repeated & KEY_DOWN) {
        row++;
        if (!(menu->flags & QUEST_MENU_SCROLLS)) {
            if (row >= menu->count) {
                row = menu->count - 1;
            }
        } else if (row > VISIBLE_QUESTS - 1) {
            top++;
            row = VISIBLE_QUESTS - 1;
            if (top > menu->count - VISIBLE_QUESTS) {
                top = menu->count - VISIBLE_QUESTS;
            }
        }
    } else if (repeated & KEY_LEFT) {
        top -= 2;
        if (top < 0) {
            row = 0;
            top = 0;
        }
    } else if (repeated & KEY_RIGHT) {
        top += 2;
        if (!(menu->flags & QUEST_MENU_SCROLLS)) {
            top = 0;
            row = menu->count - 1;
        } else if (top > menu->count - VISIBLE_QUESTS) {
            top = menu->count - VISIBLE_QUESTS;
            row = VISIBLE_QUESTS - 1;
        }
    } else if (!Keys_Held() && touched > 2) {
        row = touched - 3;
    } else if (Touch_IsHeld() && (menu->flags & QUEST_MENU_SCROLLS)) {
        penX = Touch_GetX();
        penY = Touch_GetY();
        if (penX > BAR_X && penX < BAR_X + 16 && penY > BAR_TOP && penY < BAR_BOTTOM + 16) {
            percent = (penY - BAR_TOP) * 100 / BAR_HEIGHT;
            if (percent < 0) {
                percent = 0;
            }
            if (percent > 100) {
                percent = 100;
            }
            top = (menu->count - VISIBLE_QUESTS) * percent / 100;
        }
    }

    if (top != menu->top || row != menu->row || infoPage != menu->infoPage) {
        if (infoPage != menu->infoPage) {
            Sound_PlayEffect(SOUND_SORT);
        } else {
            Sound_PlayEffect(SOUND_CURSOR);
        }
        menu->top = top;
        menu->row = row;
        menu->infoPage = infoPage;
        menu->barGoal = top * BAR_HEIGHT / (menu->count - VISIBLE_QUESTS) + BAR_TOP;
        QuestMenu_DrawPage(menu->window, QUEST_PAGE_LIST, menu->top, menu->row, menu->quests, menu->kind, menu->clients);
        QuestInfo_SetPage(menu->infoPage, menu->quests[top + row]);
    }
    menu->cursorY += (menu->row * LIST_LINE_HEIGHT + LIST_TOP - menu->cursorY) / 2;
    Window_SetSpritePosition(menu->window, MENU_SPRITE_FRAME_LEFT, menu->cursorX, menu->cursorY);
    Window_SetSpritePosition(menu->window, MENU_SPRITE_FRAME_RIGHT, menu->cursorX + FRAME_WIDTH, menu->cursorY);
    if (menu->flags & QUEST_MENU_SCROLLS) {
        menu->barY += (menu->barGoal - menu->barY) / 2 + (menu->barGoal - menu->barY) % 2;
        if (menu->barY < BAR_TOP) {
            menu->barY = BAR_TOP;
        }
        if (menu->barY > BAR_BOTTOM) {
            menu->barY = BAR_BOTTOM;
        }
        Window_SetSpritePosition(menu->window, MENU_SPRITE_BAR, BAR_X, menu->barY);
    }
}

/* 0x021FC908 clears the window and draws a page. row and kind are not used */
void QuestMenu_DrawPage(u8 window, s32 page, s32 top, s32 row, s16 *quests, s32 kind, u32 *clients)
{
    Rect16 headArea = sQuestListHeadArea;
    Rect16 listArea = sQuestListArea;
    s16 running = Quest_GetRunning();
    s32 i;

    Window_Get(window);
    Window_FillText(window, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Window_FillFrame(window, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    for (i = 0; i < MENU_SPRITES; i++) {
        Window_SetSpritePosition(window, i, OFF_SCREEN, OFF_SCREEN);
    }
    switch (page) {
    case QUEST_PAGE_RUNNING:
        QuestMenu_DrawRunning(window, running);
        Window_SetSpritePosition(window, MENU_SPRITE_BACK, 16, 192);
        Window_SetSpritePosition(window, MENU_SPRITE_TURN_PAGE, 178, 160);
        return;
    case QUEST_PAGE_CHOICE:
        Window_DrawFrameGraphic(window, WINDOW_OWN_GRAPHIC, headArea, 0, 1);
        Window_DrawText(window, 1, 3, 30, 2, Text_GetByNumber(TEXT_CHOOSE_MENU), 0,
                        FONT_00, DRAW_WHITE | DRAW_CENTERED);
        Window_SetSpritePosition(window, MENU_SPRITE_OK, 56, 192);
        Window_SetSpritePosition(window, MENU_SPRITE_BACK, 16, 192);
        Window_SetSpritePosition(window, MENU_SPRITE_TAKE, 128, 72);
        Window_SetSpriteAnim(window, MENU_SPRITE_TAKE, BUTTON_TAKE_CHOSEN);
        Window_SetSpritePosition(window, MENU_SPRITE_CANCEL, 128, 102);
        if (running != NO_QUEST) {
            Window_SetSpriteAnim(window, MENU_SPRITE_CANCEL, BUTTON_CANCEL);
        } else {
            Window_SetSpriteAnim(window, MENU_SPRITE_CANCEL, BUTTON_CANCEL_GREY);
        }
        return;
    case QUEST_PAGE_LIST:
        Window_DrawFrameGraphic(window, WINDOW_OWN_GRAPHIC, listArea, 0, 0);
        Window_DrawText(window, 1, 1, 30, 4, Text_GetByNumber(TEXT_CHOOSE_QUEST), 0,
                        FONT_00, DRAW_WHITE | DRAW_CENTERED);
        Window_SetSpritePosition(window, MENU_SPRITE_OK, 56, 192);
        Window_SetSpritePosition(window, MENU_SPRITE_BACK, 16, 192);
        Window_SetSpritePosition(window, MENU_SPRITE_TURN_PAGE, 178, 160);
        QuestMenu_DrawList(window, top, quests, clients);
        return;
    case QUEST_PAGE_EMPTY:
        Window_Redraw(window);
    default:
        return;
    }
}

/* 0x021FCC40 the visible lines of the list: name of the Digimon that asks, name of the quest, done or running, difficulty */
void QuestMenu_DrawList(u8 window, s32 top, s16 *quests, u32 *clients)
{
    s32 i;

    for (i = 0; i < VISIBLE_QUESTS; i++) {
        Quest *quest;
        s32 *digimon;   /* DigimonData; [1] = species and the halfword behind it: the ROM loads the whole word */
        u16 *name;

        /* NO_QUEST; written like this because the ROM takes it from the constant of the test below */
        if (quests[top + i] == ((s32)0xffff0001 >> 16)) {
            return;
        }
        quest = Quest_Get(quests[top + i]);
        if (clients[top + i] < 0xffff0001) {
            digimon = Digimon_Find(clients[top + i]);
            if (digimon == 0) {
                name = Species_GetName(quest->client);
            } else {
                name = Species_GetName((s16)digimon[1]);
            }
        } else {
            name = Species_GetName((s16)(clients[top + i] + 0xffff));
        }
        Window_DrawText(window, 2, 7 + i * 4, 8, 2, name, 128 + i * 16, FONT_DG, DRAW_NORMAL);
        Window_DrawText(window, 11, 7 + i * 4, 16, 4, TextFile_GetCopy(TEXT_FILE_QUEST_NAMES, quests[top + i]),
                        176 + i * 64, FONT_00, DRAW_WHITE);
        if (Flag_Test(quest->flagDone) != 0) {
            Window_SetSpritePosition(window, i + MENU_SPRITE_DONE, 216, LIST_TOP + 16 + i * LIST_LINE_HEIGHT);
            Window_SetSpriteAnim(window, i + MENU_SPRITE_DONE, MARK_DONE);
        } else if (quests[top + i] == Quest_GetRunning()) {
            Window_SetSpritePosition(window, i + MENU_SPRITE_DONE, 216, LIST_TOP + 16 + i * LIST_LINE_HEIGHT);
            Window_SetSpriteAnim(window, i + MENU_SPRITE_DONE, MARK_RUNNING);
        }
        Window_SetSpritePosition(window, i + MENU_SPRITE_DIFFICULTY, 22, LIST_TOP + 24 + i * LIST_LINE_HEIGHT);
        Window_SetSpriteAnim(window, i + MENU_SPRITE_DIFFICULTY, quest->difficulty + MARK_DIFFICULTY);
    }
}

/* 0x021FCE20 from now on the menu takes input */
void QuestMenu_Activate(void)
{
    if (Menu_IsOpen(MENU_QUEST_MENU) != 0) {
        QuestMenuTask *task = Task_GetById(sQuestTasks[QUEST_TASK_MENU]);
        if (task->state == MENU_STATE_READY) {
            task->state = MENU_STATE_START_INPUT;
        }
    }
}

/* 0x021FCE58 ANSWER_CANCELLED when the player has gone back or there is no menu, else -1 */
s32 QuestMenu_GetAnswer(void)
{
    if (Menu_IsOpen(MENU_QUEST_MENU) == 0) {
        return ANSWER_CANCELLED;
    }
    return ((QuestMenuTask *)Task_GetById(sQuestTasks[QUEST_TASK_MENU]))->answer;
}

/* 0x021FCE8C closes the menu */
void QuestMenu_Close(void)
{
    QuestMenuTask *task;
    s16 page;

    if (Menu_IsOpen(MENU_QUEST_MENU) == 0) {
        return;
    }
    task = Task_GetById(sQuestTasks[QUEST_TASK_MENU]);
    page = task->page;
    if (page != QUEST_PAGE_RUNNING && page != QUEST_PAGE_CHOICE && page == QUEST_PAGE_LIST) {
        Cursor_End(task->cursor);
    }
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_00);
    Font_ReleaseSub(FONT_B00);
    Window_Close(task->window);
    Graphic_Release(task->graphic);
    Task_End(task);
    TextFile_EndNothing();
    sQuestTasks[QUEST_TASK_MENU] = 0;
    Menu_SetClosed(MENU_QUEST_MENU);
}

/* 0x021FCF20 changes the page of the menu, QUEST_PAGE_ */
void QuestMenu_SetPage(s32 page)
{
    QuestMenuTask *task;

    if (Menu_IsOpen(MENU_QUEST_MENU) == 0) {
        return;
    }
    task = Task_GetById(sQuestTasks[QUEST_TASK_MENU]);
    task->page = page;
    QuestMenu_DrawPage(task->window, task->page, task->top, task->row, task->quests, task->kind, task->clients);
}

/* ---- the info window on the main screen ---- */

/* 0x021FCF8C opens it with one of the pages QUEST_INFO_, or changes the page if it is open */
void QuestInfo_Open(s32 page, s32 number, s32 palette, s32 spritePalette, s32 kind)
{
    QuestInfoTask *task;

    if (Menu_IsOpen(MENU_QUEST_INFO) != 0) {
        QuestInfo_SetPage(page, number);
        return;
    }
    task = Task_Create(QuestInfo_Task, 0x116);
    sQuestTasks[QUEST_TASK_INFO] = Task_GetId(task);
    task->state = INFO_STATE_LOAD;
    task->wait = 0;
    task->page = page;
    task->quest = number;
    task->palette = palette;
    task->spritePalette = spritePalette;
    task->kind = kind;
    Menu_SetOpen(MENU_QUEST_INFO);
}

/* 0x021FD018 its task */
void QuestInfo_Task(void)
{
    QuestInfoTask *task = Task_GetCurrent();
    s32 state;

    if (task->wait != 0) {
        task->wait--;
        return;
    }
    state = task->state;
    switch (state) {
    case INFO_STATE_LOAD:
        TextFile_BeginNothing();
        task->graphic = WindowGraphic_LoadMain(GRAPHIC_QUEST_WINDOW, NEW_TILES, task->palette);
        Font_LoadMain(FONT_DG, -1, (s8)(task->palette + 3));
        Font_LoadMain(FONT_00, -1, (s8)(task->palette + 3));
        Font_LoadMain(FONT_B00, -1, (s8)(task->palette + 4));
        task->state++;
        break;
    case INFO_STATE_OPEN: {
        WindowDesc desc = sQuestInfoWindow;
        s32 i;
        desc.graphic = task->graphic;
        task->window = Window_Open(&desc);
        Window_AddSprite(IMAGE_QUEST_KIND, OFF_SCREEN, OFF_SCREEN, task->spritePalette, 0, 0, 0, 0,
                         task->window, INFO_SPRITE_KIND);
        Window_AddSprite(IMAGE_TITLE_QUESTS, OFF_SCREEN, OFF_SCREEN, (u16)(task->spritePalette + 1), 0, 0, 0, 0,
                         task->window, INFO_SPRITE_TITLE);
        for (i = 0; i < VISIBLE_STEPS; i++) {
            Window_AddSprite(IMAGE_QUEST_MARKS, OFF_SCREEN, OFF_SCREEN, (u16)(task->spritePalette + 2), 0, 0, 0, 0,
                             task->window, (s8)(i + INFO_SPRITE_STEP));
        }
        task->state++;
        break;
    }
    case INFO_STATE_DRAW:
        QuestInfo_Draw(task->window, task->quest, task->page, task->kind);
        task->state = INFO_STATE_READY;
        break;
    case INFO_STATE_READY:
        break;
    case INFO_STATE_CLOSE:
        QuestInfo_Close();
        break;
    }
}

/* 0x021FD288 clears the window and draws a page, QUEST_INFO_ */
void QuestInfo_Draw(u8 window, s16 number, u16 page, s16 kind)
{
    s32 i;

    Window_Get(window);
    Window_FillText(window, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Window_FillFrame(window, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Window_SetSpritePosition(window, INFO_SPRITE_KIND, OFF_SCREEN, OFF_SCREEN);
    Window_SetSpritePosition(window, INFO_SPRITE_TITLE, OFF_SCREEN, OFF_SCREEN);
    for (i = 0; i < VISIBLE_STEPS; i++) {
        Window_SetSpritePosition(window, i + INFO_SPRITE_STEP, OFF_SCREEN, OFF_SCREEN);
    }
    switch (page) {
    case QUEST_INFO_KIND:
        QuestInfo_DrawKind(window, kind);
        break;
    case QUEST_INFO_STEPS:
        QuestInfo_DrawSteps(window, number);
        break;
    case QUEST_INFO_REQUIREMENTS:
        QuestInfo_DrawRequirements(window, number);
        break;
    }
    Window_Redraw(window);
}

/* 0x021FD390 the page of the menu with the running quest: its name and kind, percent of the quests done, Tamer Points */
void QuestMenu_DrawRunning(u8 window, s16 number)
{
    u16 text[16];
    Quest *quest;

    Window_FillText(window, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    quest = Quest_Get(number);
    Window_DrawFrameGraphic(window, WINDOW_OWN_GRAPHIC, sQuestRunningScreenArea, 0, 0);
    if (number != NO_QUEST) {
        Window_DrawText(window, 8, 7, 20, 2, TextFile_GetCopy(TEXT_FILE_QUEST_NAMES, number), 0,
                        FONT_B00, DRAW_WHITE | DRAW_CENTERED);
        Window_SetSpritePosition(window, MENU_SPRITE_KIND, 48, 64);
        Window_SetSpriteAnim(window, MENU_SPRITE_KIND, sQuestKindAnims[quest->kind]);
    } else {
        Window_DrawText(window, 6, 6, 20, 4, Text_GetByNumber(TEXT_NO_QUEST), 0,
                        FONT_B00, DRAW_WHITE | DRAW_CENTERED);
    }
    Quest_WritePercentDone(text);
    Window_DrawText(window, 22, 14, 6, 2, text, 88, FONT_B00, DRAW_WHITE | DRAW_RIGHT | DRAW_FIXED_WIDTH);
    Quest_WriteTamerPoints(text);
    Window_DrawText(window, 19, 17, 8, 2, text, 100, FONT_B00, DRAW_WHITE | DRAW_RIGHT | DRAW_FIXED_WIDTH);
}

/* 0x021FD564 the page of the info window with the kind of the quests, percent done and Tamer Points */
void QuestInfo_DrawKind(u8 window, s32 kind)
{
    u16 text[32];

    Window_FillText(window, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Window_DrawFrameGraphic(window, WINDOW_OWN_GRAPHIC, sQuestInfoScreenArea, 0, 0);
    Window_DrawText(window, 8, 7, 20, 2, Text_GetByNumber(kind + TEXT_FIRST_KIND), 0,
                    FONT_B00, DRAW_WHITE | DRAW_CENTERED);
    Window_SetSpritePosition(window, INFO_SPRITE_KIND, 48, 64);
    Window_SetSpriteAnim(window, INFO_SPRITE_KIND, sQuestKindAnims[kind]);
    Quest_WritePercentDone(text);
    Window_DrawText(window, 22, 14, 6, 2, text, 76, FONT_B00, DRAW_WHITE | DRAW_RIGHT | DRAW_FIXED_WIDTH);
    Quest_WriteTamerPoints(text);
    Window_DrawText(window, 19, 17, 8, 2, text, 88, FONT_B00, DRAW_WHITE | DRAW_RIGHT | DRAW_FIXED_WIDTH);
}

/* 0x021FD6E0 the page with the steps: the last four up to the part of the first open one, each with its mark; dashes without a quest */
void QuestInfo_DrawSteps(u8 window, s16 number)
{
    u16 dashes[256];
    Rect16 pageArea = sQuestStepsArea;
    Rect16 lineArea = sQuestStepLineArea;
    Quest *quest;
    QuestStep *steps;           /* without the const of Quest.steps: with it the bytes differ */
    s16 n;
    s32 part;
    s32 i;
    s16 y;

    for (i = 0; i < 20; i++) {
        dashes[i] = LETTER_MINUS;
    }
    dashes[i] = LETTER_END;

    Window_DrawFrameGraphic(window, WINDOW_OWN_GRAPHIC, pageArea, 0, 0);
    Window_SetSpritePosition(window, INFO_SPRITE_TITLE, 0, 0);
    if (number != NO_QUEST) {
        quest = Quest_Get(number);
        steps = (QuestStep *)quest->steps;
        for (n = 0; n < quest->stepCount; n++) {
            if (Flag_Test(steps[n].flag) == 0) {
                break;
            }
        }
        if (n < quest->stepCount) {
            part = steps[n].part;
        } else {
            part = steps[n - 1].part;
        }
        n = quest->stepCount - 1;
        while (steps[n].part > part) {
            n--;
        }
        for (i = VISIBLE_STEPS - 1; i >= 0; i--) {
            if (i <= n) {
                y = i * 4 + 7;
                Window_DrawFrameGraphic(window, WINDOW_OWN_GRAPHIC, lineArea, 4, y);
                Window_DrawText(window, 8, y, 19, 4, Text_GetByNumber(steps[n].text), (u16)(i * 76 + 80),
                                FONT_00, DRAW_WHITE);
                SetStepMark(window, i + INFO_SPRITE_STEP, Flag_Test(steps[n].flag), (i * 4 + 9) * 8);
                n--;
            }
        }
        Window_SetSpritePosition(window, INFO_SPRITE_KIND, 39, 41);
        Window_SetSpriteAnim(window, INFO_SPRITE_KIND, sQuestKindAnims[quest->kind]);
        Window_DrawText(window, 9, 1, 20, 4, TextFile_GetCopy(TEXT_FILE_QUEST_TITLES, number), 0,
                        FONT_00, DRAW_WHITE);
    } else {
        Window_DrawText(window, 9, 2, 20, 2, dashes, 0, FONT_00, DRAW_WHITE);
        for (i = 0; i < VISIBLE_STEPS; i++) {
            Window_DrawFrameGraphic(window, WINDOW_OWN_GRAPHIC, lineArea, 4, i * 4 + 7);
            Window_DrawText(window, 8, i * 4 + 8, 16, 2, dashes, i * 64 + 80, FONT_00, DRAW_WHITE);
        }
    }
}

/* 0x021FDB34 the page with the text that says how the quest comes about; dashes without a quest */
void QuestInfo_DrawRequirements(u8 window, s16 number)
{
    u16 dashes[256];
    s32 i;

    Window_SetSpritePosition(window, INFO_SPRITE_TITLE, 0, 0);
    Window_DrawFrameGraphic(window, WINDOW_OWN_GRAPHIC, sQuestRequirementsArea, 0, 0);
    Window_DrawFrameGraphic(window, WINDOW_OWN_GRAPHIC, sQuestTextFrameArea, 4, 7);
    Window_DrawText(window, 5, 6, 22, 2, Text_GetByNumber(TEXT_REQUIREMENTS), 0, FONT_B00, DRAW_WHITE | DRAW_CENTERED);
    if (number != NO_QUEST) {
        Window_DrawText(window, 9, 1, 20, 4, TextFile_GetCopy(TEXT_FILE_QUEST_TITLES, number), 44,
                        FONT_00, DRAW_WHITE);
        Window_DrawText(window, 6, 9, 20, 12, TextFile_GetCopy(TEXT_FILE_QUEST_REQUIREMENTS, number), 124,
                        FONT_B00, DRAW_WHITE);
        Window_SetSpritePosition(window, INFO_SPRITE_KIND, 39, 41);
        Window_SetSpriteAnim(window, INFO_SPRITE_KIND, sQuestKindAnims[gQuests[number].kind]);
    } else {
        for (i = 0; i < 40; i++) {
            dashes[i] = LETTER_MINUS;
        }
        dashes[i] = LETTER_END;
        Window_DrawText(window, 9, 2, 20, 2, dashes, 44, FONT_00, DRAW_WHITE);
        for (i = 0; i < 6; i++) {
            Window_DrawText(window, 6, 9 + i * 2, 20, 2, dashes, 84, FONT_00, DRAW_WHITE);
        }
    }
}

/* 0x021FDDB8 writes the Tamer Points and answers them; text may be 0 */
s32 Quest_WriteTamerPoints(u16 *text)
{
    s32 points = TamerPoints_Get();

    if (text != 0) {
        Text_FromNumber(points, 6, text, 0);
    }
    return points;
}

/* 0x021FDDE8 writes how many percent of the quests are done and answers it; text may be 0 */
s32 Quest_WritePercentDone(u16 *text)
{
    s32 done = Quest_CountDone();
    s32 percent = done * 100 / Quest_CountAll();

    if (text != 0) {
        Text_FromNumber(percent, 3, text, NUMBER_PERCENT);
    }
    return percent;
}

/* 0x021FDE30 another page or another quest in the info window */
void QuestInfo_SetPage(s32 page, s32 number)
{
    QuestInfoTask *task;

    if (Menu_IsOpen(MENU_QUEST_INFO) == 0) {
        return;
    }
    task = Task_GetById(sQuestTasks[QUEST_TASK_INFO]);
    ((QuestInfoPage *)task)->page = page;
    task->quest = number;
    QuestInfo_Draw(task->window, number, page, task->kind);
}

/* 0x021FDE88 closes the info window */
void QuestInfo_Close(void)
{
    QuestInfoTask *task;

    if (Menu_IsOpen(MENU_QUEST_INFO) == 0) {
        return;
    }
    task = Task_GetById(sQuestTasks[QUEST_TASK_INFO]);
    Window_Close(task->window);
    Graphic_Release(task->graphic);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_00);
    Font_ReleaseMain(FONT_B00);
    TextFile_EndNothing();
    Task_End(task);
    sQuestTasks[QUEST_TASK_INFO] = 0;
    Menu_SetClosed(MENU_QUEST_INFO);
}

/* ---- the screen around both ---- */

/* 0x021FDEFC opens the quest screen for one kind of quests (scripts), or QUEST_SCREEN_LOOK (main menu) */
void QuestScreen_Open(s16 kind)
{
    QuestScreenTask *task = Task_Create(QuestScreen_Task, 0x115);

    sQuestTasks[QUEST_TASK_SCREEN] = Task_GetId(task);
    task->state = SCREEN_STATE_OPEN;
    task->wait = 0;
    task->kind = kind;
    Menu_SetOpen(MENU_QUEST_SCREEN);
}

/* 0x021FDF48 its task: the background, menu and info window, and the reward if the running quest has come to its end */
void QuestScreen_Task(void)
{
    QuestScreenTask *task;
    Quest *quest;
    s32 graphics[6]; /* the files of the background, for one frame */
    s32 running;
    s32 result; /* is the item new?, then the number of quests done */
    s32 kind;
    s32 text;

    task = Task_GetCurrent();
    if (ChoiceBox_GetAnswer() == ANSWER_WAITING) {
        return;
    }
    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case SCREEN_STATE_OPEN:
        Screen_ClearMain();
        Screen_ClearSub();
        Palette_LockMain();
        Palette_LockSub();
        Screen_SetMode(0xf);
        Window_SetLayersMain(0, 1);
        Window_SetLayersSub(0, 1);
        Background_LoadForFrame(GRAPHIC_QUEST_BACK, graphics);
        task->tilesMain = Background_ShowMain(graphics, 3, 0xffff, 0, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0, 0);
        task->tilesSub = Background_ShowSub(graphics, 3, 0xffff, 0, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0, 0);
        task->effectMain = PaletteCycle_StartMain(10, 6, 6, 1, PALETTE_ENDLESS);
        task->effectSub = PaletteCycle_StartSub(10, 6, 6, 1, PALETTE_ENDLESS);
        if (task->kind == QUEST_SCREEN_LOOK) {
            task->state = SCREEN_STATE_LOOK_OPEN;
        } else {
            task->state = SCREEN_STATE_MENU_OPEN;
        }
        break;
    case SCREEN_STATE_LOOK_OPEN:
        running = Quest_GetRunning();
        kind = task->kind;
        QuestInfo_Open(QUEST_INFO_STEPS, running, 2, 0, kind);
        QuestMenu_Open(QUEST_PAGE_RUNNING, 0, 2, 0);
        task->state++;
        break;
    case SCREEN_STATE_LOOK_FADE_IN:
        Screen_FadeInMain(0, 0, 4);
        Screen_FadeInSub(0, 0, 4);
        task->state++;
        break;
    case SCREEN_STATE_LOOK_FADING:
        if (Palette_IsFadingMain(-1) != 0) {
            return;
        }
        if (Palette_IsFadingSub(-1) != 0) {
            return;
        }
        QuestMenu_Activate();
        task->state = SCREEN_STATE_LOOK;
        break;
    case SCREEN_STATE_LOOK:
        if (QuestMenu_GetAnswer() != -1) {
            task->state = SCREEN_STATE_FADE_OUT;
        }
        break;
    case SCREEN_STATE_MENU_OPEN:
        Flag_Clear(FLAG_QUEST_TAKEN);
        running = Quest_GetRunning();
        kind = task->kind;
        QuestInfo_Open(QUEST_INFO_KIND, running, 2, 0, kind);
        if (Quest_IsRewardDue() == 1) {
            QuestMenu_Open(QUEST_PAGE_EMPTY, 0, 2, 0);
        } else {
            QuestMenu_Open(QUEST_PAGE_CHOICE, task->kind, 2, 0);
        }
        task->state++;
        break;
    case SCREEN_STATE_MENU_FADE_IN:
        Screen_FadeInMain(0, 0, 4);
        Screen_FadeInSub(0, 0, 4);
        task->state++;
        break;
    case SCREEN_STATE_MENU_FADING:
        if (Palette_IsFadingMain(-1) != 0) {
            return;
        }
        if (Palette_IsFadingSub(-1) != 0) {
            return;
        }
        if (Quest_IsRewardDue() == 1) {
            QuestMenu_SetPage(QUEST_PAGE_EMPTY);
            Sound_PauseAll();
            task->state = SCREEN_STATE_REWARD;
        } else {
            QuestMenu_Activate();
            task->state = SCREEN_STATE_MENU;
        }
        break;
    case SCREEN_STATE_MENU:
        if (QuestMenu_GetAnswer() == ANSWER_CANCELLED) {
            task->state = SCREEN_STATE_FADE_OUT;
        }
        break;
    case SCREEN_STATE_REWARD:
        task->box = QuestScreen_ShowText(TEXT_QUEST_COMPLETE, CHOICE_NO_CANCEL | CHOICE_SUB | CHOICE_SILENT);
        Sound_PlayEffect(SOUND_QUEST_COMPLETE);
        task->state++;
        break;
    case SCREEN_STATE_REWARD_POINTS:
        running = Quest_GetRunning();
        quest = Quest_Get(running);
        TamerPoints_Add(quest->rewardPoints);
        TextInsert_SetNumberWithFlags(0, quest->rewardPoints, 5, 0);
        task->box = QuestScreen_ShowText(TEXT_REWARD_POINTS, CHOICE_NO_CANCEL | CHOICE_SUB | CHOICE_SILENT);
        Sound_PlayEffect(SOUND_REWARD);
        task->state++;
        break;
    case SCREEN_STATE_REWARD_MONEY:
        running = Quest_GetRunning();
        quest = Quest_Get(running);
        Money_Add(quest->rewardMoney);
        TextInsert_SetNumberWithFlags(2, quest->rewardMoney, 5, NUMBER_MONEY);
        task->box = QuestScreen_ShowText(TEXT_REWARD_MONEY, CHOICE_NO_CANCEL | CHOICE_SUB | CHOICE_SILENT);
        Sound_PlayEffect(SOUND_REWARD);
        task->state++;
        break;
    case SCREEN_STATE_REWARD_ITEM:
        running = Quest_GetRunning();
        quest = Quest_Get(running);
        result = Bag_AddItems(quest->rewardItem, 1);
        TextInsert_SetText(1, Item_GetName(quest->rewardItem));
        task->box = QuestScreen_ShowText(TEXT_REWARD_ITEM, CHOICE_NO_CANCEL | CHOICE_SUB | CHOICE_SILENT);
        Sound_PlayEffect(SOUND_REWARD);
        if (result != 0) {
            Script_SetNewItem(quest->rewardItem);
        }
        task->state++;
        break;
    case SCREEN_STATE_FINISH:
        Quest_Finish();
        result = Quest_CountDone();
        if (result == Quest_CountAll()) {
            Flag_Set(FLAG_ALL_QUESTS_DONE);
            Sound_PlayEffect(SOUND_ALL_DONE);
            text = TEXT_ALL_DONE;
        } else {
            Sound_PlayEffect(SOUND_WELL_DONE);
            text = TEXT_WELL_DONE;
        }
        task->box = QuestScreen_ShowText(text, CHOICE_NO_CANCEL | CHOICE_SUB | CHOICE_SILENT);
        task->state++;
        break;
    case SCREEN_STATE_REWARD_END:
        Sound_ResumeAll();
        task->state = SCREEN_STATE_FADE_OUT;
        break;
    case SCREEN_STATE_FADE_OUT:
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        task->state++;
        break;
    case SCREEN_STATE_CLOSE:
        if (Palette_IsFadingMain(-1) != 0) {
            return;
        }
        if (Palette_IsFadingSub(-1) != 0) {
            return;
        }
        QuestInfo_Close();
        QuestMenu_Close();
        QuestScreen_Close();
        break;
    default:
        break;
    }
}

/* 0x021FE5F8 a box with a text and no question; flags: CHOICE_. Answers the id of the box */
s32 QuestScreen_ShowText(s32 text, u16 flags)
{
    u16 *copy = Text_GetByNumber(text);

    return ChoiceBox_Open(flags, copy, 0, 0, 10, 15, 7);
}

/* 0x021FE644 is the quest screen there? The callers wait until it is not */
BOOL QuestScreen_IsOpen(void)
{
    return Menu_IsOpen(MENU_QUEST_SCREEN) != 0;
}

/* 0x021FE660 closes the quest screen */
void QuestScreen_Close(void)
{
    QuestScreenTask *task = Task_GetById(sQuestTasks[QUEST_TASK_SCREEN]);

    PaletteEffect_EndMain(task->effectMain);
    PaletteEffect_EndSub(task->effectSub);
    Video_FreeTilesMain(3, task->tilesMain);
    Video_FreeTilesSub(3, task->tilesSub);
    Task_End(task);
    Screen_ClearMain();
    Screen_ClearSub();
    sQuestTasks[QUEST_TASK_SCREEN] = 0;
    Menu_SetClosed(MENU_QUEST_SCREEN);
}

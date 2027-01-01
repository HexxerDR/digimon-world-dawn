/* arm9 0x020EB2F8-0x020EDB48, 25 functions: the screen that moves Digimon between the party, the farms and the DigiBank. The
 * player chooses a Digimon in the DigimonList and then "Move", "See Stats" or "Delete Data". For "Move" a second list opens: a
 * free place there takes the Digimon, another Digimon changes places with it. The TargetPanel on the main screen shows both
 * places. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* MoveDigimonTask.state */
enum {
    STATE_START = 0,
    STATE_WAIT_A_FRAME = 1,
    STATE_WAIT_FADE_IN = 2,             /* also the way back to the list */
    STATE_LIST = 3,
    STATE_OPEN_LIST = 10,

    STATE_MENU_COMES = 100,
    STATE_MENU_WAIT = 101,
    STATE_MENU = 102,
    STATE_MENU_GOES = 103,
    STATE_MENU_CHOSEN = 104,

    STATE_DELETE = 200,
    STATE_DELETE_ASK_1 = 201,           /* three questions one after the other */
    STATE_DELETE_ANSWER_1 = 202,
    STATE_DELETE_ASK_2 = 203,
    STATE_DELETE_ANSWER_2 = 204,
    STATE_DELETE_ASK_3 = 205,
    STATE_DELETE_ANSWER_3 = 206,
    STATE_DELETE_SAY = 207,
    STATE_DELETE_SAID = 208,
    STATE_DELETE_DO = 209,
    STATE_DELETE_WAIT_LIST = 210,
    STATE_DELETE_REFUSE = 220,
    STATE_DELETE_REFUSED = 221,

    STATE_STATS_FADE_OUT = 300,
    STATE_STATS_LEAVE = 301,
    STATE_STATS_OPEN = 302,
    STATE_STATS = 303,
    STATE_STATS_BACK = 304,

    STATE_CHOSEN_REFUSE = 400,
    STATE_CHOSEN_REFUSED = 401,

    STATE_LIST_FADE_OUT = 500,
    STATE_LIST_CLOSE = 501,
    STATE_LIST_CLOSED = 502,

    STATE_TARGET_OPEN = 600,
    STATE_TARGET_OPEN_PANEL = 601,
    STATE_TARGET_WAIT_FADE_IN = 602,    /* also the way back to the second list */
    STATE_TARGET_LIST = 603,
    STATE_TARGET_CHECK = 604,
    STATE_TARGET_REFUSE = 700,
    STATE_TARGET_REFUSED = 701,

    STATE_TARGET_FADE_OUT = 800,
    STATE_TARGET_CLOSE = 801,
    STATE_TARGET_CLOSED = 802,

    STATE_MOVE_ASK = 900,
    STATE_MOVE_ANSWER = 901,
    STATE_MOVE_ASK_EQUIPMENT = 903,
    STATE_MOVE_ANSWER_EQUIPMENT = 904,
    STATE_MOVE_SAY = 905,
    STATE_MOVE_SAID = 906,
    STATE_MOVE_DO = 907,

    STATE_EXCHANGE_ASK = 1000,
    STATE_EXCHANGE_ANSWER = 1001,
    STATE_EXCHANGE_ASK_EQUIPMENT = 1002,
    STATE_EXCHANGE_ANSWER_EQUIPMENT = 1003,
    STATE_EXCHANGE_SAY_1 = 1004,        /* where the chosen Digimon is now */
    STATE_EXCHANGE_SAID_1 = 1005,
    STATE_EXCHANGE_SAY_2 = 1006,        /* and the other one */
    STATE_EXCHANGE_SAID_2 = 1007,
    STATE_EXCHANGE_DO = 1008,

    STATE_TREE_FADE_IN = 1200,
    STATE_TREE_OPEN = 1201,
    STATE_TREE = 1202,
    STATE_TREE_WAIT_FADE_OUT = 1203,

    STATE_END = 10000,
    STATE_END_WAIT_LIST = 10001
};

/* rows of the menu */
enum {
    MENU_MOVE = 0,              /* or "Family Tree" */
    MENU_STATS = 1,
    MENU_DELETE = 2,            /* or "End Training" */
    MENU_BACK = 3,
    MENU_COUNT = 4
};

/* what the player does in the menu, bits */
enum {
    DO_CHOOSE = 1,
    DO_BACK = 2
};

/* gMoveDigimonCursorSprites */
enum {
    CURSOR_LEFT = 0,
    CURSOR_RIGHT = 1,
    CURSOR_COUNT = 2
};

/* answers of MoveDigimon_GetPlace */
enum {
    PLACE_NONE = -1,            /* there is no Digimon */
    PLACE_FARM = 0,             /* 0 to 3: the number of the farm */
    PLACE_PARTY = 4,
    PLACE_BANK = 5
};

/* MoveDigimonTask.deleteKind: which of the gMoveDigimonDeleteTexts */
enum {
    DELETE_DIGIMON = 0,
    DELETE_END_TRAINING = 1,
    DELETE_EGG = 2,
    DELETE_KINDS = 3
};

/* numbers of gSystemTexts */
enum {
    TEXT_FAMILY_TREE = 0x15e,
    TEXT_MOVE = 0x15f,
    TEXT_SEE_STATS = 0x160,
    TEXT_DELETE_DATA = 0x161,
    TEXT_END_TRAINING = 0x162,
    TEXT_BACK = 0x163,

    TEXT_IN_PARTY_ALREADY = 0x165,
    TEXT_ON_FARM_ALREADY = 0x166,
    TEXT_IN_BANK_ALREADY = 0x167,
    TEXT_ASK_TO_PARTY = 0x168,
    TEXT_ASK_TO_FARM = 0x169,
    TEXT_ASK_TO_BANK = 0x16a,
    TEXT_NOW_IN_PARTY = 0x16b,
    TEXT_NOW_ON_FARM = 0x16c,
    TEXT_NOW_IN_BANK = 0x16d,
    TEXT_ASK_EXCHANGE = 0x16e,
    TEXT_ASK_EQUIPMENT = 0x16f,         /* it loses its equipment outside the party */
    TEXT_LAST_OF_PARTY = 0x170,
    TEXT_LAST_NOT_ERASED = 0x171,
    TEXT_QUEST_NOT_ERASED = 0x172,
    TEXT_QUEST_NOT_MOVED = 0x173,
    TEXT_AWAY_NOT_MOVED = 0x174,
    TEXT_GUEST_NOT_IN_PARTY = 0x175,
    TEXT_EGG_NOT_IN_PARTY = 0x176,

    TEXT_ASK_DELETE = 0x177,            /* two more questions and the result follow, the same for the next two */
    TEXT_ASK_END_TRAINING = 0x17b,
    TEXT_ASK_DELETE_EGG = 0x17f,
    TEXTS_OF_DELETE = 4
};

enum {
    INSERT_DIGIMON = 0,         /* TextInsert_SetText */
    INSERT_OTHER_DIGIMON = 1,
    INSERT_FARM = 2,

    NO_TEXT = -1,

    MENU_Y = 8,                 /* tiles */
    MENU_X_HIDDEN = 33,
    MENU_X = 16,
    CURSOR_Y = 72,              /* pixels */
    ROW_HEIGHT = 16,

    TASK_PRIORITY = 0x110,
    GRAPHIC_MENU = 0x9f,
    PICTURE_BACKGROUND = 0x80,
    LIST_PALETTE = 7,
    MENU_PALETTE = 12,
    DIALOG_PALETTE = 13,
    DIALOG_PRIORITY = 14
};

/* ---- types ---- */

/* the task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 mode;                   /* 0x1c: MOVE_DIGIMON_... */
    s32 state;                  /* 0x20: STATE_ */
    DigimonData *digimon;       /* 0x24: all Digimon */
    SaveFarm *farms;            /* 0x28 */
    SaveItem *goods;            /* 0x2c: farm goods, only for the list */
    s32 sprites;                /* 0x30: SpriteGroup of the cursors, -1 = none */
    s8 graphic;                 /* 0x34: slot of the menu's graphic */
    u8 menuWindow;              /* 0x35 */
    u8 pad36[2];
    s32 menuRow;                /* 0x38: MENU_ */
    s32 mainCycle;              /* 0x3c: palette cycle of the background, -1 = none */
    s32 subCycle;               /* 0x40 */
    DigimonData *chosen;        /* 0x44: the Digimon of the first list */
    DigimonData *target;        /* 0x48: that of the second one, 0 = a free place */
    DigimonListState list;      /* 0x4c: how the first list opens */
    DigimonListState targetList;    /* 0x60: the second one; its page is the place to move to */
    u16 textId;                 /* 0x74: the refusal or result to show next */
    u8 pad76[2];
    s32 deleteKind;             /* 0x78: DELETE_ */
} MoveDigimonTask;

/* the texts of the menu and the box of the next row */
typedef struct {
    u16 texts[MENU_COUNT];
    Box8 box;
} MenuLayout;

/* the texts for one way to delete */
typedef struct {
    u16 texts[TEXTS_OF_DELETE];
} DeleteTexts;

/* ---- the functions of this file ---- */

void *MoveDigimon_GetTask(void);
s32 MoveDigimon_GetPlace(MoveDigimonTask *task, DigimonData *digimon);
void MoveDigimon_LoadBackground(MoveDigimonTask *task);
void MoveDigimon_FreeBackground(MoveDigimonTask *task);
void MoveDigimon_DrawMenu(MoveDigimonTask *task);
void MoveDigimon_LoadFonts(void);
void MoveDigimon_ReleaseFonts(void);
void MoveDigimon_SetUp(MoveDigimonTask *task);
void MoveDigimon_Free(MoveDigimonTask *task);
void MoveDigimon_Init(MoveDigimonTask *task);
void MoveDigimon_OnEnd(void);
void MoveDigimon_Task(void);
s32 MoveDigimon_CheckChosen(MoveDigimonTask *task);
s32 MoveDigimon_CheckTarget(MoveDigimonTask *task);
s32 MoveDigimon_IsSamePlace(MoveDigimonTask *task);
BOOL MoveDigimon_IsAnyAway(MoveDigimonTask *task);
BOOL MoveDigimon_IsAnyQuestClient(MoveDigimonTask *task);
s32 MoveDigimon_IsGuestForParty(MoveDigimonTask *task);
s32 MoveDigimon_IsEggForParty(MoveDigimonTask *task);
s32 MoveDigimon_IsLastOfParty(MoveDigimonTask *task);
void MoveDigimon_Delete(MoveDigimonTask *task);
void MoveDigimon_Move(MoveDigimonTask *task);
void MoveDigimon_Exchange(MoveDigimonTask *task);

/* ---- tables and variables ---- */

/* The menu of four rows. (The compiler puts tables of one size in its own order.) */
/* 0x0211CD88 text of the first row, in the window */
const Box8 gMoveDigimonTextBox = { 2, 1, 10, 2 };
/* 0x0211CD84 the first row for the pen, on the screen */
const Box8 gMoveDigimonTouchRow = { 17, 9, 11, 2 };
/* 0x0211CD94 the part of the graphic behind the menu */
const Rect16 gMoveDigimonMenuFrame = { 19, 2, 13, 10 };
/* 0x0211CD8C */
const u16 gMoveDigimonMenuTexts[MENU_COUNT] = { TEXT_MOVE, TEXT_SEE_STATS, TEXT_DELETE_DATA, TEXT_BACK };

/* 0x02130808 three questions and the result, for each DELETE_ */
DeleteTexts gMoveDigimonDeleteTexts[DELETE_KINDS] = {
    { { TEXT_ASK_DELETE, TEXT_ASK_DELETE + 1, TEXT_ASK_DELETE + 2, TEXT_ASK_DELETE + 3 } },
    { { TEXT_ASK_END_TRAINING, TEXT_ASK_END_TRAINING + 1, TEXT_ASK_END_TRAINING + 2, TEXT_ASK_END_TRAINING + 3 } },
    { { TEXT_ASK_DELETE_EGG, TEXT_ASK_DELETE_EGG + 1, TEXT_ASK_DELETE_EGG + 2, TEXT_ASK_DELETE_EGG + 3 } },
};

/* 0x02130820 */
SpriteEntry gMoveDigimonCursorSprites[CURSOR_COUNT] = {
    { 351, 144, 72, 13, 0, 0, 0, 0, -1, 0 },
    { 351, 216, 72, 13, 0, 0, 0, 2, -1, 0 },
};

/* 0x021FA8E8 number of the task, 0 = closed */
u32 gMoveDigimonTask;

/* ---- functions ---- */

/* 0x020EB2F8 the task of the screen, 0 = closed */
void *MoveDigimon_GetTask(void)
{
    u32 id = gMoveDigimonTask;

    if (id != 0) {
        return Task_GetById(id);
    }
    return 0;
}

/* 0x020EB31C where a Digimon is: PLACE_ */
s32 MoveDigimon_GetPlace(MoveDigimonTask *task, DigimonData *digimon)
{
    s32 place;

    if (digimon == 0) {
        return PLACE_NONE;
    }
    if (Party_Find(digimon->id) != -1) {
        return PLACE_PARTY;
    }
    place = Farm_FindIndexByMember(digimon->id, task->farms);
    if (place < 0) {
        place = PLACE_BANK;
    }
    return place;
}

/* 0x020EB360 opens the screen for these Digimon, farms and farm goods. mode: MOVE_DIGIMON_MOVE, or MOVE_DIGIMON_FAMILY_TREE for
 * the first row "Family Tree" */
void MoveDigimon_Open(void *digimon, void *farms, void *goods, s32 mode)
{
    MoveDigimonTask *task = Task_Create(MoveDigimon_Task, TASK_PRIORITY);

    task->onEnd = MoveDigimon_OnEnd;
    task->mode = mode;
    task->digimon = digimon;
    task->farms = farms;
    task->goods = goods;
    task->graphic = task->sprites = -1;
    task->menuWindow = NO_WINDOW;
    task->menuRow = 0;
    task->mainCycle = task->subCycle = -1;
    task->chosen = 0;
    task->target = 0;
    MoveDigimon_Init(task);
    gMoveDigimonTask = Task_GetId(task);
}

/* 0x020EB3EC is the screen closed? */
s32 MoveDigimon_IsClosed(void)
{
    return gMoveDigimonTask == 0;
}

/* 0x020EB408 the background picture of both screens and its moving colours */
void MoveDigimon_LoadBackground(MoveDigimonTask *task)
{
    ScreenPicture_LoadFull(SCREEN_MAIN, 3, PICTURE_BACKGROUND, 0);
    if (task->mainCycle < 0) {
        task->mainCycle = Screen_StartPaletteCycle(SCREEN_MAIN, 0, 2, 15, 6);
    }
    ScreenPicture_LoadFull(SCREEN_SUB, 3, PICTURE_BACKGROUND, 0);
    if (task->subCycle < 0) {
        task->subCycle = Screen_StartPaletteCycle(SCREEN_SUB, 0, 2, 15, 6);
    }
}

/* 0x020EB4A0 the opposite */
void MoveDigimon_FreeBackground(MoveDigimonTask *task)
{
    if (task->mainCycle >= 0) {
        Screen_StopPaletteCycle(SCREEN_MAIN, task->mainCycle);
        task->mainCycle = -1;
    }
    ScreenPicture_Free(SCREEN_MAIN, 3);
    if (task->subCycle >= 0) {
        Screen_StopPaletteCycle(SCREEN_SUB, task->subCycle);
        task->subCycle = -1;
    }
    ScreenPicture_Free(SCREEN_SUB, 3);
}

/* 0x020EB4FC writes the four rows of the menu. For a Digimon in Wireless Training the third row is "End Training". */
void MoveDigimon_DrawMenu(MoveDigimonTask *task)
{
    s32 i;
    u16 tile;
    MenuLayout menu;

    tile = 0;
    menu.box = gMoveDigimonTextBox;
    menu.texts[0] = gMoveDigimonMenuTexts[0];
    menu.texts[1] = gMoveDigimonMenuTexts[1];
    menu.texts[2] = gMoveDigimonMenuTexts[2];
    menu.texts[3] = gMoveDigimonMenuTexts[3];
    Window_DrawTextGraphic(task->menuWindow, task->graphic, gMoveDigimonMenuFrame, 0, 0);
    if (task->mode == MOVE_DIGIMON_FAMILY_TREE) {
        menu.texts[MENU_MOVE] = TEXT_FAMILY_TREE;
    }
    if (Digimon_GetFlags(DigimonList_GetDigimon()) & (DIGIMON_GUEST | DIGIMON_AWAY)) {
        menu.texts[MENU_DELETE] = TEXT_END_TRAINING;
    }
    for (i = 0; i < MENU_COUNT; i++) {
        Window_DrawTextColored(task->menuWindow, menu.box.x, menu.box.y, menu.box.w, menu.box.h,
                               Text_GetSystemText(menu.texts[i]), tile, MENU_PALETTE, 3, FONT_00, DRAW_NORMAL);
        tile += menu.box.w * menu.box.h;
        menu.box.y += menu.box.h;
    }
}

/* 0x020EB640 loads the fonts of the screen */
void MoveDigimon_LoadFonts(void)
{
    Font_LoadMain(FONT_S, -1, 31);
    Font_LoadMain(FONT_S2, -1, 15);
    Font_LoadMain(FONT_DG, -1, 15);
    Font_LoadMain(FONT_00, -1, 15);
    Font_LoadSub(FONT_S, -1, 15);
    Font_LoadSub(FONT_S2, -1, 15);
    Font_LoadSub(FONT_DG, -1, 15);
    Font_LoadSub(FONT_00, -1, 15);
}

/* 0x020EB6C8 releases the same fonts */
void MoveDigimon_ReleaseFonts(void)
{
    Font_ReleaseMain(FONT_S);
    Font_ReleaseMain(FONT_S2);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_00);
    Font_ReleaseSub(FONT_S);
    Font_ReleaseSub(FONT_S2);
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_00);
}

/* 0x020EB710 screens, fonts, characters (for the panels of the main screen), and the menu, which waits beside the screen */
void MoveDigimon_SetUp(MoveDigimonTask *task)
{
    WindowDesc desc;
    volatile u16 *powerControl = (volatile u16 *)REG_POWCNT_ADDR;

    Screen_ClearMain();
    Screen_ClearSub();
    Screen_SetMode(4);
    Screen_SetMode(5);
    *powerControl |= 0x8000;        /* the main screen is the upper one */
    Window_SetLayersMain(0, 1);
    Window_SetLayersSub(0, 1);
    MoveDigimon_LoadFonts();
    Character_StartSizedMain(0x100);
    task->sprites = SpriteGroup_Create(gMoveDigimonCursorSprites, CURSOR_COUNT, 0, GROUP_SCREEN_SUB);
    SpriteGroup_Hide(task->sprites, CURSOR_LEFT);
    SpriteGroup_Hide(task->sprites, CURSOR_RIGHT);
    task->graphic = WindowGraphic_LoadTextLayerSub(GRAPHIC_MENU, NEW_TILES, MENU_PALETTE);
    desc.flags = WINDOW_SUB | WINDOW_NO_FRAME | WINDOW_GRAPHIC_AS_TEXT;
    desc.x = MENU_X_HIDDEN;
    desc.y = MENU_Y;
    desc.graphic = task->graphic;
    desc.graphicX = 19;
    desc.graphicY = 2;
    desc.width = 13;
    desc.height = 10;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = 80;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->menuWindow = Window_Open(&desc);
    task->menuRow = 0;
}

/* 0x020EB830 the opposite of MoveDigimon_SetUp and MoveDigimon_LoadBackground */
void MoveDigimon_Free(MoveDigimonTask *task)
{
    if (task->sprites >= 0) {
        SpriteGroup_Delete(task->sprites);
        task->sprites = -1;
    }
    if (task->menuWindow != NO_WINDOW) {
        Window_Close(task->menuWindow);
        task->menuWindow = NO_WINDOW;
    }
    if (task->graphic >= 0) {
        WindowGraphic_Release(task->graphic);
        task->graphic = -1;
    }
    MoveDigimon_FreeBackground(task);
    Character_StopMain();
    MoveDigimon_ReleaseFonts();
}

/* 0x020EB894 the first list begins with all Digimon, in the order of their places */
void MoveDigimon_Init(MoveDigimonTask *task)
{
    task->state = STATE_START;
    task->list.pages = DIGIMON_LIST_EVERY_PAGE;
    task->list.page = DIGIMON_LIST_ALL;
    task->list.sort = DIGIMON_LIST_BY_PLACE;
    task->list.cursor = 0;
    task->list.top = 0;
    task->list.row = 0;
}

/* 0x020EB8BC end function of the task */
void MoveDigimon_OnEnd(void)
{
    Task_GetCurrent();
    gMoveDigimonTask = 0;
}

/* 0x020EB8D8 run function of the task */
void MoveDigimon_Task(void)
{
    MoveDigimonTask *task;
    s32 row;
    s32 action;                 /* DO_ */
    s32 touchedRow;
    u16 x;
    s32 answer;                 /* of a list, a question or a check */
    u16 textId;

    task = MoveDigimon_GetTask();
    switch (task->state) {
    case STATE_START:
        MoveDigimon_SetUp(task);
        MoveDigimon_LoadBackground(task);
        /* and on: the list */
    case STATE_OPEN_LIST:
        DigimonList_OpenFor(task->digimon, task->farms, task->goods, task->list, LIST_PALETTE, LIST_PALETTE, 0);
        DigimonList_SetMode(DIGIMON_LIST_PAUSED);
        DigimonInfo_OpenByIdMain(0, 1, 0);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = STATE_WAIT_A_FRAME;
        return;
    case STATE_WAIT_A_FRAME:
        task->state = STATE_WAIT_FADE_IN;
        return;
    case STATE_WAIT_FADE_IN:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        DigimonList_SetMode(DIGIMON_LIST_ACTIVE);
        task->state = STATE_LIST;
        return;
    case STATE_LIST:
        answer = DigimonList_GetAnswer();
        if (answer == DIGIMON_LIST_NOTHING) {
            return;
        }
        if (answer == DIGIMON_LIST_BACK) {
            DigimonList_SetMode(DIGIMON_LIST_PAUSED);
            Screen_FadeOut(SCREEN_MAIN, 0, 4);
            Screen_FadeOut(SCREEN_SUB, 0, 4);
            task->state = STATE_END;
            return;
        }
        if (answer != DIGIMON_LIST_CHOSEN) {
            return;
        }
        Sound_PlayEffect(SOUND_CONFIRM);
        MoveDigimon_DrawMenu(task);
        Window_MoveTo(task->menuWindow, MENU_X_HIDDEN, MENU_Y);
        task->state = STATE_MENU_COMES;
        return;
    case STATE_MENU_COMES:
        DigimonList_SetMode(DIGIMON_LIST_PAUSED);
        Window_SlideTo(task->menuWindow, MENU_X, MENU_Y, 4, 4);
        task->state = STATE_MENU_WAIT;
        return;
    case STATE_MENU_WAIT:
        if (Window_IsMoving(task->menuWindow) == 1) {
            return;
        }
        task->menuRow = 0;
        SpriteGroup_Show(task->sprites, CURSOR_LEFT);
        SpriteGroup_Show(task->sprites, CURSOR_RIGHT);
        SpriteGroup_MoveY(task->sprites, CURSOR_LEFT, task->menuRow * ROW_HEIGHT + CURSOR_Y, MOVE_AT_ONCE);
        SpriteGroup_MoveY(task->sprites, CURSOR_RIGHT, task->menuRow * ROW_HEIGHT + CURSOR_Y, MOVE_AT_ONCE);
        task->state = STATE_MENU;
        return;
    case STATE_MENU:
        row = task->menuRow;
        action = 0;
        if (Touch_IsHeld() != 0) {
            x = Touch_GetX();
            touchedRow = Rows_FindAt(gMoveDigimonTouchRow, MENU_COUNT, x, Touch_GetY());
            if (Touch_IsPressed() != 0 && touchedRow == task->menuRow) {
                action |= DO_CHOOSE;
            }
            if (action == 0 && touchedRow >= 0 && touchedRow < MENU_COUNT) {
                row = touchedRow;
            }
        } else {
            if (Keys_RepeatedUntilEnd(KEY_UP, task->menuRow == 0) != 0) {
                row = (row + MENU_COUNT - 1) % MENU_COUNT;
            }
            if (Keys_RepeatedUntilEnd(KEY_DOWN, task->menuRow == MENU_COUNT - 1) != 0) {
                row = (row + MENU_COUNT + 1) % MENU_COUNT;
            }
            if (Keys_Pressed() & KEY_A) {
                action |= DO_CHOOSE;
            }
            if (Keys_Pressed() & KEY_B) {
                action |= DO_BACK;
            }
        }
        if (action & DO_CHOOSE) {
            Sound_PlayEffect(SOUND_CONFIRM);
            task->state = STATE_MENU_GOES;
            return;
        }
        if (action & DO_BACK) {
            Sound_PlayEffect(SOUND_CANCEL);
            task->menuRow = MENU_BACK;
            task->state = STATE_MENU_GOES;
            return;
        }
        if (row == task->menuRow) {
            return;
        }
        SpriteGroup_MoveY(task->sprites, CURSOR_LEFT, row * ROW_HEIGHT + CURSOR_Y, MOVE_HALFWAY);
        SpriteGroup_MoveY(task->sprites, CURSOR_RIGHT, row * ROW_HEIGHT + CURSOR_Y, MOVE_HALFWAY);
        Sound_PlayEffect(SOUND_CURSOR);
        task->menuRow = row;
        return;
    case STATE_MENU_GOES:
        Window_MoveTo(task->menuWindow, MENU_X_HIDDEN, MENU_Y);
        SpriteGroup_Hide(task->sprites, CURSOR_LEFT);
        SpriteGroup_Hide(task->sprites, CURSOR_RIGHT);
        task->state = STATE_MENU_CHOSEN;
        return;
    case STATE_MENU_CHOSEN:
        if (Window_IsMoving(task->menuWindow) == 1) {
            return;
        }
        if (task->menuRow == MENU_MOVE) {
            task->chosen = DigimonList_GetDigimon();
            task->target = 0;
            if (task->chosen != 0) {
                TextInsert_SetText(INSERT_DIGIMON, Digimon_GetNameOrNone(task->chosen));
            }
            DigimonList_GetState(&task->list);
            if (task->mode != MOVE_DIGIMON_FAMILY_TREE) {
                answer = MoveDigimon_CheckChosen(task);
                if (answer >= 0) {
                    task->textId = answer;
                    task->state = STATE_CHOSEN_REFUSE;
                    return;
                }
            }
            task->state = STATE_LIST_FADE_OUT;
            return;
        } else if (task->menuRow == MENU_STATS) {
            task->state = STATE_STATS_FADE_OUT;
            return;
        } else if (task->menuRow == MENU_DELETE) {
            task->chosen = DigimonList_GetDigimon();
            task->target = 0;
            if (task->chosen != 0) {
                TextInsert_SetText(INSERT_DIGIMON, Digimon_GetNameOrNone(task->chosen));
            }
            DigimonList_GetState(&task->list);
            task->state = STATE_DELETE;
            return;
        } else if (task->menuRow == MENU_BACK) {
            task->state = STATE_WAIT_FADE_IN;
        }
        return;
    case STATE_END:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        DigimonList_Close();
        task->state = STATE_END_WAIT_LIST;
        return;
    case STATE_END_WAIT_LIST:
        if (DigimonList_IsClosed() == 0) {
            return;
        }
        DigimonInfo_CloseMain();
        MoveDigimon_Free(task);
        Task_EndById(gMoveDigimonTask);
        return;
    case STATE_DELETE:
        if (MoveDigimon_IsAnyQuestClient(task) != 0) {
            task->textId = TEXT_QUEST_NOT_ERASED;
            task->state = STATE_DELETE_REFUSE;
            return;
        }
        if (MoveDigimon_IsLastOfParty(task) != 0) {
            task->textId = TEXT_LAST_NOT_ERASED;
            task->state = STATE_DELETE_REFUSE;
            return;
        }
        if (Digimon_GetFlags(task->chosen) & (DIGIMON_GUEST | DIGIMON_AWAY)) {
            task->deleteKind = DELETE_END_TRAINING;
        } else if (Digimon_GetFlags(task->chosen) & DIGIMON_MATCHING_EGG) {
            task->deleteKind = DELETE_EGG;
        } else {
            task->deleteKind = DELETE_DIGIMON;
        }
        task->state = STATE_DELETE_ASK_1;
        return;
    case STATE_DELETE_ASK_1:
        Dialog_OpenSystemText(gMoveDigimonDeleteTexts[task->deleteKind].texts[0], ANSWER_NO, 0, DIALOG_PALETTE,
                              DIALOG_PRIORITY, 0);
        task->state = STATE_DELETE_ANSWER_1;
        return;
    case STATE_DELETE_ANSWER_1:
        if (Dialog_IsWindowMoving() == 1) {
            return;
        }
        answer = Dialog_GetAnswer();
        if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            answer = ANSWER_NO;
        }
        if (answer == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        if (answer == ANSWER_YES) {
            task->state = STATE_DELETE_ASK_2;
            return;
        }
        task->state = STATE_WAIT_FADE_IN;
        return;
    case STATE_DELETE_ASK_2:
        Dialog_OpenSystemText(gMoveDigimonDeleteTexts[task->deleteKind].texts[1], ANSWER_NO, 0, DIALOG_PALETTE,
                              DIALOG_PRIORITY, 0);
        task->state = STATE_DELETE_ANSWER_2;
        return;
    case STATE_DELETE_ANSWER_2:
        if (Dialog_IsWindowMoving() == 1) {
            return;
        }
        answer = Dialog_GetAnswer();
        if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            answer = ANSWER_NO;
        }
        if (answer == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        if (answer == ANSWER_YES) {
            task->state = STATE_DELETE_ASK_3;
            return;
        }
        task->state = STATE_WAIT_FADE_IN;
        return;
    case STATE_DELETE_ASK_3:
        Dialog_OpenSystemText(gMoveDigimonDeleteTexts[task->deleteKind].texts[2], ANSWER_NO, 0, DIALOG_PALETTE,
                              DIALOG_PRIORITY, 0);
        task->state = STATE_DELETE_ANSWER_3;
        return;
    case STATE_DELETE_ANSWER_3:
        if (Dialog_IsWindowMoving() == 1) {
            return;
        }
        answer = Dialog_GetAnswer();
        if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            answer = ANSWER_NO;
        }
        if (answer == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        if (answer == ANSWER_YES) {
            task->state = STATE_DELETE_SAY;
            return;
        }
        task->state = STATE_WAIT_FADE_IN;
        return;
    case STATE_DELETE_SAY:
        Dialog_OpenSystemText(gMoveDigimonDeleteTexts[task->deleteKind].texts[3], ANSWER_NO, 0, DIALOG_PALETTE,
                              DIALOG_PRIORITY, DIALOG_NO_QUESTION);
        task->state = STATE_DELETE_SAID;
        return;
    case STATE_DELETE_SAID:
        if (Dialog_IsWindowMoving() == 1 || Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_DELETE_DO;
        return;
    case STATE_DELETE_DO:
        MoveDigimon_Delete(task);
        DigimonList_Close();
        task->state = STATE_DELETE_WAIT_LIST;
        return;
    case STATE_DELETE_WAIT_LIST:
        if (DigimonList_IsClosed() == 0) {
            return;
        }
        task->list.cursor = 0;
        task->list.top = 0;
        task->list.row = 0;
        task->state = STATE_OPEN_LIST;
        return;
    case STATE_DELETE_REFUSE:
        Sound_PlayEffect(SOUND_ERROR);
        Dialog_OpenSystemText(task->textId, ANSWER_NO, 0, DIALOG_PALETTE, DIALOG_PRIORITY, DIALOG_NO_QUESTION);
        task->state = STATE_DELETE_REFUSED;
        return;
    case STATE_DELETE_REFUSED:
        if (Dialog_IsWindowMoving() == 1 || Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_WAIT_FADE_IN;
        return;
    case STATE_STATS_FADE_OUT:
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_STATS_LEAVE;
        return;
    case STATE_STATS_LEAVE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        task->chosen = DigimonList_GetDigimon();
        task->target = 0;
        DigimonList_GetState(&task->list);
        DigimonList_Close();
        DigimonInfo_CloseMain();
        MoveDigimon_Free(task);
        Screen_ClearMain();
        Screen_ClearSub();
        task->state = STATE_STATS_OPEN;
        return;
    case STATE_STATS_OPEN:
        if (DigimonList_IsClosed() == 0) {
            return;
        }
        Overlay_Load(OVERLAY_OV01);
        Overlay_Load(OVERLAY_OV07);
        DigimonStatus_Open(task->chosen);
        task->state = STATE_STATS;
        return;
    case STATE_STATS:
        if (DigimonStatus_IsClosed() == 0) {
            return;
        }
        Screen_ClearMain();
        Screen_ClearSub();
        Overlay_Load(OVERLAY_MAP);
        Overlay_Load(OVERLAY_OV06);
        Screen_SetMode(4);
        Screen_SetMode(5);
        reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;
        Window_SetLayersMain(0, 1);
        Window_SetLayersSub(0, 1);
        task->state = STATE_STATS_BACK;
        return;
    case STATE_STATS_BACK:
        task->state = STATE_START;
        return;
    case STATE_CHOSEN_REFUSE:
        Sound_PlayEffect(SOUND_ERROR);
        Dialog_OpenSystemText(task->textId, ANSWER_NO, 0, DIALOG_PALETTE, DIALOG_PRIORITY, DIALOG_NO_QUESTION);
        task->state = STATE_CHOSEN_REFUSED;
        return;
    case STATE_CHOSEN_REFUSED:
        if (Dialog_IsWindowMoving() == 1 || Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_WAIT_FADE_IN;
        return;
    case STATE_LIST_FADE_OUT:
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_LIST_CLOSE;
        return;
    case STATE_LIST_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        DigimonInfo_CloseMain();
        DigimonList_Close();
        task->state = STATE_LIST_CLOSED;
        return;
    case STATE_LIST_CLOSED:
        if (DigimonList_IsClosed() == 0) {
            return;
        }
        if (task->mode == MOVE_DIGIMON_FAMILY_TREE) {
            task->state = STATE_TREE_FADE_IN;
            return;
        }
        task->state = STATE_TARGET_OPEN;
        return;
    case STATE_TREE_FADE_IN:
        MoveDigimon_ReleaseFonts();
        Character_StartSub();
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = STATE_TREE_OPEN;
        return;
    case STATE_TREE_OPEN:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        FamilyTree_Open(task->chosen, 7, 7, 7, 7, 0);
        task->state = STATE_TREE;
        return;
    case STATE_TREE:
        if (FamilyTree_IsOpen() == 1) {
            return;
        }
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_TREE_WAIT_FADE_OUT;
        return;
    case STATE_TREE_WAIT_FADE_OUT:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Character_StopSub();
        MoveDigimon_LoadFonts();
        task->state = STATE_OPEN_LIST;
        return;
    case STATE_TARGET_FADE_OUT:
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_TARGET_CLOSE;
        return;
    case STATE_TARGET_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        TargetPanel_Close();
        DigimonList_Close();
        task->state = STATE_TARGET_CLOSED;
        return;
    case STATE_TARGET_CLOSED:
        if (DigimonList_IsClosed() == 0) {
            return;
        }
        if (TargetPanel_IsClosed() != 0) {
            task->state = STATE_OPEN_LIST;
        }
        return;
    case STATE_TARGET_OPEN:
        task->targetList.pages = DIGIMON_LIST_EVERY_PLACE;
        task->targetList.page = DIGIMON_LIST_PARTY;
        task->targetList.sort = DIGIMON_LIST_BY_PLACE;
        task->targetList.cursor = 0;
        task->targetList.top = 0;
        task->targetList.row = 0;
        task->targetList.marked = task->chosen;
        task->state = STATE_TARGET_OPEN_PANEL;
        switch (MoveDigimon_GetPlace(task, task->chosen)) {
        case PLACE_NONE:
        default:
            task->targetList.page = DIGIMON_LIST_PARTY;
            break;
        case PLACE_FARM:
            task->targetList.page = DIGIMON_LIST_FARM;
            break;
        case PLACE_FARM + 1:
            task->targetList.page = DIGIMON_LIST_FARM + 1;
            break;
        case PLACE_FARM + 2:
            task->targetList.page = DIGIMON_LIST_FARM + 2;
            break;
        case PLACE_FARM + 3:
            task->targetList.page = DIGIMON_LIST_FARM + 3;
            break;
        case PLACE_PARTY:
            task->targetList.page = DIGIMON_LIST_PARTY;
            break;
        case PLACE_BANK:
            task->targetList.page = DIGIMON_LIST_BANK;
            break;
        }
        DigimonList_OpenFor(task->digimon, task->farms, task->goods, task->targetList, LIST_PALETTE, LIST_PALETTE,
                            DIGIMON_LIST_NO_SORT | DIGIMON_LIST_FREE_PLACES);
        DigimonList_SetMode(DIGIMON_LIST_PAUSED);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = STATE_TARGET_OPEN_PANEL;
        return;
    case STATE_TARGET_OPEN_PANEL:
        TargetPanel_Open(task->chosen);
        task->state = STATE_TARGET_WAIT_FADE_IN;
        return;
    case STATE_TARGET_WAIT_FADE_IN:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        DigimonList_SetMode(DIGIMON_LIST_ACTIVE);
        task->state = STATE_TARGET_LIST;
        return;
    case STATE_TARGET_LIST:
        answer = DigimonList_GetAnswer();
        if (answer == DIGIMON_LIST_NOTHING) {
            return;
        }
        DigimonList_SetMode(DIGIMON_LIST_PAUSED);
        if (answer == DIGIMON_LIST_BACK) {
            Sound_PlayEffect(SOUND_CANCEL);
            task->state = STATE_TARGET_FADE_OUT;
            return;
        }
        if (answer != DIGIMON_LIST_CHOSEN) {
            return;
        }
        Sound_PlayEffect(SOUND_CONFIRM);
        task->target = DigimonList_GetDigimon();
        DigimonList_GetState(&task->targetList);
        if (task->target != 0) {
            TextInsert_SetText(INSERT_OTHER_DIGIMON, Digimon_GetNameOrNone(task->target));
        }
        task->state = STATE_TARGET_CHECK;
        return;
    case STATE_TARGET_CHECK:
        answer = MoveDigimon_CheckTarget(task);
        if (answer >= 0) {
            task->textId = answer;
            task->state = STATE_TARGET_REFUSE;
            return;
        }
        if (task->target == 0) {
            task->state = STATE_MOVE_ASK;
            return;
        }
        task->state = STATE_EXCHANGE_ASK;
        return;
    case STATE_TARGET_REFUSE:
        Sound_PlayEffect(SOUND_ERROR);
        Dialog_OpenSystemText(task->textId, ANSWER_NO, 0, DIALOG_PALETTE, DIALOG_PRIORITY, DIALOG_NO_QUESTION);
        task->state = STATE_TARGET_REFUSED;
        return;
    case STATE_TARGET_REFUSED:
        if (Dialog_IsWindowMoving() == 1 || Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_TARGET_WAIT_FADE_IN;
        return;
    case STATE_MOVE_ASK:
        switch (task->targetList.page) {
        case DIGIMON_LIST_PARTY:
            textId = TEXT_ASK_TO_PARTY;
            task->textId = TEXT_NOW_IN_PARTY;
            break;
        case DIGIMON_LIST_FARM:
            TextInsert_SetText(INSERT_FARM, Farm_GetName(&task->farms[0]));
            textId = TEXT_ASK_TO_FARM;
            task->textId = TEXT_NOW_ON_FARM;
            break;
        case DIGIMON_LIST_FARM + 1:
            TextInsert_SetText(INSERT_FARM, Farm_GetName(&task->farms[1]));
            textId = TEXT_ASK_TO_FARM;
            task->textId = TEXT_NOW_ON_FARM;
            break;
        case DIGIMON_LIST_FARM + 2:
            TextInsert_SetText(INSERT_FARM, Farm_GetName(&task->farms[2]));
            textId = TEXT_ASK_TO_FARM;
            task->textId = TEXT_NOW_ON_FARM;
            break;
        case DIGIMON_LIST_FARM + 3:
            TextInsert_SetText(INSERT_FARM, Farm_GetName(&task->farms[3]));
            textId = TEXT_ASK_TO_FARM;
            task->textId = TEXT_NOW_ON_FARM;
            break;
        case DIGIMON_LIST_BANK:
            textId = TEXT_ASK_TO_BANK;
            task->textId = TEXT_NOW_IN_BANK;
            break;
        case DIGIMON_LIST_ALL:
        default:
            task->textId = TEXT_NOW_ON_FARM;
            textId = TEXT_ASK_TO_PARTY;
            break;
        }
        Dialog_OpenSystemText(textId, ANSWER_NO, 0, DIALOG_PALETTE, DIALOG_PRIORITY, 0);
        task->state = STATE_MOVE_ANSWER;
        return;
    case STATE_MOVE_ANSWER:
        if (Dialog_IsWindowMoving() == 1) {
            return;
        }
        answer = Dialog_GetAnswer();
        if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            answer = ANSWER_NO;
        }
        if (answer == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        if (answer == ANSWER_YES) {
            if (Party_Find(task->chosen->id) >= 0) {
                task->state = STATE_MOVE_ASK_EQUIPMENT;
            } else {
                task->state = STATE_MOVE_SAY;
            }
        } else {
            task->state = STATE_TARGET_WAIT_FADE_IN;
        }
        return;
    case STATE_MOVE_ASK_EQUIPMENT:
        Dialog_OpenSystemText(TEXT_ASK_EQUIPMENT, ANSWER_NO, 0, DIALOG_PALETTE, DIALOG_PRIORITY, 0);
        task->state = STATE_MOVE_ANSWER_EQUIPMENT;
        return;
    case STATE_MOVE_ANSWER_EQUIPMENT:
        if (Dialog_IsWindowMoving() == 1) {
            return;
        }
        answer = Dialog_GetAnswer();
        if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            answer = ANSWER_NO;
        }
        if (answer == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        if (answer == ANSWER_YES) {
            task->state = STATE_MOVE_SAY;
            return;
        }
        task->state = STATE_TARGET_WAIT_FADE_IN;
        return;
    case STATE_MOVE_SAY:
        Dialog_OpenSystemText(task->textId, ANSWER_NO, 0, DIALOG_PALETTE, DIALOG_PRIORITY, DIALOG_NO_QUESTION);
        task->state = STATE_MOVE_SAID;
        return;
    case STATE_MOVE_SAID:
        if (Dialog_IsWindowMoving() == 1 || Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_MOVE_DO;
        return;
    case STATE_MOVE_DO:
        MoveDigimon_Move(task);
        task->list.cursor = 0;
        task->list.top = 0;
        task->list.row = 0;
        task->state = STATE_TARGET_FADE_OUT;
        return;
    case STATE_EXCHANGE_ASK:
        Dialog_OpenSystemText(TEXT_ASK_EXCHANGE, ANSWER_NO, 0, DIALOG_PALETTE, DIALOG_PRIORITY, 0);
        task->state = STATE_EXCHANGE_ANSWER;
        return;
    case STATE_EXCHANGE_ANSWER:
        if (Dialog_IsWindowMoving() == 1) {
            return;
        }
        answer = Dialog_GetAnswer();
        if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            answer = ANSWER_NO;
        }
        if (answer == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        if (answer == ANSWER_YES) {
            if (Party_Find(task->chosen->id) >= 0 || Party_Find(task->target->id) >= 0) {
                task->state = STATE_EXCHANGE_ASK_EQUIPMENT;
            } else {
                task->state = STATE_EXCHANGE_SAY_1;
            }
        } else {
            task->state = STATE_TARGET_WAIT_FADE_IN;
        }
        return;
    case STATE_EXCHANGE_ASK_EQUIPMENT:
        Dialog_OpenSystemText(TEXT_ASK_EQUIPMENT, ANSWER_NO, 0, DIALOG_PALETTE, DIALOG_PRIORITY, 0);
        task->state = STATE_EXCHANGE_ANSWER_EQUIPMENT;
        return;
    case STATE_EXCHANGE_ANSWER_EQUIPMENT:
        if (Dialog_IsWindowMoving() == 1) {
            return;
        }
        answer = Dialog_GetAnswer();
        if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            answer = ANSWER_NO;
        }
        if (answer == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        if (answer == ANSWER_YES) {
            task->state = STATE_EXCHANGE_SAY_1;
            return;
        }
        task->state = STATE_TARGET_WAIT_FADE_IN;
        return;
    case STATE_EXCHANGE_SAY_1:
        TextInsert_SetText(INSERT_DIGIMON, Digimon_GetNameOrNone(task->chosen));
        switch (MoveDigimon_GetPlace(task, task->target)) {
        case PLACE_FARM:
        default:
            textId = TEXT_NOW_ON_FARM;
            TextInsert_SetText(INSERT_FARM, Farm_GetName(&task->farms[0]));
            break;
        case PLACE_FARM + 1:
            textId = TEXT_NOW_ON_FARM;
            TextInsert_SetText(INSERT_FARM, Farm_GetName(&task->farms[1]));
            break;
        case PLACE_FARM + 2:
            textId = TEXT_NOW_ON_FARM;
            TextInsert_SetText(INSERT_FARM, Farm_GetName(&task->farms[2]));
            break;
        case PLACE_FARM + 3:
            textId = TEXT_NOW_ON_FARM;
            TextInsert_SetText(INSERT_FARM, Farm_GetName(&task->farms[3]));
            break;
        case PLACE_PARTY:
            textId = TEXT_NOW_IN_PARTY;
            break;
        case PLACE_BANK:
            textId = TEXT_NOW_IN_BANK;
            break;
        }
        Dialog_OpenSystemText(textId, ANSWER_NO, 0, DIALOG_PALETTE, DIALOG_PRIORITY, DIALOG_NO_QUESTION);
        task->state = STATE_EXCHANGE_SAID_1;
        return;
    case STATE_EXCHANGE_SAID_1:
        if (Dialog_IsWindowMoving() == 1 || Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_EXCHANGE_SAY_2;
        return;
    case STATE_EXCHANGE_SAY_2:
        TextInsert_SetText(INSERT_DIGIMON, Digimon_GetNameOrNone(task->target));
        switch (MoveDigimon_GetPlace(task, task->chosen)) {
        case PLACE_FARM:
        default:
            textId = TEXT_NOW_ON_FARM;
            TextInsert_SetText(INSERT_FARM, Farm_GetName(&task->farms[0]));
            break;
        case PLACE_FARM + 1:
            textId = TEXT_NOW_ON_FARM;
            TextInsert_SetText(INSERT_FARM, Farm_GetName(&task->farms[1]));
            break;
        case PLACE_FARM + 2:
            textId = TEXT_NOW_ON_FARM;
            TextInsert_SetText(INSERT_FARM, Farm_GetName(&task->farms[2]));
            break;
        case PLACE_FARM + 3:
            textId = TEXT_NOW_ON_FARM;
            TextInsert_SetText(INSERT_FARM, Farm_GetName(&task->farms[3]));
            break;
        case PLACE_PARTY:
            textId = TEXT_NOW_IN_PARTY;
            break;
        case PLACE_BANK:
            textId = TEXT_NOW_IN_BANK;
            break;
        }
        Dialog_OpenSystemText(textId, ANSWER_NO, 0, DIALOG_PALETTE, DIALOG_PRIORITY, DIALOG_NO_QUESTION);
        task->state = STATE_EXCHANGE_SAID_2;
        return;
    case STATE_EXCHANGE_SAID_2:
        if (Dialog_IsWindowMoving() == 1 || Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_EXCHANGE_DO;
        return;
    case STATE_EXCHANGE_DO:
        MoveDigimon_Exchange(task);
        task->list.cursor = 0;
        task->list.top = 0;
        task->list.row = 0;
        task->state = STATE_TARGET_FADE_OUT;
        break;
    }
}

/* 0x020ED460 can the chosen Digimon go anywhere at all? Returns the text that says why not, or NO_TEXT. */
s32 MoveDigimon_CheckChosen(MoveDigimonTask *task)
{
    if (MoveDigimon_IsAnyAway(task) != 0) {
        return TEXT_AWAY_NOT_MOVED;
    }
    if (MoveDigimon_IsAnyQuestClient(task) != 0) {
        return TEXT_QUEST_NOT_MOVED;
    }
    return NO_TEXT;
}

/* 0x020ED494 can it go to the chosen target? Returns the text that says why not, or NO_TEXT. */
s32 MoveDigimon_CheckTarget(MoveDigimonTask *task)
{
    if (MoveDigimon_IsSamePlace(task) != 0) {
        switch (task->targetList.page) {
        case DIGIMON_LIST_PARTY:
            return TEXT_IN_PARTY_ALREADY;
        case DIGIMON_LIST_FARM:
        case DIGIMON_LIST_FARM + 1:
        case DIGIMON_LIST_FARM + 2:
        case DIGIMON_LIST_FARM + 3:
            return TEXT_ON_FARM_ALREADY;
        case DIGIMON_LIST_BANK:
            return TEXT_IN_BANK_ALREADY;
        default:
            return TEXT_IN_PARTY_ALREADY;
        }
    }
    if (MoveDigimon_IsAnyAway(task) != 0) {
        return TEXT_AWAY_NOT_MOVED;
    }
    if (MoveDigimon_IsAnyQuestClient(task) != 0) {
        return TEXT_QUEST_NOT_MOVED;
    }
    if (MoveDigimon_IsGuestForParty(task) != 0) {
        return TEXT_GUEST_NOT_IN_PARTY;
    }
    if (MoveDigimon_IsEggForParty(task) != 0) {
        return TEXT_EGG_NOT_IN_PARTY;
    }
    if (MoveDigimon_IsLastOfParty(task) != 0) {
        return TEXT_LAST_OF_PARTY;
    }
    return NO_TEXT;
}

/* 0x020ED574 is the target in the place where the chosen Digimon is already? For a free place the page of the list says which
 * place it is. */
s32 MoveDigimon_IsSamePlace(MoveDigimonTask *task)
{
    s32 pagePlace;
    s32 chosenPlace;
    s32 targetPlace;

    chosenPlace = MoveDigimon_GetPlace(task, task->chosen);
    targetPlace = MoveDigimon_GetPlace(task, task->target);
    if (chosenPlace == targetPlace) {
        return 1;
    }
    if (targetPlace != PLACE_NONE) {
        return 0;
    }
    switch (task->targetList.page) {
    case DIGIMON_LIST_ALL:
        break;
    case DIGIMON_LIST_PARTY:
        pagePlace = PLACE_PARTY;
        break;
    case DIGIMON_LIST_FARM:
        pagePlace = PLACE_FARM;
        break;
    case DIGIMON_LIST_FARM + 1:
        pagePlace = PLACE_FARM + 1;
        break;
    case DIGIMON_LIST_FARM + 2:
        pagePlace = PLACE_FARM + 2;
        break;
    case DIGIMON_LIST_FARM + 3:
        pagePlace = PLACE_FARM + 3;
        break;
    case DIGIMON_LIST_BANK:
        pagePlace = PLACE_BANK;
        break;
    }
    if (chosenPlace == pagePlace) {
        return 1;
    }
    return 0;
}

/* 0x020ED618 is one of the two at a friend's for Wireless Training? */
BOOL MoveDigimon_IsAnyAway(MoveDigimonTask *task)
{
    if ((Digimon_GetFlags(task->chosen) & DIGIMON_AWAY) != 0) {
        return 1;
    }
    if (task->target == 0) {
        return 0;
    }
    return (Digimon_GetFlags(task->target) & DIGIMON_AWAY) != 0;
}

/* 0x020ED658 does one of the two take part in a quest? */
BOOL MoveDigimon_IsAnyQuestClient(MoveDigimonTask *task)
{
    if ((Digimon_GetFlags(task->chosen) & DIGIMON_QUEST_CLIENT) != 0) {
        return 1;
    }
    if (task->target == 0) {
        return 0;
    }
    return (Digimon_GetFlags(task->target) & DIGIMON_QUEST_CLIENT) != 0;
}

/* 0x020ED698 would a friend's Digimon come into the party? */
s32 MoveDigimon_IsGuestForParty(MoveDigimonTask *task)
{
    DigimonData *chosen = task->chosen;

    if (chosen == 0 || task->target == 0) {
        if (task->targetList.page == DIGIMON_LIST_PARTY && (Digimon_GetFlags(chosen) & DIGIMON_GUEST)) {
            return 1;
        }
        return 0;
    }
    if ((Digimon_GetFlags(chosen) & DIGIMON_GUEST) && Party_Find(task->target->id) >= 0) {
        return 1;
    }
    if ((Digimon_GetFlags(task->target) & DIGIMON_GUEST) && Party_Find(task->chosen->id) >= 0) {
        return 1;
    }
    return 0;
}

/* 0x020ED72C would a DigiEgg come into the party? */
s32 MoveDigimon_IsEggForParty(MoveDigimonTask *task)
{
    DigimonData *chosen = task->chosen;

    if (chosen == 0 || task->target == 0) {
        if (task->targetList.page == DIGIMON_LIST_PARTY && (Digimon_GetFlags(chosen) & DIGIMON_MATCHING_EGG)) {
            return 1;
        }
        return 0;
    }
    if ((Digimon_GetFlags(chosen) & DIGIMON_MATCHING_EGG) && Party_Find(task->target->id) >= 0) {
        return 1;
    }
    if ((Digimon_GetFlags(task->target) & DIGIMON_MATCHING_EGG) && Party_Find(task->chosen->id) >= 0) {
        return 1;
    }
    return 0;
}

/* 0x020ED7C0 would the party be empty afterwards? */
s32 MoveDigimon_IsLastOfParty(MoveDigimonTask *task)
{
    if (Party_Count() > 1) {
        return 0;
    }
    if (task->chosen != 0 && Party_Find(task->chosen->id) >= 0 && task->target == 0) {
        return 1;
    }
    if (task->target != 0 && Party_Find(task->target->id) >= 0 && task->chosen == 0) {
        return 1;
    }
    return 0;
}

/* 0x020ED838 deletes the chosen Digimon; its species gets 100 percent of Scan Data. If it is in Wireless Training, the training
 * ends instead: the friend's Digimon goes, the own one is back. */
void MoveDigimon_Delete(MoveDigimonTask *task)
{
    DigimonData *digimon = task->chosen;
    u32 flags = Digimon_GetFlags(digimon);

    Farm_RemoveMember(digimon->id);
    Party_Remove(digimon->id);
    if ((flags & (DIGIMON_GUEST | DIGIMON_AWAY | DIGIMON_MATCHING_EGG)) == 0) {
        ScanData_Add(digimon->species, 100);
    }
    if ((flags & (DIGIMON_GUEST | DIGIMON_AWAY)) != 0) {
        Digimon_Delete(Digimon_FindByFlags(DIGIMON_GUEST));
        Digimon_ClearFlags(0, DIGIMON_AWAY);
        return;
    }
    Digimon_Delete(digimon->id);
}

/* 0x020ED8A0 moves the chosen Digimon to the place that the second list shows. In the DigiBank is who is nowhere else. */
void MoveDigimon_Move(MoveDigimonTask *task)
{
    DigimonData *digimon = task->chosen;
    u32 page = task->targetList.page;

    Farm_RemoveMember(digimon->id);
    Party_Remove(digimon->id);
    switch (page) {
    case DIGIMON_LIST_ALL:
        break;
    case DIGIMON_LIST_PARTY:
        Party_Add(digimon->id);
        break;
    case DIGIMON_LIST_FARM:
        Farm_AddMember(&task->farms[0], digimon->id);
        break;
    case DIGIMON_LIST_FARM + 1:
        Farm_AddMember(&task->farms[1], digimon->id);
        break;
    case DIGIMON_LIST_FARM + 2:
        Farm_AddMember(&task->farms[2], digimon->id);
        break;
    case DIGIMON_LIST_FARM + 3:
        Farm_AddMember(&task->farms[3], digimon->id);
        break;
    case DIGIMON_LIST_BANK:
        break;
    }
}

/* 0x020ED940 the two Digimon change places. In the party each takes the very place of the other. */
void MoveDigimon_Exchange(MoveDigimonTask *task)
{
    DigimonData *chosen;
    s32 chosenGoesTo;           /* DIGIMON_LIST_... */
    s32 targetGoesTo;
    s32 targetPartyPlace;       /* the place it had in the party, -1 = none */
    s32 chosenPartyPlace;
    DigimonData *target;
    s32 partyPlace;

    target = task->target;
    targetPartyPlace = -1;
    chosenPartyPlace = -1;
    chosen = task->chosen;
    switch (MoveDigimon_GetPlace(task, target)) {
    case PLACE_FARM:
    default:
        chosenGoesTo = DIGIMON_LIST_FARM;
        break;
    case PLACE_FARM + 1:
        chosenGoesTo = DIGIMON_LIST_FARM + 1;
        break;
    case PLACE_FARM + 2:
        chosenGoesTo = DIGIMON_LIST_FARM + 2;
        break;
    case PLACE_FARM + 3:
        chosenGoesTo = DIGIMON_LIST_FARM + 3;
        break;
    case PLACE_PARTY:
        chosenGoesTo = DIGIMON_LIST_PARTY;
        break;
    case PLACE_BANK:
        chosenGoesTo = DIGIMON_LIST_BANK;
        break;
    }
    switch (MoveDigimon_GetPlace(task, task->chosen)) {
    case PLACE_FARM:
    default:
        targetGoesTo = DIGIMON_LIST_FARM;
        break;
    case PLACE_FARM + 1:
        targetGoesTo = DIGIMON_LIST_FARM + 1;
        break;
    case PLACE_FARM + 2:
        targetGoesTo = DIGIMON_LIST_FARM + 2;
        break;
    case PLACE_FARM + 3:
        targetGoesTo = DIGIMON_LIST_FARM + 3;
        break;
    case PLACE_PARTY:
        targetGoesTo = DIGIMON_LIST_PARTY;
        break;
    case PLACE_BANK:
        targetGoesTo = DIGIMON_LIST_BANK;
        break;
    }

    Farm_RemoveMember(chosen->id);
    partyPlace = Party_RemoveOnly(chosen->id);
    if (partyPlace != -1) {
        chosenPartyPlace = partyPlace;
    }
    Farm_RemoveMember(target->id);
    partyPlace = Party_RemoveOnly(target->id);
    if (partyPlace != -1) {
        targetPartyPlace = partyPlace;
    }

    switch (chosenGoesTo) {
    case DIGIMON_LIST_ALL:
        break;
    case DIGIMON_LIST_PARTY:
        Party_SetId(targetPartyPlace, chosen->id);
        break;
    case DIGIMON_LIST_FARM:
        Farm_AddMember(&task->farms[0], chosen->id);
        break;
    case DIGIMON_LIST_FARM + 1:
        Farm_AddMember(&task->farms[1], chosen->id);
        break;
    case DIGIMON_LIST_FARM + 2:
        Farm_AddMember(&task->farms[2], chosen->id);
        break;
    case DIGIMON_LIST_FARM + 3:
        Farm_AddMember(&task->farms[3], chosen->id);
        break;
    case DIGIMON_LIST_BANK:
        break;
    }
    switch (targetGoesTo) {
    case DIGIMON_LIST_ALL:
        break;
    case DIGIMON_LIST_PARTY:
        Party_SetId(chosenPartyPlace, target->id);
        break;
    case DIGIMON_LIST_FARM:
        Farm_AddMember(&task->farms[0], target->id);
        break;
    case DIGIMON_LIST_FARM + 1:
        Farm_AddMember(&task->farms[1], target->id);
        break;
    case DIGIMON_LIST_FARM + 2:
        Farm_AddMember(&task->farms[2], target->id);
        break;
    case DIGIMON_LIST_FARM + 3:
        Farm_AddMember(&task->farms[3], target->id);
        break;
    case DIGIMON_LIST_BANK:
        break;
    }
}

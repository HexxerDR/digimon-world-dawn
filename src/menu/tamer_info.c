/* TamerInfo_: the screen behind "Check info for <player>" of the main menu (main_menu.c), "Tamer Info" in its picture.
 * Overlay 7, 0x02292078-0x022935E4, 14 functions.
 * Sub screen: name, rank, location, play time and points of the tamer. Main screen: three round buttons: Tamer Info (a page
 * with records), Digiegg Gallery (EggBook_) and DigimonGallery (Gallery_, gallery.c). The last two are screens of their own,
 * for which this one is taken away and made again.
 *
 * Needs -ipa file: TamerInfo_Open writes gTamerInfoPageMain and gTamerInfoHelpFrame through the address of gTamerInfo. */
#include "types.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/quest.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* TamerInfoTask.state */
enum {
    TAMER_INFO_CREATE_BUTTONS = 0,
    TAMER_INFO_START = 1,
    TAMER_INFO_BUTTONS = 10,            /* waits for a choice */
    TAMER_INFO_REOPEN = 700,            /* back from one of the galleries */
    TAMER_INFO_REOPEN_START = 701,
    TAMER_INFO_LEAVE = 900,             /* B, set by MenuButtons_Start */
    TAMER_INFO_LEAVE_FREE = 901,
    TAMER_INFO_LEAVE_END = 902,
    TAMER_INFO_CHOSEN = 1800,           /* A or a tap on a button */
    TAMER_INFO_GALLERY_FREE = 2801,
    TAMER_INFO_GALLERY_OPEN = 2802,
    TAMER_INFO_GALLERY_WAIT = 2803,
    TAMER_INFO_RECORDS_SHOW = 3801,
    TAMER_INFO_RECORDS = 3802,          /* waits for B */
    TAMER_INFO_RECORDS_BACK = 3803,
    TAMER_INFO_EGG_BOOK_FREE = 4801,
    TAMER_INFO_EGG_BOOK_OPEN = 4802,
    TAMER_INFO_EGG_BOOK_WAIT = 4803
};

/* TamerInfoTask.choice; also the number of the button's sprite. Animation 2 * button, + 1 when it is chosen */
enum {
    BUTTON_RECORDS = 0,                 /* "Tamer Info" */
    BUTTON_EGG_BOOK = 1,                /* "Digiegg Gallery" */
    BUTTON_GALLERY = 2,                 /* "DigimonGallery" */
    BUTTONS = 3
};

/* animations of IMAGE_BUTTONS and IMAGE_BUTTON_HINTS */
enum {
    ANIM_RECORDS = 0,
    ANIM_RECORDS_CHOSEN = 1,
    ANIM_EGG_BOOK = 2,
    ANIM_EGG_BOOK_CHOSEN = 3,
    ANIM_GALLERY = 4,
    ANIM_GALLERY_CHOSEN = 5,

    ANIM_HINTS_BOTH = 1,
    ANIM_HINTS_BACK = 2
};

/* pictures of sprites and backgrounds, texts of Help_GetText */
enum {
    IMAGE_TITLE = 0x17f,                /* "Tamer Info" */
    IMAGE_BUTTONS = 0x1fb,

    BACKGROUND_TAMER = 0x86,            /* sub screen */
    BACKGROUND_BUTTONS = 0x88,          /* main screen: the place of the three buttons */
    BACKGROUND_HELP = 0x8a,             /* main screen: the frame at the lower edge */
    BACKGROUND_RECORDS = 0x8c,          /* main screen: the page with the labels of the records */

    HELP_TEXT_TAMER = 0x4b,             /* Tamer Rank, Location, Play Time, Tamer Points */
    HELP_TEXT_PLAY_TIME = 0x4c          /* <0>:<1>:<2> */
};

/* ---- types ---- */

/* The task object of this screen (TamerInfo_Task); every function below gets the same one. */
typedef struct TamerInfoTask {
    u8 pad0[0x10];
    s32 onEnd;                  /* 0x10: here always 0 */
    u8 pad14[8];
    u16 state;                  /* 0x1c: TAMER_INFO_ */
    u8 pad1e[2];
    s32 paletteCycleSub;        /* 0x20 */
    s32 paletteCycleMain;       /* 0x24 */
    s32 buttonHints;            /* 0x28: sprite */
    s32 title;                  /* 0x2c: sprite */
    s32 cursor;                 /* 0x30: NO_TASK = none */
    s16 choice;                 /* 0x34: BUTTON_ */
    u8 pad36[2];
    s32 digimonPermille;        /* 0x38: "Digimon Completion %", in tenths of a percent */
    s32 questPermille;          /* 0x3c: "Quest Completion %", the same */
    s32 defeated;               /* 0x40: "Digimon Defeated" */
    s16 topLevel;               /* 0x44: "Top Digimon Level" */
    s16 topDamage;              /* 0x46: "Top Damage" */
    s16 friends;                /* 0x48: "Number of Friends" */
    u16 tilesMain;              /* 0x4a: first tiles of the texts, main and sub screen */
    u16 tilesSub;
    u8 pad4e[2];
    s32 hours;                  /* 0x50: the play time that is shown */
    s32 minutes;
    s32 seconds;
    s16 timeTile;               /* 0x5c: tiles of the play time, -1 = it is not shown */
} TamerInfoTask;

/* the files of one background, as in background_loading.c; set up by Background_LoadMain and Sub, freed by Background_Free */
typedef struct BgGraphics {
    s32 paletteFile;
    s32 charFile;
    s32 screenFile;
    s32 palette;
    s32 chars;
    s32 screen;
} BgGraphics;

/* a written text, as in menu_panels.c, for Text_Init */
typedef struct Text {
    s32 flags;                  /* DRAW_ */
    u16 bg;
    u16 palette;
    u16 color;
    u16 tile;
    u16 font;
    u16 spacing;
    u16 fixedWidth;
    s16 width;
    s16 height;
    u16 x;
    s32 y;
    void *buffer;
    void *map;
    s32 priorities;
} Text;

typedef struct TamerInfoRef {
    TamerInfoTask *task;        /* 0 = the screen is closed */
    s32 taskId;                 /* Task_GetId */
} TamerInfoRef;

/* ---- tables and variables ---- */

/* 0x022A4478 x, y, width, height of each button */
const s16 gTamerInfoButtonAreas[] = {
    72, 40, 32, 64,
    112, 40, 32, 64,
    152, 40, 32, 64,
};

/* All of one size: the compiler puts a later definition at a lower address, so their order here is that of the ROM. */
/* 0x022A4810 */
BgGraphics gTamerInfoBackMain;
/* 0x022A47F8 */
BgGraphics gTamerInfoHelpFrame;
/* 0x022A4798 */
BgGraphics gTamerInfoBackSub;
/* 0x022A47B0 */
BgGraphics gTamerInfoPageSub;
/* 0x022A47C8 */
BgGraphics gTamerInfoPageMain;
/* 0x022A47E0 */
BgGraphics gTamerInfoUnusedPage;
/* 0x022A4790 */
TamerInfoRef gTamerInfo;

/* ---- the functions of this file ---- */

void TamerInfo_Free(TamerInfoTask *task);
void TamerInfo_Task(void);
void TamerInfo_Show(TamerInfoTask *task);
void TamerInfo_FreeBackgrounds(TamerInfoTask *task);
void TamerInfo_ClearScreens(void);
void TamerInfo_CreateButtons(TamerInfoTask *task);
void TamerInfo_DeleteButtons(TamerInfoTask *task);
void TamerInfo_OnCursor(s32 result, s32 place, void *cursor);
void TamerInfo_ShowRecords(TamerInfoTask *task);
void TamerInfo_HideRecords(void);
void TamerInfo_UpdatePlayTime(TamerInfoTask *task);
s32 TamerInfo_CountFriends(void);

/* ---- functions ---- */

/* 0x02292078 deletes sprites, buttons, tiles and fonts of the screen; the backgrounds are freed by TamerInfo_FreeBackgrounds */
void TamerInfo_Free(TamerInfoTask *task)
{
    Sprite_DeleteMain(task->buttonHints);
    Sprite_DeleteMain(task->title);
    TamerInfo_DeleteButtons(task);
    Video_FreeTilesMain(2, task->tilesMain);
    Video_FreeTilesSub(2, task->tilesSub);
    task->timeTile = -1;
    Font_ReleaseMain(FONT_00);
    Font_ReleaseSub(FONT_00);
}

/* 0x022920CC 1 = the screen is closed */
u8 TamerInfo_IsClosed(void)
{
    return gTamerInfo.task == 0;
}

/* 0x022920EC opens the screen: creates the task, collects the records of the player and shows the backgrounds. (Page and frame of the
 * main screen are cleared twice) */
void TamerInfo_Open(void)
{
    TamerInfoTask *task;

    Screen_SetMode(9);
    gTamerInfoPageMain.paletteFile = 0;
    gTamerInfoPageMain.charFile = 0;
    gTamerInfoPageMain.screenFile = 0;
    gTamerInfoHelpFrame.paletteFile = 0;
    gTamerInfoHelpFrame.charFile = 0;
    gTamerInfoHelpFrame.screenFile = 0;
    gTamerInfoPageMain.paletteFile = 0;
    gTamerInfoPageMain.charFile = 0;
    gTamerInfoPageMain.screenFile = 0;
    gTamerInfoHelpFrame.paletteFile = 0;
    gTamerInfoHelpFrame.charFile = 0;
    gTamerInfoHelpFrame.screenFile = 0;
    task = Task_Create(TamerInfo_Task, 0x11d);
    gTamerInfo.taskId = Task_GetId(task);
    gTamerInfo.task = task;
    task->onEnd = 0;
    task->state = TAMER_INFO_CREATE_BUTTONS;
    task->cursor = NO_TASK;
    task->choice = BUTTON_RECORDS;
    task->digimonPermille = Species_CountOwned() * 1000 / SPECIES_LIST_COUNT;
    task->questPermille = Quest_CountDone() * 1000 / Quest_CountAll();
    task->defeated = SpeciesCount_SumDefeated();
    Record_UpdateLevel();
    task->topLevel = Record_GetLevel();
    task->topDamage = Record_UpdateDamage(0);
    task->friends = TamerInfo_CountFriends();
    Video_AllocTilesMain(2, 128);
    task->tilesMain = Video_AllocTilesMain(2, 1);
    task->tilesSub = Video_AllocTilesSub(2, 1);
    task->hours = 0;
    task->minutes = 0;
    task->seconds = 0;
    task->timeTile = -1;
    Font_LoadMain(FONT_00, 0, 15);
    Font_LoadSub(FONT_00, 1, 15);
    TamerInfo_Show(task);
}

/* 0x0229224C the task, one step of TAMER_INFO_ per frame, and then the play time */
void TamerInfo_Task(void)
{
    TamerInfoTask *task = Task_GetCurrent();
    s32 state = task->state;

    switch (state) {
    case TAMER_INFO_CREATE_BUTTONS:
        TamerInfo_CreateButtons(task);
        task->state++;
        break;
    case TAMER_INFO_START:
        task->buttonHints = Sprite_CreateMain(IMAGE_BUTTON_HINTS, 16, 168, 15, 0);
        task->title = Sprite_CreateMain(IMAGE_TITLE, 164, 176, 14, 0);
        MenuButtons_Start(&task->state, TAMER_INFO_LEAVE, KEY_B, TAMER_INFO_CHOSEN, KEY_A);
        Sprite_SetAnimMain(task->buttonHints, ANIM_HINTS_BOTH, ANIM_FOREVER);
        task->state = TAMER_INFO_BUTTONS;
        break;
    case TAMER_INFO_BUTTONS:
        break;
    case TAMER_INFO_REOPEN:
        Screen_SetMode(9);
        Video_AllocTilesMain(2, 128);
        task->tilesMain = Video_AllocTilesMain(2, 1);
        task->tilesSub = Video_AllocTilesSub(2, 1);
        Font_LoadMain(FONT_00, 0, 15);
        Font_LoadSub(FONT_00, 1, 15);
        TamerInfo_Show(task);
        TamerInfo_CreateButtons(task);
        task->state++;
        break;
    case TAMER_INFO_REOPEN_START:
        task->buttonHints = Sprite_CreateMain(IMAGE_BUTTON_HINTS, 16, 168, 15, 0);
        task->title = Sprite_CreateMain(IMAGE_TITLE, 164, 176, 14, 0);
        MenuButtons_Start(&task->state, TAMER_INFO_LEAVE, KEY_B, TAMER_INFO_CHOSEN, KEY_A);
        Sprite_SetAnimMain(task->buttonHints, ANIM_HINTS_BOTH, ANIM_FOREVER);
        task->state = TAMER_INFO_BUTTONS;
        break;
    case TAMER_INFO_CHOSEN:
        MenuButtons_End();
        Sound_PlayEffect(SOUND_CONFIRM);
        switch (task->choice) {
        case BUTTON_RECORDS:
            task->state = TAMER_INFO_RECORDS_SHOW;
            break;
        case BUTTON_EGG_BOOK:
            task->state = TAMER_INFO_EGG_BOOK_FREE;
            break;
        case BUTTON_GALLERY:
            task->state = TAMER_INFO_GALLERY_FREE;
            break;
        }
        break;
    case TAMER_INFO_RECORDS_SHOW:
        TamerInfo_DeleteButtons(task);
        TamerInfo_ShowRecords(task);
        MenuButtons_Start(&task->state, TAMER_INFO_RECORDS_BACK, KEY_B, 0, 0);
        Sprite_SetAnimMain(task->buttonHints, ANIM_HINTS_BACK, ANIM_FOREVER);
        task->state++;
        break;
    case TAMER_INFO_RECORDS:
        break;
    case TAMER_INFO_RECORDS_BACK:
        Sound_PlayEffect(SOUND_CANCEL);
        TamerInfo_CreateButtons(task);
        TamerInfo_HideRecords();
        MenuButtons_Start(&task->state, TAMER_INFO_LEAVE, KEY_B, TAMER_INFO_CHOSEN, KEY_A);
        Sprite_SetAnimMain(task->buttonHints, ANIM_HINTS_BOTH, ANIM_FOREVER);
        task->state = TAMER_INFO_BUTTONS;
        break;
    case TAMER_INFO_EGG_BOOK_FREE:
        TamerInfo_Free(task);
        TamerInfo_FreeBackgrounds(task);
        TamerInfo_ClearScreens();
        task->state++;
        break;
    case TAMER_INFO_EGG_BOOK_OPEN:
        task->state = state + 1;
        EggBook_Open();
        break;
    case TAMER_INFO_EGG_BOOK_WAIT:
        if (EggBook_IsOpen() == 0) {
            task->state = TAMER_INFO_REOPEN;
        }
        break;
    case TAMER_INFO_GALLERY_FREE:
        TamerInfo_Free(task);
        TamerInfo_FreeBackgrounds(task);
        TamerInfo_ClearScreens();
        task->state++;
        break;
    case TAMER_INFO_GALLERY_OPEN:
        Gallery_Open();
        task->state++;
        break;
    case TAMER_INFO_GALLERY_WAIT:
        if (Gallery_IsClosed() == 1) {
            task->state = TAMER_INFO_REOPEN;
        }
        break;
    case TAMER_INFO_LEAVE:
        Sound_PlayEffect(SOUND_CANCEL);
        task->state++;
        break;
    case TAMER_INFO_LEAVE_FREE:
        TamerInfo_Free(task);
        TamerInfo_FreeBackgrounds(task);
        TamerInfo_ClearScreens();
        task->state++;
        break;
    case TAMER_INFO_LEAVE_END:
        Task_End(task);
        gTamerInfo.task = 0;
        gTamerInfo.taskId = NO_TASK;
        return;
    }
    TamerInfo_UpdatePlayTime(task);
}

/* 0x022926F8 shows the backgrounds of both screens and writes name, rank, location and points of the tamer on the sub
 * screen; the play time gets its tiles here and is written by TamerInfo_UpdatePlayTime */
void TamerInfo_Show(TamerInfoTask *task)
{
    Text text;
    u16 *string;
    u16 *points;

    Background_LoadSub(&gTamerInfoBackSub, BACKGROUND_PATTERN, 0, 0);
    Background_LoadMain(&gTamerInfoBackMain, BACKGROUND_PATTERN, 0, 0);
    task->paletteCycleSub = PaletteCycle_StartSub(2, 14, 6, 1, PALETTE_ENDLESS);
    task->paletteCycleMain = PaletteCycle_StartMain(2, 14, 6, 1, PALETTE_ENDLESS);
    Background_LoadSub(&gTamerInfoPageSub, BACKGROUND_TAMER, 1, 2);
    Background_LoadMain(&gTamerInfoPageMain, BACKGROUND_BUTTONS, 1, 2);
    Background_LoadMain(&gTamerInfoHelpFrame, BACKGROUND_HELP, 2, 2);
    Video_FreeTilesSub(2, task->tilesSub);
    task->tilesSub = Video_AllocTilesSub(2, 1);
    Text_StartWhite();
    text.bg = 2;
    text.tile = Video_AllocTilesSub(2, 5 * 2);
    text.font = FONT_00;
    text.width = 5;
    text.height = 2;
    text.buffer = Video_AllocForFrame(5 * 2 * TILE_BYTES_16);
    text.map = Video_AllocForFrame(5 * 2 * 2);
    text.flags = DRAW_SUB;
    Text_Init(&text);
    Text_DrawExpanded(&text, (u16 *)gSaveData.name);
    Text_ShowOnBackground(23, 7, &text);
    if (text.width != 0 && text.height != 0) {
        Text_Free(&text);
        __builtin__clear(&text, sizeof(text));
    }
    string = TamerRank_GetName(gSaveData.tamerRank);
    TextInsert_SetText(0, string);
    string = Place_GetNameOfMap(gSaveData.map.map);
    TextInsert_SetText(1, string);
    points = Video_AllocForFrame(7 * sizeof(u16));
    Text_FromNumber(gSaveData.tamerPoints, 6, points, 0);
    TextInsert_SetText(2, points);
    string = Text_Expand(Help_GetText(HELP_TEXT_TAMER));
    text.bg = 2;
    text.tile = Video_AllocTilesSub(2, 19 * 8 * 2); /* twice as many as the text needs */
    text.font = FONT_00;
    text.width = 19;
    text.height = 8;
    text.buffer = Video_AllocForFrame(19 * 8 * TILE_BYTES_16);
    text.map = Video_AllocForFrame(19 * 8 * 2);
    text.flags = DRAW_SUB;
    Text_Init(&text);
    Text_DrawExpanded(&text, string);
    Text_ShowOnBackground(10, 10, &text);
    if (text.width != 0 && text.height != 0) {
        Text_Free(&text);
        __builtin__clear(&text, sizeof(text));
    }
    Text_EndWhite();
    task->timeTile = Video_AllocTilesSub(2, 9 * 2);
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
}

/* 0x02292A4C stops the palette cycles and frees the files of all backgrounds, also of gTamerInfoUnusedPage, which nothing loads */
void TamerInfo_FreeBackgrounds(TamerInfoTask *task)
{
    PaletteCycle_StopSub(task->paletteCycleSub);
    PaletteCycle_StopMain(task->paletteCycleMain);
    Background_Free(&gTamerInfoBackSub);
    Background_Free(&gTamerInfoBackMain);
    Background_Free(&gTamerInfoPageSub);
    Background_Free(&gTamerInfoPageMain);
    Background_Free(&gTamerInfoUnusedPage);
    Background_Free(&gTamerInfoHelpFrame);
}

/* 0x02292AB0 clears both screens */
void TamerInfo_ClearScreens(void)
{
    Screen_ClearMain();
    Screen_ClearSub();
}

/* 0x02292AC0 makes the three buttons and the cursor over them; the chosen one is lit */
void TamerInfo_CreateButtons(TamerInfoTask *task)
{
    s32 i;

    task->cursor = Cursor_Create(CURSOR_NO_WRAP_Y, task->choice, TamerInfo_OnCursor);
    for (i = 0; i < BUTTONS; i++) {
        Cursor_AddRect(gTamerInfoButtonAreas[i * 4], gTamerInfoButtonAreas[i * 4 + 1], gTamerInfoButtonAreas[i * 4 + 2],
                       gTamerInfoButtonAreas[i * 4 + 3], 0, task->cursor);
    }
    Sprite_CreateAtMain(IMAGE_BUTTONS, 32, 56, 0, 0, BUTTON_RECORDS);
    Sprite_SetAnimMain(BUTTON_RECORDS, ANIM_RECORDS, ANIM_FOREVER);
    Sprite_CreateAtMain(IMAGE_BUTTONS, 112, 32, 0, 0, BUTTON_EGG_BOOK);
    Sprite_SetAnimMain(BUTTON_EGG_BOOK, ANIM_EGG_BOOK, ANIM_FOREVER);
    Sprite_CreateAtMain(IMAGE_BUTTONS, 160, 56, 0, 0, BUTTON_GALLERY);
    Sprite_SetAnimMain(BUTTON_GALLERY, ANIM_GALLERY, ANIM_FOREVER);
    switch (task->choice) {
    case BUTTON_RECORDS:
        Sprite_SetAnimMain(BUTTON_RECORDS, ANIM_RECORDS_CHOSEN, ANIM_FOREVER);
        break;
    case BUTTON_EGG_BOOK:
        Sprite_SetAnimMain(BUTTON_EGG_BOOK, ANIM_EGG_BOOK_CHOSEN, ANIM_FOREVER);
        break;
    case BUTTON_GALLERY:
        Sprite_SetAnimMain(BUTTON_GALLERY, ANIM_GALLERY_CHOSEN, ANIM_FOREVER);
        break;
    }
}

/* 0x02292C28 takes them away */
void TamerInfo_DeleteButtons(TamerInfoTask *task)
{
    if (task->cursor != NO_TASK) {
        Cursor_End(task->cursor);
        task->cursor = NO_TASK;
    }
    Sprite_DeleteMain(BUTTON_RECORDS);
    Sprite_DeleteMain(BUTTON_EGG_BOOK);
    Sprite_DeleteMain(BUTTON_GALLERY);
}

/* 0x02292C68 step function of the cursor over the buttons: lights the chosen one; A or a tap opens what it stands for */
void TamerInfo_OnCursor(s32 result, s32 place, void *cursor)
{
    s32 changed;
    TamerInfoTask *task;
    s32 cursorId;

    task = Task_GetById(gTamerInfo.taskId);
    cursorId = Task_GetId(cursor);
    changed = 0;
    if ((Keys_Pressed() & KEY_A) != 0 && Touch_IsHeld() == 0) {
        task->state = TAMER_INFO_CHOSEN;
    } else if (Cursor_TakeTap(cursorId) != 0) {
        task->state = TAMER_INFO_CHOSEN;
    }
    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        Touch_GetX();
        Touch_GetY();
    }
    switch (result) {
    case BUTTON_RECORDS:
        if (task->choice != result) {
            task->choice = result;
            changed = 1;
        }
        break;
    case BUTTON_EGG_BOOK:
        if (task->choice != result) {
            task->choice = result;
            changed = 1;
        }
        break;
    case BUTTON_GALLERY:
        if (task->choice != result) {
            task->choice = result;
            changed = 1;
        }
        break;
    }
    if (changed != 1) {
        return;
    }
    Sprite_SetAnimMain(BUTTON_RECORDS, ANIM_RECORDS, ANIM_FOREVER);
    Sprite_SetAnimMain(BUTTON_EGG_BOOK, ANIM_EGG_BOOK, ANIM_FOREVER);
    Sprite_SetAnimMain(BUTTON_GALLERY, ANIM_GALLERY, ANIM_FOREVER);
    switch (task->choice) {
    case BUTTON_RECORDS:
        Sprite_SetAnimMain(BUTTON_RECORDS, ANIM_RECORDS_CHOSEN, ANIM_FOREVER);
        break;
    case BUTTON_EGG_BOOK:
        Sprite_SetAnimMain(BUTTON_EGG_BOOK, ANIM_EGG_BOOK_CHOSEN, ANIM_FOREVER);
        break;
    case BUTTON_GALLERY:
        Sprite_SetAnimMain(BUTTON_GALLERY, ANIM_GALLERY_CHOSEN, ANIM_FOREVER);
        break;
    }
}

/* 0x02292DD8 shows the page with the records on the main screen and writes the six numbers behind their labels, from top to
 * bottom */
void TamerInfo_ShowRecords(TamerInfoTask *task)
{
    Text text;
    u16 *number;

    Background_Free(&gTamerInfoPageMain);
    Background_Free(&gTamerInfoHelpFrame);
    Background_LoadMain(&gTamerInfoPageMain, BACKGROUND_RECORDS, 1, 5);
    Video_FreeTilesMain(2, task->tilesMain);
    task->tilesMain = Video_AllocTilesMain(2, 1);
    Text_StartWhite();
    /* Digimon Completion % */
    number = Video_AllocForFrame(7 * sizeof(u16));
    Text_FromNumber(task->digimonPermille / 10, 3, number, NUMBER_ZEROS);
    number[3] = LETTER_PERIOD;
    Text_FromNumber(task->digimonPermille % 10, 1, number + 4, NUMBER_ZEROS | NUMBER_PERCENT);
    text.bg = 2;
    text.tile = Video_AllocTilesMain(2, 6 * 2);
    text.font = FONT_00;
    text.height = 2;
    text.width = 6;
    text.buffer = Video_AllocForFrame(6 * 2 * TILE_BYTES_16);
    text.map = Video_AllocForFrame(6 * 2 * 2);
    text.flags = DRAW_FIXED_WIDTH | DRAW_RIGHT;
    Text_Init(&text);
    Text_Draw(&text, number, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(24, 2, &text);
    if (text.width != 0 && text.height != 0) {
        Text_Free(&text);
        __builtin__clear(&text, sizeof(text));
    }

    /* Quest Completion % */
    number = Video_AllocForFrame(7 * sizeof(u16));
    Text_FromNumber(task->questPermille / 10, 3, number, NUMBER_ZEROS);
    number[3] = LETTER_PERIOD;
    Text_FromNumber(task->questPermille % 10, 1, number + 4, NUMBER_ZEROS | NUMBER_PERCENT);
    text.bg = 2;
    text.tile = Video_AllocTilesMain(2, 6 * 2);
    text.font = FONT_00;
    text.height = 2;
    text.width = 6;
    text.buffer = Video_AllocForFrame(6 * 2 * TILE_BYTES_16);
    text.map = Video_AllocForFrame(6 * 2 * 2);
    text.flags = DRAW_FIXED_WIDTH | DRAW_RIGHT;
    Text_Init(&text);
    Text_Draw(&text, number, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(24, 5, &text);
    if (text.width != 0 && text.height != 0) {
        Text_Free(&text);
        __builtin__clear(&text, sizeof(text));
    }

    /* Digimon Defeated */
    number = Video_AllocForFrame(7 * sizeof(u16));
    Text_FromNumber(task->defeated, 5, number, 0);
    number[5] = LETTER_END;
    text.bg = 2;
    text.tile = Video_AllocTilesMain(2, 6 * 2);
    text.font = FONT_00;
    text.height = 2;
    text.width = 6;
    text.buffer = Video_AllocForFrame(6 * 2 * TILE_BYTES_16);
    text.map = Video_AllocForFrame(6 * 2 * 2);
    text.flags = DRAW_FIXED_WIDTH | DRAW_RIGHT;
    Text_Init(&text);
    Text_Draw(&text, number, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(24, 8, &text);
    if (text.width != 0 && text.height != 0) {
        Text_Free(&text);
        __builtin__clear(&text, sizeof(text));
    }

    /* Top Damage */
    number = Video_AllocForFrame(5 * sizeof(u16));
    Text_FromNumber(task->topDamage, 4, number, 0);
    text.bg = 2;
    text.tile = Video_AllocTilesMain(2, 4 * 2);
    text.font = FONT_00;
    text.height = 2;
    text.width = 4;
    text.buffer = Video_AllocForFrame(4 * 2 * TILE_BYTES_16);
    text.map = Video_AllocForFrame(4 * 2 * 2);
    text.flags = DRAW_FIXED_WIDTH | DRAW_RIGHT;
    Text_Init(&text);
    Text_Draw(&text, number, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(26, 11, &text);
    if (text.width != 0 && text.height != 0) {
        Text_Free(&text);
        __builtin__clear(&text, sizeof(text));
    }

    /* Top Digimon Level, with "LV" in front */
    number = Video_AllocForFrame(5 * sizeof(u16));
    number[0] = LETTER_L;
    number[1] = LETTER_V;
    Text_FromNumber(task->topLevel, 2, number + 2, 0);
    text.bg = 2;
    text.tile = Video_AllocTilesMain(2, 4 * 2);
    text.font = FONT_00;
    text.height = 2;
    text.width = 4;
    text.buffer = Video_AllocForFrame(4 * 2 * TILE_BYTES_16);
    text.map = Video_AllocForFrame(4 * 2 * 2);
    text.flags = DRAW_FIXED_WIDTH | DRAW_RIGHT;
    Text_Init(&text);
    Text_Draw(&text, number, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(26, 14, &text);
    if (text.width != 0 && text.height != 0) {
        Text_Free(&text);
        __builtin__clear(&text, sizeof(text));
    }

    /* Number of Friends */
    number = Video_AllocForFrame(4 * sizeof(u16));
    Text_FromNumber(task->friends, 2, number, 0);
    number[2] = LETTER_END;
    text.bg = 2;
    text.tile = Video_AllocTilesMain(2, 3 * 2);
    text.font = FONT_00;
    text.height = 2;
    text.width = 3;
    text.buffer = Video_AllocForFrame(3 * 2 * TILE_BYTES_16);
    text.map = Video_AllocForFrame(3 * 2 * 2);
    text.flags = DRAW_RIGHT;
    Text_Init(&text);
    Text_Draw(&text, number, 0, TEXT_NO_LIMIT);
    Text_ShowOnBackground(27, 17, &text);
    if (text.width != 0 && text.height != 0) {
        Text_Free(&text);
        __builtin__clear(&text, sizeof(text));
    }
    Text_EndWhite();
}

/* 0x022933D8 brings the page with the buttons back */
void TamerInfo_HideRecords(void)
{
    Background_Free(&gTamerInfoPageMain);
    Background_Free(&gTamerInfoHelpFrame);
    Background_LoadMain(&gTamerInfoPageMain, BACKGROUND_BUTTONS, 1, 2);
    Background_LoadMain(&gTamerInfoHelpFrame, BACKGROUND_HELP, 2, 2);
}

/* 0x02293420 writes the play time on the sub screen when it has changed */
void TamerInfo_UpdatePlayTime(TamerInfoTask *task)
{
    Text text;
    s32 hours;
    s32 minutes;
    s32 seconds;
    u16 *string;

    if (task->timeTile == -1) {
        return;
    }
    PlayTime_Get(&hours, &minutes, &seconds);
    if (task->hours == hours && task->minutes == minutes && task->seconds == seconds) {
        return;
    }
    task->hours = hours;
    task->minutes = minutes;
    task->seconds = seconds;
    Text_StartWhite();
    string = Video_AllocForFrame(4 * sizeof(u16));
    Text_FromNumber(hours, 3, string, 0);
    TextInsert_SetText(0, string);
    string = Video_AllocForFrame(3 * sizeof(u16));
    Text_FromNumber(minutes, 2, string, NUMBER_ZEROS);
    TextInsert_SetText(1, string);
    string = Video_AllocForFrame(3 * sizeof(u16));
    Text_FromNumber(seconds, 2, string, NUMBER_ZEROS);
    TextInsert_SetText(2, string);
    string = Text_Expand(Help_GetText(HELP_TEXT_PLAY_TIME));
    text.bg = 2;
    text.tile = task->timeTile;
    text.width = 9;
    text.buffer = (void *)-1;
    text.map = (void *)-1;
    text.flags = DRAW_SUB | DRAW_FIXED_WIDTH;
    text.font = FONT_00;
    text.height = 2;
    Text_Init(&text);
    Text_Redraw(&text, string);
    Text_ShowOnBackground(21, 14, &text);
    if (text.width != 0 && text.height != 0) {
        Text_Free(&text);
        __builtin__clear(&text, sizeof(text));
    }
    Text_EndWhite();
}

/* 0x022935C8 number of friends in the save */
s32 TamerInfo_CountFriends(void)
{
    return (s16)FriendRoster_Count(gSaveData.friendRoster);
}

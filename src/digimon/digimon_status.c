/* arm9 0x0205B398-0x0205ECC8, 43 functions, with their tables (0x02119158-0x021191D8) and variables (0x02170ED8-0x02170F28).
 * DigimonStatus_: the status screen of one Digimon ("This is the Digimon's status, select a sub-menu."): the overview with
 * five round buttons, the lists of its attacks and of its traits, and the ways to two other screens, the experience by species
 * and the Digivolutions. "Moves" in the names are what the game calls attacks.
 * Edges: every function that uses this data is here, and the functions of this range are called by nobody else except the
 * three entrances 0x0205B53C, 0x0205B9C0 and (as a task) 0x0205B9E0. The small functions in front (0x0205B2B8-0x0205B398) and
 * those behind (0x0205EC4C on, FriendMenu_) use none of it. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/background_files.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/video.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* StatusTask.state. The buttons and MenuButtons_Start set the ones from 1010 on. */
enum {
    STATUS_SET_UP = 0,
    STATUS_SLIDE_IN = 1,
    STATUS_SLIDE_IN_WAIT = 2,
    STATUS_SHOW_HELP = 3,
    STATUS_OVERVIEW = 10,           /* DigimonStatus_OnButtonCursor waits for a choice */

    MOVES_SET_UP = 20,
    MOVES_SLIDE_IN = 21,
    MOVES_SLIDE_IN_WAIT = 22,
    MOVES_START_CURSOR = 23,
    MOVES_SHOWN = 30,

    TRAITS_SET_UP = 40,
    TRAITS_SLIDE_IN = 41,
    TRAITS_SLIDE_IN_WAIT = 42,
    TRAITS_START_CURSOR = 43,
    TRAITS_SHOWN = 50,

    EXP_FADE_OUT = 60,              /* the screen with the experience by species */
    EXP_FREE = 61,
    EXP_OPEN = 62,
    EXP_WAIT = 63,
    EXP_REOPEN = 64,

    DIGIVOLUTIONS_FADE_OUT = 80,    /* the screen with the Digivolutions */
    DIGIVOLUTIONS_FREE = 81,
    DIGIVOLUTIONS_OPEN = 82,
    DIGIVOLUTIONS_WAIT = 83,
    DIGIVOLUTIONS_REOPEN = 84,

    STATUS_FREE = 900,
    STATUS_END = 901,

    TO_MOVES = 1010,                /* closes the overview */
    TO_MOVES_WAIT = 1011,
    TO_MOVES_DONE = 1012,
    LEAVE_MOVES = 1030,             /* back to the overview */
    LEAVE_MOVES_WAIT = 1031,
    LEAVE_MOVES_DONE = 1032,
    LEAVE_TRAITS = 1050,
    LEAVE_TRAITS_WAIT = 1051,
    LEAVE_TRAITS_DONE = 1052,
    TO_TRAITS = 2010,
    TO_TRAITS_WAIT = 2011,
    TO_TRAITS_DONE = 2012,
    TO_EXP = 3010,
    TO_EXP_WAIT = 3011,
    TO_EXP_DONE = 3012,
    TO_DIGIVOLUTIONS = 4010,
    TO_DIGIVOLUTIONS_WAIT = 4011,
    TO_DIGIVOLUTIONS_DONE = 4012,
    STATUS_LEAVE = 9010
};

/* StatusTask.flags */
enum {
    PICTURE_REQUESTED = 1
};

/* the round buttons, StatusTask.choice; the sprite of a button is its number + 1 */
enum {
    BUTTON_MOVES = 0,
    BUTTON_TRAITS = 1,
    BUTTON_EXP = 2,
    BUTTON_DIGIVOLUTIONS = 3,
    BUTTON_EQUIPMENT = 4,           /* "Equipment", help text 10; it is only drawn, the cursor has no place for it */
    BUTTONS_IN_USE = 4,
    SPRITE_BUTTON_MOVES = 1,
    SPRITE_BUTTON_TRAITS = 2,
    SPRITE_BUTTON_EXP = 3,
    SPRITE_BUTTON_DIGIVOLUTIONS = 4,
    SPRITE_BUTTON_EQUIPMENT = 5
};

/* RoundMenu.state */
enum {
    BUTTONS_START = 0,
    BUTTONS_TURN_IN = 1,
    BUTTONS_SHOW_CHOICE = 2,
    BUTTONS_READY = 10,
    BUTTONS_START_LEAVE = 20,
    BUTTONS_TURN_OUT = 21,
    BUTTONS_DELETE = 22
};

/* the circle of the buttons: 256 steps are a whole turn, lengths in pixels */
enum {
    CIRCLE_X = 196,
    CIRCLE_Y = 60,
    RADIUS_READY = 34,
    RADIUS_FAR = 255,
    ANGLE_FAR = 34,
    ANGLE_READY = 255,
    QUARTER_TURN = 64,
    BUTTON_DISTANCE = 51,           /* a fifth of the circle */
    BUTTON_ORDER = 0x40             /* place of the button in front in the order of the sprites */
};

/* animations of the sprites */
enum {
    ANIM_HINTS_BOTH = 1,            /* IMAGE_BUTTON_HINTS: Back and Confirm bright, or only Back */
    ANIM_HINTS_BACK = 2,
    ANIM_MOVES = 0,
    ANIM_MOVES_CHOSEN = 1,
    ANIM_EQUIPMENT_GREY = 5,
    ANIM_TRAITS = 6,
    ANIM_TRAITS_CHOSEN = 7,
    ANIM_DIGIVOLUTIONS = 9,
    ANIM_DIGIVOLUTIONS_CHOSEN = 10,
    ANIM_EXP = 12,
    ANIM_EXP_CHOSEN = 13
};

/* texts of Help_Show */
enum {
    HELP_TEXT_BUTTONS = 6,          /* + BUTTON_ */
    HELP_TEXT_OVERVIEW = 11,
    HELP_TEXT_MOVES = 12,
    HELP_TEXT_TRAITS = 14
};

/* the lists; their rows have a colour of their own each, so that the chosen one can shine */
enum {
    MOVE_ROWS = 6,
    ROW_OWN_MOVE = 5,               /* the move of the species */
    MOVE_ROW_COLORS = 0x31,
    TRAIT_ROWS = 5,
    ROW_OWN_TRAIT = 4,              /* the trait of the species */
    TRAIT_ROW_COLORS = 0x37
};

enum {
    TASK_PRIORITY = 0x11d,
    TITLE_X = 164,                  /* the title in the lower right corner of the main screen */
    TITLE_Y = 176,
    LOWER_FRAME_TILE = 0x380,       /* first tile and palette of the lower frame, which lies on the text layer */
    LOWER_FRAME_PALETTE = 5
};

/* ---- types ---- */

/* a written text and the space it takes */
typedef struct {
    u8 pad0[0x12];
    s16 width;                  /* 0x12: 0 = not in use */
    s16 height;
    u8 pad16[0x12];
} Text;                         /* 0x28 */

/* the task. Windows: NO_WINDOW = not open */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);
    u8 pad14[4];
    u16 priority;               /* 0x18: of the task, also handed over with the picture */
    u8 pad1a[2];
    u16 state;                  /* 0x1c */
    u8 pad1e[2];
    s32 buttonHintsSprite;      /* 0x20: see IMAGE_BUTTON_HINTS */
    s32 upperTitleSprite;       /* 0x24: IMAGE_TITLE_DIGIMON */
    s32 titleSprite;            /* 0x28 */
    u8 pad2c[4];
    s32 listTitleSprite;        /* 0x30: over the own trait of the species */
    DigimonData *digimon;       /* 0x34 */
    u8 upperWindow;             /* 0x38: frame at the upper edge of the sub screen, always there */
    u8 profileWindow;           /* 0x39: overview, sub screen */
    u8 statusWindow;            /* 0x3a: overview, main screen; with the moves on the sub screen */
    u8 helpWindow;              /* 0x3b: overview, main screen: the text about the chosen button */
    u8 traitStatusWindow;       /* 0x3c: traits, sub screen */
    u8 traitWindow;             /* 0x3d: main screen: the chosen trait */
    u8 traitListWindow;         /* 0x3e: main screen */
    u8 moveWindow;              /* 0x3f: moves, sub screen: the chosen move */
    u8 moveListWindow;          /* 0x40: main screen */
    u8 ownTraitWindow;          /* 0x41: traits, main screen: name of the species' own trait */
    u8 pad42[2];
    s32 subPaletteCycle;        /* 0x44 */
    s32 mainPaletteCycle;       /* 0x48 */
    s32 cursor;                 /* 0x4c: task id or NO_TASK */
    s16 choice;                 /* 0x50: BUTTON_ */
    s16 row;                    /* 0x52: of the list */
    u32 flags;                  /* 0x54 */
    Text *texts;                /* 0x58: two: the long help text and the one about the button */
    s16 unusedSubTile;          /* 0x5c: first tiles of the texts; nobody uses the first two */
    s16 unusedMainTile;         /* 0x5e */
    s16 profileTile;            /* 0x60: sub: profile, or status beside the moves */
    s16 moveTile;               /* 0x62: sub: the chosen move, or status beside the traits */
    s16 statusTile;             /* 0x64: main: status, or the list of moves or traits */
    s16 traitTile;              /* 0x66: main: the chosen trait */
    u16 ownTraitTile;           /* 0x68: main */
    s16 buttonsStarted;         /* 0x6a: 0 = the text about the button is written again */
} StatusTask;

/* the cursor's task with the round buttons in its free part */
typedef struct {
    u8 pad0[0x50];
    s16 order[5];               /* 0x50: drawing order of the five buttons, 0 = in front */
    u8 angle;                   /* 0x5a */
    u8 radius;                  /* 0x5b */
    s16 state;                  /* 0x5c: BUTTONS_ */
} RoundMenu;

/* the place of a sprite, in whole pixels */
typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
} Sprite;

/* ---- tables and variables ---- */

/* The same variables as in stats_screen.c of DWDS (the public decompilation of Digimon World DS): task id, screen and three
 * backgrounds. */
/* 0x02170EF8 picture behind the help texts, on the text layer of the main screen */
static BgGraphics sStatusHelpBackground = { 0 };
/* 0x02170EE0 */
static BgGraphics sStatusSubBackground = { 0 };
/* 0x02170F10 */
static BgGraphics sStatusMainBackground = { 0 };
/* 0x02170ED8 */
static s32 sStatusTaskId = 0;
/* 0x02170EDC 0 = the screen is closed */
static StatusTask *sStatusTask = 0;

/* The fields the stylus can touch: x, y, width, height each. */
/* 0x02119158 the traits; the last one is the own trait of the species */
static const s16 sTraitRowAreas[TRAIT_ROWS * 4] = {
    144, 40, 120, 16,
    144, 56, 120, 16,
    144, 72, 120, 16,
    144, 88, 120, 16,
    144, 120, 120, 16,
};

/* 0x02119180 the fifth button has a field, but DigimonStatus_CreateButtons takes only four */
static const s16 sStatusButtonAreas[5 * 4] = {
    176, 8, 40, 40,
    208, 30, 40, 40,
    196, 64, 40, 40,
    156, 64, 40, 40,
    144, 30, 40, 40,
};

/* 0x021191A8 the moves; the last one is the own move of the species */
static const s16 sMoveRowAreas[MOVE_ROWS * 4] = {
    16, 32, 224, 16,
    16, 48, 224, 16,
    16, 64, 224, 16,
    16, 80, 224, 16,
    -983, 96, 224, 16,                  /* so in the ROM: out of reach, the row that is always empty */
    16, 112, 224, 16,
};

/* ---- the functions of this file ---- */

void DigimonStatus_Reopen(void);
void DigimonStatus_OnEnd(void);
void DigimonStatus_Task(void);
void DigimonStatus_LoadBackgrounds(void);
void DigimonStatus_FreeBackgrounds(StatusTask *task);
void DigimonStatus_ShowBackgrounds(StatusTask *task);
void DigimonStatus_ClearVideo(void);
void DigimonStatus_LoadFonts(void);
void DigimonStatus_ReleaseFonts(void);
void DigimonStatus_RequestPicture(void);
void DigimonStatus_UpdatePicture(StatusTask *task);
void DigimonStatus_OpenProfile(StatusTask *task);
void DigimonStatus_CloseProfile(void);
void DigimonStatus_OpenOverviewStats(StatusTask *task);
void DigimonStatus_CloseOverviewStats(void);
void DigimonStatus_OpenTraitStats(StatusTask *task);
void DigimonStatus_CloseTraitStats(void);
void DigimonStatus_OpenMovePanels(StatusTask *task);
void DigimonStatus_CloseMovePanels(void);
void DigimonStatus_OpenTraitPanels(StatusTask *task);
void DigimonStatus_CloseTraitPanels(void);
void DigimonStatus_CreateButtons(StatusTask *task);
void DigimonStatus_HideButtons(StatusTask *task);
void DigimonStatus_DeleteButtons(StatusTask *task);
u8 DigimonStatus_AreButtonsGone(StatusTask *task);
void DigimonStatus_OnButtonCursor(s32 place, s32 unused, RoundMenu *menu);
void DigimonStatus_StartMoveCursor(StatusTask *task);
void DigimonStatus_EndMoveCursor(StatusTask *task);
void DigimonStatus_OnMoveCursor(s32 place, s32 unused, RoundMenu *cursor);
void DigimonStatus_StartTraitCursor(StatusTask *task);
void DigimonStatus_EndTraitCursor(StatusTask *task);
void DigimonStatus_OnTraitCursor(s32 place, s32 unused, RoundMenu *cursor);
void DigimonStatus_DrawTraitName(s16 traitId, u8 window, s16 x, s16 y, u16 tile, s32 unused, u16 flags);

/* ---- functions ---- */

static inline void FreeFile(void *file)
{
    if (file != 0) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, file);
}

/* closes a window at once if it is there */
#define CLOSE_WINDOW(window) \
    if ((window) != NO_WINDOW) { \
        Window_Close(window); \
        (window) = NO_WINDOW; \
    }

/* let a window slide to its place, or shrink; both use the local setup of the case */
#define SLIDE_WINDOW(windowId, x, y, slideSpeed) \
    setup.window = (windowId); \
    setup.goalX = (x); \
    setup.goalY = (y); \
    setup.speed = (slideSpeed); \
    WindowSlide_Start(&setup)

#define SHRINK_WINDOW(windowId) \
    setup.window = (windowId); \
    setup.flags = SHRINK_CLEAR_TEXT; \
    WindowShrink_Start(&setup)

/* 0x0205B398 takes everything of the screen down, but not the task */
void DigimonStatus_Free(StatusTask *task)
{
    DigimonStatus_CloseProfile();
    DigimonStatus_CloseOverviewStats();
    if (task->texts[0].width != 0 && task->texts[0].height != 0) {
        Text_Free(&task->texts[0]);
        memset(&task->texts[0], 0, sizeof(Text));
    }
    if (task->texts[1].width != 0 && task->texts[1].height != 0) {
        Text_Free(&task->texts[1]);
        memset(&task->texts[1], 0, sizeof(Text));
    }
    DigimonStatus_ReleaseFonts();
    DigimonStatus_DeleteButtons(task);
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
    BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
    BattleSprite_End();
    DigimonStatus_FreeBackgrounds(task);
    DigimonStatus_ClearVideo();
    CLOSE_WINDOW(task->upperWindow);
    CLOSE_WINDOW(task->profileWindow);
    CLOSE_WINDOW(task->statusWindow);
    CLOSE_WINDOW(task->helpWindow);
    CLOSE_WINDOW(task->traitStatusWindow);
    CLOSE_WINDOW(task->traitWindow);
    CLOSE_WINDOW(task->traitListWindow);
    CLOSE_WINDOW(task->moveWindow);
    CLOSE_WINDOW(task->moveListWindow);
    CLOSE_WINDOW(task->ownTraitWindow);
    PanelGraphic_ReleaseMain();
    PanelGraphic_ReleaseSub();
    TextFile_Close();
}

/* 0x0205B53C opens the screen for a Digimon */
void DigimonStatus_Open(DigimonData *digimon)
{
    StatusTask *task;
    Text *texts;
    u32 used;

    Screen_SetMode(9);
    BattleSprite_Start(-1, 0x100);
    task = Task_Create(DigimonStatus_Task, TASK_PRIORITY);
    sStatusTaskId = Task_GetId(task);
    sStatusTask = task;
    task->onEnd = DigimonStatus_OnEnd;
    texts = NNS_FndAllocFromExpHeapEx(gHeap, 2 * sizeof(Text), 4);
    if (texts != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        used = Heap_GetUsedSize();
        if (used <= gHeapPeak) {
            used = gHeapPeak;
        }
        gHeapPeak = used;
    }
    task->texts = texts;
    memset(texts, 0, 2 * sizeof(Text));
    task->state = STATUS_SET_UP;
    task->flags = 0;
    task->digimon = digimon;
    task->upperWindow = NO_WINDOW;
    task->statusWindow = NO_WINDOW;
    task->profileWindow = NO_WINDOW;
    task->helpWindow = NO_WINDOW;
    task->traitWindow = NO_WINDOW;
    task->traitStatusWindow = NO_WINDOW;
    task->traitListWindow = NO_WINDOW;
    task->moveWindow = NO_WINDOW;
    task->moveListWindow = NO_WINDOW;
    task->ownTraitWindow = NO_WINDOW;
    task->cursor = NO_TASK;
    task->choice = BUTTON_MOVES;
    DigimonStatus_LoadBackgrounds();
    DigimonStatus_ShowBackgrounds(task);
    Window_SetLayersMain(2, 1);
    Window_SetLayersSub(2, 1);
    DigimonStatus_LoadFonts();
    MenuPanels_Start();
    PanelGraphic_LoadMain(1, 2);
    PanelGraphic_LoadSub(0, 2);
    task->upperWindow = PanelWindow_Open(10, WINDOW_SUB, 0, 0);
    task->upperTitleSprite = Sprite_CreateSub(IMAGE_TITLE_DIGIMON, 0, 0, 15, 0);
    task->buttonHintsSprite = Sprite_CreateMain(IMAGE_BUTTON_HINTS, 16, 168, 15, 0);
    Sprite_SetAnimMain(task->buttonHintsSprite, ANIM_HINTS_BOTH, ANIM_FOREVER);
    task->titleSprite = Sprite_CreateMain(IMAGE_TITLE_STATS, TITLE_X, TITLE_Y, 15, 0);
    task->unusedSubTile = Video_AllocTilesSub(2, 80);
    task->unusedMainTile = Video_AllocTilesMain(2, 48);
    task->profileTile = Video_AllocTilesSub(2, StatusPanel_GetTileCount(0));
    task->moveTile = Video_AllocTilesSub(2, StatusPanel_GetTileCount(0));
    task->statusTile = Video_AllocTilesMain(2, StatusPanel_GetTileCount(0));
    task->traitTile = Video_AllocTilesMain(2, 175);
    task->ownTraitTile = Video_AllocTilesMain(2, 18);
}

/* 0x0205B79C builds the screen up again after one of the two other screens */
void DigimonStatus_Reopen(void)
{
    StatusTask *task;

    Screen_SetMode(9);
    BattleSprite_Start(-1, 0x100);
    task = Task_GetById(sStatusTaskId);
    task->state = STATUS_SET_UP;
    task->flags = 0;
    task->upperWindow = NO_WINDOW;
    task->statusWindow = NO_WINDOW;
    task->profileWindow = NO_WINDOW;
    task->helpWindow = NO_WINDOW;
    task->traitWindow = NO_WINDOW;
    task->traitStatusWindow = NO_WINDOW;
    task->traitListWindow = NO_WINDOW;
    task->moveWindow = NO_WINDOW;
    task->moveListWindow = NO_WINDOW;
    task->ownTraitWindow = NO_WINDOW;
    task->cursor = NO_TASK;
    task->choice = BUTTON_MOVES;
    DigimonStatus_LoadBackgrounds();
    DigimonStatus_ShowBackgrounds(task);
    Window_SetLayersMain(2, 1);
    Window_SetLayersSub(2, 1);
    DigimonStatus_LoadFonts();
    PanelGraphic_LoadMain(1, 2);
    PanelGraphic_LoadSub(0, 2);
    task->upperWindow = PanelWindow_Open(10, WINDOW_SUB, 0, 0);
    task->upperTitleSprite = Sprite_CreateSub(IMAGE_TITLE_DIGIMON, 0, 0, 15, 0);
    task->buttonHintsSprite = Sprite_CreateMain(IMAGE_BUTTON_HINTS, 16, 168, 15, 0);
    Sprite_SetAnimMain(task->buttonHintsSprite, ANIM_HINTS_BOTH, ANIM_FOREVER);
    task->titleSprite = Sprite_CreateMain(IMAGE_TITLE_STATS, TITLE_X, TITLE_Y, 15, 0);
    task->unusedSubTile = Video_AllocTilesSub(2, 80);
    task->unusedMainTile = Video_AllocTilesMain(2, 48);
    task->profileTile = Video_AllocTilesSub(2, StatusPanel_GetTileCount(0));
    task->moveTile = Video_AllocTilesSub(2, StatusPanel_GetTileCount(0));
    task->statusTile = Video_AllocTilesMain(2, StatusPanel_GetTileCount(0));
    task->traitTile = Video_AllocTilesMain(2, 175);
    task->ownTraitTile = Video_AllocTilesMain(2, 18);
}

/* 0x0205B96C called when the task ends */
void DigimonStatus_OnEnd(void)
{
    FreeFile(((StatusTask *)Task_GetCurrent())->texts);
    sStatusTaskId = NO_TASK;
    sStatusTask = 0;
    MenuPanels_Stop();
    PanelGraphic_ReleaseMain();
    PanelGraphic_ReleaseSub();
}

/* 0x0205B9C0 */
u8 DigimonStatus_IsClosed(void)
{
    return sStatusTask == 0;
}

/* 0x0205B9E0 the task: the overview, and by the button chosen there the moves, the traits or one of the two other screens.
 * For those the whole screen is taken down and built up again afterwards. */
void DigimonStatus_Task(void)
{
    StatusTask *task = Task_GetCurrent();

    switch (task->state) {
    case STATUS_SET_UP:
        task->profileWindow = PanelWindow_Open(2, WINDOW_SUB, -17, 7);
        task->statusWindow = PanelWindow_Open(0, 0, -17, 2);
        task->helpWindow = PanelWindow_Open(11, 0, 32, 14);
        DigimonStatus_RequestPicture();
        DigimonStatus_OpenProfile(task);
        DigimonStatus_OpenOverviewStats(task);
        DigimonStatus_CreateButtons(task);
        Sprite_CreateAtMain(IMAGE_TITLE_STATS, TITLE_X, TITLE_Y, 15, 0, task->titleSprite);
        task->state++;
        break;
    case STATUS_SLIDE_IN: {
        WindowSlideSetup setup;

        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) != 0) {
            break;
        }
        SLIDE_WINDOW(task->profileWindow, 1, 7, 1);
        SLIDE_WINDOW(task->statusWindow, 1, 2, 1);
        SLIDE_WINDOW(task->helpWindow, 17, 14, 1);
        task->state++;
        break;
    }
    case STATUS_SLIDE_IN_WAIT: {
        s32 profileDone = WindowSlide_IsDone(task->profileWindow);
        s32 statusDone = WindowSlide_IsDone(task->statusWindow);
        s32 helpDone = WindowSlide_IsDone(task->helpWindow);

        if (profileDone != 0 && statusDone != 0 && helpDone != 0) {
            task->state++;
        }
        break;
    }
    case STATUS_SHOW_HELP:
        Help_Show(HELP_TEXT_OVERVIEW, task->texts, 2, 0, FONT_00, DRAW_SUB);
        task->state = STATUS_OVERVIEW;
        MenuButtons_Start(&task->state, STATUS_LEAVE, KEY_B, 0, 0);
        Sprite_SetAnimMain(task->buttonHintsSprite, ANIM_HINTS_BOTH, ANIM_FOREVER);
        break;
    case STATUS_OVERVIEW:
        break;
    case TO_MOVES: {
        WindowShrinkSetup setup;

        Sprite_SetAnimMain(task->buttonHintsSprite, ANIM_HINTS_BACK, ANIM_FOREVER);
        SHRINK_WINDOW(task->profileWindow);
        SHRINK_WINDOW(task->statusWindow);
        SHRINK_WINDOW(task->helpWindow);
        Help_ClearSmall(2, 0);
        DigimonStatus_CloseProfile();
        DigimonStatus_CloseOverviewStats();
        DigimonStatus_HideButtons(task);
        MenuButtons_End();
        task->state++;
        break;
    }
    case TO_MOVES_WAIT: {
        s32 profileDone = WindowShrink_IsDone(task->profileWindow);
        s32 statusDone = WindowShrink_IsDone(task->statusWindow);
        s32 helpDone = WindowShrink_IsDone(task->helpWindow);
        s32 buttonsDone = DigimonStatus_AreButtonsGone(task);

        if (profileDone != 0 && statusDone != 0 && helpDone != 0 && buttonsDone != 0) {
            task->state++;
        }
        break;
    }
    case TO_MOVES_DONE:
        CLOSE_WINDOW(task->profileWindow);
        CLOSE_WINDOW(task->statusWindow);
        CLOSE_WINDOW(task->helpWindow);
        task->state = MOVES_SET_UP;
        break;
    case TO_TRAITS: {
        WindowShrinkSetup setup;

        SHRINK_WINDOW(task->profileWindow);
        SHRINK_WINDOW(task->statusWindow);
        SHRINK_WINDOW(task->helpWindow);
        Help_ClearSmall(2, 0);
        DigimonStatus_CloseProfile();
        DigimonStatus_CloseOverviewStats();
        DigimonStatus_HideButtons(task);
        MenuButtons_End();
        task->state++;
        break;
    }
    case TO_TRAITS_WAIT: {
        s32 profileDone = WindowShrink_IsDone(task->profileWindow);
        s32 statusDone = WindowShrink_IsDone(task->statusWindow);
        s32 helpDone = WindowShrink_IsDone(task->helpWindow);
        s32 buttonsDone = DigimonStatus_AreButtonsGone(task);

        if (profileDone != 0 && statusDone != 0 && helpDone != 0 && buttonsDone != 0) {
            task->state++;
        }
        break;
    }
    case TO_TRAITS_DONE:
        CLOSE_WINDOW(task->profileWindow);
        CLOSE_WINDOW(task->statusWindow);
        CLOSE_WINDOW(task->helpWindow);
        task->state = TRAITS_SET_UP;
        break;
    case TO_EXP: {
        WindowShrinkSetup setup;

        SHRINK_WINDOW(task->profileWindow);
        SHRINK_WINDOW(task->statusWindow);
        SHRINK_WINDOW(task->helpWindow);
        Help_ClearSmall(2, 0);
        DigimonStatus_CloseProfile();
        DigimonStatus_CloseOverviewStats();
        DigimonStatus_HideButtons(task);
        MenuButtons_End();
        task->state++;
        break;
    }
    case TO_EXP_WAIT: {
        s32 profileDone = WindowShrink_IsDone(task->profileWindow);
        s32 statusDone = WindowShrink_IsDone(task->statusWindow);
        s32 helpDone = WindowShrink_IsDone(task->helpWindow);
        s32 buttonsDone = DigimonStatus_AreButtonsGone(task);

        if (profileDone != 0 && statusDone != 0 && helpDone != 0 && buttonsDone != 0) {
            task->state++;
        }
        break;
    }
    case TO_EXP_DONE:
        CLOSE_WINDOW(task->profileWindow);
        CLOSE_WINDOW(task->statusWindow);
        CLOSE_WINDOW(task->helpWindow);
        task->state = EXP_FADE_OUT;
        break;
    case TO_DIGIVOLUTIONS: {
        WindowShrinkSetup setup;

        SHRINK_WINDOW(task->profileWindow);
        SHRINK_WINDOW(task->statusWindow);
        SHRINK_WINDOW(task->helpWindow);
        Help_ClearSmall(2, 0);
        DigimonStatus_CloseProfile();
        DigimonStatus_CloseOverviewStats();
        DigimonStatus_HideButtons(task);
        MenuButtons_End();
        task->state++;
        break;
    }
    case TO_DIGIVOLUTIONS_WAIT: {
        s32 profileDone = WindowShrink_IsDone(task->profileWindow);
        s32 statusDone = WindowShrink_IsDone(task->statusWindow);
        s32 helpDone = WindowShrink_IsDone(task->helpWindow);
        s32 buttonsDone = DigimonStatus_AreButtonsGone(task);

        if (profileDone != 0 && statusDone != 0 && helpDone != 0 && buttonsDone != 0) {
            task->state++;
        }
        break;
    }
    case TO_DIGIVOLUTIONS_DONE:
        CLOSE_WINDOW(task->profileWindow);
        CLOSE_WINDOW(task->statusWindow);
        CLOSE_WINDOW(task->helpWindow);
        task->state = DIGIVOLUTIONS_FADE_OUT;
        break;

    /* the moves; the Digimon's picture is hidden as long as they are shown */
    case MOVES_SET_UP:
        task->moveWindow = PanelWindow_Open(1, WINDOW_SUB, 32, 7);
        task->moveListWindow = PanelWindow_Open(4, 0, -32, 3);
        task->statusWindow = PanelWindow_Open(0, WINDOW_SUB, -17, 7);
        Help_Show(HELP_TEXT_MOVES, task->texts, 2, 0, FONT_00, DRAW_SUB);
        DigimonStatus_OpenMovePanels(task);
        Sprite_CreateAtMain(IMAGE_TITLE_MOVES, TITLE_X, TITLE_Y, 15, 0, task->titleSprite);
        BattleSprite_AddFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
        Sprite_SetAnimMain(task->buttonHintsSprite, ANIM_HINTS_BACK, ANIM_FOREVER);
        task->state++;
        break;
    case MOVES_SLIDE_IN: {
        WindowSlideSetup setup;

        SLIDE_WINDOW(task->moveWindow, 16, 7, 1);
        SLIDE_WINDOW(task->moveListWindow, 2, 3, 2);
        SLIDE_WINDOW(task->statusWindow, 1, 7, 1);
        task->state++;
        break;
    }
    case MOVES_SLIDE_IN_WAIT: {
        s32 moveDone = WindowSlide_IsDone(task->moveWindow);
        s32 listDone = WindowSlide_IsDone(task->moveListWindow);
        s32 statusDone = WindowSlide_IsDone(task->statusWindow);

        if (moveDone != 0 && listDone != 0 && statusDone != 0) {
            task->state++;
        }
        break;
    }
    case MOVES_START_CURSOR:
        DigimonStatus_StartMoveCursor(task);
        MenuButtons_Start(&task->state, LEAVE_MOVES, KEY_B, 0, 0);
        task->state = MOVES_SHOWN;
        break;
    case MOVES_SHOWN:
        break;
    case LEAVE_MOVES: {
        WindowShrinkSetup setup;

        DigimonStatus_EndMoveCursor(task);
        SHRINK_WINDOW(task->moveWindow);
        SHRINK_WINDOW(task->moveListWindow);
        SHRINK_WINDOW(task->statusWindow);
        DigimonStatus_CloseMovePanels();
        Sound_PlayEffect(SOUND_CANCEL);
        task->state++;
        break;
    }
    case LEAVE_MOVES_WAIT: {
        s32 moveDone = WindowShrink_IsDone(task->moveWindow);
        s32 listDone = WindowShrink_IsDone(task->moveListWindow);
        s32 statusDone = WindowShrink_IsDone(task->statusWindow);

        if (moveDone != 0 && listDone != 0 && statusDone != 0) {
            task->state++;
        }
        break;
    }
    case LEAVE_MOVES_DONE:
        CLOSE_WINDOW(task->moveWindow);
        CLOSE_WINDOW(task->moveListWindow);
        CLOSE_WINDOW(task->statusWindow);
        BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
        task->state = STATUS_SET_UP;
        TextFile_Close();
        break;

    /* the traits */
    case TRAITS_SET_UP:
        task->traitStatusWindow = PanelWindow_Open(0, WINDOW_SUB, -17, 7);
        task->traitWindow = PanelWindow_Open(16, 0, -17, 2);
        task->traitListWindow = PanelWindow_Open(8, 0, 32, 4);
        task->ownTraitWindow = PanelWindow_Open(14, 0, 32, 15);
        Help_Show(HELP_TEXT_TRAITS, task->texts, 2, 0, FONT_00, DRAW_SUB);
        DigimonStatus_OpenTraitPanels(task);
        DigimonStatus_OpenTraitStats(task);
        Sprite_CreateAtMain(IMAGE_TITLE_TRAITS, TITLE_X, TITLE_Y, 15, 0, task->titleSprite);
        task->state++;
        break;
    case TRAITS_SLIDE_IN: {
        WindowSlideSetup setup;

        SLIDE_WINDOW(task->traitStatusWindow, 1, 7, 1);
        SLIDE_WINDOW(task->traitWindow, 1, 2, 1);
        SLIDE_WINDOW(task->traitListWindow, 16, 4, 1);
        SLIDE_WINDOW(task->ownTraitWindow, 16, 15, 1);
        DigimonStatus_DrawTraitName(((Species *)Species_GetRecord(task->digimon->species))->ownTrait,
                                    task->ownTraitWindow, 2, 1, task->ownTraitTile, 2, DRAW_NORMAL);
        task->state++;
        break;
    }
    case TRAITS_SLIDE_IN_WAIT: {
        s32 statusDone = WindowSlide_IsDone(task->traitStatusWindow);
        s32 traitDone = WindowSlide_IsDone(task->traitWindow);
        s32 listDone = WindowSlide_IsDone(task->traitListWindow);
        s32 ownTraitDone = WindowSlide_IsDone(task->ownTraitWindow);

        if (statusDone != 0 && traitDone != 0 && listDone != 0 && ownTraitDone != 0) {
            task->state++;
        }
        break;
    }
    case TRAITS_START_CURSOR:
        DigimonStatus_StartTraitCursor(task);
        MenuButtons_Start(&task->state, LEAVE_TRAITS, KEY_B, 0, 0);
        task->state = TRAITS_SHOWN;
        break;
    case TRAITS_SHOWN:
        break;
    case LEAVE_TRAITS: {
        WindowShrinkSetup setup;

        SHRINK_WINDOW(task->traitStatusWindow);
        SHRINK_WINDOW(task->traitWindow);
        SHRINK_WINDOW(task->traitListWindow);
        SHRINK_WINDOW(task->ownTraitWindow);
        DigimonStatus_CloseTraitStats();
        DigimonStatus_CloseTraitPanels();
        DigimonStatus_EndTraitCursor(task);
        Sound_PlayEffect(SOUND_CANCEL);
        task->state++;
        break;
    }
    case LEAVE_TRAITS_WAIT: {
        s32 statusDone = WindowShrink_IsDone(task->traitStatusWindow);
        s32 traitDone = WindowShrink_IsDone(task->traitWindow);
        s32 listDone = WindowShrink_IsDone(task->traitListWindow);
        s32 ownTraitDone = WindowShrink_IsDone(task->ownTraitWindow);

        if (statusDone != 0 && traitDone != 0 && listDone != 0 && ownTraitDone != 0) {
            task->state++;
        }
        break;
    }
    case LEAVE_TRAITS_DONE:
        CLOSE_WINDOW(task->traitStatusWindow);
        CLOSE_WINDOW(task->traitWindow);
        CLOSE_WINDOW(task->traitListWindow);
        CLOSE_WINDOW(task->ownTraitWindow);
        task->state = STATUS_SET_UP;
        TextFile_Close();
        break;

    /* another screen, then this one again */
    case EXP_FADE_OUT:
        Palette_FadeOutMain(COLORS_BG, 0x100, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, 0x100, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, 0x7fd, 0, 0, 4);
        Palette_FadeOutSub(COLORS_BG, 0x100, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, 0x100, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, 0x7fd, 0, 0, 4);
        task->state++;
        return;
    case EXP_FREE:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        DigimonStatus_Free(task);
        task->state++;
        return;
    case EXP_OPEN:
        SpeciesExp_Open(task->digimon);
        task->state++;
        return;
    case EXP_WAIT:
        if (SpeciesExp_IsOpen() == 0) {
            task->state++;
        }
        return;
    case EXP_REOPEN:
        DigimonStatus_Reopen();
        return;

    case DIGIVOLUTIONS_FADE_OUT:
        Palette_FadeOutMain(COLORS_BG, 0x100, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ, 0x100, 0, 0, 4);
        Palette_FadeOutMain(COLORS_OBJ_EXT, 0x7fd, 0, 0, 4);
        Palette_FadeOutSub(COLORS_BG, 0x100, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ, 0x100, 0, 0, 4);
        Palette_FadeOutSub(COLORS_OBJ_EXT, 0x7fd, 0, 0, 4);
        task->state++;
        return;
    case DIGIVOLUTIONS_FREE:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) == 1) {
            return;
        }
        DigimonStatus_Free(task);
        task->state++;
        return;
    case DIGIVOLUTIONS_OPEN:
        DigivolutionScreen_Open(task->digimon);
        task->state++;
        return;
    case DIGIVOLUTIONS_WAIT:
        if (DigivolutionScreen_IsClosed() == 1) {
            task->state++;
        }
        return;
    case DIGIVOLUTIONS_REOPEN:
        DigimonStatus_Reopen();
        return;

    case STATUS_LEAVE:
        Sound_PlayEffect(SOUND_CANCEL);
        task->state = STATUS_FREE;
        break;
    case STATUS_FREE:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) != 0) {
            break;
        }
        DigimonStatus_Free(task);
        task->state++;
        break;
    case STATUS_END:
        Task_End(task);
        break;
    }
    DigimonStatus_UpdatePicture(task);
}

/* 0x0205CBC0 loads the three backgrounds; palette, characters and screen of each from its list of files */
void DigimonStatus_LoadBackgrounds(void)
{
    char *const *files = Background_GetFiles(BACKGROUND_PATTERN);

    sStatusSubBackground.paletteFile = File_LoadPalette(&sStatusSubBackground.palette, files[0]);
    sStatusSubBackground.charFile = File_LoadChars(&sStatusSubBackground.chars, files[1]);
    sStatusSubBackground.screenFile = File_LoadScreen(&sStatusSubBackground.screen, files[2]);
    files = Background_GetFiles(BACKGROUND_PATTERN);
    sStatusMainBackground.paletteFile = File_LoadPalette(&sStatusMainBackground.palette, files[0]);
    sStatusMainBackground.charFile = File_LoadChars(&sStatusMainBackground.chars, files[1]);
    sStatusMainBackground.screenFile = File_LoadScreen(&sStatusMainBackground.screen, files[2]);
    files = Background_GetFiles(BACKGROUND_LOWER_FRAME);
    sStatusHelpBackground.paletteFile = File_LoadPalette(&sStatusHelpBackground.palette, files[0]);
    sStatusHelpBackground.charFile = File_LoadChars(&sStatusHelpBackground.chars, files[1]);
    sStatusHelpBackground.screenFile = File_LoadScreen(&sStatusHelpBackground.screen, files[2]);
}

/* 0x0205CCC8 stops their moving colours and frees them */
void DigimonStatus_FreeBackgrounds(StatusTask *task)
{
    PaletteCycle_StopSub(task->subPaletteCycle);
    PaletteCycle_StopMain(task->mainPaletteCycle);
    if (sStatusSubBackground.paletteFile != 0) {
        FreeFile(sStatusSubBackground.paletteFile);
        sStatusSubBackground.paletteFile = 0;
    }
    if (sStatusSubBackground.charFile != 0) {
        FreeFile(sStatusSubBackground.charFile);
        sStatusSubBackground.charFile = 0;
    }
    if (sStatusSubBackground.screenFile != 0) {
        FreeFile(sStatusSubBackground.screenFile);
        sStatusSubBackground.screenFile = 0;
    }
    if (sStatusMainBackground.paletteFile != 0) {
        FreeFile(sStatusMainBackground.paletteFile);
        sStatusMainBackground.paletteFile = 0;
    }
    if (sStatusMainBackground.charFile != 0) {
        FreeFile(sStatusMainBackground.charFile);
        sStatusMainBackground.charFile = 0;
    }
    if (sStatusMainBackground.screenFile != 0) {
        FreeFile(sStatusMainBackground.screenFile);
        sStatusMainBackground.screenFile = 0;
    }
    if (sStatusHelpBackground.paletteFile != 0) {
        FreeFile(sStatusHelpBackground.paletteFile);
        sStatusHelpBackground.paletteFile = 0;
    }
    if (sStatusHelpBackground.charFile != 0) {
        FreeFile(sStatusHelpBackground.charFile);
        sStatusHelpBackground.charFile = 0;
    }
    if (sStatusHelpBackground.screenFile != 0) {
        FreeFile(sStatusHelpBackground.screenFile);
        sStatusHelpBackground.screenFile = 0;
    }
}

/* 0x0205CEC0 copies the three backgrounds into the video memory, lets their colours turn and puts all layers at 0, 0 */
void DigimonStatus_ShowBackgrounds(StatusTask *task)
{
    VramRequest request = { 0 };
    ScreenCopy copy = { 0 };
    CharacterData *chars;
    PaletteData *palette;
    ScreenData *screen;
    u32 colors;

    chars = sStatusSubBackground.chars;
    request.src = chars->data;
    request.dst = G2S_GetBG0CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = sStatusSubBackground.palette;
    colors = Palette_GetSize(sStatusSubBackground.paletteFile, palette) >> 1;
    Palette_LoadSub(COLORS_BG, (u16)colors, palette->data);
    task->subPaletteCycle = PaletteCycle_StartSub(2, 14, 6, 1, PALETTE_ENDLESS);
    screen = sStatusSubBackground.screen;
    copy.bg = 0;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 0;
    copy.y = 0;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = 32;
    copy.height = 32;
    copy.src = screen->data;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    Background_CopyScreenSub(&copy);

    chars = sStatusMainBackground.chars;
    request.src = chars->data;
    request.dst = G2_GetBG0CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = sStatusMainBackground.palette;
    colors = Palette_GetSize(sStatusMainBackground.paletteFile, palette) >> 1;
    Palette_LoadMain(COLORS_BG, (u16)colors, palette->data);
    task->mainPaletteCycle = PaletteCycle_StartMain(2, 14, 6, 1, PALETTE_ENDLESS);
    screen = sStatusMainBackground.screen;
    copy.bg = 0;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 0;
    copy.y = 0;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = 32;
    copy.height = 32;
    copy.src = screen->data;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    Background_CopyScreenMain(&copy);

    chars = sStatusHelpBackground.chars;
    request.src = chars->data;
    request.dst = (u8 *)G2_GetBG2CharPtr() + LOWER_FRAME_TILE * 0x20;
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = sStatusHelpBackground.palette;
    colors = Palette_GetSize(sStatusHelpBackground.paletteFile, palette) >> 1;
    Palette_LoadMain(COLORS_BG + LOWER_FRAME_PALETTE * 16, (u16)colors, palette->data);
    screen = sStatusHelpBackground.screen;
    copy.bg = 2;
    copy.firstTile = LOWER_FRAME_TILE;
    copy.palette = LOWER_FRAME_PALETTE;
    copy.x = 0;
    copy.y = 0;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = 32;
    copy.height = 32;
    copy.src = screen->data;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    Background_CopyScreenMain(&copy);

    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
}

/* 0x0205D1C0 clears the video memory of both screens and takes the banks away */
void DigimonStatus_ClearVideo(void)
{
    MIi_CpuClearFast(0, (void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    reg_G2_BLDCNT = 0;

    MIi_CpuClearFast(0, (void *)HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    reg_G2S_DB_BLDCNT = 0;
}

/* 0x0205D268 */
void DigimonStatus_LoadFonts(void)
{
    Font_LoadMain(FONT_DG, 3, 15);
    Font_LoadMain(FONT_00, 5, 15);
    Font_LoadMain(FONT_S, 7, 15);
    Font_LoadMain(FONT_S2, 9, 15);
    Font_LoadSub(FONT_DG, 2, 15);
    Font_LoadSub(FONT_00, 4, 15);
    Font_LoadSub(FONT_S, 6, 15);
    Font_LoadSub(FONT_S2, 8, 15);
}

/* 0x0205D2F0 */
void DigimonStatus_ReleaseFonts(void)
{
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_00);
    Font_ReleaseMain(FONT_S);
    Font_ReleaseMain(FONT_S2);
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_00);
    Font_ReleaseSub(FONT_S);
    Font_ReleaseSub(FONT_S2);
}

/* 0x0205D338 asks for the Digimon's picture; DigimonStatus_UpdatePicture loads it */
void DigimonStatus_RequestPicture(void)
{
    StatusTask *task = Task_GetById(sStatusTaskId);

    if (task != 0) {
        task->flags |= PICTURE_REQUESTED;
    }
}

/* 0x0205D360 every frame: loads the picture for the sub screen if it was asked for, and sets its priority */
void DigimonStatus_UpdatePicture(StatusTask *task)
{
    s32 picture;
    PictureOffset *offset;

    if ((task->flags & PICTURE_REQUESTED) != 0) {
        task->flags &= ~PICTURE_REQUESTED;
        picture = Species_GetBattleSprite(task->digimon->species);
        offset = BattlePicture_GetOffset(picture);
        BattleSprite_CreateLater(picture, offset->x + 192, offset->y + offset->y / 2 + 166, 0, 0, 0, 0, 0, 5,
                                 task->priority, 1, BATTLE_SPRITE_SUB);
    }
    BattleSprite_SetPriority(0, 1, BATTLE_SPRITE_SUB);
}

/* 0x0205D410 overview: the panel with name, species, element and so on */
void DigimonStatus_OpenProfile(StatusTask *task)
{
    ProfilePanelSetup setup;

    setup.digimon = task->digimon;
    setup.window = task->profileWindow;
    setup.x = 1;
    setup.y = 1;
    setup.labelPalette = 0;
    setup.elementPalette = 1;
    setup.friendshipPalette = 2;
    setup.unreadPalette = 14;
    setup.textColors[0] = 0;
    setup.textColors[1] = 0;
    setup.textColors[2] = 0;
    setup.textColors[3] = 0;
    setup.textColors[4] = 0;
    setup.priority = 2;
    setup.bg = 2;
    setup.tile = task->profileTile;
    setup.font = FONT_00;
    setup.flags = DRAW_SUB | DRAW_RIGHT;
    ProfilePanel_Open(0, &setup);
}

/* 0x0205D494 */
void DigimonStatus_CloseProfile(void)
{
    ProfilePanel_DeleteSprites(0);
    ProfilePanel_Close(0);
}

/* 0x0205D4AC overview: the panel with the values */
void DigimonStatus_OpenOverviewStats(StatusTask *task)
{
    StatusPanelSetup setup;

    MI_CpuFill8(&setup, 0, sizeof(setup));
    setup.digimon = task->digimon;
    setup.window = task->statusWindow;
    setup.x = 1;
    setup.y = 5;
    setup.nameX = 1;
    setup.nameY = 1;
    setup.labelPalette = 7;
    setup.hpLabelPalette = 8;
    setup.iconPalette = 9;
    setup.gaugePalette = 14;
    setup.bg = 2;
    setup.tile = task->statusTile;
    setup.font = FONT_00;
    setup.flags = DRAW_NORMAL;
    setup.priority = 1;
    setup.showBonuses = 0;
    StatusPanel_Open(0, &setup);
}

/* 0x0205D544 */
void DigimonStatus_CloseOverviewStats(void)
{
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
}

/* 0x0205D55C traits: the panel with the values, here with the panel of the bonuses beside it */
void DigimonStatus_OpenTraitStats(StatusTask *task)
{
    StatusPanelSetup setup;

    MI_CpuFill8(&setup, 0, sizeof(setup));
    setup.digimon = task->digimon;
    setup.window = task->traitStatusWindow;
    setup.y = 5;
    setup.x = 1;
    setup.nameX = 1;
    setup.nameY = 1;
    setup.labelPalette = 0;
    setup.gaugePalette = 14;
    setup.hpLabelPalette = 1;
    setup.iconPalette = 2;
    setup.bg = 2;
    setup.tile = task->moveTile;
    setup.font = FONT_00;
    setup.flags = DRAW_SUB;
    setup.priority = 2;
    setup.showBonuses = 1;
    StatusPanel_Open(0, &setup);
}

/* 0x0205D5E8 */
void DigimonStatus_CloseTraitStats(void)
{
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
}

/* 0x0205D600 moves: the list, the panel of the first one (empty before the level at which it is learned), and the panel with
 * the values */
void DigimonStatus_OpenMovePanels(StatusTask *task)
{
    StatusPanelSetup status;
    MovePanelSetup move;
    MoveListPanelSetup list;
    Species *species;

    list.digimon = task->digimon;
    species = Species_GetRecord(list.digimon->species);
    list.window = task->moveListWindow;
    list.x = 1;
    list.y = 0;
    list.unreadPalette = 7;
    list.arrowPalette = 8;
    list.headerPalette = 9;
    list.elementPalette = 0;
    list.rangePalettes[0] = 1;
    list.rangePalettes[1] = 2;
    list.rangePalettes[2] = 3;
    list.rangePalettes[3] = 4;
    list.rangePalettes[4] = 5;
    list.rangePalettes[5] = 6;
    list.bg = 2;
    list.tile = task->statusTile;
    list.font = FONT_00;
    list.flags = DRAW_NORMAL;
    MoveListPanel_Open(0, &list);

    if (list.digimon->level >= species->learnLevels[0]) {
        move.moveId = list.digimon->moves[0];
    } else {
        move.moveId = NO_MOVE;
    }
    move.window = task->moveWindow;
    move.x = 0;
    move.y = 4;
    move.nameX = 1;
    move.nameY = 1;
    move.labelPalette = 3;
    move.rangePalette = 5;
    move.elementPalette = 4;
    move.bg = 2;
    move.tile = task->moveTile;
    move.font = FONT_00;
    move.flags = DRAW_SUB;
    MovePanel_Open(0, &move);

    MI_CpuFill8(&status, 0, sizeof(status));
    status.digimon = task->digimon;
    status.window = task->statusWindow;
    status.x = 1;
    status.y = 5;
    status.nameX = 1;
    status.nameY = 1;
    status.labelPalette = 0;
    status.hpLabelPalette = 1;
    status.iconPalette = 2;
    status.gaugePalette = 14;
    status.bg = 2;
    status.tile = task->profileTile;
    status.font = FONT_00;
    status.flags = DRAW_SUB;
    status.priority = 2;
    status.showBonuses = 0;
    StatusPanel_Open(0, &status);
}

/* 0x0205D794 */
void DigimonStatus_CloseMovePanels(void)
{
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
    MovePanel_DeleteSprites(0);
    MovePanel_Close(0);
    MoveListPanel_DeleteSprites(0);
    MoveListPanel_Close(0);
}

/* 0x0205D7CC traits: the list and the panel of the first one */
void DigimonStatus_OpenTraitPanels(StatusTask *task)
{
    TraitPanelSetup trait;
    TraitListPanelSetup list;

    list.window = task->traitListWindow;
    list.x = 0;
    list.y = 0;
    list.digimon = task->digimon;
    list.titlePalette = 1;
    list.bg = 2;
    list.tile = task->statusTile;
    list.font = FONT_00;
    list.flags = DRAW_NORMAL;
    TraitListPanel_Open(0, &list);

    trait.traitId = list.digimon->traits[0];
    trait.traitSpecies = list.digimon->traitSpecies[0];
    trait.window = task->traitWindow;
    trait.x = 1;
    trait.y = 4;
    trait.nameX = 1;
    trait.nameY = 1;
    trait.spritePalette = 0;
    trait.priority = 1;
    trait.bg = 2;
    trait.tile = task->traitTile;
    trait.font = FONT_00;
    trait.flags = DRAW_NORMAL;
    TraitPanel_Open(0, &trait);
}

/* 0x0205D884 */
void DigimonStatus_CloseTraitPanels(void)
{
    TraitListPanel_DeleteSprites(0);
    TraitListPanel_Close(0);
    TraitPanel_DeleteSprites(0);
    TraitPanel_Close(0);
}

/* 0x0205D8AC overview: makes the five round buttons, still hidden, and the cursor over the first four */
void DigimonStatus_CreateButtons(StatusTask *task)
{
    RoundMenu *menu;
    s32 i;

    Sprite_CreateAtMain(IMAGE_ROUND_BUTTON, 164, 50, 0, 0, SPRITE_BUTTON_EQUIPMENT);
    Sprite_CreateAtMain(IMAGE_ROUND_BUTTON, 176, 84, 0, 0, SPRITE_BUTTON_DIGIVOLUTIONS);
    Sprite_CreateAtMain(IMAGE_ROUND_BUTTON, 216, 84, 0, 0, SPRITE_BUTTON_EXP);
    Sprite_CreateAtMain(IMAGE_ROUND_BUTTON, 228, 50, 0, 0, SPRITE_BUTTON_TRAITS);
    Sprite_CreateAtMain(IMAGE_ROUND_BUTTON, 196, 28, 0, 0, SPRITE_BUTTON_MOVES);
    Sprite_AddFlagsMain(SPRITE_BUTTON_MOVES, SPRITE_HIDDEN);
    Sprite_AddFlagsMain(SPRITE_BUTTON_TRAITS, SPRITE_HIDDEN);
    Sprite_AddFlagsMain(SPRITE_BUTTON_EXP, SPRITE_HIDDEN);
    Sprite_AddFlagsMain(SPRITE_BUTTON_DIGIVOLUTIONS, SPRITE_HIDDEN);
    Sprite_AddFlagsMain(SPRITE_BUTTON_EQUIPMENT, SPRITE_HIDDEN);
    Sprite_SetPriorityMain(SPRITE_BUTTON_MOVES, 0);
    Sprite_SetPriorityMain(SPRITE_BUTTON_TRAITS, 0);
    Sprite_SetPriorityMain(SPRITE_BUTTON_EXP, 0);
    Sprite_SetPriorityMain(SPRITE_BUTTON_DIGIVOLUTIONS, 0);
    Sprite_SetPriorityMain(SPRITE_BUTTON_EQUIPMENT, 0);
    Sprite_SetAnimMain(SPRITE_BUTTON_MOVES, ANIM_MOVES, ANIM_FOREVER);
    Sprite_SetAnimMain(SPRITE_BUTTON_TRAITS, ANIM_TRAITS, ANIM_FOREVER);
    Sprite_SetAnimMain(SPRITE_BUTTON_EXP, ANIM_EXP, ANIM_FOREVER);
    Sprite_SetAnimMain(SPRITE_BUTTON_DIGIVOLUTIONS, ANIM_DIGIVOLUTIONS, ANIM_FOREVER);
    Sprite_SetAnimMain(SPRITE_BUTTON_EQUIPMENT, ANIM_EQUIPMENT_GREY, ANIM_FOREVER);

    task->cursor =
        Cursor_Create(CURSOR_SILENT | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->choice, DigimonStatus_OnButtonCursor);
    for (i = 0; i < BUTTONS_IN_USE; i++) {
        Cursor_AddRect(sStatusButtonAreas[i * 4], sStatusButtonAreas[i * 4 + 1], sStatusButtonAreas[i * 4 + 2],
                       sStatusButtonAreas[i * 4 + 3], 0, task->cursor);
    }

    menu = Task_GetById(task->cursor);
    menu->order[BUTTON_MOVES] = 0;
    menu->order[BUTTON_TRAITS] = 1;
    menu->order[BUTTON_EXP] = 2;
    menu->order[BUTTON_DIGIVOLUTIONS] = 3;
    menu->order[BUTTON_EQUIPMENT] = 4;
    Sprite_SetOrderMain(SPRITE_BUTTON_MOVES, menu->order[BUTTON_MOVES] + BUTTON_ORDER);
    Sprite_SetOrderMain(SPRITE_BUTTON_TRAITS, menu->order[BUTTON_TRAITS] + BUTTON_ORDER);
    Sprite_SetOrderMain(SPRITE_BUTTON_EXP, menu->order[BUTTON_EXP] + BUTTON_ORDER);
    Sprite_SetOrderMain(SPRITE_BUTTON_DIGIVOLUTIONS, menu->order[BUTTON_DIGIVOLUTIONS] + BUTTON_ORDER);
    Sprite_SetOrderMain(SPRITE_BUTTON_EQUIPMENT, menu->order[BUTTON_EQUIPMENT] + BUTTON_ORDER);
    *(s16 *)&menu->angle = 0;       /* angle and radius at once */
    menu->state = BUTTONS_START;
}

/* 0x0205DB40 lets the buttons turn out of the screen; they delete themselves then */
void DigimonStatus_HideButtons(StatusTask *task)
{
    RoundMenu *menu = Task_GetById(task->cursor);

    menu->state = BUTTONS_START_LEAVE;
}

/* 0x0205DB58 takes the buttons away at once, and whatever cursor there is */
void DigimonStatus_DeleteButtons(StatusTask *task)
{
    Sprite_DeleteMain(SPRITE_BUTTON_MOVES);
    Sprite_DeleteMain(SPRITE_BUTTON_TRAITS);
    Sprite_DeleteMain(SPRITE_BUTTON_EXP);
    Sprite_DeleteMain(SPRITE_BUTTON_DIGIVOLUTIONS);
    Sprite_DeleteMain(SPRITE_BUTTON_EQUIPMENT);
    if (task->cursor == NO_TASK) {
        return;
    }
    Cursor_End(task->cursor);
    task->cursor = NO_TASK;
}

/* 0x0205DBA8 */
u8 DigimonStatus_AreButtonsGone(StatusTask *task)
{
    return task->cursor == NO_TASK;
}

/* puts one button on the circle, at the local angle */
#define PLACE_BUTTON(button) do { \
    if (angle < 0) { \
        angle += 0xff; \
    } \
    angle %= 0x100; \
    sprite = Sprite_GetMain(button); \
    sprite->x = menu->radius * gCosineTable[angle] / 0x100 + CIRCLE_X; \
    sprite->y = menu->radius * gSineTable[angle] / 0x100 + CIRCLE_Y; \
} while (0)

/* puts the five buttons a fifth of the circle apart */
#define PLACE_BUTTONS(first) do { \
    angle = (first); \
    PLACE_BUTTON(SPRITE_BUTTON_MOVES); \
    angle += BUTTON_DISTANCE; \
    PLACE_BUTTON(SPRITE_BUTTON_TRAITS); \
    angle += BUTTON_DISTANCE; \
    PLACE_BUTTON(SPRITE_BUTTON_EXP); \
    angle += BUTTON_DISTANCE; \
    PLACE_BUTTON(SPRITE_BUTTON_DIGIVOLUTIONS); \
    angle += BUTTON_DISTANCE; \
    PLACE_BUTTON(SPRITE_BUTTON_EQUIPMENT); \
} while (0)

/* moves a button's drawing order one back if it was in front of the chosen one; value is the old order of that one */
#define MOVE_BACK(button) \
    if (menu->order[button] < value) { \
        menu->order[button]++; \
    }

/* 0x0205DBC4 function of the cursor over the round buttons, every frame. The buttons turn in on a circle that grows smaller, wait for a
 * choice and turn out again. */
void DigimonStatus_OnButtonCursor(s32 place, s32 unused, RoundMenu *menu)
{
    s32 cursorId;
    s32 changed;
    StatusTask *task;
    Sprite *sprite;
    s16 angle;
    s32 value;                  /* the next angle or radius; the old order of the chosen button */

    task = Task_GetById(sStatusTaskId);
    cursorId = Task_GetId(menu);
    changed = 0;
    Touch_GetX();
    Touch_GetY();
    switch (menu->state) {
    case BUTTONS_START:
        menu->angle = ANGLE_FAR;
        menu->radius = RADIUS_FAR;
        menu->state++;
        return;
    case BUTTONS_TURN_IN:
        Sprite_ClearFlagsMain(SPRITE_BUTTON_MOVES, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(SPRITE_BUTTON_TRAITS, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(SPRITE_BUTTON_EXP, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(SPRITE_BUTTON_DIGIVOLUTIONS, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(SPRITE_BUTTON_EQUIPMENT, SPRITE_HIDDEN);
        value = menu->angle + 4;
        if ((s16)value < ANGLE_READY) {
            menu->angle = (u8)value;
        } else {
            menu->angle = ANGLE_READY;
            menu->state++;
        }
        menu->radius -= 4;
        if (menu->radius <= RADIUS_READY) {
            menu->radius = RADIUS_READY;
        }
        PLACE_BUTTONS((s16)(menu->angle - QUARTER_TURN));
        return;
    case BUTTONS_SHOW_CHOICE:
        switch (task->choice) {
        case BUTTON_MOVES:
            Sprite_SetAnimMain(SPRITE_BUTTON_MOVES, ANIM_MOVES_CHOSEN, ANIM_FOREVER);
            break;
        case BUTTON_TRAITS:
            Sprite_SetAnimMain(SPRITE_BUTTON_TRAITS, ANIM_TRAITS_CHOSEN, ANIM_FOREVER);
            break;
        }
        Help_ShowSmall((u16)(task->choice + HELP_TEXT_BUTTONS), &task->texts[1], 2, 0, FONT_00, DRAW_NORMAL);
        Cursor_Select(task->choice, task->cursor);
        task->buttonsStarted = 0;
        menu->state = BUTTONS_READY;
        return;
    case BUTTONS_START_LEAVE:
        menu->angle = ANGLE_READY;
        menu->radius = RADIUS_READY;
        menu->state++;
        return;
    case BUTTONS_TURN_OUT:
        menu->angle -= 8;
        if (menu->angle <= ANGLE_FAR) {
            menu->angle = ANGLE_FAR;
            menu->state++;
        }
        value = menu->radius + 8;
        if ((s16)value >= RADIUS_FAR) {
            menu->radius = RADIUS_FAR;
        } else {
            menu->radius = (u8)value;
        }
        PLACE_BUTTONS((s16)(menu->angle - QUARTER_TURN));
        return;
    case BUTTONS_DELETE:
        DigimonStatus_DeleteButtons(task);
        return;
    case BUTTONS_READY:
        if (task->buttonsStarted == 0) {
            changed = 1;
            task->buttonsStarted = 1;
        }
        switch (place) {
        case BUTTON_MOVES:
            if (task->choice == place) {
                break;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            task->choice = place;
            changed = 1;
            break;
        case BUTTON_TRAITS:
            if (task->choice == place) {
                break;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            task->choice = place;
            changed = 1;
            break;
        case BUTTON_EXP:
            if (task->choice == place) {
                break;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            task->choice = place;
            changed = 1;
            break;
        case BUTTON_DIGIVOLUTIONS:
            if (task->choice == place) {
                break;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            task->choice = place;
            changed = 1;
            break;
        case BUTTON_EQUIPMENT:
            if (task->choice == place) {
                break;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            task->choice = place;
            changed = 1;
            break;
        }
        if (changed == 1) {
            Help_ShowSmall((u16)(task->choice + HELP_TEXT_BUTTONS), &task->texts[1], 2, 0, FONT_00, DRAW_NORMAL);
            Sprite_SetAnimMain(SPRITE_BUTTON_MOVES, ANIM_MOVES, ANIM_FOREVER);
            Sprite_SetAnimMain(SPRITE_BUTTON_TRAITS, ANIM_TRAITS, ANIM_FOREVER);
            Sprite_SetAnimMain(SPRITE_BUTTON_EXP, ANIM_EXP, ANIM_FOREVER);
            Sprite_SetAnimMain(SPRITE_BUTTON_DIGIVOLUTIONS, ANIM_DIGIVOLUTIONS, ANIM_FOREVER);
            Sprite_SetAnimMain(SPRITE_BUTTON_EQUIPMENT, ANIM_EQUIPMENT_GREY, ANIM_FOREVER);
            switch (task->choice) {
            case BUTTON_MOVES:
                Sprite_SetAnimMain(SPRITE_BUTTON_MOVES, ANIM_MOVES_CHOSEN, ANIM_FOREVER);
                value = (u16)menu->order[BUTTON_MOVES];
                MOVE_BACK(BUTTON_TRAITS)
                MOVE_BACK(BUTTON_EXP)
                MOVE_BACK(BUTTON_DIGIVOLUTIONS)
                MOVE_BACK(BUTTON_EQUIPMENT)
                menu->order[BUTTON_MOVES] = 0;
                break;
            case BUTTON_TRAITS:
                Sprite_SetAnimMain(SPRITE_BUTTON_TRAITS, ANIM_TRAITS_CHOSEN, ANIM_FOREVER);
                value = (u16)menu->order[BUTTON_TRAITS];
                MOVE_BACK(BUTTON_MOVES)
                MOVE_BACK(BUTTON_EXP)
                MOVE_BACK(BUTTON_DIGIVOLUTIONS)
                MOVE_BACK(BUTTON_EQUIPMENT)
                menu->order[BUTTON_TRAITS] = 0;
                break;
            case BUTTON_EXP:
                Sprite_SetAnimMain(SPRITE_BUTTON_EXP, ANIM_EXP_CHOSEN, ANIM_FOREVER);
                value = (u16)menu->order[BUTTON_EXP];
                MOVE_BACK(BUTTON_MOVES)
                MOVE_BACK(BUTTON_TRAITS)
                MOVE_BACK(BUTTON_DIGIVOLUTIONS)
                MOVE_BACK(BUTTON_EQUIPMENT)
                menu->order[BUTTON_EXP] = 0;
                break;
            case BUTTON_DIGIVOLUTIONS:
                Sprite_SetAnimMain(SPRITE_BUTTON_DIGIVOLUTIONS, ANIM_DIGIVOLUTIONS_CHOSEN, ANIM_FOREVER);
                value = (u16)menu->order[BUTTON_DIGIVOLUTIONS];
                MOVE_BACK(BUTTON_MOVES)
                MOVE_BACK(BUTTON_TRAITS)
                MOVE_BACK(BUTTON_EXP)
                MOVE_BACK(BUTTON_EQUIPMENT)
                menu->order[BUTTON_DIGIVOLUTIONS] = 0;
                break;
            }
            Sprite_SetOrderMain(SPRITE_BUTTON_MOVES, (u16)(menu->order[BUTTON_MOVES] + BUTTON_ORDER));
            Sprite_SetOrderMain(SPRITE_BUTTON_TRAITS, (u16)(menu->order[BUTTON_TRAITS] + BUTTON_ORDER));
            Sprite_SetOrderMain(SPRITE_BUTTON_EXP, (u16)(menu->order[BUTTON_EXP] + BUTTON_ORDER));
            Sprite_SetOrderMain(SPRITE_BUTTON_DIGIVOLUTIONS, (u16)(menu->order[BUTTON_DIGIVOLUTIONS] + BUTTON_ORDER));
            Sprite_SetOrderMain(SPRITE_BUTTON_EQUIPMENT, (u16)(menu->order[BUTTON_EQUIPMENT] + BUTTON_ORDER));
        }
        if (((Keys_Pressed() & KEY_A) && Touch_IsHeld() == 0) || Touch_IsTapInside(56, 168, 56, 16) != 0
            || Cursor_TakeTap(cursorId) != 0) {
            switch (task->choice) {
            case BUTTON_MOVES:
                Sound_PlayEffect(SOUND_CONFIRM);
                task->state = TO_MOVES;
                return;
            case BUTTON_TRAITS:
                Sound_PlayEffect(SOUND_CONFIRM);
                task->state = TO_TRAITS;
                return;
            case BUTTON_EXP:
                Sound_PlayEffect(SOUND_CONFIRM);
                task->state = TO_EXP;
                return;
            case BUTTON_DIGIVOLUTIONS:
                Sound_PlayEffect(SOUND_CONFIRM);
                task->state = TO_DIGIVOLUTIONS;
                return;
            }
        }
        return;
    }
}

/* 0x0205E780 moves: starts the cursor over the six rows, on the first one */
void DigimonStatus_StartMoveCursor(StatusTask *task)
{
    s32 i;

    task->row = 0;
    task->cursor = Cursor_Create(CURSOR_SAME_ROW | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, 0, DigimonStatus_OnMoveCursor);
    for (i = 0; i < MOVE_ROWS; i++) {
        Cursor_AddRect(sMoveRowAreas[i * 4], sMoveRowAreas[i * 4 + 1], sMoveRowAreas[i * 4 + 2], sMoveRowAreas[i * 4 + 3], 0,
                       task->cursor);
    }
    Task_GetById(task->cursor);
    Palette_SetBrightnessMain(task->row + MOVE_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
    Sprite_SetAnimMain(task->buttonHintsSprite, ANIM_HINTS_BACK, ANIM_FOREVER);
}

/* 0x0205E828 */
void DigimonStatus_EndMoveCursor(StatusTask *task)
{
    Palette_SetBrightnessMain(MOVE_ROW_COLORS, MOVE_ROWS, 0);
    if (task->cursor == NO_TASK) {
        return;
    }
    Cursor_End(task->cursor);
    task->cursor = NO_TASK;
}

/* 0x0205E860 function of the cursor over the moves, every frame: shows the chosen move; Y or a tap on the button in the list changes
 * the list between power with range and level */
void DigimonStatus_OnMoveCursor(s32 place, s32 unused, RoundMenu *cursor)
{
    StatusTask *task = Task_GetById(sStatusTaskId);
    s32 changed;

    Task_GetId(cursor);
    changed = 0;
    Touch_GetX();
    Touch_GetY();
    switch (place) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case ROW_OWN_MOVE:
        if (task->row != place) {
            task->row = place;
            changed = 1;
        }
        break;
    default:
        break;
    }
    if (changed == 1) {
        Palette_SetBrightnessMain(MOVE_ROW_COLORS, MOVE_ROWS, 0);
        Palette_SetBrightnessMain(task->row + MOVE_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
        if (task->row == ROW_OWN_MOVE) {
            MovePanel_SetMove(0, ((Species *)Species_GetRecord(task->digimon->species))->ownMove);
        } else {
            MovePanel_SetMove(0, task->digimon->moves[task->row]);
        }
    }
    if ((Keys_Pressed() & KEY_Y) == 0 && Touch_IsTapInside(160, 132, 76, 16) == 0) {
        return;
    }
    MoveListPanel_ToggleView(0, task->digimon);
}

/* 0x0205E968 traits: starts the cursor over the five rows, on the first one */
void DigimonStatus_StartTraitCursor(StatusTask *task)
{
    s32 i;

    task->row = 0;
    task->cursor = Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, 0, DigimonStatus_OnTraitCursor);
    for (i = 0; i < TRAIT_ROWS; i++) {
        Cursor_AddRect(sTraitRowAreas[i * 4], sTraitRowAreas[i * 4 + 1], sTraitRowAreas[i * 4 + 2],
                       sTraitRowAreas[i * 4 + 3], 0, task->cursor);
    }
    Task_GetById(task->cursor);
    Palette_SetBrightnessMain(task->row + TRAIT_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
    Sprite_SetAnimMain(task->buttonHintsSprite, ANIM_HINTS_BACK, ANIM_FOREVER);
    task->listTitleSprite = Sprite_CreateMain(IMAGE_LIST_TITLE, 200, 112, 2, 0);
    Sprite_SetAnimMain(task->listTitleSprite, 2, ANIM_FOREVER);
}

/* 0x0205EA40 */
void DigimonStatus_EndTraitCursor(StatusTask *task)
{
    Palette_SetBrightnessMain(TRAIT_ROW_COLORS, TRAIT_ROWS, 0);
    if (task->cursor != NO_TASK) {
        Cursor_End(task->cursor);
        task->cursor = NO_TASK;
    }
    Sprite_DeleteMain(task->listTitleSprite);
}

/* 0x0205EA80 function of the cursor over the traits, every frame: shows the chosen trait */
void DigimonStatus_OnTraitCursor(s32 place, s32 unused, RoundMenu *cursor)
{
    u32 changed;
    StatusTask *task;

    task = Task_GetById(sStatusTaskId);
    Task_GetId(cursor);
    changed = 0;
    Touch_GetX();
    Touch_GetY();
    if (place != -1 && task->row != place) {
        task->row = place;
        changed = 1;
    }
    if (changed != 1) {
        return;
    }
    Palette_SetBrightnessMain(TRAIT_ROW_COLORS, TRAIT_ROWS, 0);
    Palette_SetBrightnessMain(task->row + TRAIT_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
    switch (task->row) {
    case 0:
        TraitPanel_SetTrait(0, task->digimon->traits[0], task->digimon->traitSpecies[0]);
        break;
    case 1:
        TraitPanel_SetTrait(0, task->digimon->traits[1], task->digimon->traitSpecies[1]);
        break;
    case 2:
        TraitPanel_SetTrait(0, task->digimon->traits[2], task->digimon->traitSpecies[2]);
        break;
    case 3:
        TraitPanel_SetTrait(0, task->digimon->traits[3], task->digimon->traitSpecies[3]);
        break;
    case ROW_OWN_TRAIT:
        TraitPanel_SetTrait(0, ((Species *)Species_GetRecord(task->digimon->species))->ownTrait, -1);
        break;
    }
}

/* 0x0205EBA0 writes a trait's name into a window, nothing for NO_SPECIES_TRAIT */
void DigimonStatus_DrawTraitName(s16 traitId, u8 window, s16 x, s16 y, u16 tile, s32 unused, u16 flags)
{
    Window_FillText(window, x, y, 8, 2, 0);
    if (traitId == NO_SPECIES_TRAIT) {
        Window_Redraw(window);
        return;
    }
    Window_DrawText(window, x, y, 8, 2, Trait_GetName(traitId), tile + 1 + ABSOLUTE_TILE, FONT_00, flags | DRAW_WHITE);
}

/* The small functions behind the status screen: they use none of its data. Scripts start the three screens of the
 * friend list with them, through a table in script_commands.c. */

/* 0x0205EC4C empty; Game_InitModules calls it; it stands in front of the functions of the friend menu */
void FriendMenu_InitNothing(void)
{
}

/* 0x0205EC50 */
void FriendMenu_StartRemove(void)
{
    RemoveFriend_Start();
}

/* 0x0205EC5C */
u8 FriendMenu_IsRemoveDone(void)
{
    return RemoveFriend_IsClosed() == 1;
}

/* 0x0205EC78 */
void FriendMenu_StartShowCode(void)
{
    OwnFriendCode_Start();
}

/* 0x0205EC84 */
u8 FriendMenu_IsShowCodeDone(void)
{
    return OwnFriendCode_IsClosed() == 1;
}

/* 0x0205ECA0 */
void FriendMenu_StartAdd(void)
{
    AddFriend_Start();
}

/* 0x0205ECAC */
u8 FriendMenu_IsAddDone(void)
{
    return AddFriend_IsClosed() == 1;
}

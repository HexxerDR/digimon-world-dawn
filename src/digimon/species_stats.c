/* ov07 0x0229AD08-0x0229DC28, 34 functions, with their tables (0x022A45E8-0x022A4668) and variables (0x022A4830-0x022A4880).
 * Compiler flag: -ipa file (three functions reach several of the variables from one address).
 * SpeciesStats_: the screen "View Stats" of a species, not of a Digimon the player has. The Digivolution screen (digivolution_screen.c)
 * and the gallery (gallery.c) open it. It makes a new Digimon of the species and shows its overview with round buttons, its attacks
 * and its traits.
 * It is nearly the same code as DigimonStatus_ in digimon_status.c. "Moves" in the names are what the game calls attacks.
 * (The public decompilation of Digimon World DS, DWDS, has it as menus/farm_stats/stats_screen.c; nothing here has to do with a
 * farm.) */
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
#include "shared/video.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* StatsTask.state. The buttons and MenuButtons_Start set the ones from 1010 on. */
enum {
    STATS_SET_UP = 0,
    STATS_SLIDE_IN = 1,
    STATS_SLIDE_IN_WAIT = 2,
    STATS_SHOW_HELP = 3,
    STATS_OVERVIEW = 10,            /* SpeciesStats_OnButtonCursor waits for a choice */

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

    STATS_FREE = 900,
    STATS_END = 901,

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
    STATS_LEAVE = 9010
};

/* StatsTask.flags */
enum {
    PICTURE_REQUESTED = 1
};

/* the round buttons, StatsTask.choice; the sprite of a button is its number + 1. The last three are only drawn, in grey */
enum {
    BUTTON_MOVES = 0,
    BUTTON_TRAITS = 1,
    BUTTON_EXP = 2,
    BUTTON_DIGIVOLUTIONS = 3,
    BUTTON_EQUIPMENT = 4,
    BUTTONS = 5,
    BUTTONS_IN_USE = 2,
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
    ANIM_HINTS_BOTH = 1,
    ANIM_HINTS_BACK = 2,
    ANIM_MOVES = 0,
    ANIM_MOVES_CHOSEN = 1,
    ANIM_EQUIPMENT_GREY = 5,        /* the three GREY: the buttons that cannot be chosen here have these */
    ANIM_TRAITS = 6,
    ANIM_TRAITS_CHOSEN = 7,
    ANIM_DIGIVOLUTIONS_GREY = 11,
    ANIM_EXP_GREY = 14
};

/* texts of Help_Show */
enum {
    HELP_TEXT_BUTTONS = 6,          /* + BUTTON_ */
    HELP_TEXT_OVERVIEW = 0xb,       /* "This is the Digimon's status ..." */
    HELP_TEXT_MOVES = 0xc,          /* "Check Digimon attacks" */
    HELP_TEXT_TRAITS = 0xe          /* "Check Digimon characteristics" */
};

/* the lists; their rows have a colour of their own each, so that the chosen one can shine */
enum {
    MOVE_ROWS = 6,
    ROW_OWN_MOVE = 5,               /* the move of the species */
    MOVE_ROW_COLORS = 0x31,
    TRAIT_ROWS = 5,
    TRAIT_ROW_COLORS = 0x37
};

enum {
    NOT_KNOWN = 0xff,               /* DigimonData.expCurve and personality: the panels do not show them for a species */
    TASK_PRIORITY = 0x11d,
    TITLE_X = 164,                  /* the title in the lower right corner of the main screen */
    TITLE_Y = 176,
    LOWER_FRAME_TILE = 0x380,       /* first tile and palette of the lower frame, which lies on the text layer */
    LOWER_FRAME_PALETTE = 5
};

/* ---- types ---- */

typedef struct {
    s16 x, y, width, height;
} Area;

/* a written text and the space it takes */
typedef struct {
    u8 pad0[0x12];
    s16 width;                  /* 0x12: 0 = not in use */
    s16 height;
    u8 pad16[0x12];
} Text;

typedef struct {
    Text helpText;              /* 0x00: the long one */
    Text buttonText;            /* 0x28: about the round button */
    DigimonData digimon;        /* 0x50: made from the species again for every panel */
} StatsData;

/* the task. Windows: NO_WINDOW = not open */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[4];
    u16 priority;               /* 0x18: of the task, also handed over with the picture */
    u8 pad1a[2];
    u16 state;                  /* 0x1c */
    u8 pad1e[2];
    s32 buttonHintsSprite;      /* 0x20 */
    s32 upperTitleSprite;       /* 0x24: IMAGE_TITLE_DIGIMON on the sub screen */
    s32 titleSprite;            /* 0x28 */
    u8 pad2c[4];
    s32 species;                /* 0x30 */
    u8 upperWindow;             /* 0x34: frame at the upper edge of the sub screen, always there */
    u8 profileWindow;           /* 0x35: overview, sub screen */
    u8 statusWindow;            /* 0x36: overview, main screen; with the moves on the sub screen */
    u8 helpWindow;              /* 0x37: overview, main screen: the text about the chosen button */
    u8 traitStatusWindow;       /* 0x38: traits, sub screen */
    u8 traitWindow;             /* 0x39: main screen: the chosen trait */
    u8 traitListWindow;         /* 0x3a: main screen */
    u8 moveWindow;              /* 0x3b: moves, sub screen: the chosen move */
    u8 moveListWindow;          /* 0x3c: main screen */
    u8 pad3d[3];
    s32 subPaletteCycle;        /* 0x40 */
    s32 mainPaletteCycle;       /* 0x44 */
    s32 cursor;                 /* 0x48: task id or NO_TASK */
    s16 choice;                 /* 0x4c: BUTTON_ */
    s16 row;                    /* 0x4e: of the list */
    u32 flags;                  /* 0x50 */
    StatsData *data;            /* 0x54 */
    s16 buttonsStarted;         /* 0x58: 0 = the text about the button is written again */
    u8 pad5a[0xc3];
} StatsTask;

/* the cursor's task with the round buttons in its free part */
typedef struct {
    u8 pad0[0x50];
    s16 order[BUTTONS];         /* 0x50: drawing order of the five buttons, 0 = in front */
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

/* ---- the functions of this file ---- */

void SpeciesStats_OnEnd(void);
void SpeciesStats_Task(void);
void SpeciesStats_StartTraitCursor(StatsTask *task);
void SpeciesStats_EndTraitCursor(StatsTask *task);
void SpeciesStats_OnTraitCursor(s32 place, s32 unused, RoundMenu *cursor);
void SpeciesStats_LoadBackgrounds(void);
void SpeciesStats_FreeBackgrounds(StatsTask *task);
void SpeciesStats_ShowBackgrounds(StatsTask *task);
void SpeciesStats_ClearVideo(void);
void SpeciesStats_LoadFonts(void);
void SpeciesStats_ReleaseFonts(void);
void SpeciesStats_RequestPicture(void);
void SpeciesStats_UpdatePicture(StatsTask *task);
void SpeciesStats_OpenProfile(StatsTask *task);
void SpeciesStats_CloseProfile(void);
void SpeciesStats_OpenOverviewStats(StatsTask *task);
void SpeciesStats_CloseOverviewStats(void);
void SpeciesStats_OpenTraitStats(StatsTask *task);
void SpeciesStats_CloseTraitStats(void);
void SpeciesStats_OpenMovePanels(StatsTask *task);
void SpeciesStats_CloseMovePanels(void);
void SpeciesStats_OpenTraitPanels(StatsTask *task);
void SpeciesStats_CloseTraitPanels(void);
void SpeciesStats_CreateButtons(StatsTask *task);
void SpeciesStats_HideButtons(StatsTask *task);
void SpeciesStats_DeleteButtons(StatsTask *task);
u8 SpeciesStats_AreButtonsGone(StatsTask *task);
void SpeciesStats_OnButtonCursor(s32 place, s32 unused, RoundMenu *menu);
void SpeciesStats_StartMoveCursor(StatsTask *task);
void SpeciesStats_EndMoveCursor(StatsTask *task);
void SpeciesStats_OnMoveCursor(s32 place, s32 unused, RoundMenu *cursor);

/* ---- tables and variables ---- */

/* The fields the stylus can touch. The first two have one size: the compiler puts them in reverse. */

/* 0x022A4610 the four traits; nothing uses the fifth field */
static const Area sStatsTraitRowAreas[TRAIT_ROWS] = {
    { 144,  40, 120,  16 },
    { 144,  56, 120,  16 },
    { 144,  72, 120,  16 },
    { 144,  88, 120,  16 },
    { 144, 120, 120,  16 },
};

/* 0x022A45E8 x, y, width, height of the five round buttons; two are used */
static const s16 sStatsButtonAreas[BUTTONS * 4] = {
    176,   8,  40,  40,
    208,  30,  40,  40,
    196,  64,  40,  40,
    156,  64,  40,  40,
    144,  30,  40,  40,
};

/* 0x022A4638 the last one is the own move of the species */
static const s16 sStatsMoveRowAreas[MOVE_ROWS * 4] = {
    16,    32, 224,  16,
    16,    48, 224,  16,
    16,    64, 224,  16,
    16,    80, 224,  16,
    -983,  96, 224,  16,        /* so in the ROM: out of reach, the row that is always empty */
    16,   112, 224,  16,
};

/* 0x022A4850 the frame behind the help texts, on the text layer of the main screen */
static BgGraphics sStatsHelpBackground = {0};
/* 0x022A4868 */
static BgGraphics sStatsMainBackground = {0};
/* 0x022A4838 */
static BgGraphics sStatsSubBackground = {0};
/* 0x022A4834 0 = the screen is closed */
static StatsTask *sStatsTask = 0;
/* 0x022A4830 */
static s32 sStatsTaskId = 0;

/* ---- functions ---- */

#define FREE_MEMORY(memory) do { \
    if ((memory) != 0) { \
        Heap_CountFree(); \
    } \
    NNS_FndFreeToExpHeap(gHeap, (memory)); \
} while (0)

#define FREE_FILE(field) do { \
    void *file = (field); \
    if (file != 0) { \
        FREE_MEMORY(file); \
        (field) = 0; \
    } \
} while (0)

/* closes a window at once if it is there */
#define CLOSE_WINDOW(window) do { \
    if ((window) != NO_WINDOW) { \
        Window_Close(window); \
        (window) = NO_WINDOW; \
    } \
} while (0)

/* let a window slide to its place, or shrink */
#define SLIDE_WINDOW(setup, windowId, x, y, slideSpeed) \
    setup.window = (windowId); \
    setup.goalX = (x); \
    setup.goalY = (y); \
    setup.speed = (slideSpeed); \
    WindowSlide_Start(&setup)

#define SHRINK_WINDOW(setup, windowId) \
    setup.window = (windowId); \
    setup.flags = SHRINK_CLEAR_TEXT; \
    WindowShrink_Start(&setup)

/* the Digimon that the panels show: a new one of the species */
#define MAKE_DIGIMON() \
    Digimon_Init(task->species, &task->data->digimon); \
    task->data->digimon.expCurve = NOT_KNOWN; \
    task->data->digimon.personality = NOT_KNOWN

/* 0x0229AD08 takes everything of the screen down, but not the task */
void SpeciesStats_Free(StatsTask *task)
{
    SpeciesStats_CloseProfile();
    SpeciesStats_CloseOverviewStats();
    if (task->data->helpText.width != 0 && task->data->helpText.height != 0) {
        Text_Free(&task->data->helpText);
        memset(&task->data->helpText, 0, sizeof(Text));
    }
    if (task->data->buttonText.width != 0 && task->data->buttonText.height != 0) {
        Text_Free(&task->data->buttonText);
        memset(&task->data->buttonText, 0, sizeof(Text));
    }
    SpeciesStats_ReleaseFonts();
    SpeciesStats_DeleteButtons(task);
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
    BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
    BattleSprite_End();
    SpeciesStats_FreeBackgrounds(task);
    SpeciesStats_ClearVideo();
    CLOSE_WINDOW(task->upperWindow);
    CLOSE_WINDOW(task->profileWindow);
    CLOSE_WINDOW(task->statusWindow);
    CLOSE_WINDOW(task->helpWindow);
    CLOSE_WINDOW(task->traitStatusWindow);
    CLOSE_WINDOW(task->traitWindow);
    CLOSE_WINDOW(task->traitListWindow);
    CLOSE_WINDOW(task->moveWindow);
    CLOSE_WINDOW(task->moveListWindow);
    PanelGraphic_ReleaseMain();
    PanelGraphic_ReleaseSub();
}

/* 0x0229AE90 opens the screen for a species */
void SpeciesStats_Open(s32 species)
{
    StatsTask *task;
    StatsData *data;
    u32 used;

    Screen_SetMode(9);
    BattleSprite_Start(-1, 0);
    task = Task_Create(SpeciesStats_Task, TASK_PRIORITY);
    sStatsTaskId = Task_GetId(task);
    sStatsTask = task;
    task->onEnd = SpeciesStats_OnEnd;
    data = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(StatsData), 4);
    if (data != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        used = Heap_GetUsedSize();
        if (used <= gHeapPeak) {
            used = gHeapPeak;
        }
        gHeapPeak = used;
    }
    task->data = data;
    memset(data, 0, sizeof(StatsData));
    task->species = species;
    task->state = STATS_SET_UP;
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
    task->cursor = NO_TASK;
    task->choice = BUTTON_MOVES;
    SpeciesStats_LoadBackgrounds();
    SpeciesStats_ShowBackgrounds(task);
    Window_SetLayersMain(2, 1);
    Window_SetLayersSub(2, 1);
    SpeciesStats_LoadFonts();
    PanelGraphic_LoadMain(1, 2);
    PanelGraphic_LoadSub(0, 2);
    task->upperWindow = PanelWindow_Open(10, WINDOW_SUB, 0, 0);
    task->upperTitleSprite = Sprite_CreateSub(IMAGE_TITLE_DIGIMON, 0, 0, 15, 0);
    task->buttonHintsSprite = Sprite_CreateMain(IMAGE_BUTTON_HINTS, 16, 168, 15, 0);
    Sprite_SetAnimMain(task->buttonHintsSprite, ANIM_HINTS_BOTH, ANIM_FOREVER);
    task->titleSprite = Sprite_CreateMain(IMAGE_TITLE_STATS, TITLE_X, TITLE_Y, 15, 0);
}

/* 0x0229B060 called when the task ends */
void SpeciesStats_OnEnd(void)
{
    StatsData *data = ((StatsTask *)Task_GetCurrent())->data;

    FREE_MEMORY(data);
    sStatsTaskId = NO_TASK;
    sStatsTask = 0;
}

/* 0x0229B0A8 */
u8 SpeciesStats_IsClosed(void)
{
    return sStatsTask == 0;
}

/* 0x0229B0C8 the task: the overview, and by the button chosen there the moves or the traits */
void SpeciesStats_Task(void)
{
    StatsTask *task;
    WindowSlideSetup overviewSlide;
    WindowSlideSetup movesSlide;
    WindowSlideSetup traitsSlide;
    WindowShrinkSetup toMovesShrink;
    WindowShrinkSetup toTraitsShrink;
    WindowShrinkSetup movesShrink;
    WindowShrinkSetup traitsShrink;
    s32 firstDone;
    s32 secondDone;
    s32 thirdDone;
    s32 buttonsDone;

    task = Task_GetCurrent();

    switch (task->state) {
    case STATS_SET_UP:
        task->profileWindow = PanelWindow_Open(2, WINDOW_SUB, -17, 7);
        task->statusWindow = PanelWindow_Open(0, 0, -17, 2);
        task->helpWindow = PanelWindow_Open(11, 0, 32, 14);
        SpeciesStats_RequestPicture();
        SpeciesStats_OpenProfile(task);
        SpeciesStats_OpenOverviewStats(task);
        Sprite_CreateAtMain(IMAGE_TITLE_STATS, TITLE_X, TITLE_Y, 15, 0, task->titleSprite);
        task->state++;
        break;
    case STATS_SLIDE_IN:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) != 0) {
            break;
        }
        SLIDE_WINDOW(overviewSlide, task->profileWindow, 1, 7, 1);
        SLIDE_WINDOW(overviewSlide, task->statusWindow, 1, 2, 1);
        SLIDE_WINDOW(overviewSlide, task->helpWindow, 17, 14, 1);
        SpeciesStats_CreateButtons(task);
        task->state++;
        break;
    case STATS_SLIDE_IN_WAIT:
        firstDone = WindowSlide_IsDone(task->profileWindow);
        secondDone = WindowSlide_IsDone(task->statusWindow);
        thirdDone = WindowSlide_IsDone(task->helpWindow);
        if (firstDone && secondDone && thirdDone) {
            task->state++;
        }
        break;
    case STATS_SHOW_HELP:
        Help_Show(HELP_TEXT_OVERVIEW, &task->data->helpText, 2, 0, FONT_00, DRAW_SUB);
        task->state = STATS_OVERVIEW;
        MenuButtons_Start(&task->state, STATS_LEAVE, KEY_B, 0, 0);
        Sprite_SetAnimMain(task->buttonHintsSprite, ANIM_HINTS_BOTH, ANIM_FOREVER);
        break;
    case TO_MOVES:
        SHRINK_WINDOW(toMovesShrink, task->profileWindow);
        SHRINK_WINDOW(toMovesShrink, task->statusWindow);
        SHRINK_WINDOW(toMovesShrink, task->helpWindow);
        Help_ClearSmall(2, 0);
        SpeciesStats_CloseProfile();
        SpeciesStats_CloseOverviewStats();
        SpeciesStats_HideButtons(task);
        MenuButtons_End();
        Sprite_SetAnimMain(task->buttonHintsSprite, ANIM_HINTS_BACK, ANIM_FOREVER);
        task->state++;
        break;
    case TO_MOVES_WAIT:
        firstDone = WindowShrink_IsDone(task->profileWindow);
        secondDone = WindowShrink_IsDone(task->statusWindow);
        thirdDone = WindowShrink_IsDone(task->helpWindow);
        buttonsDone = SpeciesStats_AreButtonsGone(task);
        if (firstDone && secondDone && thirdDone && buttonsDone) {
            task->state++;
        }
        break;
    case TO_MOVES_DONE:
        CLOSE_WINDOW(task->profileWindow);
        CLOSE_WINDOW(task->statusWindow);
        CLOSE_WINDOW(task->helpWindow);
        task->state = MOVES_SET_UP;
        break;
    case TO_TRAITS:
        SHRINK_WINDOW(toTraitsShrink, task->profileWindow);
        SHRINK_WINDOW(toTraitsShrink, task->statusWindow);
        SHRINK_WINDOW(toTraitsShrink, task->helpWindow);
        Help_ClearSmall(2, 0);
        SpeciesStats_CloseProfile();
        SpeciesStats_CloseOverviewStats();
        SpeciesStats_HideButtons(task);
        MenuButtons_End();
        task->state++;
        break;
    case TO_TRAITS_WAIT:
        firstDone = WindowShrink_IsDone(task->profileWindow);
        secondDone = WindowShrink_IsDone(task->statusWindow);
        thirdDone = WindowShrink_IsDone(task->helpWindow);
        buttonsDone = SpeciesStats_AreButtonsGone(task);
        if (firstDone && secondDone && thirdDone && buttonsDone) {
            task->state++;
        }
        break;
    case TO_TRAITS_DONE:
        CLOSE_WINDOW(task->profileWindow);
        CLOSE_WINDOW(task->statusWindow);
        CLOSE_WINDOW(task->helpWindow);
        task->state = TRAITS_SET_UP;
        break;
    case MOVES_SET_UP:
        task->moveWindow = PanelWindow_Open(1, WINDOW_SUB, 32, 7);
        task->moveListWindow = PanelWindow_Open(4, 0, -32, 3);
        task->statusWindow = PanelWindow_Open(0, WINDOW_SUB, -17, 7);
        Help_Show(HELP_TEXT_MOVES, &task->data->helpText, 2, 0, FONT_00, DRAW_SUB);
        SpeciesStats_OpenMovePanels(task);
        Sprite_CreateAtMain(IMAGE_TITLE_MOVES, TITLE_X, TITLE_Y, 15, 0, task->titleSprite);
        BattleSprite_AddFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
        task->state++;
        break;
    case MOVES_SLIDE_IN:
        SLIDE_WINDOW(movesSlide, task->moveWindow, 16, 7, 1);
        SLIDE_WINDOW(movesSlide, task->moveListWindow, 2, 3, 2);
        SLIDE_WINDOW(movesSlide, task->statusWindow, 1, 7, 1);
        task->state++;
        break;
    case MOVES_SLIDE_IN_WAIT:
        firstDone = WindowSlide_IsDone(task->moveWindow);
        secondDone = WindowSlide_IsDone(task->moveListWindow);
        thirdDone = WindowSlide_IsDone(task->statusWindow);
        if (firstDone && secondDone && thirdDone) {
            task->state++;
        }
        break;
    case MOVES_START_CURSOR:
        SpeciesStats_StartMoveCursor(task);
        MenuButtons_Start(&task->state, LEAVE_MOVES, KEY_B, 0, 0);
        task->state = MOVES_SHOWN;
        break;
    case LEAVE_MOVES:
        Sound_PlayEffect(SOUND_CANCEL);
        SpeciesStats_EndMoveCursor(task);
        SHRINK_WINDOW(movesShrink, task->moveWindow);
        SHRINK_WINDOW(movesShrink, task->moveListWindow);
        SHRINK_WINDOW(movesShrink, task->statusWindow);
        SpeciesStats_CloseMovePanels();
        task->state++;
        break;
    case LEAVE_MOVES_WAIT:
        firstDone = WindowShrink_IsDone(task->moveWindow);
        secondDone = WindowShrink_IsDone(task->moveListWindow);
        thirdDone = WindowShrink_IsDone(task->statusWindow);
        if (firstDone && secondDone && thirdDone) {
            task->state++;
        }
        break;
    case LEAVE_MOVES_DONE:
        CLOSE_WINDOW(task->moveWindow);
        CLOSE_WINDOW(task->moveListWindow);
        CLOSE_WINDOW(task->statusWindow);
        BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
        task->state = STATS_SET_UP;
        break;
    case TRAITS_SET_UP:
        task->traitStatusWindow = PanelWindow_Open(0, WINDOW_SUB, -17, 7);
        task->traitWindow = PanelWindow_Open(16, 0, -17, 2);
        task->traitListWindow = PanelWindow_Open(8, 0, 32, 4);
        Help_Show(HELP_TEXT_TRAITS, &task->data->helpText, 2, 0, FONT_00, DRAW_SUB);
        SpeciesStats_OpenTraitPanels(task);
        SpeciesStats_OpenTraitStats(task);
        Sprite_CreateAtMain(IMAGE_TITLE_TRAITS, TITLE_X, TITLE_Y, 15, 0, task->titleSprite);
        task->state++;
        break;
    case TRAITS_SLIDE_IN:
        SLIDE_WINDOW(traitsSlide, task->traitStatusWindow, 1, 7, 1);
        SLIDE_WINDOW(traitsSlide, task->traitWindow, 1, 2, 1);
        SLIDE_WINDOW(traitsSlide, task->traitListWindow, 16, 4, 1);
        task->state++;
        break;
    case TRAITS_SLIDE_IN_WAIT:
        firstDone = WindowSlide_IsDone(task->traitStatusWindow);
        secondDone = WindowSlide_IsDone(task->traitWindow);
        thirdDone = WindowSlide_IsDone(task->traitListWindow);
        if (firstDone && secondDone && thirdDone) {
            task->state++;
        }
        break;
    case TRAITS_START_CURSOR:
        SpeciesStats_StartTraitCursor(task);
        MenuButtons_Start(&task->state, LEAVE_TRAITS, KEY_B, 0, 0);
        task->state = TRAITS_SHOWN;
        break;
    case LEAVE_TRAITS:
        Sound_PlayEffect(SOUND_CANCEL);
        SHRINK_WINDOW(traitsShrink, task->traitStatusWindow);
        SHRINK_WINDOW(traitsShrink, task->traitWindow);
        SHRINK_WINDOW(traitsShrink, task->traitListWindow);
        SpeciesStats_CloseTraitStats();
        SpeciesStats_CloseTraitPanels();
        SpeciesStats_EndTraitCursor(task);
        task->state++;
        break;
    case LEAVE_TRAITS_WAIT:
        firstDone = WindowShrink_IsDone(task->traitStatusWindow);
        secondDone = WindowShrink_IsDone(task->traitWindow);
        thirdDone = WindowShrink_IsDone(task->traitListWindow);
        if (firstDone && secondDone && thirdDone) {
            task->state++;
        }
        break;
    case LEAVE_TRAITS_DONE:
        CLOSE_WINDOW(task->traitStatusWindow);
        CLOSE_WINDOW(task->traitWindow);
        CLOSE_WINDOW(task->traitListWindow);
        task->state = STATS_SET_UP;
        break;
    case STATS_LEAVE:
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        Sound_PlayEffect(SOUND_CANCEL);
        task->state = STATS_FREE;
        break;
    case STATS_FREE:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) != 0 || Palette_IsFadingSub(PALETTE_EFFECT_ALL) != 0) {
            break;
        }
        SpeciesStats_Free(task);
        task->state++;
        break;
    case STATS_END:
        Task_End(task);
        break;
    case STATS_OVERVIEW:
    case MOVES_SHOWN:
    case TRAITS_SHOWN:
        break;
    }
    SpeciesStats_UpdatePicture(task);
}

/* 0x0229BC74 the cursor over the traits; the empty rows get no place */
void SpeciesStats_StartTraitCursor(StatsTask *task)
{
    Species *species;

    species = Species_GetRecord(task->species);
    task->row = 0;
    task->cursor = Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, 0, SpeciesStats_OnTraitCursor);
    if (species->traits[0] != NO_SPECIES_TRAIT) {
        Cursor_AddRect(sStatsTraitRowAreas[0].x, sStatsTraitRowAreas[0].y, sStatsTraitRowAreas[0].width,
                       sStatsTraitRowAreas[0].height, 0, task->cursor);
    }
    if (species->traits[1] != NO_SPECIES_TRAIT) {
        Cursor_AddRect(sStatsTraitRowAreas[1].x, sStatsTraitRowAreas[1].y, sStatsTraitRowAreas[1].width,
                       sStatsTraitRowAreas[1].height, 0, task->cursor);
    }
    if (species->traits[2] != NO_SPECIES_TRAIT) {
        Cursor_AddRect(sStatsTraitRowAreas[2].x, sStatsTraitRowAreas[2].y, sStatsTraitRowAreas[2].width,
                       sStatsTraitRowAreas[2].height, 0, task->cursor);
    }
    if (species->traits[3] != NO_SPECIES_TRAIT) {
        Cursor_AddRect(sStatsTraitRowAreas[3].x, sStatsTraitRowAreas[3].y, sStatsTraitRowAreas[3].width,
                       sStatsTraitRowAreas[3].height, 0, task->cursor);
    }
    Task_GetById(task->cursor);
    Palette_SetBrightnessMain(task->row + TRAIT_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
    Sprite_SetAnimMain(task->buttonHintsSprite, ANIM_HINTS_BACK, ANIM_FOREVER);
}

/* 0x0229BD9C */
void SpeciesStats_EndTraitCursor(StatsTask *task)
{
    Palette_SetBrightnessMain(TRAIT_ROW_COLORS, TRAIT_ROWS, 0);
    if (task->cursor == NO_TASK) {
        return;
    }
    Cursor_End(task->cursor);
    task->cursor = NO_TASK;
}

/* 0x0229BDD4 function of the cursor over the traits, every frame: shows the chosen one */
void SpeciesStats_OnTraitCursor(s32 place, s32 unused, RoundMenu *cursor)
{
    s32 changed;
    StatsTask *task;
    Species *species;

    task = Task_GetById(sStatsTaskId);
    Task_GetId(cursor);
    changed = 0;
    Touch_GetX();
    Touch_GetY();
    if (place != -1 && task->row != place) {
        changed = 1;
        task->row = place;
    }
    if (changed == 1) {
        Palette_SetBrightnessMain(TRAIT_ROW_COLORS, TRAIT_ROWS, 0);
        Palette_SetBrightnessMain(task->row + TRAIT_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
        species = Species_GetRecord(task->species);
        switch (task->row) {
        case 0:
            TraitPanel_SetTrait(0, species->traits[0], -1);
            break;
        case 1:
            TraitPanel_SetTrait(0, species->traits[1], -1);
            break;
        case 2:
            TraitPanel_SetTrait(0, species->traits[2], -1);
            break;
        case 3:
            TraitPanel_SetTrait(0, species->traits[3], -1);
            break;
        }
    }
}

/* 0x0229BEC4 loads the three backgrounds; palette, characters and screen of each from its list of files */
void SpeciesStats_LoadBackgrounds(void)
{
    char *const *files;

    files = Background_GetFiles(BACKGROUND_PATTERN);
    sStatsSubBackground.paletteFile = File_LoadPalette(&sStatsSubBackground.palette, files[0]);
    sStatsSubBackground.charFile = File_LoadChars(&sStatsSubBackground.chars, files[1]);
    sStatsSubBackground.screenFile = File_LoadScreen(&sStatsSubBackground.screen, files[2]);
    files = Background_GetFiles(BACKGROUND_PATTERN);
    sStatsMainBackground.paletteFile = File_LoadPalette(&sStatsMainBackground.palette, files[0]);
    sStatsMainBackground.charFile = File_LoadChars(&sStatsMainBackground.chars, files[1]);
    sStatsMainBackground.screenFile = File_LoadScreen(&sStatsMainBackground.screen, files[2]);
    files = Background_GetFiles(BACKGROUND_LOWER_FRAME);
    sStatsHelpBackground.paletteFile = File_LoadPalette(&sStatsHelpBackground.palette, files[0]);
    sStatsHelpBackground.charFile = File_LoadChars(&sStatsHelpBackground.chars, files[1]);
    sStatsHelpBackground.screenFile = File_LoadScreen(&sStatsHelpBackground.screen, files[2]);
}

/* 0x0229BFCC stops their moving colours and frees them */
void SpeciesStats_FreeBackgrounds(StatsTask *task)
{
    PaletteCycle_StopSub(task->subPaletteCycle);
    PaletteCycle_StopMain(task->mainPaletteCycle);
    FREE_FILE(sStatsSubBackground.paletteFile);
    FREE_FILE(sStatsSubBackground.charFile);
    FREE_FILE(sStatsSubBackground.screenFile);
    FREE_FILE(sStatsMainBackground.paletteFile);
    FREE_FILE(sStatsMainBackground.charFile);
    FREE_FILE(sStatsMainBackground.screenFile);
    FREE_FILE(sStatsHelpBackground.paletteFile);
    FREE_FILE(sStatsHelpBackground.charFile);
    FREE_FILE(sStatsHelpBackground.screenFile);
}

/* 0x0229C1C4 puts them into video memory and starts their moving colours */
void SpeciesStats_ShowBackgrounds(StatsTask *task)
{
    VramRequest request = {0};
    ScreenCopy copy = {0};
    CharacterData *chars;
    PaletteData *palette;
    ScreenData *screen;
    u32 colorCount;

    chars = sStatsSubBackground.chars;
    request.src = chars->data;
    request.dst = G2S_GetBG0CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = sStatsSubBackground.palette;
    colorCount = (u16)Palette_GetSize(sStatsSubBackground.paletteFile, palette);    /* here still in bytes */
    Palette_LoadSub(COLORS_BG, colorCount >> 1, palette->data);
    task->subPaletteCycle = PaletteCycle_StartSub(2, 0xe, 6, 1, PALETTE_ENDLESS);
    screen = sStatsSubBackground.screen;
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

    chars = sStatsMainBackground.chars;
    request.src = chars->data;
    request.dst = G2_GetBG0CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = sStatsMainBackground.palette;
    colorCount = Palette_GetSize(sStatsMainBackground.paletteFile, palette) >> 1;
    Palette_LoadMain(COLORS_BG, (u16)colorCount, palette->data);
    task->mainPaletteCycle = PaletteCycle_StartMain(2, 0xe, 6, 1, PALETTE_ENDLESS);
    screen = sStatsMainBackground.screen;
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

    chars = sStatsHelpBackground.chars;
    request.src = chars->data;
    request.dst = (u8 *)G2_GetBG2CharPtr() + LOWER_FRAME_TILE * 0x20;
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = sStatsHelpBackground.palette;
    colorCount = Palette_GetSize(sStatsHelpBackground.paletteFile, palette) >> 1;
    Palette_LoadMain(COLORS_BG + LOWER_FRAME_PALETTE * 16, (u16)colorCount, palette->data);
    screen = sStatsHelpBackground.screen;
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

/* 0x0229C4C4 clears the video memory of both engines and gives its banks back */
void SpeciesStats_ClearVideo(void)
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

/* 0x0229C56C */
void SpeciesStats_LoadFonts(void)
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

/* 0x0229C5F4 */
void SpeciesStats_ReleaseFonts(void)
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

/* 0x0229C63C lets SpeciesStats_UpdatePicture make the picture */
void SpeciesStats_RequestPicture(void)
{
    StatsTask *task = Task_GetById(sStatsTaskId);

    if (task != NULL) {
        task->flags |= PICTURE_REQUESTED;
    }
}

/* 0x0229C664 the big picture of the species on the sub screen, every frame */
void SpeciesStats_UpdatePicture(StatsTask *task)
{
    if (task->flags & PICTURE_REQUESTED) {
        s32 picture;
        PictureOffset *offset;

        task->flags &= ~PICTURE_REQUESTED;
        picture = Species_GetBattleSprite(task->species);
        offset = BattlePicture_GetOffset(picture);
        BattleSprite_CreateLater(picture, offset->x + 192, offset->y + offset->y / 2 + 166, 0, 0, 0, 0, 0, 5,
                                 task->priority, 1, BATTLE_SPRITE_SUB);
    }
    BattleSprite_SetPriority(0, 3, BATTLE_SPRITE_SUB);
}

/* 0x0229C710 the overview's panel on the sub screen */
void SpeciesStats_OpenProfile(StatsTask *task)
{
    ProfilePanelSetup setup;

    MAKE_DIGIMON();
    setup.digimon = &task->data->digimon;
    setup.window = task->profileWindow;
    setup.x = 1;
    setup.y = 1;
    setup.labelPalette = 0;
    setup.elementPalette = 1;
    setup.friendshipPalette = 2;
    setup.unreadPalette = 0xe;
    setup.textColors[0] = 0;
    setup.textColors[1] = 0;
    setup.textColors[2] = 0;
    setup.textColors[3] = 0;
    setup.textColors[4] = 0;
    setup.priority = 2;
    setup.bg = 2;
    setup.tile = 0x50;
    setup.font = FONT_00;
    setup.flags = DRAW_SUB | DRAW_RIGHT;
    ProfilePanel_Open(0, &setup);
}

/* 0x0229C7BC */
void SpeciesStats_CloseProfile(void)
{
    ProfilePanel_DeleteSprites(0);
    ProfilePanel_Close(0);
}

/* 0x0229C7D4 the overview's panel on the main screen */
void SpeciesStats_OpenOverviewStats(StatsTask *task)
{
    StatusPanelSetup setup;

    MI_CpuFill8(&setup, 0, sizeof(setup));
    MAKE_DIGIMON();
    setup.digimon = &task->data->digimon;
    setup.window = task->statusWindow;
    setup.y = 5;
    setup.x = 1;
    setup.nameX = 1;
    setup.nameY = 1;
    setup.labelPalette = 7;
    setup.hpLabelPalette = 8;
    setup.iconPalette = 9;
    setup.gaugePalette = 0xe;
    setup.bg = 2;
    setup.tile = 0x30;
    setup.font = FONT_00;
    setup.flags = DRAW_NORMAL;
    setup.priority = 1;
    setup.showBonuses = 0;
    StatusPanel_Open(0, &setup);
}

/* 0x0229C894 */
void SpeciesStats_CloseOverviewStats(void)
{
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
}

/* 0x0229C8AC the status beside the traits, on the sub screen */
void SpeciesStats_OpenTraitStats(StatsTask *task)
{
    StatusPanelSetup setup;

    MI_CpuFill8(&setup, 0, sizeof(setup));
    MAKE_DIGIMON();
    setup.digimon = &task->data->digimon;
    setup.window = task->traitStatusWindow;
    setup.x = 1;
    setup.y = 5;
    setup.nameX = 1;
    setup.nameY = 1;
    setup.labelPalette = 0;
    setup.hpLabelPalette = 1;
    setup.iconPalette = 2;
    setup.gaugePalette = 0xe;
    setup.bg = 2;
    setup.tile = 0x50;
    setup.font = FONT_00;
    setup.flags = DRAW_SUB;
    setup.priority = 2;
    setup.showBonuses = 1;
    StatusPanel_Open(0, &setup);
}

/* 0x0229C960 */
void SpeciesStats_CloseTraitStats(void)
{
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
}

/* 0x0229C978 the list of moves on the main screen, the first move and the status on the sub screen */
void SpeciesStats_OpenMovePanels(StatsTask *task)
{
    StatusPanelSetup status;
    MovePanelSetup move;
    MoveListPanelSetup list;
    Species *species;

    MAKE_DIGIMON();
    list.digimon = &task->data->digimon;
    species = Species_GetRecord(list.digimon->species);
    list.window = task->moveListWindow;
    list.unreadPalette = 7;
    list.arrowPalette = 8;
    list.headerPalette = 9;
    list.x = 1;
    list.y = 0;
    list.elementPalette = 0;
    list.rangePalettes[0] = 1;
    list.rangePalettes[1] = 2;
    list.rangePalettes[2] = 3;
    list.rangePalettes[3] = 4;
    list.rangePalettes[4] = 5;
    list.rangePalettes[5] = 6;
    list.bg = 2;
    list.tile = 1;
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
    move.elementPalette = 4;
    move.rangePalette = 5;
    move.bg = 2;
    move.tile = 0x50;
    move.font = FONT_00;
    move.flags = DRAW_SUB;
    MovePanel_Open(0, &move);
    MI_CpuFill8(&status, 0, sizeof(status));
    status.digimon = &task->data->digimon;
    status.window = task->statusWindow;
    status.x = 1;
    status.y = 5;
    status.nameX = 1;
    status.nameY = 1;
    status.labelPalette = 0;
    status.hpLabelPalette = 1;
    status.iconPalette = 2;
    status.gaugePalette = 0xe;
    status.bg = 2;
    status.tile = 0xc2;
    status.font = FONT_00;
    status.flags = DRAW_SUB;
    status.priority = 2;
    status.showBonuses = 0;
    StatusPanel_Open(0, &status);
}

/* 0x0229CB38 */
void SpeciesStats_CloseMovePanels(void)
{
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
    MovePanel_DeleteSprites(0);
    MovePanel_Close(0);
    MoveListPanel_DeleteSprites(0);
    MoveListPanel_Close(0);
}

/* 0x0229CB70 the list of traits and the first one, on the main screen */
void SpeciesStats_OpenTraitPanels(StatsTask *task)
{
    TraitPanelSetup trait;
    TraitListPanelSetup list;

    list.window = task->traitListWindow;
    list.x = 0;
    list.y = 0;
    MAKE_DIGIMON();
    list.digimon = &task->data->digimon;
    list.titlePalette = 1;
    list.bg = 2;
    list.tile = 0xd0;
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
    trait.tile = 0;
    trait.font = FONT_00;
    trait.flags = DRAW_NORMAL;
    TraitPanel_Open(0, &trait);
}

/* 0x0229CC50 */
void SpeciesStats_CloseTraitPanels(void)
{
    TraitListPanel_DeleteSprites(0);
    TraitListPanel_Close(0);
    TraitPanel_DeleteSprites(0);
    TraitPanel_Close(0);
}

/* 0x0229CC78 the five round buttons, hidden at first; the cursor has places for the first two only */
void SpeciesStats_CreateButtons(StatsTask *task)
{
    s32 i;
    RoundMenu *menu;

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
    Sprite_SetAnimMain(SPRITE_BUTTON_EXP, ANIM_EXP_GREY, ANIM_FOREVER);
    Sprite_SetAnimMain(SPRITE_BUTTON_DIGIVOLUTIONS, ANIM_DIGIVOLUTIONS_GREY, ANIM_FOREVER);
    Sprite_SetAnimMain(SPRITE_BUTTON_EQUIPMENT, ANIM_EQUIPMENT_GREY, ANIM_FOREVER);

    task->cursor =
        Cursor_Create(CURSOR_SILENT | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->choice, SpeciesStats_OnButtonCursor);
    for (i = 0; i < BUTTONS_IN_USE; i++) {
        Cursor_AddRect(sStatsButtonAreas[i * 4], sStatsButtonAreas[i * 4 + 1], sStatsButtonAreas[i * 4 + 2],
                       sStatsButtonAreas[i * 4 + 3], 0, task->cursor);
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

/* 0x0229CF0C lets the buttons turn out; SpeciesStats_AreButtonsGone tells when they are deleted */
void SpeciesStats_HideButtons(StatsTask *task)
{
    RoundMenu *menu = Task_GetById(task->cursor);

    menu->state = BUTTONS_START_LEAVE;
}

/* 0x0229CF24 */
void SpeciesStats_DeleteButtons(StatsTask *task)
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

/* 0x0229CF74 */
u8 SpeciesStats_AreButtonsGone(StatsTask *task)
{
    return task->cursor == NO_TASK;
}

/* puts the sprite of one button on the circle, at the local angle */
#define PLACE_BUTTON(button) do { \
    sprite = Sprite_GetMain(button); \
    sprite->x = menu->radius * gCosineTable[angle] / 256 + CIRCLE_X; \
    sprite->y = menu->radius * gSineTable[angle] / 256 + CIRCLE_Y; \
} while (0)

#define NEXT_ANGLE() do { \
    angle += BUTTON_DISTANCE; \
    if (angle < 0) { \
        angle += 0xff; \
    } \
    angle %= 256; \
} while (0)

/* puts the five buttons a fifth of the circle apart */
#define PLACE_BUTTONS() do { \
    angle = menu->angle - QUARTER_TURN; \
    if (angle < 0) { \
        angle += 0xff; \
    } \
    angle %= 256; \
    PLACE_BUTTON(SPRITE_BUTTON_MOVES); \
    NEXT_ANGLE(); \
    PLACE_BUTTON(SPRITE_BUTTON_TRAITS); \
    NEXT_ANGLE(); \
    PLACE_BUTTON(SPRITE_BUTTON_EXP); \
    NEXT_ANGLE(); \
    PLACE_BUTTON(SPRITE_BUTTON_DIGIVOLUTIONS); \
    NEXT_ANGLE(); \
    PLACE_BUTTON(SPRITE_BUTTON_EQUIPMENT); \
} while (0)

/* moves a button's drawing order one back if it was in front of the chosen one */
#define MOVE_BACK(button) do { \
    if (menu->order[button] < oldOrder) { \
        menu->order[button]++; \
    } \
} while (0)

/* 0x0229CF90 function of the cursor over the round buttons, every frame. The buttons turn in on a circle that grows smaller, wait for a
 * choice and turn out again. */
void SpeciesStats_OnButtonCursor(s32 place, s32 unused, RoundMenu *menu)
{
    s32 cursorId;
    s32 changed;
    StatsTask *task;
    s16 angle;
    Sprite *sprite;
    u16 oldOrder;

    task = Task_GetById(sStatsTaskId);
    cursorId = Task_GetId(menu);
    changed = 0;
    Touch_GetX();
    Touch_GetY();

    switch (menu->state) {
    case BUTTONS_START:
        menu->angle = ANGLE_FAR;
        menu->radius = RADIUS_FAR;
        menu->state++;
        break;
    case BUTTONS_TURN_IN:
        Sprite_ClearFlagsMain(SPRITE_BUTTON_MOVES, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(SPRITE_BUTTON_TRAITS, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(SPRITE_BUTTON_EXP, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(SPRITE_BUTTON_DIGIVOLUTIONS, SPRITE_HIDDEN);
        Sprite_ClearFlagsMain(SPRITE_BUTTON_EQUIPMENT, SPRITE_HIDDEN);
        if ((s16)(menu->angle + 4) < ANGLE_READY) {
            menu->angle += 4;
        } else {
            menu->angle = ANGLE_READY;
            menu->state++;
        }
        menu->radius -= 4;
        if (menu->radius <= RADIUS_READY) {
            menu->radius = RADIUS_READY;
        }
        PLACE_BUTTONS();
        break;
    case BUTTONS_SHOW_CHOICE:
        switch (task->choice) {
        case BUTTON_MOVES:
            Sprite_SetAnimMain(SPRITE_BUTTON_MOVES, ANIM_MOVES_CHOSEN, ANIM_FOREVER);
            break;
        case BUTTON_TRAITS:
            Sprite_SetAnimMain(SPRITE_BUTTON_TRAITS, ANIM_TRAITS_CHOSEN, ANIM_FOREVER);
            break;
        }
        Help_ShowSmall((u16)(task->choice + HELP_TEXT_BUTTONS), &task->data->buttonText, 2, 0, FONT_00, DRAW_NORMAL);
        Cursor_Select(task->choice, task->cursor);
        task->buttonsStarted = 0;
        menu->state = BUTTONS_READY;
        break;
    case BUTTONS_START_LEAVE:
        menu->angle = ANGLE_READY;
        menu->radius = RADIUS_READY;
        menu->state++;
        break;
    case BUTTONS_TURN_OUT:
        menu->angle -= 8;
        if (menu->angle <= ANGLE_FAR) {
            menu->angle = ANGLE_FAR;
            menu->state++;
        }
        if ((s16)(menu->radius + 8) >= RADIUS_FAR) {
            menu->radius = RADIUS_FAR;
        } else {
            menu->radius += 8;
        }
        PLACE_BUTTONS();
        break;
    case BUTTONS_DELETE:
        SpeciesStats_DeleteButtons(task);
        break;
    case BUTTONS_READY:
        if (task->buttonsStarted == 0) {
            changed = 1;
            task->buttonsStarted = 1;
        }
        switch (place) {
        case BUTTON_MOVES:
            if (task->choice != place) {
                Sound_PlayEffect(SOUND_CURSOR);
                task->choice = place;
                changed = 1;
            }
            break;
        case BUTTON_TRAITS:
            if (task->choice != place) {
                Sound_PlayEffect(SOUND_CURSOR);
                task->choice = place;
                changed = 1;
            }
            break;
        case BUTTON_EXP:
        case BUTTON_DIGIVOLUTIONS:
        case BUTTON_EQUIPMENT:
            return;
        }
        if (changed == 1) {
            Help_ShowSmall((u16)(task->choice + HELP_TEXT_BUTTONS), &task->data->buttonText, 2, 0, FONT_00, DRAW_NORMAL);
            Sprite_SetAnimMain(SPRITE_BUTTON_MOVES, ANIM_MOVES, ANIM_FOREVER);
            Sprite_SetAnimMain(SPRITE_BUTTON_TRAITS, ANIM_TRAITS, ANIM_FOREVER);
            Sprite_SetAnimMain(SPRITE_BUTTON_EXP, ANIM_EXP_GREY, ANIM_FOREVER);
            Sprite_SetAnimMain(SPRITE_BUTTON_DIGIVOLUTIONS, ANIM_DIGIVOLUTIONS_GREY, ANIM_FOREVER);
            Sprite_SetAnimMain(SPRITE_BUTTON_EQUIPMENT, ANIM_EQUIPMENT_GREY, ANIM_FOREVER);
            switch (task->choice) {
            case BUTTON_MOVES:
                Sprite_SetAnimMain(SPRITE_BUTTON_MOVES, ANIM_MOVES_CHOSEN, ANIM_FOREVER);
                oldOrder = menu->order[BUTTON_MOVES];
                MOVE_BACK(BUTTON_TRAITS);
                MOVE_BACK(BUTTON_EXP);
                MOVE_BACK(BUTTON_DIGIVOLUTIONS);
                MOVE_BACK(BUTTON_EQUIPMENT);
                menu->order[BUTTON_MOVES] = 0;
                break;
            case BUTTON_TRAITS:
                Sprite_SetAnimMain(SPRITE_BUTTON_TRAITS, ANIM_TRAITS_CHOSEN, ANIM_FOREVER);
                oldOrder = menu->order[BUTTON_TRAITS];
                MOVE_BACK(BUTTON_MOVES);
                MOVE_BACK(BUTTON_EXP);
                MOVE_BACK(BUTTON_DIGIVOLUTIONS);
                MOVE_BACK(BUTTON_EQUIPMENT);
                menu->order[BUTTON_TRAITS] = 0;
                break;
            }
            Sprite_SetOrderMain(SPRITE_BUTTON_MOVES, (u16)(menu->order[BUTTON_MOVES] + BUTTON_ORDER));
            Sprite_SetOrderMain(SPRITE_BUTTON_TRAITS, (u16)(menu->order[BUTTON_TRAITS] + BUTTON_ORDER));
            Sprite_SetOrderMain(SPRITE_BUTTON_EXP, (u16)(menu->order[BUTTON_EXP] + BUTTON_ORDER));
            Sprite_SetOrderMain(SPRITE_BUTTON_DIGIVOLUTIONS, (u16)(menu->order[BUTTON_DIGIVOLUTIONS] + BUTTON_ORDER));
            Sprite_SetOrderMain(SPRITE_BUTTON_EQUIPMENT, (u16)(menu->order[BUTTON_EQUIPMENT] + BUTTON_ORDER));
        }
        if (!((Keys_Pressed() & KEY_A) && Touch_IsHeld() == 0) && Cursor_TakeTap(cursorId) == 0
            && Touch_IsTapInside(56, 168, 56, 16) == 0) {
            return;
        }
        if (task->state != STATS_OVERVIEW) {
            return;
        }
        switch (task->choice) {
        case BUTTON_MOVES:
            Sound_PlayEffect(SOUND_CONFIRM);
            task->state = TO_MOVES;
            break;
        case BUTTON_TRAITS:
            Sound_PlayEffect(SOUND_CONFIRM);
            task->state = TO_TRAITS;
            break;
        }
        break;
    }
}

/* 0x0229DA04 */
void SpeciesStats_StartMoveCursor(StatsTask *task)
{
    s32 i;

    Digimon_Init(task->species, &task->data->digimon);
    task->row = 0;
    task->cursor = Cursor_Create(CURSOR_SAME_ROW | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, 0, SpeciesStats_OnMoveCursor);
    for (i = 0; i < MOVE_ROWS; i++) {
        Cursor_AddRect(sStatsMoveRowAreas[i * 4], sStatsMoveRowAreas[i * 4 + 1], sStatsMoveRowAreas[i * 4 + 2],
                       sStatsMoveRowAreas[i * 4 + 3], 0, task->cursor);
    }
    Task_GetById(task->cursor);
    Palette_SetBrightnessMain(task->row + MOVE_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
}

/* 0x0229DAAC */
void SpeciesStats_EndMoveCursor(StatsTask *task)
{
    Palette_SetBrightnessMain(MOVE_ROW_COLORS, MOVE_ROWS, 0);
    if (task->cursor == NO_TASK) {
        return;
    }
    Cursor_End(task->cursor);
    task->cursor = NO_TASK;
}

/* 0x0229DAE4 function of the cursor over the moves, every frame: shows the chosen one; Y shows the other columns of the list */
void SpeciesStats_OnMoveCursor(s32 place, s32 unused, RoundMenu *cursor)
{
    StatsTask *task;
    s32 changed;

    task = Task_GetById(sStatsTaskId);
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
    case 5:
        if (task->row != place) {
            task->row = place;
            changed = 1;
        }
        break;
    }
    if (changed == 1) {
        Palette_SetBrightnessMain(MOVE_ROW_COLORS, MOVE_ROWS, 0);
        Palette_SetBrightnessMain(task->row + MOVE_ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
        if (task->row == ROW_OWN_MOVE) {
            MovePanel_SetMove(0, ((Species *)Species_GetRecord(task->data->digimon.species))->ownMove);
        } else {
            Digimon_Init(task->species, &task->data->digimon);
            MovePanel_SetMove(0, task->data->digimon.moves[task->row]);
        }
    }
    if ((Keys_Pressed() & KEY_Y) == 0 && Touch_IsTapInside(160, 132, 76, 16) == 0) {
        return;
    }
    MAKE_DIGIMON();
    MoveListPanel_ToggleView(0, &task->data->digimon);
}

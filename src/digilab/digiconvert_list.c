/* DigiconvertList_: "Convert Digimon using scan data" of the DigiLab PC (overlay 11, 0x022A4CA0-0x022A9118, .rodata
 * 0x022A9118-0x022A91B8, .bss 0x022A91C0; built without -ipa file).
 *
 * The title picture of the screen says "Digiconvert". Main screen: the list of all species of the gallery with their
 * Scan Data, and a dial that chooses its order (Digimon No., Scan, Species, Name), like the one of Gallery_ (gallery.c).
 * Sub screen: the values and the picture of the selected species. The change itself is shown by the scene Digiconvert_
 * (digivolve_scenes.c); after it the new Digimon gets its name (DigimonRename_) and the list comes back.
 *
 * Rules, as the code has them:
 *  - The Scan Data of the species must be at least 100 %, else HELP_TEXT_TOO_LITTLE_DATA. It can grow up to 999 %
 *    (ScanData_Add).
 *  - There must be a free place among the 40 Digimon (MAX_DIGIMON) of the player, wherever they are, else
 *    HELP_TEXT_NO_PLACE. The party and the farms are not asked for room: the new Digimon is put into neither, so it is in
 *    the DigiBank.
 *  - The Scan Data is tested first. FLAG_SKIP_DIGIVOLVE_CHECKS switches both tests off.
 *  - All Scan Data of the species is used up, also what is above 100 % (Digiconvert_ClearScanData).
 *  - The new Digimon has the first values of its species. Each percent of Scan Data raises them by 15 to 35 thousandths
 *    of a percent, by growth type (gScanDataGrowth): attack, defense, spirit, speed, HP, MP, and by 15 the aptitude.
 *    999 % would be a quarter more on an average value. The scene counts the Scan Data down while it runs and makes the
 *    Digimon out of what is left by then. The Digimon has only its first move and is marked with DIGIMON_FROM_SCAN_DATA.
 *  - A species that the player neither had nor has in the gallery stands as dashes in the list and cannot be chosen. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/background_files.h"
#include "shared/common.h"
#include "shared/digilab.h"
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

/* ---- constants ---- */

/* DigiconvertListTask.state */
enum {
    STATE_OPEN = 0,
    STATE_FADE_IN = 1,
    STATE_SLIDE_IN = 2,
    STATE_SLID_IN = 3,
    STATE_START_LIST = 4,
    STATE_LIST = 10,                    /* waits for a choice, see DigiconvertList_OnRowCursor */

    STATE_QUESTION_OPEN = 20,           /* "Use scan data and digiconvert ...?" */
    STATE_QUESTION_SLIDE = 21,
    STATE_QUESTION_SLIDE_WAIT = 22,
    STATE_QUESTION_START = 23,
    STATE_QUESTION = 25,                /* waits for the answer, see DigiconvertList_OnAnswerCursor */

    STATE_BACK_OPEN = 30,               /* back to the list */
    STATE_BACK_SLIDE = 31,
    STATE_BACK_SLIDE_WAIT = 32,
    STATE_BACK_START = 33,

    STATE_CONVERT_FADE_OUT = 100,       /* the scene Digiconvert_ */
    STATE_CONVERT_FREE = 101,
    STATE_CONVERT_CLEAR_VIDEO = 102,
    STATE_CONVERT_START = 103,
    STATE_CONVERT_WAIT = 104,
    STATE_CONVERT_DONE = 105,
    STATE_CONVERT_SET_UP = 106,

    STATE_RENAME = 400,                 /* name of the new Digimon */
    STATE_RENAME_WAIT = 401,
    STATE_RENAME_DONE = 402,

    STATE_END = 900,
    STATE_END_FREE = 901,
    STATE_END_TASK = 902,

    STATE_CHOSEN = 1010,                /* a species was chosen: the list goes away */
    STATE_CHOSEN_SLIDE_WAIT = 1011,
    STATE_CHOSEN_CHECK = 1012,

    STATE_YES = 1025,
    STATE_YES_SHRINK_WAIT = 1026,
    STATE_YES_SHRUNK = 1027,
    STATE_YES_DONE = 1028,

    STATE_NO_PLACE_OPEN = 5020,         /* "You cannot befriend any more Digimon." */
    STATE_NO_PLACE_SLIDE = 5021,
    STATE_NO_PLACE_SLIDE_WAIT = 5022,
    STATE_NO_PLACE = 5023,
    STATE_NO_PLACE_CLOSE = 5024,
    STATE_NO_PLACE_SHRINK_WAIT = 5025,
    STATE_NO_PLACE_DONE = 5026,

    STATE_TOO_LITTLE_OPEN = 6020,       /* "You must have at least 100% scan data to digiconvert." */
    STATE_TOO_LITTLE_SLIDE = 6021,
    STATE_TOO_LITTLE_SLIDE_WAIT = 6022,
    STATE_TOO_LITTLE = 6023,
    STATE_TOO_LITTLE_CLOSE = 6024,
    STATE_TOO_LITTLE_SHRINK_WAIT = 6025,
    STATE_TOO_LITTLE_DONE = 6026,

    STATE_LEAVE = 9010,
    STATE_LEAVE_FADE_WAIT = 9011,

    STATE_NO = 9025,
    STATE_NO_SHRINK_WAIT = 9026,
    STATE_NO_DONE = 9027
};

/* ListWheel.tab: the notches of the dial, as in gallery.c */
enum {
    TAB_BETWEEN = -1,                   /* the dial is not at a notch */
    TAB_NUMBER = 0,                     /* "Digimon No." */
    TAB_SCAN = 1,                       /* "Scan": here the first */
    TAB_FAMILY = 2,                     /* "Species" */
    TAB_NAME = 3                        /* "Name" */
};

/* DigiconvertData.lists, and what stands in them for a species that the player has not met */
enum {
    LIST_BY_NUMBER = 0,
    LIST_BY_NAME = 1,
    LIST_BY_FAMILY = 2,
    LIST_BY_SCAN = 3,
    LIST_NOTHING = 4,

    LIST_DASHES = (u16)TEXT_LIST_DASHES
};

/* ListTurn.turn: L and R turn the dial by one notch */
enum {
    TURN_NONE = 0,
    TURN_L = 1,
    TURN_R = 2
};

/* DigiconvertData.gfx */
enum {
    GFX_PATTERN_SUB = 0,
    GFX_PATTERN_MAIN = 1,
    GFX_WHEEL = 4,                      /* nothing is loaded into 2 and 3 */
    GFX_COUNT = 5
};

/* picture of a sprite */
enum {
    IMAGE_TITLE = 0x1e9                 /* "Digiconvert" */
};

/* picture of Background_GetFiles */
enum {
    BACKGROUND_WINDOWS = 0x7b           /* frames of the windows; "Yes" and "No", each lit and dark */
};

/* numbers for Help_GetText */
enum {
    HELP_TEXT_ASK_CONVERT = 0x18,       /* "Use scan data and digiconvert ...?" */
    HELP_TEXT_NO_PLACE = 0x19,          /* "You cannot befriend any more Digimon. (Max ... befriended)" */
    HELP_TEXT_TOO_LITTLE_DATA = 0x1a    /* "You must have at least 100% scan data to digiconvert." */
};

/* sizes and other numbers */
enum {
    LIST_ROWS = 8,
    PAGE_ROWS = 7,                      /* left and right scroll that far */
    SPECIES_IN_LIST = 778,              /* species numbers that the lists go through, from 0 on */
    SCAN_DATA_NEEDED = 100,             /* percent */
    VALUE_UNKNOWN = 0xff,
    ARROW_DELAY = 32,                   /* frames from row to row at first, then ARROW_DELAY_STEP less each time */
    ARROW_DELAY_STEP = 8,
    ARROW_DELAY_LEAST = 4,
    WHEEL_X = -96,                      /* ListWheel.x beside the list */
    WHEEL_X_HIDDEN = -208,
    WHEEL_RADIUS = 88,                  /* the words stand that far from its middle */
    ROW_COLORS = 0x31,                  /* one colour for each row, so that the chosen one can shine */
    GLOW_MAX = 64,                      /* RowCursor.glow, 8 times the brightness */
    GLOW_STEP = 4,
    WINDOW_X_HIDDEN = 32                /* tiles: right of the screen */
};

/* ---- types ---- */

/* a written text, as in menu_panels.c */
typedef struct Text {
    s32 flags;          /* 0x00: DRAW_ */
    s16 bg;             /* 0x04 */
    u8 pad6[4];
    s16 tile;           /* 0x0a */
    s16 font;           /* 0x0c: FONT_ */
    u8 padE[4];
    s16 width;          /* 0x12: 0 = not in use */
    s16 height;         /* 0x14 */
    u8 pad16[6];
    void *buffer;       /* 0x1c */
    void *map;          /* 0x20 */
    s32 priorities;
} Text;

/* record of Sprite_GetSub and BattleSprite_Get */
typedef struct Sprite {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
} Sprite;

/* the round dial and its parameters, as in background_loading.c; angles are 0 to 255 */
typedef struct Dial {
    u8 pad0[0x1e];
    u8 dragging;        /* 0x1e: the stylus holds it */
    u8 rolling;         /* 0x1f: it rolls to the next notch */
    u8 pad20[0x16];
    s16 step;           /* 0x36: angle from notch to notch */
} Dial;

/* what the screen keeps until it is left */
typedef struct DigiconvertData {
    BgGraphics gfx[GFX_COUNT];      /* 0x0000 */
    u16 **names;                    /* 0x0078: Species_MakeNameTable, 0 = none */
    u16 *current;                   /* 0x007c: the one of the lists that is shown */
    Text nameLines[LIST_ROWS];      /* 0x0080 */
    u16 lists[5][SPECIES_IN_LIST];  /* 0x01c0: species in the order of LIST_, LIST_DASHES or 0xffff = empty */
    u16 *scanTexts[LIST_ROWS];      /* 0x2024: the Scan Data of the rows that are shown, as texts */
    u16 scanOrder[LIST_ROWS];       /* 0x2044: 0 to 7 */
    Text scanLines[LIST_ROWS];      /* 0x2054 */
    Text message;                   /* 0x2194 */
    DigimonData digimon;            /* 0x21bc: a Digimon of the selected species, for the status panel */
    Species species[SPECIES_IN_LIST];   /* 0x2320 */
} DigiconvertData;                  /* 0xf1c8 */

/* the wheel, which is background 3 of the main screen */
typedef struct ListWheel {
    s16 x;
    s16 y;
    s16 centerX;
    s16 centerY;
    s16 angle;          /* 0x08: of the dial, 0 to 255 */
    s16 openingTurn;    /* 0x0a: how far it has turned while the list opens */
    s16 tab;            /* 0x0c: TAB_ */
    u8 padE[2];
} ListWheel;

/* which rows are shown */
typedef struct ListPlace {
    u8 pad0[2];
    s16 top;            /* 0x02: the entry in the first row */
    s16 lastTop;        /* 0x04: the same when the texts were last made */
    s16 topMax;         /* 0x06: largest top */
    s16 row;            /* 0x08: selected row, from the first one shown */
    u8 padA[2];
    s16 rows;           /* 0x0c: LIST_ROWS */
} ListPlace;

typedef struct ListTurn {
    u8 pad0[8];
    s16 turn;           /* 0x08: TURN_ */
    u8 padA[4];
} ListTurn;

/* the task */
typedef struct DigiconvertListTask {
    u8 pad0[0x10];
    s32 onEnd;              /* 0x10 */
    u8 pad14[4];
    u16 priority;           /* 0x18: of the task, handed on to the task that loads the picture */
    u8 pad1a[2];
    u16 state;              /* 0x1c: STATE_ */
    u8 pad1e[2];
    s32 species;            /* 0x20: the selected one, below 0 = a row without a species */
    void *newDigimon;       /* 0x24: DigimonData that the scene has made */
    DigiconvertData *data;  /* 0x28 */
    ListWheel *wheel;       /* 0x2c */
    ListPlace *place;       /* 0x30 */
    ListTurn *turning;      /* 0x34 */
    s32 scrollBar;          /* 0x38 */
    s32 rowCursor;          /* 0x3c: this one and the other cursors: -1 = none */
    s32 dial;               /* 0x40 */
    s32 answerCursor;       /* 0x44 */
    s32 nameList;           /* 0x48: TextList_Create */
    s32 scanList;           /* 0x4c: the same for the Scan Data */
    s32 stepCursor;         /* 0x50: the arrows above and below the list */
    s32 backSprite;         /* 0x54: from here to dialArrows: sprites */
    s32 titleSprite;        /* 0x58 */
    u8 pad5c[4];
    s32 knob;               /* 0x60: of the scroll bar */
    s32 arrowUp;            /* 0x64 */
    s32 arrowDown;          /* 0x68 */
    u8 pad6c[8];
    s32 ground;             /* 0x74: sub screen */
    s32 tabSprites[4];      /* 0x78: the words around the dial: number, name, family, scan */
    s32 sortLine;           /* 0x88 */
    s32 dialArrows;         /* 0x8c */
    u8 pad90[4];
    u8 statusWindow;        /* 0x94: this one and the next four: windows, NO_WINDOW = none */
    u8 listWindow;          /* 0x95 */
    u8 messageWindow;       /* 0x96: the question or a refusal */
    u8 answerWindow;        /* 0x97 */
    u8 unusedWindow;        /* 0x98: closed, but nothing opens it */
    u8 pad99;
    s16 pictureX;           /* 0x9a: place of the picture of the species and of the circle below it */
    s16 pictureY;           /* 0x9c */
    u8 redraw;              /* 0x9e: 1 = another species is selected, load its picture */
    u8 pad9f;
    s32 paletteCycleSub;    /* 0xa0 */
    s32 paletteCycleMain;   /* 0xa4 */
} DigiconvertListTask;

/* CursorTask (cursor_dialogs.c) with what the cursors of the list keep in its userData */
typedef struct RowCursor {
    u8 pad0[0x26];
    s16 result;             /* 0x26: place under the stylus or just reached by key, -1 = none */
    s16 cursor;             /* 0x28: place it stands on */
    u8 pad2a[0x26];
    s16 count;              /* 0x50: frames since the last step */
    s16 delay;              /* 0x52: frames from step to step, shorter the longer the stylus stays */
    u8 pad54[6];
    s16 glow;               /* 0x5a: the selected row shines up and down: 0 to GLOW_MAX */
    s16 glowStep;           /* 0x5c */
    s16 locked;             /* 0x5e: 1 = the stylus went down outside the rows, wait until it is lifted */
} RowCursor;

/* the same for the two answers */
typedef struct AnswerCursor {
    u8 pad0[0x50];
    s16 answer;             /* 0x50: ANSWER_YES or ANSWER_NO */
    u8 pad52[0xc];
    s16 unusedLock;         /* 0x5e: as RowCursor.locked; set to 0, nothing reads it */
} AnswerCursor;

/* ---- the functions of this file ---- */

void DigiconvertList_MakeScanTexts(u16 **texts, u16 *list, s32 top);

void DigiconvertList_UpdateTab(DigiconvertListTask *task);
void DigiconvertList_PlaceTabs(DigiconvertListTask *task);
void DigiconvertList_LoadBackgrounds(DigiconvertListTask *task);
void DigiconvertList_ShowBackgrounds(DigiconvertListTask *task);
void DigiconvertList_CreateLists(DigiconvertListTask *task);

void DigiconvertList_Free(DigiconvertListTask *task);
void DigiconvertList_FreeScreen(DigiconvertListTask *task);
void DigiconvertList_OnEnd(void);
void DigiconvertList_Task(void);
void DigiconvertList_Reopen(void);
void DigiconvertList_FreeBackgrounds(DigiconvertListTask *task);
void DigiconvertList_ClearVideo(void);
void DigiconvertList_LoadWindowGraphics(void);
void DigiconvertList_ReleaseWindowGraphics(void);
void DigiconvertList_LoadFonts(void);
void DigiconvertList_ReleaseFonts(void);
s32 DigiconvertList_OpenListWindow(s32 x, s32 y);
s32 DigiconvertList_OpenMessageWindow(s32 x, s32 y);
s32 DigiconvertList_OpenAnswerWindow(s32 x, s32 y);
void DigiconvertList_DrawAnswer(DigiconvertListTask *task, u8 answer);
void DigiconvertList_CreateDial(DigiconvertListTask *task);
void DigiconvertList_DeleteDial(DigiconvertListTask *task);
void DigiconvertList_CreateScrollBar(DigiconvertListTask *task);
void DigiconvertList_DeleteScrollBar(DigiconvertListTask *task);
void DigiconvertList_DeleteLists(DigiconvertListTask *task);
void DigiconvertList_OpenStatus(DigiconvertListTask *task);
void DigiconvertList_UpdateStatus(DigiconvertListTask *task);
void DigiconvertList_CloseStatus(void);
void DigiconvertList_ShowQuestion(DigiconvertListTask *task);
void DigiconvertList_ShowNoPlace(DigiconvertListTask *task);
void DigiconvertList_ShowTooLittleData(DigiconvertListTask *task);
void DigiconvertList_FreeQuestion(DigiconvertListTask *task);
void DigiconvertList_FreeNoPlace(DigiconvertListTask *task);
void DigiconvertList_FreeTooLittleData(DigiconvertListTask *task);
void DigiconvertList_StartStepCursor(DigiconvertListTask *task);
void DigiconvertList_EndStepCursor(DigiconvertListTask *task);
void DigiconvertList_OnStepCursor(s32 result, s32 place, RowCursor *cursor);
void DigiconvertList_StartRowCursor(DigiconvertListTask *task);
void DigiconvertList_EndRowCursor(DigiconvertListTask *task);
void DigiconvertList_OnRowCursor(s32 result, s32 place, RowCursor *cursor);
void DigiconvertList_StartAnswerCursor(DigiconvertListTask *task);
void DigiconvertList_EndAnswerCursor(DigiconvertListTask *task);
void DigiconvertList_OnAnswerCursor(s32 result, s32 place, AnswerCursor *cursor);
s16 DigiconvertList_CountEntries(void);
void DigiconvertList_ListByNumber(u16 *out);
void DigiconvertList_ListByName(u16 *out);
void DigiconvertList_ListByFamily(u16 *out);
void DigiconvertList_ListByScanData(u16 *out);
void DigiconvertList_ListNothing(u16 *out);
void DigiconvertList_RequestPicture(void);
void DigiconvertList_UpdatePicture(DigiconvertListTask *task);
Species *DigiconvertList_GetSpecies(s32 id);
void DigiconvertList_CopySpecies(DigiconvertListTask *task);

/* ---- tables and variables ---- */

/* The areas are x, y, width, height of each place in pixels.
 * 0x022A9118 the two answers */
const s16 gDigiconvertAnswerAreas[8] = {24, 112, 88, 32, 136, 112, 88, 32};
/* 0x022A9128 the arrows above and below the list */
const s16 gDigiconvertStepAreas[8] = {168, 0, 16, 16, 168, 144, 16, 16};
/* 0x022A9138 x, y of the name in each row, in tiles of the window */
const s16 gDigiconvertNamePlaces[16] = {2, 1, 2, 3, 2, 5, 2, 7, 2, 9, 2, 11, 2, 13, 2, 15};
/* 0x022A9158 the same for the Scan Data */
const s16 gDigiconvertScanPlaces[16] = {11, 1, 11, 3, 11, 5, 11, 7, 11, 9, 11, 11, 11, 13, 11, 15};
/* 0x022A9178 the rows */
const s16 gDigiconvertRowAreas[32] = {
    112, 16, 96, 16, 112, 32, 96, 16, 112, 48, 96, 16, 112, 64, 96, 16,
    112, 80, 96, 16, 112, 96, 96, 16, 112, 112, 96, 16, 112, 128, 96, 16,
};
/* 0x022A91C0 .bss: the task, 0 = the screen is closed */
DigiconvertListTask *gDigiconvertListTask;

/* ---- functions ---- */

/* 0x022A4CA0 1 = the player has left the screen */
u8 DigiconvertList_IsClosed(void)
{
    return gDigiconvertListTask == 0;
}

/* 0x022A4CC0 takes the screen away and frees the four blocks of the task */
void DigiconvertList_Free(DigiconvertListTask *task)
{
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
    BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
    BattleSprite_End();
    DigiconvertList_FreeBackgrounds(task);
    DigiconvertList_ReleaseWindowGraphics();
    DigiconvertList_ReleaseFonts();
    if (task->statusWindow != NO_WINDOW) {
        Window_Close(task->statusWindow);
        task->statusWindow = NO_WINDOW;
    }
    if (task->listWindow != NO_WINDOW) {
        Window_Close(task->listWindow);
        task->listWindow = NO_WINDOW;
    }
    if (task->messageWindow != NO_WINDOW) {
        Window_Close(task->messageWindow);
        task->messageWindow = NO_WINDOW;
    }
    if (task->answerWindow != NO_WINDOW) {
        Window_Close(task->answerWindow);
        task->answerWindow = NO_WINDOW;
    }
    if (task->unusedWindow != NO_WINDOW) {
        Window_Close(task->unusedWindow);
        task->unusedWindow = NO_WINDOW;
    }
    if (task->rowCursor != -1) {
        Cursor_End(task->rowCursor);
        task->rowCursor = -1;
    }
    MenuPanels_Stop();
    {
        void *block = task->data;
        if (block != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, block);
    }
    {
        void *block = task->wheel;
        if (block != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, block);
    }
    {
        void *block = task->place;
        if (block != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, block);
    }
    {
        void *block = task->turning;
        if (block != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, block);
    }
}

/* 0x022A4E14 takes the screen away for the scene Digiconvert_; the task and its blocks stay */
void DigiconvertList_FreeScreen(DigiconvertListTask *task)
{
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    BattleSprite_DeleteAll(BATTLE_SPRITE_MAIN);
    BattleSprite_DeleteAll(BATTLE_SPRITE_SUB);
    BattleSprite_End();
    DigiconvertList_FreeBackgrounds(task);
    DigiconvertList_ReleaseWindowGraphics();
    DigiconvertList_ReleaseFonts();
    if (task->statusWindow != NO_WINDOW) {
        Window_Close(task->statusWindow);
        task->statusWindow = NO_WINDOW;
    }
    if (task->listWindow != NO_WINDOW) {
        Window_Close(task->listWindow);
        task->listWindow = NO_WINDOW;
    }
    if (task->messageWindow != NO_WINDOW) {
        Window_Close(task->messageWindow);
        task->messageWindow = NO_WINDOW;
    }
    if (task->answerWindow != NO_WINDOW) {
        Window_Close(task->answerWindow);
        task->answerWindow = NO_WINDOW;
    }
    if (task->unusedWindow != NO_WINDOW) {
        Window_Close(task->unusedWindow);
        task->unusedWindow = NO_WINDOW;
    }
    if (task->rowCursor != -1) {
        Cursor_End(task->rowCursor);
        task->rowCursor = -1;
    }
}

/* 0x022A4EE0 onEnd of the task */
void DigiconvertList_OnEnd(void)
{
    gDigiconvertListTask = 0;
}

/* 0x022A4EF4 opens the screen: the task with its four blocks, copies of the species records, the five lists, backgrounds
 * and fonts */
void DigiconvertList_Start(void)
{
    DigiconvertListTask *task;
    u8 *block;
    u32 words;

    Overlay_Load(OVERLAY_OV01);
    DebugText_StopAndClear();
    DebugText_Stop();
    MenuPanels_Start();
    Screen_SetMode(8);
    task = Task_Create(DigiconvertList_Task, 0x11d);
    gDigiconvertListTask = task;
    task->onEnd = (s32)&DigiconvertList_OnEnd;
    block = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(DigiconvertData), 4);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        u32 used = Heap_GetUsedSize();
        if (used <= gHeapPeak) {
            used = gHeapPeak;
        }
        gHeapPeak = used;
    }
    task->data = (DigiconvertData *)block;
    memset(block, 0, sizeof(DigiconvertData));
    DigiconvertList_CopySpecies(task);
    task->data->current = task->data->lists[LIST_BY_SCAN];
    DigiconvertList_ListByNumber(task->data->lists[LIST_BY_NUMBER]);
    DigiconvertList_ListByName(task->data->lists[LIST_BY_NAME]);
    DigiconvertList_ListByFamily(task->data->lists[LIST_BY_FAMILY]);
    DigiconvertList_ListByScanData(task->data->lists[LIST_BY_SCAN]);
    DigiconvertList_ListNothing(task->data->lists[LIST_NOTHING]);
    block = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(ListWheel), 4);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        u32 used = Heap_GetUsedSize();
        if (used <= gHeapPeak) {
            used = gHeapPeak;
        }
        gHeapPeak = used;
    }
    task->wheel = (ListWheel *)block;
    for (words = sizeof(ListWheel) / 4; words != 0; words--) {
        block[0] = 0;
        block[1] = 0;
        block[2] = 0;
        block[3] = 0;
        block += 4;
    }
    task->wheel->tab = TAB_SCAN;
    block = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(ListPlace), 4);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        u32 used = Heap_GetUsedSize();
        if (used <= gHeapPeak) {
            used = gHeapPeak;
        }
        gHeapPeak = used;
    }
    task->place = (ListPlace *)block;
    block[0x0] = 0;
    block[0x1] = 0;
    block[0x2] = 0;
    block[0x3] = 0;
    block[0x4] = 0;
    block[0x5] = 0;
    block[0x6] = 0;
    block[0x7] = 0;
    block[0x8] = 0;
    block[0x9] = 0;
    block[0xa] = 0;
    block[0xb] = 0;
    block[0xc] = 0;
    block[0xd] = 0;
    block = NNS_FndAllocFromExpHeapEx(gHeap, sizeof(ListTurn), 4);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        u32 used = Heap_GetUsedSize();
        if (used <= gHeapPeak) {
            used = gHeapPeak;
        }
        gHeapPeak = used;
    }
    task->turning = (ListTurn *)block;
    block[0x0] = 0;
    block[0x1] = 0;
    block[0x2] = 0;
    block[0x3] = 0;
    block[0x4] = 0;
    block[0x5] = 0;
    block[0x6] = 0;
    block[0x7] = 0;
    block[0x8] = 0;
    block[0x9] = 0;
    block[0xa] = 0;
    block[0xb] = 0;
    block[0xc] = 0;
    block[0xd] = 0;
    BattleSprite_Start(0x200, -1);
    BattleSprite_Start(-1, 0x200);
    task->species = SPECIES_NONE;
    task->scrollBar = -1;
    task->rowCursor = -1;
    task->dial = -1;
    task->answerCursor = -1;
    task->unusedWindow = task->answerWindow = task->messageWindow = task->listWindow = task->statusWindow = NO_WINDOW;
    task->redraw = 0;
    DigiconvertList_LoadBackgrounds(task);
    Window_SetLayersMain(2, 1);
    Window_SetLayersSub(2, 1);
    DigiconvertList_LoadFonts();
    DigiconvertList_LoadWindowGraphics();
}

/* 0x022A5218 sets the screen up again after the new Digimon has got its name: the same as the end of
 * DigiconvertList_Start, with the list by Scan Data made anew */
void DigiconvertList_Reopen(void)
{
    DigiconvertListTask *task;

    DebugText_StopAndClear();
    DebugText_Stop();
    Palette_LockMain();
    Palette_LockSub();
    Screen_ClearMain();
    Screen_ClearSub();
    Screen_SetMode(8);
    task = gDigiconvertListTask;
    task->onEnd = (s32)&DigiconvertList_OnEnd;
    DigiconvertList_ListByScanData(task->data->lists[LIST_BY_SCAN]);
    BattleSprite_Start(0x200, -1);
    BattleSprite_Start(-1, 0x200);
    task->species = SPECIES_NONE;
    task->data->current = task->data->lists[LIST_BY_SCAN];
    task->wheel->tab = TAB_SCAN;
    task->scrollBar = -1;
    task->rowCursor = -1;
    task->dial = -1;
    task->answerCursor = -1;
    task->statusWindow = NO_WINDOW;
    task->listWindow = NO_WINDOW;
    task->messageWindow = NO_WINDOW;
    task->answerWindow = NO_WINDOW;
    task->unusedWindow = NO_WINDOW;
    task->redraw = 0;
    DigiconvertList_LoadBackgrounds(task);
    Window_SetLayersMain(2, 1);
    Window_SetLayersSub(2, 1);
    DigiconvertList_LoadFonts();
    DigiconvertList_LoadWindowGraphics();
}

/* 0x022A52FC the task, one step of STATE_ per frame; then places the wheel, its words and the picture (not in the states
 * that return, where the screen is not there) */
void DigiconvertList_Task(void)
{
    s32 statusDone;             /* these two: 1 = the window has arrived */
    DigiconvertListTask *task;
    s32 listDone;

    task = Task_GetCurrent();

    switch (task->state) {
    case STATE_OPEN:
        DigiconvertList_ShowBackgrounds(task);
        task->pictureX = 176;
        task->pictureY = 160;
        task->ground = Sprite_CreateSub(IMAGE_GROUND, 176, 160, 0, 0);
        Sprite_SetPriorityMain(task->ground, 1);        /* main, although the sprite is on the sub screen */
        task->tabSprites[0] = Sprite_CreateMain(IMAGE_TAB_NUMBER, 0, 0, 1, 0);
        task->tabSprites[1] = Sprite_CreateMain(IMAGE_TAB_NAME, 0, 0, 1, 0);
        task->tabSprites[2] = Sprite_CreateMain(IMAGE_TAB_FAMILY, 0, 0, 1, 0);
        task->tabSprites[3] = Sprite_CreateMain(IMAGE_TAB_SCAN, 0, 0, 1, 0);
        Sprite_SetPriorityMain(task->tabSprites[0], 2);
        Sprite_SetPriorityMain(task->tabSprites[1], 2);
        Sprite_SetPriorityMain(task->tabSprites[2], 2);
        Sprite_SetPriorityMain(task->tabSprites[3], 2);
        task->titleSprite = Sprite_CreateMain(IMAGE_TITLE, 0, 0, 6, 0);
        Sprite_SetPriorityMain(task->titleSprite, 1);
        task->sortLine = Sprite_CreateMain(IMAGE_SORT_LINE, 78, 92, 2, 0);
        Sprite_SetPriorityMain(task->sortLine, 2);
        task->dialArrows = Sprite_CreateMain(IMAGE_DIAL_ARROWS, 68, 58, 3, 0);
        Sprite_AddFlagsMain(task->dialArrows, SPRITE_HIDDEN);
        Sprite_SetPriorityMain(task->dialArrows, 2);
        task->backSprite = Sprite_CreateMain(IMAGE_BACK, 4, 192, 15, 0);
        task->statusWindow = PanelWindow_Open(0, WINDOW_SUB, -16, 3);
        task->listWindow = DigiconvertList_OpenListWindow(WINDOW_X_HIDDEN, 1);
        DigiconvertList_CreateLists(task);
        DigiconvertList_OpenStatus(task);
        task->wheel->x = WHEEL_X_HIDDEN;
        task->wheel->y = 46;
        task->wheel->centerX = 100;
        task->wheel->centerY = 100;
        task->wheel->angle = 0x40;
        Screen_FadeInMain(0, 0, 4);
        Screen_FadeInSub(0, 0, 4);
        task->state++;
        break;

    case STATE_FADE_IN: {
        WindowSlideSetup slide;

        if (Palette_IsAnyFading() != 0) {
            break;
        }
        slide.window = task->statusWindow;
        slide.goalX = 1;
        slide.goalY = 3;
        slide.speed = 1;
        WindowSlide_Start(&slide);
        slide.window = task->listWindow;
        slide.goalX = 14;
        slide.goalY = 1;
        slide.speed = 1;
        WindowSlide_Start(&slide);
        ValueMove_Start(0, &task->wheel->x, WHEEL_X, 6);
        task->wheel->openingTurn = 0;
        task->wheel->angle -= 0xa0;
        task->state++;
        break;
    }

    case STATE_SLIDE_IN: {
        s32 moveDone;
        s32 turnDone;

        statusDone = WindowSlide_IsDone(task->statusWindow);
        listDone = WindowSlide_IsDone(task->listWindow);
        moveDone = ValueMove_Step(0);
        if (task->wheel->openingTurn <= -0x60) {
            turnDone = 1;
        } else {
            task->wheel->openingTurn -= 4;
            task->wheel->angle -= 4;
            turnDone = 0;
        }
        if (statusDone && listDone && moveDone && turnDone) {
            task->state++;
        }
        break;
    }

    case STATE_SLID_IN:
        task->state++;
        break;

    case STATE_START_LIST:
        DigiconvertList_CreateScrollBar(task);
        DigiconvertList_StartStepCursor(task);
        DigiconvertList_StartRowCursor(task);
        DigiconvertList_CreateDial(task);
        Sprite_SetAnimMain(task->sortLine, 1, 1);
        Sprite_ClearFlagsMain(task->dialArrows, SPRITE_HIDDEN);
        task->state = STATE_LIST;
        break;

    case STATE_LIST: {
        Dial *dial = Dial_Get(task->dial);

        if (dial->dragging == 0 && dial->rolling == 0 && task->turning->turn == TURN_NONE) {
            if (Keys_Pressed() & KEY_L) {
                task->turning->turn = TURN_L;
            } else if (Keys_Pressed() & KEY_R) {
                task->turning->turn = TURN_R;
            }
        }
        switch (task->turning->turn) {
        case TURN_L:
            if (Touch_IsHeld() != 0) {
                task->turning->turn = TURN_NONE;
                break;
            }
            Dial_Turn(task->dial, 4);
            if (Dial_GetAngle(task->dial) % dial->step == 0) {
                task->turning->turn = TURN_NONE;
                dial->rolling = 1;
            }
            break;
        case TURN_R:
            if (Touch_IsHeld() != 0) {
                task->turning->turn = TURN_NONE;
                break;
            }
            Dial_Turn(task->dial, -4);
            if (Dial_GetAngle(task->dial) % dial->step == 0) {
                task->turning->turn = TURN_NONE;
                dial->rolling = 1;
            }
            break;
        }
        if (dial->dragging != 0 || task->turning->turn != TURN_NONE) {
            Sprite_SetAnimMain(task->sortLine, 0, 1);
        } else if (dial->rolling == 1 && Sprite_GetAnimMain(task->sortLine) == 0) {
            Sprite_SetAnimMain(task->sortLine, 1, 1);
        }
        task->wheel->angle = (s16)Dial_GetAngle(task->dial);
        task->place->top = (s16)ScrollBar_GetValue(task->scrollBar);
        TextList_SetTop(task->nameList, task->place->top);
        if (task->place->top != task->place->lastTop) {
            task->place->lastTop = task->place->top;
            DigiconvertList_MakeScanTexts(task->data->scanTexts, task->data->current, task->place->top);
            TextList_Redraw(task->scanList);
            task->species = ((s16 *)task->data->current)[task->place->top + task->place->row];
            DigiconvertList_RequestPicture();
            DigiconvertList_UpdateStatus(task);
        }
        DigiconvertList_UpdateTab(task);
        break;
    }

    case STATE_LEAVE:
        Sound_PlayEffect(SOUND_CANCEL);
        DigiconvertList_DeleteLists(task);
        DigiconvertList_CloseStatus();
        DigiconvertList_DeleteScrollBar(task);
        DigiconvertList_EndStepCursor(task);
        DigiconvertList_EndRowCursor(task);
        DigiconvertList_DeleteDial(task);
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        task->state++;
        break;

    case STATE_LEAVE_FADE_WAIT:
        if (Palette_IsAnyFading() == 0) {
            task->state = STATE_END;
        }
        break;

    case STATE_CHOSEN: {
        WindowSlideSetup slide;

        MenuButtons_End();
        DigiconvertList_DeleteScrollBar(task);
        DigiconvertList_EndStepCursor(task);
        DigiconvertList_EndRowCursor(task);
        DigiconvertList_DeleteDial(task);
        slide.window = task->listWindow;
        slide.goalX = WINDOW_X_HIDDEN;
        slide.goalY = 1;
        slide.speed = 2;
        WindowSlide_Start(&slide);
        task->state++;
        break;
    }

    case STATE_CHOSEN_SLIDE_WAIT:
        if (WindowSlide_IsDone(task->listWindow) != 0) {
            task->state++;
        }
        break;

    case STATE_CHOSEN_CHECK: {
        u8 window = task->listWindow;

        if (window != NO_WINDOW) {
            Window_Close(window);
            task->listWindow = NO_WINDOW;
        }
        DigiconvertList_DeleteLists(task);
        if (Flag_Test(FLAG_SKIP_DIGIVOLVE_CHECKS) == 0) {
            SpeciesCount *count = SpeciesCount_Get(task->species);

            if (count != 0 && count->scanData < SCAN_DATA_NEEDED) {
                Sound_PlayEffect(SOUND_ERROR);
                task->state = STATE_TOO_LITTLE_OPEN;
            } else if (Digimon_FindFree() == -1) {
                Sound_PlayEffect(SOUND_ERROR);
                task->state = STATE_NO_PLACE_OPEN;
            } else {
                Sound_PlayEffect(SOUND_CONFIRM);
                task->state = STATE_QUESTION_OPEN;
            }
        } else {
            Sound_PlayEffect(SOUND_CONFIRM);
            task->state = STATE_QUESTION_OPEN;
        }
        break;
    }

    case STATE_NO_PLACE_OPEN:
        task->messageWindow = DigiconvertList_OpenMessageWindow(WINDOW_X_HIDDEN, 6);
        DigiconvertList_ShowNoPlace(task);
        task->state++;
        break;

    case STATE_NO_PLACE_SLIDE: {
        WindowSlideSetup slide;

        slide.window = task->messageWindow;
        slide.goalX = 3;
        slide.goalY = 6;
        slide.speed = 2;
        WindowSlide_Start(&slide);
        task->state++;
        break;
    }

    case STATE_NO_PLACE_SLIDE_WAIT:
        if (WindowSlide_IsDone(task->messageWindow) != 0) {
            task->state++;
            MenuButtons_StartOne(&task->state, STATE_NO_PLACE_CLOSE, KEY_B);
        }
        break;

    case STATE_NO_PLACE:
        if ((Keys_Pressed() & KEY_A) || Touch_IsPressed() != 0) {
            MenuButtons_End();
            task->state++;
        }
        break;

    case STATE_NO_PLACE_CLOSE: {
        WindowShrinkSetup shrink;

        DigiconvertList_FreeNoPlace(task);
        shrink.window = task->messageWindow;
        shrink.flags = SHRINK_CLEAR_TEXT;
        WindowShrink_Start(&shrink);
        Sound_PlayEffect(SOUND_CANCEL);
        task->state++;
        break;
    }

    case STATE_NO_PLACE_SHRINK_WAIT:
        if (WindowShrink_IsDone(task->messageWindow) != 0) {
            task->state++;
        }
        break;

    case STATE_NO_PLACE_DONE:
        task->state = STATE_BACK_OPEN;
        break;

    case STATE_TOO_LITTLE_OPEN:
        task->messageWindow = DigiconvertList_OpenMessageWindow(WINDOW_X_HIDDEN, 6);
        DigiconvertList_ShowTooLittleData(task);
        task->state++;
        break;

    case STATE_TOO_LITTLE_SLIDE: {
        WindowSlideSetup slide;

        slide.window = task->messageWindow;
        slide.goalX = 3;
        slide.goalY = 6;
        slide.speed = 2;
        WindowSlide_Start(&slide);
        task->state++;
        break;
    }

    case STATE_TOO_LITTLE_SLIDE_WAIT:
        if (WindowSlide_IsDone(task->messageWindow) != 0) {
            task->state++;
            MenuButtons_StartOne(&task->state, STATE_TOO_LITTLE_CLOSE, KEY_B);
        }
        break;

    case STATE_TOO_LITTLE:
        if ((Keys_Pressed() & KEY_A) || Touch_IsPressed() != 0) {
            MenuButtons_End();
            task->state++;
        }
        break;

    case STATE_TOO_LITTLE_CLOSE: {
        WindowShrinkSetup shrink;

        DigiconvertList_FreeTooLittleData(task);
        shrink.window = task->messageWindow;
        shrink.flags = SHRINK_CLEAR_TEXT;
        WindowShrink_Start(&shrink);
        task->state++;
        break;
    }

    case STATE_TOO_LITTLE_SHRINK_WAIT:
        if (WindowShrink_IsDone(task->messageWindow) != 0) {
            task->state++;
        }
        break;

    case STATE_TOO_LITTLE_DONE:
        task->state = STATE_BACK_OPEN;
        break;

    case STATE_QUESTION_OPEN:
        task->messageWindow = DigiconvertList_OpenMessageWindow(WINDOW_X_HIDDEN, 6);
        task->answerWindow = DigiconvertList_OpenAnswerWindow(WINDOW_X_HIDDEN, 14);
        DigiconvertList_ShowQuestion(task);
        task->state++;
        break;

    case STATE_QUESTION_SLIDE: {
        WindowSlideSetup slide;

        slide.window = task->messageWindow;
        slide.goalX = 3;
        slide.goalY = 6;
        slide.speed = 2;
        WindowSlide_Start(&slide);
        slide.window = task->answerWindow;
        slide.goalX = 3;
        slide.goalY = 14;
        slide.speed = 2;
        WindowSlide_Start(&slide);
        task->state++;
        break;
    }

    case STATE_QUESTION_SLIDE_WAIT: {
        s32 messageDone = WindowSlide_IsDone(task->messageWindow);
        s32 answerDone = WindowSlide_IsDone(task->answerWindow);

        if (messageDone && answerDone) {
            task->state++;
        }
        break;
    }

    case STATE_QUESTION_START:
        MenuButtons_StartOne(&task->state, STATE_NO, KEY_B);
        DigiconvertList_StartAnswerCursor(task);
        task->state = STATE_QUESTION;
        break;

    case STATE_QUESTION:
        break;

    case STATE_YES: {
        WindowShrinkSetup shrink;

        DigiconvertList_FreeQuestion(task);
        DigiconvertList_EndAnswerCursor(task);
        shrink.window = task->messageWindow;
        shrink.flags = SHRINK_CLEAR_TEXT;
        WindowShrink_Start(&shrink);
        shrink.window = task->answerWindow;
        shrink.flags = SHRINK_CLEAR_TEXT;
        WindowShrink_Start(&shrink);
        task->state++;
        break;
    }

    case STATE_YES_SHRINK_WAIT: {
        s32 messageDone = WindowShrink_IsDone(task->messageWindow);
        s32 answerDone = WindowShrink_IsDone(task->answerWindow);

        if (messageDone && answerDone) {
            task->state++;
        }
        break;
    }

    case STATE_YES_SHRUNK:
        task->state++;
        break;

    case STATE_YES_DONE:
        task->state = STATE_CONVERT_FADE_OUT;
        break;

    case STATE_NO: {
        WindowShrinkSetup shrink;

        DigiconvertList_FreeQuestion(task);
        DigiconvertList_EndAnswerCursor(task);
        shrink.window = task->messageWindow;
        shrink.flags = SHRINK_CLEAR_TEXT;
        WindowShrink_Start(&shrink);
        shrink.window = task->answerWindow;
        shrink.flags = SHRINK_CLEAR_TEXT;
        WindowShrink_Start(&shrink);
        Sound_PlayEffect(SOUND_CANCEL);
        task->state++;
        break;
    }

    case STATE_NO_SHRINK_WAIT: {
        s32 messageDone = WindowShrink_IsDone(task->messageWindow);
        s32 answerDone = WindowShrink_IsDone(task->answerWindow);

        if (messageDone && answerDone) {
            task->state++;
        }
        break;
    }

    case STATE_NO_DONE:
        task->state = STATE_BACK_OPEN;
        break;

    case STATE_BACK_OPEN: {
        u8 messageWindow = task->messageWindow;
        u8 answerWindow;

        if (messageWindow != NO_WINDOW) {
            Window_Close(messageWindow);
            task->messageWindow = NO_WINDOW;
        }
        answerWindow = task->answerWindow;
        if (answerWindow != NO_WINDOW) {
            Window_Close(answerWindow);
            task->answerWindow = NO_WINDOW;
        }
        task->listWindow = DigiconvertList_OpenListWindow(WINDOW_X_HIDDEN, 1);
        DigiconvertList_CreateLists(task);
        task->state++;
        break;
    }

    case STATE_BACK_SLIDE: {
        WindowSlideSetup slide;

        slide.window = task->listWindow;
        slide.goalX = 14;
        slide.goalY = 1;
        slide.speed = 1;
        WindowSlide_Start(&slide);
        task->state++;
        break;
    }

    case STATE_BACK_SLIDE_WAIT:
        if (WindowSlide_IsDone(task->listWindow) != 0) {
            task->state++;
        }
        break;

    case STATE_BACK_START:
        DigiconvertList_CreateScrollBar(task);
        DigiconvertList_StartStepCursor(task);
        DigiconvertList_StartRowCursor(task);
        DigiconvertList_CreateDial(task);
        task->state = STATE_LIST;
        break;

    case STATE_CONVERT_FADE_OUT:
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        task->state++;
        break;

    case STATE_CONVERT_FREE: {
        u8 messageWindow;
        u8 answerWindow;

        if (Palette_IsAnyFading() != 0) {
            break;
        }
        messageWindow = task->messageWindow;
        if (messageWindow != NO_WINDOW) {
            Window_Close(messageWindow);
            task->messageWindow = NO_WINDOW;
        }
        answerWindow = task->answerWindow;
        if (answerWindow != NO_WINDOW) {
            Window_Close(answerWindow);
            task->answerWindow = NO_WINDOW;
        }
        DigiconvertList_CloseStatus();
        DigiconvertList_FreeScreen(task);
        task->state++;
        return;
    }

    case STATE_CONVERT_CLEAR_VIDEO:
        DigiconvertList_ClearVideo();
        task->state++;
        return;

    case STATE_CONVERT_START:
        Digiconvert_Start(task->species);
        task->state++;
        return;

    case STATE_CONVERT_WAIT: {
        s32 digimonId = Digiconvert_GetNewDigimonId();

        if (digimonId == 0) {
            return;
        }
        task->newDigimon = Digimon_Find(digimonId);
        task->state++;
        return;
    }

    case STATE_CONVERT_DONE:
        task->state++;
        return;

    case STATE_CONVERT_SET_UP:
        DebugText_StopAndClear();
        DebugText_Stop();
        Screen_SetMode(8);
        task->state = STATE_RENAME;
        return;

    case STATE_RENAME:
        DigimonRename_Start(task->newDigimon);
        task->state++;
        return;

    case STATE_RENAME_WAIT:
        if (DigimonRename_IsClosed() != 0) {
            task->state++;
        }
        return;

    case STATE_RENAME_DONE:
        DigiconvertList_Reopen();
        task->state = STATE_OPEN;
        return;

    case STATE_END:
        task->state++;
        return;

    case STATE_END_FREE:
        DigiconvertList_Free(task);
        task->state++;
        return;

    case STATE_END_TASK:
        DigiconvertList_ClearVideo();
        Task_End(gDigiconvertListTask);
        gDigiconvertListTask = 0;
        return;
    }

    {
        ListWheel *wheel = task->wheel;
        s16 angle = wheel->angle;

        if (angle < 0) {
            angle += 0x100;
        }
        angle %= 0x100;
        Background_SetAffineScrollMain(wheel->x, wheel->y);
        wheel = task->wheel;
        Background_SetAffineCenterMain(wheel->centerX, wheel->centerY);
        Background_RotateMain((u8)angle);
        task->wheel->angle = angle;
        DigiconvertList_UpdatePicture(task);
        DigiconvertList_PlaceTabs(task);
    }
}

/* 0x022A64E4 when the dial stands at another notch: gives its list to the rows and shows the species that now stands in
 * the selected row */
void DigiconvertList_UpdateTab(DigiconvertListTask *task)
{
    s32 tab;

    tab = Dial_GetSelected(task->dial);
    if (tab == task->wheel->tab) {
        return;
    }
    task->wheel->tab = tab;
    switch (task->wheel->tab) {
    case TAB_NUMBER:
        task->data->current = task->data->lists[LIST_BY_NUMBER];
        TextList_SetEntries(task->nameList, task->data->current);
        DigiconvertList_MakeScanTexts(task->data->scanTexts, task->data->current, task->place->top);
        TextList_SetEntries(task->scanList, task->data->scanOrder);
        task->species = ((s16 *)task->data->current)[task->place->top + task->place->row];
        DigiconvertList_RequestPicture();
        DigiconvertList_UpdateStatus(task);
        break;
    case TAB_NAME:
        task->data->current = task->data->lists[LIST_BY_NAME];
        TextList_SetEntries(task->nameList, task->data->current);
        DigiconvertList_MakeScanTexts(task->data->scanTexts, task->data->current, task->place->top);
        TextList_SetEntries(task->scanList, task->data->scanOrder);
        task->species = ((s16 *)task->data->current)[task->place->top + task->place->row];
        DigiconvertList_RequestPicture();
        DigiconvertList_UpdateStatus(task);
        break;
    case TAB_FAMILY:
        task->data->current = task->data->lists[LIST_BY_FAMILY];
        TextList_SetEntries(task->nameList, task->data->current);
        DigiconvertList_MakeScanTexts(task->data->scanTexts, task->data->current, task->place->top);
        TextList_SetEntries(task->scanList, task->data->scanOrder);
        task->species = ((s16 *)task->data->current)[task->place->top + task->place->row];
        DigiconvertList_RequestPicture();
        DigiconvertList_UpdateStatus(task);
        break;
    case TAB_SCAN:
        task->data->current = task->data->lists[LIST_BY_SCAN];
        TextList_SetEntries(task->nameList, task->data->current);
        DigiconvertList_MakeScanTexts(task->data->scanTexts, task->data->current, task->place->top);
        TextList_SetEntries(task->scanList, task->data->scanOrder);
        task->species = ((s16 *)task->data->current)[task->place->top + task->place->row];
        DigiconvertList_RequestPicture();
        DigiconvertList_UpdateStatus(task);
        break;
    case TAB_BETWEEN:
        task->data->current = task->data->lists[LIST_NOTHING];
        TextList_SetEntries(task->nameList, task->data->current);
        TextList_SetEntries(task->scanList, task->data->lists[LIST_NOTHING]);
        task->species = ((s16 *)task->data->current)[task->place->top + task->place->row];
        DigiconvertList_RequestPicture();
        DigiconvertList_UpdateStatus(task);
        break;
    }
    if (task->wheel->tab != TAB_BETWEEN) {
        Sound_PlayEffect(SOUND_SORT);
    }
}

/* 0x022A67C4 places the four words in a ring around the wheel and makes each one larger the nearer it is to the right
 * side, where the chosen one stands. The same code as 0x0229F820 of overlay 7 */
void DigiconvertList_PlaceTabs(DigiconvertListTask *task)
{
    s16 angle;                  /* of the word's place */
    s16 fromChosen;             /* angle between the word and the chosen place */
    s16 x;
    s16 y;
    Fx32 sx1;
    Fx32 sy1;
    Fx32 sy4;
    Fx32 sy3;
    Fx32 sy2;
    Fx32 sx4;
    Fx32 sx3;
    Fx32 sx2;

    Sprite_SetPriorityMain(task->tabSprites[0], 2);
    angle = 0xe0 - task->wheel->angle;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = gCosineTable[angle] * WHEEL_RADIUS / 256;
    y = gSineTable[angle] * WHEEL_RADIUS / 256;
    x += task->wheel->x + 100;
    y += task->wheel->y + 100;
    Sprite_SetPosMain(task->tabSprites[0], x, y);
    fromChosen = 0x100 - task->wheel->angle;
    if (fromChosen < 0) {
        fromChosen += 0x100;
    }
    fromChosen %= 0x100;
    if (fromChosen > 0xc0) {
        sx1.v = sy1.v = ((fromChosen - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (fromChosen < 0x40) {
        sx1.v = sy1.v = ((0x40 - fromChosen) * 0x400) / 2 + 0x8000;
    } else {
        sx1.v = sy1.v = 0x8000;
    }
    Sprite_SetScaleMain(task->tabSprites[0], sx1, sy1);

    Sprite_SetPriorityMain(task->tabSprites[1], 2);
    angle -= 0x40;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = gCosineTable[angle] * WHEEL_RADIUS / 256;
    y = gSineTable[angle] * WHEEL_RADIUS / 256;
    x += task->wheel->x + 100;
    y += task->wheel->y + 100;
    Sprite_SetPosMain(task->tabSprites[1], x, y);
    fromChosen -= 0x40;
    if (fromChosen < 0) {
        fromChosen += 0x100;
    }
    fromChosen %= 0x100;
    if (fromChosen > 0xc0) {
        sx2.v = sy2.v = ((fromChosen - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (fromChosen < 0x40) {
        sx2.v = sy2.v = ((0x40 - fromChosen) * 0x400) / 2 + 0x8000;
    } else {
        sx2.v = sy2.v = 0x8000;
    }
    Sprite_SetScaleMain(task->tabSprites[1], sx2, sy2);

    Sprite_SetPriorityMain(task->tabSprites[2], 2);
    angle -= 0x40;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = gCosineTable[angle] * WHEEL_RADIUS / 256;
    y = gSineTable[angle] * WHEEL_RADIUS / 256;
    x += task->wheel->x + 100;
    y += task->wheel->y + 100;
    Sprite_SetPosMain(task->tabSprites[2], x, y);
    fromChosen -= 0x40;
    if (fromChosen < 0) {
        fromChosen += 0x100;
    }
    fromChosen %= 0x100;
    if (fromChosen > 0xc0) {
        sx3.v = sy3.v = ((fromChosen - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (fromChosen < 0x40) {
        sx3.v = sy3.v = ((0x40 - fromChosen) * 0x400) / 2 + 0x8000;
    } else {
        sx3.v = sy3.v = 0x8000;
    }
    Sprite_SetScaleMain(task->tabSprites[2], sx3, sy3);

    Sprite_SetPriorityMain(task->tabSprites[3], 2);
    angle -= 0x40;
    if (angle < 0) {
        angle += 0x100;
    }
    angle %= 0x100;
    x = gCosineTable[angle] * WHEEL_RADIUS / 256;
    y = gSineTable[angle] * WHEEL_RADIUS / 256;
    x += task->wheel->x + 100;
    y += task->wheel->y + 100;
    Sprite_SetPosMain(task->tabSprites[3], x, y);
    fromChosen -= 0x40;
    if (fromChosen < 0) {
        fromChosen += 0x100;
    }
    fromChosen %= 0x100;
    if (fromChosen > 0xc0) {
        sx4.v = sy4.v = ((fromChosen - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (fromChosen < 0x40) {
        sx4.v = sy4.v = ((0x40 - fromChosen) * 0x400) / 2 + 0x8000;
    } else {
        sx4.v = sy4.v = 0x8000;
    }
    Sprite_SetScaleMain(task->tabSprites[3], sx4, sy4);
}

/* 0x022A6CE8 loads the files of the pattern, once for each screen, and of the wheel */
void DigiconvertList_LoadBackgrounds(DigiconvertListTask *task)
{
    char *const *files;

    files = Background_GetFiles(BACKGROUND_PATTERN);
    task->data->gfx[GFX_PATTERN_MAIN].paletteFile = File_LoadPalette(&task->data->gfx[GFX_PATTERN_MAIN].palette, files[0]);
    task->data->gfx[GFX_PATTERN_MAIN].charFile = File_LoadChars(&task->data->gfx[GFX_PATTERN_MAIN].chars, files[1]);
    task->data->gfx[GFX_PATTERN_MAIN].screenFile = File_LoadScreen(&task->data->gfx[GFX_PATTERN_MAIN].screen, files[2]);
    files = Background_GetFiles(BACKGROUND_PATTERN);
    task->data->gfx[GFX_PATTERN_SUB].paletteFile = File_LoadPalette(&task->data->gfx[GFX_PATTERN_SUB].palette, files[0]);
    task->data->gfx[GFX_PATTERN_SUB].charFile = File_LoadChars(&task->data->gfx[GFX_PATTERN_SUB].chars, files[1]);
    task->data->gfx[GFX_PATTERN_SUB].screenFile = File_LoadScreen(&task->data->gfx[GFX_PATTERN_SUB].screen, files[2]);
    files = Background_GetFiles(BACKGROUND_WHEEL);
    task->data->gfx[GFX_WHEEL].paletteFile = File_LoadPalette(&task->data->gfx[GFX_WHEEL].palette, files[0]);
    task->data->gfx[GFX_WHEEL].charFile = File_LoadChars(&task->data->gfx[GFX_WHEEL].chars, files[1]);
    task->data->gfx[GFX_WHEEL].screenFile = File_LoadScreen(&task->data->gfx[GFX_WHEEL].screen, files[2]);
}

/* 0x022A6DF0 stops the palette cycles and frees these files */
void DigiconvertList_FreeBackgrounds(DigiconvertListTask *task)
{
    void *file;

    PaletteCycle_StopSub(task->paletteCycleSub);
    PaletteCycle_StopMain(task->paletteCycleMain);
    file = task->data->gfx[GFX_PATTERN_MAIN].paletteFile;
    if (file != 0) {
        if (file != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, file);
        task->data->gfx[GFX_PATTERN_MAIN].paletteFile = 0;
    }
    file = task->data->gfx[GFX_PATTERN_MAIN].charFile;
    if (file != 0) {
        if (file != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, file);
        task->data->gfx[GFX_PATTERN_MAIN].charFile = 0;
    }
    file = task->data->gfx[GFX_PATTERN_MAIN].screenFile;
    if (file != 0) {
        if (file != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, file);
        task->data->gfx[GFX_PATTERN_MAIN].screenFile = 0;
    }
    file = task->data->gfx[GFX_PATTERN_SUB].paletteFile;
    if (file != 0) {
        if (file != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, file);
        task->data->gfx[GFX_PATTERN_SUB].paletteFile = 0;
    }
    file = task->data->gfx[GFX_PATTERN_SUB].charFile;
    if (file != 0) {
        if (file != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, file);
        task->data->gfx[GFX_PATTERN_SUB].charFile = 0;
    }
    file = task->data->gfx[GFX_PATTERN_SUB].screenFile;
    if (file != 0) {
        if (file != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, file);
        task->data->gfx[GFX_PATTERN_SUB].screenFile = 0;
    }
    file = task->data->gfx[GFX_WHEEL].paletteFile;
    if (file != 0) {
        if (file != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, file);
        task->data->gfx[GFX_WHEEL].paletteFile = 0;
    }
    file = task->data->gfx[GFX_WHEEL].charFile;
    if (file != 0) {
        if (file != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, file);
        task->data->gfx[GFX_WHEEL].charFile = 0;
    }
    file = task->data->gfx[GFX_WHEEL].screenFile;
    if (file != 0) {
        if (file != 0) {
            Heap_CountFree();
        }
        NNS_FndFreeToExpHeap(gHeap, file);
        task->data->gfx[GFX_WHEEL].screenFile = 0;
    }
}

/* 0x022A6FE4 puts the pattern on background 0 of both screens and the wheel on background 3 of the main screen, which
 * can turn */
void DigiconvertList_ShowBackgrounds(DigiconvertListTask *task)
{
    BgGraphics **data = (BgGraphics **)&task->data;     /* the block begins with its gfx */
    VramRequest request = {0};
    ScreenCopy copy = {0};
    CharacterData *chars;
    PaletteData *palette;
    ScreenData *screen;
    u32 paletteSize;

    copy.bg = 2;
    copy.firstTile = 0;
    copy.palette = 0;
    copy.x = 0;
    copy.y = 0;
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = 32;
    copy.height = 32;
    copy.src = 0;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    Background_CopyScreenMain(&copy);

    chars = task->data->gfx[GFX_PATTERN_SUB].chars;
    request.src = chars->data;
    request.dst = (void *)G2S_GetBG0CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = task->data->gfx[GFX_PATTERN_SUB].palette;
    paletteSize = Palette_GetSize(task->data->gfx[GFX_PATTERN_SUB].paletteFile, palette);
    Palette_LoadSub(0, (u16)(paletteSize / 2), palette->data);
    task->paletteCycleSub = PaletteCycle_StartSub(2, 0xe, 6, 1, PALETTE_ENDLESS);
    screen = task->data->gfx[GFX_PATTERN_SUB].screen;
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

    chars = task->data->gfx[GFX_PATTERN_MAIN].chars;
    request.src = chars->data;
    request.dst = (void *)G2_GetBG0CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = task->data->gfx[GFX_PATTERN_MAIN].palette;
    paletteSize = Palette_GetSize(task->data->gfx[GFX_PATTERN_MAIN].paletteFile, palette);
    Palette_LoadMain(0, (u16)(paletteSize / 2), palette->data);
    task->paletteCycleMain = PaletteCycle_StartMain(2, 0xe, 6, 1, PALETTE_ENDLESS);
    screen = task->data->gfx[GFX_PATTERN_MAIN].screen;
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

    chars = task->data->gfx[GFX_WHEEL].chars;
    request.src = chars->data;
    request.dst = (void *)G2_GetBG3CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = task->data->gfx[GFX_WHEEL].palette;
    paletteSize = Palette_GetSize(task->data->gfx[GFX_WHEEL].paletteFile, palette);
    Palette_LoadMain(0x100, (u16)(paletteSize / 2), palette->data);
    screen = task->data->gfx[GFX_WHEEL].screen;
    copy.bg = 3;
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
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
}

/* 0x022A7300 empties the video memory of both screens and switches its banks off */
void DigiconvertList_ClearVideo(void)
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

/* 0x022A73A8 loads the frames of the windows: of the status panel on the sub screen, of the others on the main screen */
void DigiconvertList_LoadWindowGraphics(void)
{
    char *const *files;

    PanelGraphic_LoadSub(1, 2);
    files = Background_GetFiles(BACKGROUND_WINDOWS);
    WindowGraphic_LoadFilesMain(files, 0, -1, 2);
}

/* 0x022A73D4 releases them */
void DigiconvertList_ReleaseWindowGraphics(void)
{
    PanelGraphic_ReleaseSub();
    WindowGraphic_Release(0);
}

/* 0x022A73E8 */
void DigiconvertList_LoadFonts(void)
{
    Font_LoadSub(FONT_DG, 2, 0xf);
    Font_LoadSub(FONT_00, 4, 0xf);
    Font_LoadSub(FONT_S, 7, 0xf);
    Font_LoadSub(FONT_S2, 8, 0xf);
    Font_LoadMain(FONT_DG, 3, 0xf);
    Font_LoadMain(FONT_00, 5, 0xf);
    Font_LoadMain(FONT_N, 6, 0xf);
}

/* 0x022A7460 */
void DigiconvertList_ReleaseFonts(void)
{
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_00);
    Font_ReleaseSub(FONT_S);
    Font_ReleaseSub(FONT_S2);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_00);
    Font_ReleaseMain(FONT_N);
}

/* 0x022A74A0 opens the window of the list, main screen */
s32 DigiconvertList_OpenListWindow(s32 x, s32 y)
{
    WindowDesc desc;

    desc.flags = 0;
    desc.x = x;
    desc.y = y;
    desc.graphic = 0;
    desc.graphicX = 0;
    desc.graphicY = 0;
    desc.width = 18;
    desc.height = 18;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    return Window_Open(&desc);
}

/* 0x022A7500 opens the window for the question or a refusal, main screen */
s32 DigiconvertList_OpenMessageWindow(s32 x, s32 y)
{
    WindowDesc desc;

    desc.flags = 0;
    desc.x = x;
    desc.y = y;
    desc.graphic = 0;
    desc.graphicX = 17;
    desc.graphicY = 20;
    desc.width = 26;
    desc.height = 8;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    return Window_Open(&desc);
}

/* 0x022A756C opens the window with the two answers, which are part of its graphic; "no" is marked at first */
s32 DigiconvertList_OpenAnswerWindow(s32 x, s32 y)
{
    WindowDesc desc;

    desc.flags = 0;
    desc.x = x;
    desc.y = y;
    desc.graphic = 0;
    desc.graphicX = 17;
    desc.graphicY = 28;
    desc.width = 26;
    desc.height = 4;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    return Window_Open(&desc);
}

/* 0x022A75D8 marks an answer: takes the other part of the graphic */
void DigiconvertList_DrawAnswer(DigiconvertListTask *task, u8 answer)
{
    Rect16 rect;

    if (answer == ANSWER_YES) {
        rect.x = 17;
        rect.y = 32;
        rect.w = 26;
        rect.h = 4;
        Window_DrawFrameGraphic(task->answerWindow, 0, rect, 0, 0);
    } else {
        rect.x = 17;
        rect.y = 28;
        rect.w = 26;
        rect.h = 4;
        Window_DrawFrameGraphic(task->answerWindow, 0, rect, 0, 0);
    }
    Window_Redraw(task->answerWindow);
}

/* 0x022A76AC makes the dial, which stands at the tab that was chosen last */
void DigiconvertList_CreateDial(DigiconvertListTask *task)
{
    DialSetup setup;

    setup.centerX = 4;
    setup.centerY = 146;
    setup.outer = 100;
    setup.inner = 33;
    setup.notchWidth = 48;
    setup.count = 4;
    setup.selected = task->wheel->tab;
    task->dial = Dial_Create(&setup);
}

/* 0x022A7704 takes the dial away */
void DigiconvertList_DeleteDial(DigiconvertListTask *task)
{
    Dial_Delete(task->dial);
    task->dial = -1;
}

/* 0x022A7720 makes the scroll bar of the list and its knob */
void DigiconvertList_CreateScrollBar(DigiconvertListTask *task)
{
    ScrollBarSetup setup;

    task->knob = Sprite_CreateMain(IMAGE_SCROLL_KNOB, 0, 0, 5, 0);
    setup.value = task->place->top;
    setup.visible = task->place->rows;
    setup.count = task->place->topMax + task->place->rows;
    setup.x = 232;
    setup.y = 16;
    setup.width = 16;
    setup.height = 128;
    setup.knobSprite = task->knob;
    setup.knobOffsetX = 0;
    setup.knobOffsetY = -8;
    task->scrollBar = ScrollBar_Create(0, &setup);
}

/* 0x022A77BC takes both away */
void DigiconvertList_DeleteScrollBar(DigiconvertListTask *task)
{
    Sprite_DeleteMain(task->knob);
    ScrollBar_Delete(task->scrollBar);
    task->scrollBar = -1;
}

/* 0x022A77E0 makes the two lists of LIST_ROWS rows in the same window: the names in the order of the current tab, and
 * beside them the Scan Data */
void DigiconvertList_CreateLists(DigiconvertListTask *task)
{
    TextListSetup setup;
    s32 i;
    ListPlace *place;

    if (task->data->names == 0) {
        task->data->names = Species_MakeNameTable();
    }
    switch (task->wheel->tab) {
    case TAB_NUMBER:
        task->data->current = task->data->lists[LIST_BY_NUMBER];
        break;
    case TAB_NAME:
        task->data->current = task->data->lists[LIST_BY_NAME];
        break;
    case TAB_FAMILY:
        task->data->current = task->data->lists[LIST_BY_FAMILY];
        break;
    case TAB_SCAN:
        task->data->current = task->data->lists[LIST_BY_SCAN];
        break;
    case TAB_BETWEEN:
        task->data->current = task->data->lists[LIST_NOTHING];
        break;
    }
    task->place->rows = LIST_ROWS;
    place = task->place;
    place->topMax = DigiconvertList_CountEntries() - place->rows;
    setup.bg = 2;
    setup.width = 9;
    setup.tile = 1;
    setup.font = FONT_DG;
    setup.texts = task->data->names;
    setup.order = task->data->current;
    setup.unreadE = -1;
    setup.visible = task->place->rows;
    setup.total = task->place->topMax + task->place->rows;
    setup.places = gDigiconvertNamePlaces;
    setup.first = task->place->top;
    setup.window = task->listWindow;
    setup.flags = 0;
    setup.isWhite = 0;
    setup.lines = task->data->nameLines;
    for (i = 0; i < LIST_ROWS; i++) {
        setup.rowColors[i] = TEXT_LIST_ROW_NORMAL;
    }
    task->nameList = TextList_Create(&setup);
    DigiconvertList_MakeScanTexts(task->data->scanTexts, task->data->current, task->place->top);
    for (i = 0; i < LIST_ROWS; i++) {
        task->data->scanOrder[i] = i;
    }
    setup.bg = 2;
    setup.width = 5;
    setup.tile = 145;               /* behind the 8 names of 9 * 2 tiles */
    setup.font = FONT_N;
    setup.texts = task->data->scanTexts;
    setup.order = task->data->scanOrder;
    setup.unreadE = -1;
    setup.visible = LIST_ROWS;
    setup.total = LIST_ROWS;
    setup.first = 0;
    setup.places = gDigiconvertScanPlaces;
    setup.window = task->listWindow;
    setup.flags = 0;
    setup.isWhite = 1;
    setup.lines = task->data->scanLines;
    for (i = 0; i < LIST_ROWS; i++) {
        setup.rowColors[i] = TEXT_LIST_ROW_NORMAL;
    }
    task->scanList = TextList_Create(&setup);
}

/* 0x022A7A64 takes both away and frees the names */
void DigiconvertList_DeleteLists(DigiconvertListTask *task)
{
    void *names = task->data->names;

    if (names != 0) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, names);
    task->data->names = 0;
    TextList_Delete(task->nameList);
    task->nameList = -1;
    TextList_Delete(task->scanList);
    task->scanList = -1;
}

/* 0x022A7AC4 opens the status panel on the sub screen with the first values of the selected species. The personality is
 * chosen only when the Digimon is made, so the panel gets VALUE_UNKNOWN for it, which it shows as dashes. What the Scan
 * Data adds is not shown */
void DigiconvertList_OpenStatus(DigiconvertListTask *task)
{
    StatusPanelSetup setup;

    MI_CpuFill8(&setup, 0, sizeof(StatusPanelSetup));
    if (task->species >= 0) {
        Digimon_Init(task->species, &task->data->digimon);
        task->data->digimon.expCurve = VALUE_UNKNOWN;
        task->data->digimon.personality = VALUE_UNKNOWN;
    }
    setup.digimon = task->species >= 0 ? &task->data->digimon : 0;
    setup.window = task->statusWindow;
    setup.x = 1;
    setup.y = 5;
    setup.nameX = 1;
    setup.nameY = 1;
    setup.labelPalette = 0;
    setup.hpLabelPalette = 1;
    setup.iconPalette = 2;
    setup.gaugePalette = 0xe;
    setup.bg = 2;
    setup.tile = 1;
    setup.font = FONT_00;
    setup.flags = DRAW_SUB;
    setup.priority = 2;
    setup.showBonuses = 0;
    StatusPanel_Open(0, &setup);
}

/* 0x022A7B9C shows the values of the species that is selected now, or empties the panel */
void DigiconvertList_UpdateStatus(DigiconvertListTask *task)
{
    if (task->species >= 0) {
        Digimon_Init(task->species, &task->data->digimon);
        task->data->digimon.expCurve = VALUE_UNKNOWN;
        task->data->digimon.personality = VALUE_UNKNOWN;
    }
    StatusPanel_SetDigimon(0, task->species >= 0 ? &task->data->digimon : 0);
}

/* 0x022A7C04 takes the panel away */
void DigiconvertList_CloseStatus(void)
{
    StatusPanel_DeleteSprites(0);
    StatusPanel_Close(0);
}

/* 0x022A7C1C writes the question with the name of the species into the message window */
void DigiconvertList_ShowQuestion(DigiconvertListTask *task)
{
    DigiconvertData *data;
    u16 *letters;
    Text *text;

    data = task->data;
    if (data->message.width != 0 && data->message.height != 0) {
        Text_Free(&data->message);
        memset(&task->data->message, 0, sizeof(Text));
    }
    TextInsert_SetText(0, Species_GetName(task->species));
    letters = Text_Expand(Help_GetText(HELP_TEXT_ASK_CONVERT));
    Text_StartWhite();
    data = task->data;
    text = &data->message;
    text->bg = 2;
    text->tile = 1;
    text->font = FONT_00;
    text->width = 23;
    text->height = 4;
    text->buffer = Video_AllocForFrame(23 * 4 * 32);
    text->map = Video_AllocForFrame(23 * 4 * 2);
    text->flags = DRAW_NORMAL;
    Text_Init(text);
    Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
    Text_ShowInWindow(text, 2, 1, task->messageWindow);
    Text_EndWhite();
}

/* 0x022A7D24 the same: "You cannot befriend any more Digimon." */
void DigiconvertList_ShowNoPlace(DigiconvertListTask *task)
{
    DigiconvertData *data;
    u16 *letters;
    Text *text;

    data = task->data;
    if (data->message.width != 0 && data->message.height != 0) {
        Text_Free(&data->message);
        memset(&task->data->message, 0, sizeof(Text));
    }
    letters = Help_GetText(HELP_TEXT_NO_PLACE);
    Text_StartWhite();
    data = task->data;
    text = &data->message;
    text->bg = 2;
    text->tile = 1;
    text->font = FONT_00;
    text->width = 23;
    text->height = 4;
    text->buffer = Video_AllocForFrame(23 * 4 * 32);
    text->map = Video_AllocForFrame(23 * 4 * 2);
    text->flags = DRAW_NORMAL;
    Text_Init(text);
    Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
    Text_ShowInWindow(text, 2, 1, task->messageWindow);
    Text_EndWhite();
}

/* 0x022A7E0C the same: "You must have at least 100% scan data to digiconvert." */
void DigiconvertList_ShowTooLittleData(DigiconvertListTask *task)
{
    DigiconvertData *data;
    u16 *letters;
    Text *text;

    data = task->data;
    if (data->message.width != 0 && data->message.height != 0) {
        Text_Free(&data->message);
        memset(&task->data->message, 0, sizeof(Text));
    }
    letters = Help_GetText(HELP_TEXT_TOO_LITTLE_DATA);
    Text_StartWhite();
    data = task->data;
    text = &data->message;
    text->bg = 2;
    text->tile = 1;
    text->font = FONT_00;
    text->width = 23;
    text->height = 4;
    text->buffer = Video_AllocForFrame(23 * 4 * 32);
    text->map = Video_AllocForFrame(23 * 4 * 2);
    text->flags = DRAW_NORMAL;
    Text_Init(text);
    Text_Draw(text, letters, 0, TEXT_NO_LIMIT);
    Text_ShowInWindow(text, 2, 1, task->messageWindow);
    Text_EndWhite();
}

/* 0x022A7EF4 frees the text of the question; the next two do the same after the refusals */
void DigiconvertList_FreeQuestion(DigiconvertListTask *task)
{
    DigiconvertData *data = task->data;

    if (data->message.width != 0 && data->message.height != 0) {
        Text_Free(&data->message);
        memset(&task->data->message, 0, sizeof(Text));
    }
}

/* 0x022A7F40 */
void DigiconvertList_FreeNoPlace(DigiconvertListTask *task)
{
    DigiconvertData *data = task->data;

    if (data->message.width != 0 && data->message.height != 0) {
        Text_Free(&data->message);
        memset(&task->data->message, 0, sizeof(Text));
    }
}

/* 0x022A7F8C */
void DigiconvertList_FreeTooLittleData(DigiconvertListTask *task)
{
    DigiconvertData *data = task->data;

    if (data->message.width != 0 && data->message.height != 0) {
        Text_Free(&data->message);
        memset(&task->data->message, 0, sizeof(Text));
    }
}

/* 0x022A7FD8 makes the arrows above and below the list, which scroll by one row, and their cursor */
void DigiconvertList_StartStepCursor(DigiconvertListTask *task)
{
    s32 i;
    RowCursor *cursor;

    task->stepCursor =
        Cursor_Create(CURSOR_SAME_ROW | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, 0, &DigiconvertList_OnStepCursor);
    for (i = 0; i < 2; i++) {
        Cursor_AddRect(gDigiconvertStepAreas[i * 4], gDigiconvertStepAreas[i * 4 + 1], gDigiconvertStepAreas[i * 4 + 2],
                       gDigiconvertStepAreas[i * 4 + 3], 0, task->stepCursor);
    }
    cursor = Task_GetById(task->stepCursor);
    cursor->count = ARROW_DELAY;
    cursor->delay = ARROW_DELAY;
    task->arrowUp = Sprite_CreateMain(IMAGE_ARROW_UP, 168, 0, 4, 0);
    task->arrowDown = Sprite_CreateMain(IMAGE_ARROW_DOWN, 168, 144, 4, 0);
}

/* 0x022A80A8 ends it and takes the arrows away */
void DigiconvertList_EndStepCursor(DigiconvertListTask *task)
{
    if (task->stepCursor != -1) {
        Cursor_End(task->stepCursor);
        task->stepCursor = -1;
    }
    Sprite_DeleteMain(task->arrowUp);
    Sprite_DeleteMain(task->arrowDown);
}

/* 0x022A80E0 onStep of the two arrows: as long as the stylus stays on one the list scrolls, faster and faster */
void DigiconvertList_OnStepCursor(s32 result, s32 place, RowCursor *cursor)
{
    DigiconvertListTask *task;

    task = gDigiconvertListTask;
    if (Touch_IsInRects(gDigiconvertStepAreas, 2) == 0) {
        return;
    }
    if (result == -1) {
        cursor->count = ARROW_DELAY;
        cursor->delay = ARROW_DELAY;
    }
    switch (result) {
    case 0:
        if (task->place->top <= 0) {
            return;
        }
        cursor->count++;
        if (cursor->count < cursor->delay) {
            return;
        }
        task->place->top--;
        ScrollBar_SetValue(task->scrollBar, task->place->top);
        task->species = ((s16 *)task->data->current)[task->place->top + task->place->row];
        DigiconvertList_RequestPicture();
        DigiconvertList_UpdateStatus(task);
        cursor->count = 0;
        cursor->delay -= ARROW_DELAY_STEP;
        if (cursor->delay < ARROW_DELAY_LEAST) {
            cursor->delay = ARROW_DELAY_LEAST;
        }
        return;
    case 1:
        if (task->place->top >= task->place->topMax) {
            return;
        }
        cursor->count++;
        if (cursor->count < cursor->delay) {
            return;
        }
        task->place->top++;
        ScrollBar_SetValue(task->scrollBar, task->place->top);
        task->species = ((s16 *)task->data->current)[task->place->top + task->place->row];
        DigiconvertList_RequestPicture();
        DigiconvertList_UpdateStatus(task);
        cursor->count = 0;
        cursor->delay -= ARROW_DELAY_STEP;
        if (cursor->delay < ARROW_DELAY_LEAST) {
            cursor->delay = ARROW_DELAY_LEAST;
        }
        return;
    }
}

/* 0x022A8284 makes the cursor over the rows of the list and shows the species it stands on */
void DigiconvertList_StartRowCursor(DigiconvertListTask *task)
{
    s32 i;
    RowCursor *cursor;

    task->rowCursor = Cursor_Create(CURSOR_SAME_ROW | CURSOR_SILENT | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->place->row,
                                    &DigiconvertList_OnRowCursor);
    for (i = 0; i < LIST_ROWS; i++) {
        Cursor_AddRect(gDigiconvertRowAreas[i * 4], gDigiconvertRowAreas[i * 4 + 1], gDigiconvertRowAreas[i * 4 + 2],
                       gDigiconvertRowAreas[i * 4 + 3], 0, task->rowCursor);
    }
    task->species = ((s16 *)task->data->current)[task->place->top + task->place->row];
    DigiconvertList_RequestPicture();
    DigiconvertList_UpdateStatus(task);
    cursor = Task_GetById(task->rowCursor);
    cursor->count = ARROW_DELAY;
    cursor->delay = ARROW_DELAY;
    cursor->glow = GLOW_MAX;
    cursor->glowStep = -GLOW_STEP;
    cursor->locked = 0;
}

/* 0x022A835C ends it */
void DigiconvertList_EndRowCursor(DigiconvertListTask *task)
{
    if (task->rowCursor != -1) {
        Cursor_End(task->rowCursor);
        task->rowCursor = -1;
    }
}

/* 0x022A8384 onStep of the cursor over the rows: selects the row, scrolls with up and down at the edges and by PAGE_ROWS
 * with left and right, chooses the species (not in a row without one) with A or a tap on the row, leaves the screen with
 * B or a tap on "Back", and lets the selected row shine up and down. Does nothing while the dial is between two notches */
void DigiconvertList_OnRowCursor(s32 result, s32 place, RowCursor *cursor)
{
    s32 i;
    u8 chosen;
    s32 id;
    s32 moved;
    Dial *dial;
    DigiconvertListTask *task = gDigiconvertListTask;

    dial = Dial_Get(task->dial);
    id = Task_GetId(cursor);
    moved = 0;
    chosen = 0;

    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        Touch_GetX();
        Touch_GetY();
        if (Touch_IsReleased() != 0) {
            cursor->locked = 0;
            dial->rolling = 1;
        }
        for (i = 0; i < LIST_ROWS; i++) {
            Palette_SetBrightnessMain(i + ROW_COLORS, 1, 0);
        }
        Palette_MarkChangedMain();
    }

    if (Touch_IsInRects(gDigiconvertRowAreas, LIST_ROWS) == 0 && Touch_IsPressed() != 0) {
        cursor->locked = 1;
    }
    if (cursor->locked == 1) {
        return;
    }

    if (task->wheel->tab == TAB_BETWEEN) {
        for (i = 0; i < LIST_ROWS; i++) {
            Palette_SetBrightnessMain(i + ROW_COLORS, 1, 0);
        }
        Palette_MarkChangedMain();
        cursor->result = task->place->row;
        cursor->cursor = task->place->row;
        return;
    }

    if ((Keys_Pressed() & KEY_A) != 0 && Touch_IsHeld() == 0 && dial->dragging == 0 && dial->rolling == 0) {
        if ((s16)task->species < 0) {
            moved = 1;
        } else {
            chosen = 1;
            task->state = STATE_CHOSEN;
        }
    } else if (Cursor_TakeTap(id) != 0) {
        if ((s16)task->species < 0) {
            moved = 1;
        } else {
            chosen = 1;
            task->state = STATE_CHOSEN;
        }
    } else if ((Keys_Pressed() & KEY_B) != 0 || Touch_IsTapInside(0, 168, 56, 16) != 0) {
        task->state = STATE_LEAVE;
    }

    if (result == -1) {
        cursor->count = ARROW_DELAY;
        cursor->delay = ARROW_DELAY;
    }

    if (task->place->top <= 0) {
        Sprite_AddFlagsMain(task->arrowUp, SPRITE_HIDDEN);
    } else {
        Sprite_ClearFlagsMain(task->arrowUp, SPRITE_HIDDEN);
    }
    if (task->place->top >= task->place->topMax) {
        Sprite_AddFlagsMain(task->arrowDown, SPRITE_HIDDEN);
    } else {
        Sprite_ClearFlagsMain(task->arrowDown, SPRITE_HIDDEN);
    }

    switch (task->place->row) {
    case 0:
        if (task->place->top > 0) {
            if ((Keys_Repeated() & KEY_UP) != 0 && Touch_IsInRects(gDigiconvertRowAreas, LIST_ROWS) != 1) {
                task->place->top--;
                Sound_PlayEffect(SOUND_CURSOR);
                ScrollBar_SetValue(task->scrollBar, task->place->top);
                task->species = ((s16 *)task->data->current)[task->place->top + task->place->row];
                DigiconvertList_RequestPicture();
                DigiconvertList_UpdateStatus(task);
                moved = 1;
            }
        }
        break;
    case LIST_ROWS - 1:
        if (task->place->top < task->place->topMax) {
            if ((Keys_Repeated() & KEY_DOWN) != 0 && Touch_IsInRects(gDigiconvertRowAreas, LIST_ROWS) != 1) {
                task->place->top++;
                Sound_PlayEffect(SOUND_CURSOR);
                ScrollBar_SetValue(task->scrollBar, task->place->top);
                task->species = ((s16 *)task->data->current)[task->place->top + task->place->row];
                DigiconvertList_RequestPicture();
                DigiconvertList_UpdateStatus(task);
                moved = 1;
            }
        }
        break;
    }

    if ((Keys_Repeated() & KEY_LEFT) != 0) {
        if (task->place->top > 0) {
            task->place->top -= PAGE_ROWS;
            if (task->place->top <= 0) {
                task->place->top = 0;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            ScrollBar_SetValue(task->scrollBar, task->place->top);
            moved = 1;
        }
    } else if ((Keys_Repeated() & KEY_RIGHT) != 0) {
        if (task->place->top < task->place->topMax) {
            task->place->top += PAGE_ROWS;
            if (task->place->top >= task->place->topMax) {
                task->place->top = task->place->topMax;
            }
            Sound_PlayEffect(SOUND_CURSOR);
            ScrollBar_SetValue(task->scrollBar, task->place->top);
            moved = 1;
        }
    }

    switch (result) {
    case 0:
    case LIST_ROWS - 1:
        if (task->place->row != result) {
            task->place->row = result;
            task->species = ((s16 *)task->data->current)[task->place->top + task->place->row];
            DigiconvertList_RequestPicture();
            DigiconvertList_UpdateStatus(task);
            moved = 1;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        cursor->count = ARROW_DELAY;
        cursor->delay = ARROW_DELAY;
        if (task->place->row != result) {
            task->place->row = result;
            task->species = ((s16 *)task->data->current)[task->place->top + task->place->row];
            DigiconvertList_RequestPicture();
            DigiconvertList_UpdateStatus(task);
            moved = 1;
        }
        break;
    }

    if (chosen == 1) {
        for (i = 0; i < LIST_ROWS; i++) {
            Palette_SetBrightnessMain(i + ROW_COLORS, 1, 0);
        }
        Palette_MarkChangedMain();
        return;
    }

    if (moved == 1) {
        Sound_PlayEffect(SOUND_CURSOR);
        cursor->glow = GLOW_MAX;
        cursor->glowStep = -GLOW_STEP;
        for (i = 0; i < LIST_ROWS; i++) {
            if (task->place->row == i) {
                Palette_SetBrightnessMain(i + ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
            } else {
                Palette_SetBrightnessMain(i + ROW_COLORS, 1, 0);
            }
        }
        Palette_MarkChangedMain();
        return;
    }

    cursor->glow += cursor->glowStep;
    if (cursor->glow < 0) {
        cursor->glow = 0;
        cursor->glowStep *= -1;
    } else if (cursor->glow > GLOW_MAX) {
        cursor->glow = GLOW_MAX;
        cursor->glowStep *= -1;
    }
    Palette_SetBrightnessMain(task->place->row + ROW_COLORS, 1, cursor->glow / 8);
    Palette_MarkChangedMain();
}

/* 0x022A89DC makes the cursor over the two answers; it starts on "no" */
void DigiconvertList_StartAnswerCursor(DigiconvertListTask *task)
{
    s32 i;
    AnswerCursor *cursor;

    task->answerCursor = Cursor_Create(CURSOR_SAME_ROW | CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, ANSWER_NO,
                                       &DigiconvertList_OnAnswerCursor);
    for (i = 0; i < 2; i++) {
        Cursor_AddRect(gDigiconvertAnswerAreas[i * 4], gDigiconvertAnswerAreas[i * 4 + 1],
                       gDigiconvertAnswerAreas[i * 4 + 2], gDigiconvertAnswerAreas[i * 4 + 3], 0, task->answerCursor);
    }
    cursor = Task_GetById(task->answerCursor);
    cursor->answer = ANSWER_NO;
    cursor->unusedLock = 0;
}

/* 0x022A8A6C ends it */
void DigiconvertList_EndAnswerCursor(DigiconvertListTask *task)
{
    if (task->answerCursor != -1) {
        Cursor_End(task->answerCursor);
        task->answerCursor = -1;
    }
}

/* 0x022A8A94 its onStep: marks the answer and goes on when it is chosen. With "yes" the picture of the species plays its
 * animation 1 */
void DigiconvertList_OnAnswerCursor(s32 result, s32 place, AnswerCursor *cursor)
{
    s32 changed;
    s32 id;
    DigiconvertListTask *task;

    task = gDigiconvertListTask;
    id = Task_GetId(cursor);
    changed = 0;
    switch (result) {
    case ANSWER_YES:
        if (cursor->answer != result) {
            cursor->answer = result;
            changed = 1;
        }
        break;
    case ANSWER_NO:
        if (cursor->answer != result) {
            cursor->answer = result;
            changed = 1;
        }
        break;
    }
    if (changed == 1) {
        DigiconvertList_DrawAnswer(task, cursor->answer);
    }
    if ((Keys_Pressed() & KEY_A) == 0 && Cursor_TakeTap(id) == 0) {
        return;
    }
    switch (cursor->answer) {
    case ANSWER_YES:
        Sound_PlayEffect(SOUND_CONFIRM);
        MenuButtons_End();
        task->state = STATE_YES;
        BattleSprite_SetAnim(0, 1, 1, BATTLE_SPRITE_SUB);
        break;
    case ANSWER_NO:
        Sound_PlayEffect(SOUND_CONFIRM);
        MenuButtons_End();
        task->state = STATE_NO;
        break;
    }
}

/* ---- the five lists of species, as in gallery.c ---- */

/* 0x022A8B8C number of species that stand in the gallery */
s16 DigiconvertList_CountEntries(void)
{
    s32 i;
    s32 count = 0;

    for (i = 0; i < SPECIES_IN_LIST; i++) {
        if (DigiconvertList_GetSpecies(i)->inGallery != 0) {
            count++;
        }
    }
    return count;
}

/* 0x022A8BCC fills a list in the order of the species numbers; a species that was neither owned nor registered becomes
 * LIST_DASHES */
void DigiconvertList_ListByNumber(u16 *out)
{
    s32 i;
    s32 count;
    s32 owned;
    s32 registered;

    memset(out, -1, SPECIES_IN_LIST * sizeof(u16));
    count = 0;
    for (i = 0; i < SPECIES_IN_LIST; i++) {
        if (DigiconvertList_GetSpecies(i)->inGallery != 0) {
            owned = Species_WasOwned(i);
            registered = Species_IsRegistered(i);
            if (owned != 0 || registered != 0) {
                out[count] = i;
            } else {
                out[count] = LIST_DASHES;
            }
            count++;
        }
    }
}

/* 0x022A8C50 the same in the order of gSpeciesList, which is by name */
void DigiconvertList_ListByName(u16 *out)
{
    s32 count;
    s32 *list;
    s32 listSize;
    s32 i;
    s32 owned;
    s32 registered;

    memset(out, -1, SPECIES_IN_LIST * sizeof(u16));
    list = Species_GetList();
    listSize = Species_GetListCount();
    count = 0;
    for (i = 0; i < listSize; i++) {
        if (DigiconvertList_GetSpecies(list[i])->inGallery != 0) {
            owned = Species_WasOwned(list[i]);
            registered = Species_IsRegistered(list[i]);
            if (owned != 0 || registered != 0) {
                out[count] = list[i];
            } else {
                out[count] = LIST_DASHES;
            }
            count++;
        }
    }
}

/* 0x022A8CEC the same by family, the smallest number first; the rows without a species go to the end */
void DigiconvertList_ListByFamily(u16 *out)
{
    s16 i;
    s16 j;
    u16 lower;
    u16 upper;

    DigiconvertList_ListByNumber(out);
    for (i = 0; i < SPECIES_IN_LIST; i++) {
        for (j = SPECIES_IN_LIST - 1; i < j; j--) {
            lower = out[j];
            upper = out[j - 1];
            if ((s16)lower >= 0) {
                if ((s16)upper < 0) {
                    out[j] = upper;
                    out[j - 1] = lower;
                } else if (DigiconvertList_GetSpecies(lower)->family < DigiconvertList_GetSpecies(upper)->family) {
                    u16 swap = out[j];

                    out[j] = out[j - 1];
                    out[j - 1] = swap;
                }
            }
        }
    }
}

/* 0x022A8DB0 the same by Scan Data, the highest first */
void DigiconvertList_ListByScanData(u16 *out)
{
    s16 i;
    s16 j;
    u16 lower;
    u16 upper;

    DigiconvertList_ListByNumber(out);
    for (i = 0; i < SPECIES_IN_LIST; i++) {
        for (j = SPECIES_IN_LIST - 1; i < j; j--) {
            lower = out[j];
            upper = out[j - 1];
            if ((s16)lower >= 0) {
                if ((s16)upper < 0) {
                    out[j] = upper;
                    out[j - 1] = lower;
                } else {
                    SpeciesCount *lowerCount = SpeciesCount_Get(lower);
                    SpeciesCount *upperCount = SpeciesCount_Get(upper);

                    if (lowerCount->scanData > upperCount->scanData) {
                        u16 swap = out[j];

                        out[j] = out[j - 1];
                        out[j - 1] = swap;
                    }
                }
            }
        }
    }
}

/* 0x022A8E78 writes the Scan Data of the LIST_ROWS entries from top on as texts, "120%"; four spaces for a row without a
 * species */
void DigiconvertList_MakeScanTexts(u16 **texts, u16 *list, s32 top)
{
    s32 row;
    u16 *letters;
    s32 end;
    u16 species;

    end = top + LIST_ROWS;
    row = 0;
    for (; top < end; top++) {
        letters = Video_AllocForFrame(5 * sizeof(u16));
        species = list[top];
        if ((s16)species >= 0) {
            SpeciesCount *count = SpeciesCount_Get(species);

            Text_FromNumber(count->scanData, 3, letters, 0);
            letters[3] = LETTER_PERCENT;
        } else {
            letters[0] = 0;
            letters[1] = 0;
            letters[2] = 0;
            letters[3] = 0;
        }
        letters[4] = LETTER_END;
        texts[row] = letters;
        row++;
    }
}

/* 0x022A8F1C an empty list, for the time the dial is between two notches */
void DigiconvertList_ListNothing(u16 *out)
{
    memset(out, -1, SPECIES_IN_LIST * sizeof(u16));
}

/* 0x022A8F34 lets the task load the picture of the species that is selected now */
void DigiconvertList_RequestPicture(void)
{
    if (gDigiconvertListTask != NULL) {
        gDigiconvertListTask->redraw = 1;
    }
}

/* 0x022A8F50 does what DigiconvertList_RequestPicture asked for: starts loading the battle picture for the sub screen.
 * Then places it and the circle below it, and hides it in a row without a species. If the circle is missing, picture is
 * read without having been set (a mistake of the original) */
void DigiconvertList_UpdatePicture(DigiconvertListTask *task)
{
    Sprite *ground;
    Sprite *picture;

    if (task->species < 0) {
        BattleSprite_AddFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
        return;
    }
    ground = Sprite_GetSub(task->ground);
    if (task->redraw == 1 && ground != 0) {
        task->redraw = 0;
        BattleSprite_CreateLater(Species_GetBattleSprite(task->species), ground->x, ground->y, 0, 0, 0, 0, 0, 5,
                                 task->priority, 0, BATTLE_SPRITE_SUB);
    }
    if (ground != 0) {
        picture = BattleSprite_Get(0, BATTLE_SPRITE_SUB);
        ground->x = task->pictureX;
        ground->y = task->pictureY;
        if (picture != 0) {
            picture->x = task->pictureX;
            picture->y = task->pictureY - 96;
            if (BattleSprite_IsAnimDone(0, BATTLE_SPRITE_SUB) != 0) {
                BattleSprite_SetAnim(0, 0, ANIM_FOREVER, BATTLE_SPRITE_SUB);
            }
        }
    }
    if (task->species >= 0) {
        BattleSprite_ClearFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
    } else {
        BattleSprite_AddFlags(0, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
    }
    if (picture != 0) {
        BattleSprite_SetPriority(0, 0, BATTLE_SPRITE_SUB);
    }
}

/* 0x022A90A4 copy of the record of a species */
Species *DigiconvertList_GetSpecies(s32 id)
{
    return &gDigiconvertListTask->data->species[id];
}

/* 0x022A90C8 copies the records of all species */
void DigiconvertList_CopySpecies(DigiconvertListTask *task)
{
    s32 i;

    for (i = 0; i < SPECIES_IN_LIST; i++) {
        MI_CpuCopy8(Species_GetRecord(i), &task->data->species[i], sizeof(Species));
    }
}

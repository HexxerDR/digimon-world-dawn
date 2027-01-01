/* The screen behind the button "Check inventory" of the main menu (main_menu.c). Two tabs, Items and Valuables (the key items).
 * Main screen: the tabs and the list; sub screen: the selected item. A on an item opens a menu Use, Discard, Back. Use takes
 * the list away and shows the party board on the main screen and HP and MP of the three targets on the sub screen; Discard
 * asks first and then takes the whole stack. Key items can only be looked at.
 *
 * The key item functions are copies of the item functions with their own tables.
 *
 * Overlay 7 0x02283DE0-0x02288AF4, 49 functions. A name that is not proven has "guess" in its comment. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/battle.h"
#include "shared/battle_work.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/video.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* InventoryTask.state. The last digits count the steps of one action; MenuButtons_Start sets the ones above 9000 and
 * DISCARD_NO */
enum {
    INVENTORY_OPEN_WINDOWS = 0,
    INVENTORY_SLIDE = 1,
    INVENTORY_SLIDE_WAIT = 2,
    INVENTORY_START_TABS = 3,
    INVENTORY_TABS = 10,            /* Inventory_OnTabCursor waits for a choice */
    INVENTORY_ITEMS = 20,           /* Inventory_OnItemCursor does */
    INVENTORY_KEY_ITEMS = 30,       /* Inventory_OnKeyItemCursor does */
    INVENTORY_ITEM_MENU = 50,       /* Inventory_OnItemMenu does */

    TARGETS_OPEN = 100,             /* Use: the item is used on the party */
    TARGETS_SLIDE = 101,
    TARGETS_SLIDE_WAIT = 102,
    TARGETS_BOARD_WAIT = 103,
    INVENTORY_TARGETS = 110,        /* Inventory_OnTargetCursor waits for a choice */
    REOPEN_WINDOWS = 120,           /* back to the list of items */
    REOPEN_LIST = 121,
    REOPEN_SLIDE = 122,
    REOPEN_SLIDE_WAIT = 123,
    REOPEN_NOTHING = 124,
    REOPEN_START = 125,

    INVENTORY_FADE_OUT = 900,
    INVENTORY_FADE_OUT_WAIT = 901,
    INVENTORY_END = 902,

    ITEMS_CLOSE_TABS = 1010,        /* the tab Items was chosen */
    ITEMS_CREATE_CURSOR = 1011,
    ITEMS_OPEN_LIST = 1012,
    ITEMS_START = 1013,
    ITEM_MENU_PAUSE_LIST = 1020,    /* an item was chosen */
    ITEM_MENU_OPEN = 1021,
    USE_CLOSE_LIST = 1050,          /* Use was chosen */
    USE_CLOSE_WAIT = 1051,
    USE_CLOSE_WINDOWS = 1052,
    USE_CLOSE_DONE = 1053,

    KEY_ITEMS_CLOSE_TABS = 2010,    /* the tab Valuables was chosen */
    KEY_ITEMS_CREATE_CURSOR = 2011,
    KEY_ITEMS_OPEN_LIST = 2012,
    KEY_ITEMS_START = 2013,
    DISCARD_CLOSE_MENU = 2050,      /* Discard was chosen */
    DISCARD_OPEN = 2051,
    INVENTORY_DISCARD = 3050,       /* Inventory_OnDiscardQuestion waits for the answer */
    DISCARD_NO = 4050,
    DISCARD_NO_DONE = 4051,
    DISCARDED_CLOSE = 5050,         /* the stack is gone: the list is made anew */
    DISCARDED_CREATE_CURSOR = 5051,
    DISCARDED_OPEN_LIST = 5052,
    DISCARDED_NOTHING = 5053,
    DISCARDED_START = 5054,

    INVENTORY_LEAVE = 9010,
    ITEMS_BACK = 9020,              /* to the tabs */
    ITEMS_BACK_DONE = 9021,
    KEY_ITEMS_BACK = 9030,
    KEY_ITEMS_BACK_DONE = 9031,
    ITEM_MENU_BACK = 9050,
    ITEM_MENU_BACK_DONE = 9051,
    TARGETS_BACK = 9110,
    TARGETS_BACK_WAIT = 9111,
    TARGETS_BACK_CLOSE = 9112,
    TARGETS_BACK_DONE = 9113
};

/* rows of the tabs, of the menu of an item and of the question; the number is also that of the picture's animation
 * (tabs: + 1) */
enum {
    TAB_ITEMS = 0,
    TAB_KEY_ITEMS = 1,              /* "Valuables" */
    TABS = 2,
    ITEM_MENU_USE = 0,
    ITEM_MENU_DISCARD = 1,
    ITEM_MENU_BACK_ROW = 2,
    ITEM_MENU_ROWS = 3,
    DISCARD_ROW_NO = 0,
    DISCARD_ROW_YES = 1,
    DISCARD_ROWS = 2,
    ANIM_DISCARDED = 2              /* the picture of the question then says "Discarded" */
};

/* QuestionCursor.step */
enum {
    QUESTION_ASK = 0,
    QUESTION_SHOW_DISCARDED = 10,
    QUESTION_DISCARDED_WAIT = 11
};

/* TargetCursor.step */
enum {
    TARGET_CHOOSE = 0,
    TARGET_RUN_GAUGES = 1,
    TARGET_EFFECT_WAIT = 2
};

/* sizes */
enum {
    LIST_ROWS = 6,
    PAGE_ROWS = 5,                  /* left and right scroll that far */
    ARROW_DELAY = 32,               /* frames from row to row at first, then ARROW_DELAY_STEP less each time */
    ARROW_DELAY_STEP = 8,
    ARROW_DELAY_LEAST = 4,
    ACTIVE_PLACES = 5,              /* places of the party board: 0 to 4 active row, */
    BOARD_PLACES = 8,               /* 5 to 7 reserve */
    TARGETS = 3,
    WHOLE_STACK = 99,
    USED_FRAMES = 60,               /* that long at least the effect of an item takes */

    NOTHING = -1,                   /* no cursor, no scroll bar */
    HELP_FIRST_TILE = 0x380,        /* of BACKGROUND_LOWER_FRAME */
    HELP_PALETTE = 5,
    MARK_FIRST_TILE = 0x180,        /* of BACKGROUND_TARGET_MARK */
    MARK_TILES = 0x80,              /* no more than that */
    MARK_PALETTE = 6,
    /* what shines through the marks */
    BEHIND_MARKS = GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ
};

/* InventoryData.backgrounds */
enum {
    GRAPHICS_SUB = 0,
    GRAPHICS_MAIN = 1,
    GRAPHICS_HELP = 2,
    GRAPHICS_MARK = 3
};

/* pictures of sprites */
enum {
    IMAGE_TITLE_ITEMS = 0x184,      /* "Items", main screen, in the frame at the lower edge */
    IMAGE_TITLE_ITEMS_SUB = 0x1e6,  /* "Items", sub screen */
    IMAGE_TABS = 0x1fd,             /* "Items", "Valuables"; animation 1 or 2: this one is chosen */
    IMAGE_ITEM_MENU = 0x204,        /* Use, Discard, Back */
    IMAGE_DISCARD = 0x207           /* "Discard?" with Yes and No, and "Discarded" */
};

/* animations of IMAGE_BUTTON_HINTS */
enum {
    HINTS_CONFIRM_BACK = 1,
    HINTS_BACK = 2                  /* only Back is bright: key items can only be looked at */
};

/* pictures of Background_GetFiles */
enum {
    BACKGROUND_TARGET_MARK = 2      /* a red frame of 6 x 8 tiles */
};

/* texts of Help_Show */
enum {
    HELP_TEXT_TABS = 0x11,          /* Select the category of the item you want to check */
    HELP_TEXT_ITEMS = 0x12,         /* Select an item */
    HELP_TEXT_ITEM_MENU = 0x13,     /* What would you like to do? */
    HELP_TEXT_TARGETS = 0x14        /* Select a target Digimon for the item. */
};

/* kinds of windows for PanelWindow_Open */
enum {
    PANEL_ITEM = 1,
    PANEL_LIST = 5,
    PANEL_HELP = 10,
    PANEL_ITEM_COUNT = 12,
    PANEL_HP_MP = 13
};

/* ItemRecord.usePlace */
enum {
    USE_PLACE_BATTLE = 2            /* only in battle: the menu refuses it */
};

/* zones of an item, as TargetCursor.zones has them */
enum {
    ZONE_1 = 0x10,                  /* two places left of the target */
    ZONE_2 = 8,
    ZONE_3 = 4,                     /* the target */
    ZONE_4 = 2,
    ZONE_5 = 1                      /* two places right of it */
};

enum {
    ROW_COLORS = 0x31,              /* one colour for each row, so that the chosen one can shine */
    ORDER_IN_FRONT = 0x3f           /* Sprite_SetOrderMain: in front of the others, which keep 0x7f */
};

/* ---- types ---- */

/* where the player is in a list or menu; menus use only row and lastRow */
typedef struct ListState {
    s16 count;                  /* 0x00: entries of the list */
    s16 top;                    /* 0x02: the entry in the first row */
    s16 lastTop;                /* 0x04: the same when the list was last drawn */
    s16 topMax;                 /* 0x06: largest top */
    s16 row;                    /* 0x08: selected row, from the first one shown */
    s16 lastRow;                /* 0x0a: the row before; nothing reads it */
    s16 visible;                /* 0x0c: rows that are filled, up to LIST_ROWS */
} ListState;

/* a written text, as in menu_panels.c */
typedef struct Text {
    u8 pad0[0x12];
    s16 width;                  /* 0x12: 0 = not in use */
    s16 height;
    u8 pad16[0x12];
} Text;

/* the files of one background. Not the BgGraphics of background_files.h: Inventory_LoadTargetMarks needs void * here, see
 * GraphicsData */
typedef struct BgGraphics {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    void *palette;
    void *chars;
    void *screen;
} BgGraphics;

/* the larger data of the screen */
typedef struct InventoryData {
    BgGraphics backgrounds[4];  /* 0x00: GRAPHICS_ */
    u8 pad60[4];
    Text helpText;              /* 0x64: for Help_Show */
    s16 hpBefore[3];            /* 0x8c: HP of the three targets before the item, -1 = no target */
    s16 mpBefore[3];            /* 0x92: their MP */
    s32 targets[3];             /* 0x98: ids of the targets from PartyBoard_GetTargets, 0 = none */
} InventoryData; /* 0xa4 */

/* the task of the screen. Cursors, scroll bar, sprites and palette cycles are numbers, NOTHING = none */
typedef struct InventoryTask {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    u16 state;                  /* 0x1c: INVENTORY_ */
    s16 timer;                  /* 0x1e: frames in TARGETS_BOARD_WAIT */
    s32 unusedWord;             /* 0x20: only set to 0 */
    SaveData *save;             /* 0x24: only set */
    s16 tab;                    /* 0x28: TAB_ */
    s16 lastTab;                /* 0x2a: the tab before; nothing reads it */
    ListState *itemList;        /* 0x2c */
    ListState *keyItemList;     /* 0x30 */
    ListState *menuChoice;      /* 0x34: row = ITEM_MENU_ or DISCARD_ROW_ */
    ListState *targetChoice;    /* 0x38: row = place on the party board, 0 to 4 active row, 5 to 7 reserve */
    s32 scrollBar;              /* 0x3c */
    s32 tabCursor;              /* 0x40 */
    s32 itemCursor;             /* 0x44 */
    s32 arrowCursor;            /* 0x48: the two arrows above and below a list */
    s32 menuCursor;             /* 0x4c: menu of an item, and the question behind it */
    s32 targetCursor;           /* 0x50 */
    s32 keyItemCursor;          /* 0x54 */
    s32 buttonHints;            /* 0x58: sprites from here to 0x78 */
    s32 titleSub;               /* 0x5c */
    s32 titleMain;              /* 0x60 */
    s32 knob;                   /* 0x64: of the scroll bar */
    s32 tabSprite;              /* 0x68 */
    s32 arrowUp;                /* 0x6c */
    s32 arrowDown;              /* 0x70 */
    s32 menuSprite;             /* 0x74 */
    s32 questionSprite;         /* 0x78 */
    s16 *items;                 /* 0x7c: ItemListPanel_GetItems, 0 = FIRST_ITEM_ID */
    s16 *keyItems;              /* 0x80: KeyItemListPanel_GetItems, 0 = FIRST_KEY_ITEM_ID */
    u8 helpWindow;              /* 0x84: windows from here to 0x88, NO_WINDOW = none */
    u8 infoWindow;              /* 0x85: sub screen: the selected item */
    u8 listWindow;              /* 0x86 */
    u8 hpWindow;                /* 0x87: sub screen: HP and MP of the three targets */
    u8 countWindow;             /* 0x88: the item that is used and how many are left */
    s32 paletteCycleSub;        /* 0x8c */
    s32 paletteCycleMain;       /* 0x90 */
    InventoryData *data;        /* 0x94 */
    u16 itemId;                 /* 0x98: the selected item */
    s16 keyItemId;              /* 0x9a: the selected key item; nothing reads it */
} InventoryTask;

/* which of the five places around the target an item reaches, as in menu_panels.c; zone3 is the target itself */
typedef struct ItemUse {
    u32 pad : 24;
    u32 zone5 : 1;
    u32 zone4 : 1;
    u32 zone3 : 1;
    u32 zone2 : 1;
    u32 zone1 : 1;
} ItemUse;

/* record of Item_GetRecord, as ItemRow of digimon_tables.h */
typedef struct ItemRecord {
    u8 pad0[6];
    s16 usePlace;               /* 0x06: USE_PLACE_ */
    u16 script;                 /* 0x08: number of its animation, EffectScript 2 * script + 1 */
    u8 kind;                    /* 0x0a: ITEM_KIND_ */
    u8 pad0b[5];
    ItemUse use;                /* 0x10 */
} ItemRecord;

/* the next three are CursorTasks (cursor_dialogs.c) with what this screen keeps in their userData, from 0x50 on */
typedef struct ArrowCursor {
    u8 pad0[0x50];
    s16 count;                  /* 0x50: frames since the last row */
    s16 delay;                  /* 0x52: frames from row to row, shorter the longer the stylus stays */
} ArrowCursor;

typedef struct QuestionCursor {
    u8 pad0[0x50];
    u8 step;                    /* 0x50: QUESTION_ */
} QuestionCursor;

typedef struct TargetCursor {
    u8 pad0[0x22];
    u16 flags;                  /* 0x22: CURSOR_ */
    u8 pad24[0x50 - 0x24];
    ItemRecord *item;           /* 0x50 */
    BagStack *stack;            /* 0x54 */
    u8 zones;                   /* 0x58: ZONE_, the zones of the item, moved to the target */
    u8 step;                    /* 0x59: TARGET_ */
    s16 timer;                  /* 0x5a */
    u8 itemLeft;                /* 0x5c: 0 = the last one was used */
} TargetCursor;

/* what File_LoadPalette, File_LoadChars and File_LoadScreen unpack, as in background_files.h */
typedef struct PaletteData {
    u8 pad0[0xc];
    void *data;
} PaletteData;

typedef struct CharacterData {
    u8 pad0[0x10];
    u32 size;                   /* bytes */
    void *data;
} CharacterData;

typedef struct ScreenData {
    u8 pad0[0xc];
    u16 data[1];
} ScreenData;

/* both of the first two: Inventory_LoadTargetMarks reads the character data and then the palette data through one variable */
typedef struct GraphicsData {
    u8 pad0[0xc];
    void *palette;              /* of PaletteData */
    u32 charsSize;              /* of CharacterData */
    void *chars;                /* of CharacterData */
} GraphicsData;

/* record of Window_Get */
typedef struct WindowRecord {
    u8 pad0[0x12];
    s16 width;                  /* tiles */
    s16 height;
} WindowRecord;

/* VramRequest and ScreenCopy again, for the two functions of the marks */
typedef struct MarkVramRequest {
    s32 flags;
    void *src;
    void *dst;
    s32 padC;
    s32 pad10;
    u16 size;
    u16 pad16;
} MarkVramRequest;

typedef struct MarkScreenCopy {
    u8 bg;
    u8 pad1;
    u16 firstTile;
    u16 palette;
    s16 x;
    s16 y;
    u16 srcX;
    u16 srcY;
    u16 width;
    u16 height;
    u16 pad12;
    void *src;
    u16 srcWidth;
    u16 srcHeight;
} MarkScreenCopy;

/* ---- the functions of this file ---- */

void Inventory_Free(InventoryTask *task);
void Inventory_OnEnd(void);
void Inventory_Task(void);
void Inventory_LoadBackgrounds(InventoryTask *task);
void Inventory_FreeBackgrounds(InventoryTask *task);
void Inventory_ShowBackgrounds(InventoryTask *task);
void Inventory_ClearVideo(void);
void Inventory_LoadFonts(void);
void Inventory_ReleaseFonts(void);
void Inventory_OpenItemPanel(InventoryTask *task);
void Inventory_CloseItemPanel(void);
void Inventory_OpenItemList(InventoryTask *task);
void Inventory_CloseItemList(void);
void Inventory_OpenKeyItemPanel(InventoryTask *task);
void Inventory_CloseKeyItemPanel(void);
void Inventory_OpenKeyItemList(InventoryTask *task);
void Inventory_CloseKeyItemList(void);
void Inventory_StartTabCursor(InventoryTask *task);
void Inventory_EndTabCursor(InventoryTask *task);
void Inventory_OnTabCursor(s32 result, s32 place, void *cursor);
void Inventory_StartItemCursor(InventoryTask *task);
void Inventory_EndItemCursor(InventoryTask *task);
void Inventory_PauseItemCursor(InventoryTask *task);
void Inventory_ResumeItemCursor(InventoryTask *task);
void Inventory_OnItemCursor(s32 result, s32 place, void *cursor);
void Inventory_CreateItemArrows(InventoryTask *task);
void Inventory_DeleteItemArrows(InventoryTask *task);
void Inventory_OnItemArrows(s32 result, s32 place, ArrowCursor *cursor);
void Inventory_OpenItemMenu(InventoryTask *task);
void Inventory_CloseItemMenu(InventoryTask *task);
void Inventory_OnItemMenu(s32 result, s32 place, void *cursor);
void Inventory_OpenDiscardQuestion(InventoryTask *task);
void Inventory_CloseDiscardQuestion(InventoryTask *task);
void Inventory_OnDiscardQuestion(s32 result, s32 place, QuestionCursor *cursor);
void Inventory_StartTargetCursor(InventoryTask *task);
void Inventory_EndTargetCursor(InventoryTask *task);
void Inventory_OnTargetCursor(s32 result, s32 place, TargetCursor *cursor);
void Inventory_LoadTargetMarks(void);
void Inventory_ShowTargetMarks(u8 zone1, u8 zone2, u8 zone3, u8 zone4, u8 zone5, u8 reserve);
void Inventory_StartKeyItemCursor(InventoryTask *task);
void Inventory_EndKeyItemCursor(InventoryTask *task);
void Inventory_PauseKeyItemCursor(InventoryTask *task);
void Inventory_ResumeKeyItemCursor(InventoryTask *task);
void Inventory_OnKeyItemCursor(s32 result, s32 place, void *cursor);
void Inventory_CreateKeyItemArrows(InventoryTask *task);
void Inventory_DeleteKeyItemArrows(InventoryTask *task);
void Inventory_OnKeyItemArrows(s32 result, s32 place, ArrowCursor *cursor);

/* ---- tables and variables ---- */

/* The ...Areas are rectangles for the cursors, a row each: x, y, width, height in pixels. */

/* 0x022A42E4 */
const s16 gInventoryKeyItemArrowAreas[2 * 4] = {
    120, 32, 16, 16,
    120, 136, 16, 16
};
/* 0x022A42D4 */
const s16 gInventoryTabAreas[TABS * 4] = {
    8, 8, 80, 16,
    112, 8, 80, 16
};
/* 0x022A42F4 */
const s16 gInventoryItemArrowAreas[2 * 4] = {
    120, 32, 16, 16,
    120, 136, 16, 16
};
/* 0x022A42C4 */
const s16 gInventoryQuestionAreas[DISCARD_ROWS * 4] = {
    128, 80, 64, 32,
    64, 80, 64, 32
};
/* 0x022A4304 */
const s16 gInventoryMenuAreas[ITEM_MENU_ROWS * 4] = {
    8, 8, 64, 16,
    8, 24, 64, 16,
    8, 40, 64, 16
};
/* 0x022A431C x and y of the marks on the party board, in tiles */
const s16 gInventoryMarkPlaces[BOARD_PLACES * 2] = {
    1, 6, 7, 6, 13, 6, 19, 6, 25, 6,
    13, 12, 19, 12, 25, 12
};
/* 0x022A433C */
const s16 gInventoryKeyItemRowAreas[LIST_ROWS * 4] = {
    16, 48, 208, 16,
    16, 64, 208, 16,
    16, 80, 208, 16,
    16, 96, 208, 16,
    16, 112, 208, 16,
    16, 128, 208, 16
};
/* 0x022A436C */
const s16 gInventoryItemRowAreas[LIST_ROWS * 4] = {
    16, 48, 208, 16,
    16, 64, 208, 16,
    16, 80, 208, 16,
    16, 96, 208, 16,
    16, 112, 208, 16,
    16, 128, 208, 16
};
/* 0x022A439C */
const s16 gInventoryTargetAreas[BOARD_PLACES * 4] = {
    8, 64, 48, 48,
    56, 64, 48, 48,
    104, 64, 48, 48,
    152, 64, 48, 48,
    200, 64, 48, 48,
    104, 112, 48, 48,
    152, 112, 48, 48,
    200, 112, 48, 48
};

/* 0x022A4780 the open screen, 0 = closed */
InventoryTask *gInventory;

/* ---- functions ---- */

/* 0x02283DE0 frees what the screen shows: help text, fonts, sprites, backgrounds, windows. The rest is freed by
 * Inventory_OnEnd */
void Inventory_Free(InventoryTask *task)
{
    InventoryData *data = task->data;

    if (data->helpText.width != 0 && data->helpText.height != 0) {
        Text_Free(&data->helpText);
        memset(&task->data->helpText, 0, sizeof(Text));
    }
    Inventory_ReleaseFonts();
    Sprite_DeleteAllMain();
    Sprite_DeleteAllSub();
    Inventory_FreeBackgrounds(task);
    Inventory_ClearVideo();
    if (task->helpWindow != NO_WINDOW) {
        Window_Close(task->helpWindow);
        task->helpWindow = NO_WINDOW;
    }
    if (task->infoWindow != NO_WINDOW) {
        Window_Close(task->infoWindow);
        task->infoWindow = NO_WINDOW;
    }
    if (task->listWindow != NO_WINDOW) {
        Window_Close(task->listWindow);
        task->listWindow = NO_WINDOW;
    }
    if (task->hpWindow != NO_WINDOW) {
        Window_Close(task->hpWindow);
        task->hpWindow = NO_WINDOW;
    }
    if (task->countWindow != NO_WINDOW) {
        Window_Close(task->countWindow);
        task->countWindow = NO_WINDOW;
    }
    PanelGraphic_ReleaseMain();
    PanelGraphic_ReleaseSub();
    BgEffect_EndMain();
}

/* 0x02283EBC 1 = the screen is closed */
u8 Inventory_IsClosed(void)
{
    return gInventory == 0;
}

/* 0x02283EDC opens the screen: overlays for the effects of the items, the task with its lists, backgrounds, fonts, the sprites
 * that always stay, and fades both screens in. The four ListState are cleared byte by byte; memset gives other code */
void Inventory_Open(void)
{
    InventoryTask *task;
    u8 *memory;

    Overlay_Load(OVERLAY_BATTLE);
    Overlay_Load(OVERLAY_OV01);
    Screen_SetMode(10);
    task = Task_Create(Inventory_Task, 0x11d);
    gInventory = task;
    task->onEnd = Inventory_OnEnd;
    task->save = &gSaveData;

    memory = HeapAlloc(sizeof(ListState), 4);
    task->itemList = (ListState *)memory;
    memory[0] = 0;
    memory[1] = 0;
    memory[2] = 0;
    memory[3] = 0;
    memory[4] = 0;
    memory[5] = 0;
    memory[6] = 0;
    memory[7] = 0;
    memory[8] = 0;
    memory[9] = 0;
    memory[10] = 0;
    memory[11] = 0;
    memory[12] = 0;
    memory[13] = 0;

    memory = HeapAlloc(sizeof(ListState), 4);
    task->keyItemList = (ListState *)memory;
    memory[0] = 0;
    memory[1] = 0;
    memory[2] = 0;
    memory[3] = 0;
    memory[4] = 0;
    memory[5] = 0;
    memory[6] = 0;
    memory[7] = 0;
    memory[8] = 0;
    memory[9] = 0;
    memory[10] = 0;
    memory[11] = 0;
    memory[12] = 0;
    memory[13] = 0;

    memory = HeapAlloc(sizeof(ListState), 4);
    task->menuChoice = (ListState *)memory;
    memory[0] = 0;
    memory[1] = 0;
    memory[2] = 0;
    memory[3] = 0;
    memory[4] = 0;
    memory[5] = 0;
    memory[6] = 0;
    memory[7] = 0;
    memory[8] = 0;
    memory[9] = 0;
    memory[10] = 0;
    memory[11] = 0;
    memory[12] = 0;
    memory[13] = 0;

    memory = HeapAlloc(sizeof(ListState), 4);
    task->targetChoice = (ListState *)memory;
    memory[0] = 0;
    memory[1] = 0;
    memory[2] = 0;
    memory[3] = 0;
    memory[4] = 0;
    memory[5] = 0;
    memory[6] = 0;
    memory[7] = 0;
    memory[8] = 0;
    memory[9] = 0;
    memory[10] = 0;
    memory[11] = 0;
    memory[12] = 0;
    memory[13] = 0;

    memory = HeapAlloc(sizeof(InventoryData), 4);
    task->data = (InventoryData *)memory;
    memset(memory, 0, sizeof(InventoryData));

    task->state = INVENTORY_OPEN_WINDOWS;
    task->unusedWord = 0;
    task->tab = TAB_ITEMS;
    task->lastTab = TAB_ITEMS;
    task->scrollBar = NOTHING;
    task->tabCursor = NOTHING;
    task->itemCursor = NOTHING;
    task->arrowCursor = NOTHING;
    task->menuCursor = NOTHING;
    task->targetCursor = NOTHING;
    task->keyItemCursor = NOTHING;
    task->helpWindow = NO_WINDOW;
    task->infoWindow = NO_WINDOW;
    task->listWindow = NO_WINDOW;
    task->hpWindow = NO_WINDOW;
    task->countWindow = NO_WINDOW;
    task->itemId = NO_ITEM;

    Inventory_LoadBackgrounds(task);
    Inventory_ShowBackgrounds(task);
    Window_SetLayersMain(2, 1);
    Window_SetLayersSub(2, 1);
    Inventory_LoadFonts();
    PanelGraphic_LoadMain(1, 2);
    PanelGraphic_LoadSub(0, 2);
    task->helpWindow = PanelWindow_Open(PANEL_HELP, WINDOW_SUB, 0, 0);

    task->titleSub = Sprite_CreateSub(IMAGE_TITLE_ITEMS_SUB, 0, 0, 15, 0);
    task->buttonHints = Sprite_CreateMain(IMAGE_BUTTON_HINTS, 16, 168, 15, 0);
    Sprite_SetAnimMain(task->buttonHints, HINTS_CONFIRM_BACK, ANIM_FOREVER);
    task->titleMain = Sprite_CreateMain(IMAGE_TITLE_ITEMS, 164, 176, 14, 0);

    Battle_InitPanels();
    BattleSprites_InitAll();
    BgEffect_StartMain();
    Screen_FadeInMain(0, 0, 4);
    Screen_FadeInSub(0, 0, 4);
}

/* 0x02284308 onEnd of the task: frees its lists and its data */
void Inventory_OnEnd(void)
{
    InventoryTask *task = Task_GetCurrent();
    void *memory;

    Battle_FreePanelTexts();
    memory = task->data;
    HeapFree(memory);
    memory = task->itemList;
    HeapFree(memory);
    memory = task->keyItemList;
    HeapFree(memory);
    memory = task->menuChoice;
    HeapFree(memory);
    memory = task->targetChoice;
    HeapFree(memory);
    gInventory = 0;
}

/* 0x022843D0 the task, one step of INVENTORY_ per frame; in the states without a step the callback of a cursor sets the next
 * one */
void Inventory_Task(void)
{
    InventoryTask *task = Task_GetCurrent();
    s32 done1;
    s32 done2;
    u16 *name;

    switch (task->state) {
    case INVENTORY_OPEN_WINDOWS:
        task->infoWindow = PanelWindow_Open(PANEL_ITEM, WINDOW_SUB, 32, 8);
        task->listWindow = PanelWindow_Open(PANEL_LIST, 0, -31, 4);
        Sprite_CreateAtMain(IMAGE_TITLE_ITEMS, 164, 176, 14, 0, task->titleMain);
        task->state++;
        break;
    case INVENTORY_SLIDE: {
        WindowSlideSetup slide;

        slide.window = task->infoWindow;
        slide.goalX = 16;
        slide.goalY = 8;
        slide.speed = 1;
        WindowSlide_Start(&slide);
        slide.window = task->listWindow;
        slide.goalX = 1;
        slide.goalY = 4;
        slide.speed = 2;
        WindowSlide_Start(&slide);
        task->state++;
        break;
    }
    case INVENTORY_SLIDE_WAIT:
        done1 = WindowSlide_IsDone(task->infoWindow);
        done2 = WindowSlide_IsDone(task->listWindow);
        if (done1 == 0 || done2 == 0) {
            break;
        }
        task->state++;
        task->tabSprite = Sprite_CreateMain(IMAGE_TABS, -24, 0, 11, 0);
        break;
    case INVENTORY_START_TABS:
        Help_Show(HELP_TEXT_TABS, &task->data->helpText, 2, 0, 2, 1);
        MenuButtons_Start(&task->state, INVENTORY_LEAVE, KEY_B, 0, 0);
        Sprite_SetAnimMain(task->buttonHints, HINTS_CONFIRM_BACK, ANIM_FOREVER);
        Inventory_StartTabCursor(task);
        task->state = INVENTORY_TABS;
        break;
    case ITEMS_CLOSE_TABS:
        Inventory_EndTabCursor(task);
        MenuButtons_End();
        task->state++;
        break;
    case ITEMS_CREATE_CURSOR:
        Inventory_StartItemCursor(task);
        Inventory_PauseItemCursor(task);
        task->state++;
        break;
    case ITEMS_OPEN_LIST:
        Inventory_OpenItemList(task);
        Inventory_OpenItemPanel(task);
        task->state++;
        break;
    case ITEMS_START:
        Help_Show(HELP_TEXT_ITEMS, &task->data->helpText, 2, 0, 2, 1);
        MenuButtons_Start(&task->state, ITEMS_BACK, KEY_B, 0, 0);
        Inventory_ResumeItemCursor(task);
        task->state = INVENTORY_ITEMS;
        break;
    case KEY_ITEMS_CLOSE_TABS:
        Inventory_EndTabCursor(task);
        MenuButtons_End();
        Sprite_SetAnimMain(task->buttonHints, HINTS_BACK, ANIM_FOREVER);
        task->state++;
        break;
    case KEY_ITEMS_CREATE_CURSOR:
        Inventory_StartKeyItemCursor(task);
        Inventory_PauseKeyItemCursor(task);
        task->state++;
        break;
    case KEY_ITEMS_OPEN_LIST:
        Inventory_OpenKeyItemList(task);
        Inventory_OpenKeyItemPanel(task);
        task->state++;
        break;
    case KEY_ITEMS_START:
        Help_Show(HELP_TEXT_ITEMS, &task->data->helpText, 2, 0, 2, 1);
        MenuButtons_Start(&task->state, KEY_ITEMS_BACK, KEY_B, 0, 0);
        Inventory_ResumeKeyItemCursor(task);
        task->state = INVENTORY_KEY_ITEMS;
        break;
    case ITEM_MENU_PAUSE_LIST:
        Inventory_PauseItemCursor(task);
        MenuButtons_End();
        task->state++;
        break;
    case ITEM_MENU_OPEN:
        MenuButtons_Start(&task->state, ITEM_MENU_BACK, KEY_B, 0, 0);
        Inventory_OpenItemMenu(task);
        Help_Show(HELP_TEXT_ITEM_MENU, &task->data->helpText, 2, 0, 2, 1);
        task->state = INVENTORY_ITEM_MENU;
        break;
    case ITEMS_BACK:
        Sound_PlayEffect(SOUND_CANCEL);
        Inventory_CloseItemPanel();
        Inventory_CloseItemList();
        Inventory_EndItemCursor(task);
        task->state++;
        break;
    case KEY_ITEMS_BACK:
        Sound_PlayEffect(SOUND_CANCEL);
        Inventory_CloseKeyItemPanel();
        Inventory_CloseKeyItemList();
        Inventory_EndKeyItemCursor(task);
        task->state++;
        break;
    case KEY_ITEMS_BACK_DONE:
        task->state = INVENTORY_START_TABS;
        break;
    case USE_CLOSE_LIST: {
        WindowShrinkSetup shrink;

        Inventory_CloseItemMenu(task);
        Inventory_EndItemCursor(task);
        MenuButtons_End();
        Inventory_CloseItemList();
        Inventory_CloseItemPanel();
        Sprite_DeleteMain(task->tabSprite);
        shrink.window = task->listWindow;
        shrink.flags = SHRINK_CLEAR_TEXT;
        WindowShrink_Start(&shrink);
        shrink.window = task->infoWindow;
        shrink.flags = SHRINK_CLEAR_TEXT;
        WindowShrink_Start(&shrink);
        task->state++;
        break;
    }
    case USE_CLOSE_WAIT:
        done1 = WindowShrink_IsDone(task->listWindow);
        done2 = WindowShrink_IsDone(task->infoWindow);
        if (done1 == 0 || done2 == 0) {
            break;
        }
        task->state++;
        break;
    case USE_CLOSE_WINDOWS:
        if (task->listWindow != NO_WINDOW) {
            Window_Close(task->listWindow);
            task->listWindow = NO_WINDOW;
        }
        if (task->infoWindow != NO_WINDOW) {
            Window_Close(task->infoWindow);
            task->infoWindow = NO_WINDOW;
        }
        task->state++;
        break;
    case USE_CLOSE_DONE:
        task->state = TARGETS_OPEN;
        break;
    case DISCARD_CLOSE_MENU:
        Inventory_CloseItemMenu(task);
        task->state++;
        break;
    case DISCARD_OPEN:
        Inventory_OpenDiscardQuestion(task);
        MenuButtons_Start(&task->state, DISCARD_NO, KEY_B, 0, 0);
        task->state = INVENTORY_DISCARD;
        break;
    case DISCARD_NO:
        MenuButtons_End();
        Inventory_CloseDiscardQuestion(task);
        task->state++;
        break;
    case DISCARD_NO_DONE:
        MenuButtons_Start(&task->state, ITEMS_BACK, KEY_B, 0, 0);
        Inventory_ResumeItemCursor(task);
        task->state = INVENTORY_ITEMS;
        break;
    case DISCARDED_CLOSE:
        Inventory_CloseItemPanel();
        Inventory_CloseItemList();
        Inventory_EndItemCursor(task);
        MenuButtons_End();
        Inventory_CloseDiscardQuestion(task);
        task->state++;
        break;
    case DISCARDED_CREATE_CURSOR:
        Inventory_StartItemCursor(task);
        Inventory_PauseItemCursor(task);
        task->state++;
        break;
    case DISCARDED_OPEN_LIST:
        Inventory_OpenItemList(task);
        Inventory_OpenItemPanel(task);
        task->state++;
        break;
    case DISCARDED_NOTHING:
        task->state++;
        break;
    case DISCARDED_START:
        Help_Show(HELP_TEXT_ITEMS, &task->data->helpText, 2, 0, 2, 1);
        MenuButtons_Start(&task->state, ITEMS_BACK, KEY_B, 0, 0);
        Inventory_ResumeItemCursor(task);
        task->state = INVENTORY_ITEMS;
        break;
    case ITEM_MENU_BACK:
        Sound_PlayEffect(SOUND_CANCEL);
        Inventory_CloseItemMenu(task);
        MenuButtons_End();
        task->state++;
        break;
    case ITEM_MENU_BACK_DONE:
        Help_Show(HELP_TEXT_ITEMS, &task->data->helpText, 2, 0, 2, 1);
        MenuButtons_Start(&task->state, ITEMS_BACK, KEY_B, 0, 0);
        Inventory_ResumeItemCursor(task);
        task->state = INVENTORY_ITEMS;
        break;
    case TARGETS_OPEN:
        if (((ItemRecord *)Item_GetRecord(task->itemId))->kind == ITEM_KIND_GATE_DISK) {
            Bag_ChangeStack(task->itemId, -1);
            Flag_Set(FLAG_CLOSE_MAIN_MENU);
            task->state = INVENTORY_FADE_OUT;
            break;
        }
        task->hpWindow = PanelWindow_Open(PANEL_HP_MP, WINDOW_SUB, -31, 10);
        task->countWindow = PanelWindow_Open(PANEL_ITEM_COUNT, 0, 2, -5);
        name = Item_GetName(task->itemId);
        ItemCountPanel_Open(task->countWindow, 2, 1, 0, 0, IMAGE_BAG_ITEM, 12, name,
                            ((BagStack *)Bag_GetStack(task->itemId))->count);
        task->state++;
        break;
    case TARGETS_SLIDE: {
        WindowSlideSetup slide;

        slide.window = task->hpWindow;
        slide.goalX = 1;
        slide.goalY = 10;
        slide.speed = 2;
        WindowSlide_Start(&slide);
        slide.window = task->countWindow;
        slide.goalX = 2;
        slide.goalY = 1;
        slide.speed = 1;
        WindowSlide_Start(&slide);
        task->state++;
        break;
    }
    case TARGETS_SLIDE_WAIT:
        done1 = WindowSlide_IsDone(task->hpWindow);
        done2 = WindowSlide_IsDone(task->countWindow);
        if (done1 == 0 || done2 == 0) {
            break;
        }
        PartyBoard_Open(256, 0, 11);
        task->state++;
        task->timer = 0;
        break;
    case TARGETS_BOARD_WAIT:
        Battle_UpdatePanels();
        BattleSprites_UpdateAll();
        if (task->timer++ < 8) {
            break;
        }
        PartyBoard_SetPos(0, 0);
        MenuButtons_Start(&task->state, TARGETS_BACK, KEY_B, 0, 0);
        Inventory_StartTargetCursor(task);
        Help_Show(HELP_TEXT_TARGETS, &task->data->helpText, 2, 0, 2, 1);
        task->state = INVENTORY_TARGETS;
        task->timer = 0;
        break;
    case INVENTORY_TARGETS:
        Battle_UpdatePanels();
        BattleSprites_UpdateAll();
        break;
    case TARGETS_BACK: {
        WindowShrinkSetup shrink;

        Sound_PlayEffect(SOUND_CANCEL);
        shrink.window = task->hpWindow;
        shrink.flags = SHRINK_CLEAR_TEXT;
        WindowShrink_Start(&shrink);
        shrink.window = task->countWindow;
        shrink.flags = SHRINK_CLEAR_TEXT;
        WindowShrink_Start(&shrink);
        PartyBoard_Close();
        Inventory_EndTargetCursor(task);
        task->state++;
        break;
    }
    case TARGETS_BACK_WAIT:
        done1 = WindowShrink_IsDone(task->hpWindow);
        done2 = WindowShrink_IsDone(task->countWindow);
        if (done1 == 0 || done2 == 0) {
            break;
        }
        task->state++;
        break;
    case TARGETS_BACK_CLOSE:
        if (task->hpWindow != NO_WINDOW) {
            Window_Close(task->hpWindow);
            task->hpWindow = NO_WINDOW;
        }
        if (task->countWindow != NO_WINDOW) {
            Window_Close(task->countWindow);
            task->countWindow = NO_WINDOW;
        }
        task->state++;
        break;
    case REOPEN_WINDOWS:
        task->infoWindow = PanelWindow_Open(PANEL_ITEM, WINDOW_SUB, 32, 8);
        task->listWindow = PanelWindow_Open(PANEL_LIST, 0, -31, 4);
        Inventory_StartItemCursor(task);
        Inventory_PauseItemCursor(task);
        task->state++;
        break;
    case REOPEN_LIST:
        Inventory_OpenItemList(task);
        Inventory_OpenItemPanel(task);
        task->state++;
        break;
    case REOPEN_SLIDE: {
        WindowSlideSetup slide;

        slide.window = task->infoWindow;
        slide.goalX = 16;
        slide.goalY = 8;
        slide.speed = 1;
        WindowSlide_Start(&slide);
        slide.window = task->listWindow;
        slide.goalX = 1;
        slide.goalY = 4;
        slide.speed = 2;
        WindowSlide_Start(&slide);
        task->state++;
        break;
    }
    case REOPEN_SLIDE_WAIT:
        done1 = WindowSlide_IsDone(task->infoWindow);
        done2 = WindowSlide_IsDone(task->listWindow);
        if (done1 == 0 || done2 == 0) {
            break;
        }
        task->state++;
        task->tabSprite = Sprite_CreateMain(IMAGE_TABS, -24, 0, 11, 0);
        Sprite_SetAnimMain(task->tabSprite, task->tab + 1, ANIM_FOREVER);
        break;
    case REOPEN_NOTHING:
        task->state++;
        break;
    case REOPEN_START:
        Help_Show(HELP_TEXT_ITEMS, &task->data->helpText, 2, 0, 2, 1);
        Inventory_ResumeItemCursor(task);
        MenuButtons_Start(&task->state, ITEMS_BACK, KEY_B, 0, 0);
        task->state = INVENTORY_ITEMS;
        break;
    case INVENTORY_LEAVE:
        Sound_PlayEffect(SOUND_CANCEL);
        Inventory_EndTabCursor(task);
        task->state = INVENTORY_FADE_OUT;
        break;
    case INVENTORY_FADE_OUT:
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        task->state++;
        break;
    case INVENTORY_FADE_OUT_WAIT:
        if (Palette_IsFadingMain(PALETTE_EFFECT_ALL) != 0) {
            break;
        }
        if (Palette_IsFadingSub(PALETTE_EFFECT_ALL) != 0) {
            break;
        }
        Inventory_Free(task);
        task->state++;
        break;
    case INVENTORY_END:
        Task_End(task);
        break;
    case ITEMS_BACK_DONE:
        task->state = INVENTORY_START_TABS;
        break;
    case TARGETS_BACK_DONE:
        task->state = REOPEN_WINDOWS;
        break;
    case INVENTORY_TABS:
    case INVENTORY_ITEMS:
    case INVENTORY_KEY_ITEMS:
    case INVENTORY_ITEM_MENU:
    case INVENTORY_DISCARD:
        break;
    }
}

/* 0x022853F0 loads the files of the four backgrounds */
void Inventory_LoadBackgrounds(InventoryTask *task)
{
    char *const *files;

    files = Background_GetFiles(BACKGROUND_PATTERN);
    task->data->backgrounds[GRAPHICS_SUB].paletteFile =
        File_LoadPalette(&task->data->backgrounds[GRAPHICS_SUB].palette, files[0]);
    task->data->backgrounds[GRAPHICS_SUB].charFile =
        File_LoadChars(&task->data->backgrounds[GRAPHICS_SUB].chars, files[1]);
    task->data->backgrounds[GRAPHICS_SUB].screenFile =
        File_LoadScreen(&task->data->backgrounds[GRAPHICS_SUB].screen, files[2]);

    files = Background_GetFiles(BACKGROUND_PATTERN);
    task->data->backgrounds[GRAPHICS_MAIN].paletteFile =
        File_LoadPalette(&task->data->backgrounds[GRAPHICS_MAIN].palette, files[0]);
    task->data->backgrounds[GRAPHICS_MAIN].charFile =
        File_LoadChars(&task->data->backgrounds[GRAPHICS_MAIN].chars, files[1]);
    task->data->backgrounds[GRAPHICS_MAIN].screenFile =
        File_LoadScreen(&task->data->backgrounds[GRAPHICS_MAIN].screen, files[2]);

    files = Background_GetFiles(BACKGROUND_LOWER_FRAME);
    task->data->backgrounds[GRAPHICS_HELP].paletteFile =
        File_LoadPalette(&task->data->backgrounds[GRAPHICS_HELP].palette, files[0]);
    task->data->backgrounds[GRAPHICS_HELP].charFile =
        File_LoadChars(&task->data->backgrounds[GRAPHICS_HELP].chars, files[1]);
    task->data->backgrounds[GRAPHICS_HELP].screenFile =
        File_LoadScreen(&task->data->backgrounds[GRAPHICS_HELP].screen, files[2]);

    files = Background_GetFiles(BACKGROUND_TARGET_MARK);
    task->data->backgrounds[GRAPHICS_MARK].paletteFile =
        File_LoadPalette(&task->data->backgrounds[GRAPHICS_MARK].palette, files[0]);
    task->data->backgrounds[GRAPHICS_MARK].charFile =
        File_LoadChars(&task->data->backgrounds[GRAPHICS_MARK].chars, files[1]);
    task->data->backgrounds[GRAPHICS_MARK].screenFile =
        File_LoadScreen(&task->data->backgrounds[GRAPHICS_MARK].screen, files[2]);
}

/* 0x0228554C stops the two palette cycles and frees the files of the four backgrounds */
void Inventory_FreeBackgrounds(InventoryTask *task)
{
    void *file;

    PaletteCycle_StopSub(task->paletteCycleSub);
    PaletteCycle_StopMain(task->paletteCycleMain);
    file = task->data->backgrounds[GRAPHICS_SUB].paletteFile;
    if (file != 0) {
        HeapFree(file);
        task->data->backgrounds[GRAPHICS_SUB].paletteFile = 0;
    }
    file = task->data->backgrounds[GRAPHICS_SUB].charFile;
    if (file != 0) {
        HeapFree(file);
        task->data->backgrounds[GRAPHICS_SUB].charFile = 0;
    }
    file = task->data->backgrounds[GRAPHICS_SUB].screenFile;
    if (file != 0) {
        HeapFree(file);
        task->data->backgrounds[GRAPHICS_SUB].screenFile = 0;
    }
    file = task->data->backgrounds[GRAPHICS_MAIN].paletteFile;
    if (file != 0) {
        HeapFree(file);
        task->data->backgrounds[GRAPHICS_MAIN].paletteFile = 0;
    }
    file = task->data->backgrounds[GRAPHICS_MAIN].charFile;
    if (file != 0) {
        HeapFree(file);
        task->data->backgrounds[GRAPHICS_MAIN].charFile = 0;
    }
    file = task->data->backgrounds[GRAPHICS_MAIN].screenFile;
    if (file != 0) {
        HeapFree(file);
        task->data->backgrounds[GRAPHICS_MAIN].screenFile = 0;
    }
    file = task->data->backgrounds[GRAPHICS_HELP].paletteFile;
    if (file != 0) {
        HeapFree(file);
        task->data->backgrounds[GRAPHICS_HELP].paletteFile = 0;
    }
    file = task->data->backgrounds[GRAPHICS_HELP].charFile;
    if (file != 0) {
        HeapFree(file);
        task->data->backgrounds[GRAPHICS_HELP].charFile = 0;
    }
    file = task->data->backgrounds[GRAPHICS_HELP].screenFile;
    if (file != 0) {
        HeapFree(file);
        task->data->backgrounds[GRAPHICS_HELP].screenFile = 0;
    }
    file = task->data->backgrounds[GRAPHICS_MARK].paletteFile;
    if (file != 0) {
        HeapFree(file);
        task->data->backgrounds[GRAPHICS_MARK].paletteFile = 0;
    }
    file = task->data->backgrounds[GRAPHICS_MARK].charFile;
    if (file != 0) {
        HeapFree(file);
        task->data->backgrounds[GRAPHICS_MARK].charFile = 0;
    }
    file = task->data->backgrounds[GRAPHICS_MARK].screenFile;
    if (file != 0) {
        HeapFree(file);
        task->data->backgrounds[GRAPHICS_MARK].screenFile = 0;
    }
}

/* 0x022857DC puts the first three backgrounds on the screens and sets all scroll positions to 0. The marks are for
 * Inventory_LoadTargetMarks */
void Inventory_ShowBackgrounds(InventoryTask *task)
{
    VramRequest request = {0};
    ScreenCopy copy = {0};
    CharacterData *chars;
    PaletteData *palette;
    ScreenData *screen;
    u32 colors;

    chars = task->data->backgrounds[GRAPHICS_SUB].chars;
    request.src = chars->data;
    request.dst = G2S_GetBG0CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = task->data->backgrounds[GRAPHICS_SUB].palette;
    colors = Palette_GetSize(task->data->backgrounds[GRAPHICS_SUB].paletteFile, palette) / 2;
    Palette_LoadSub(0, (u16)colors, palette->data);
    task->paletteCycleSub = PaletteCycle_StartSub(2, 14, 6, 1, PALETTE_ENDLESS);
    screen = task->data->backgrounds[GRAPHICS_SUB].screen;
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

    chars = task->data->backgrounds[GRAPHICS_MAIN].chars;
    request.src = chars->data;
    request.dst = G2_GetBG3CharPtr();
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = task->data->backgrounds[GRAPHICS_MAIN].palette;
    colors = Palette_GetSize(task->data->backgrounds[GRAPHICS_MAIN].paletteFile, palette) / 2;
    Palette_LoadMain(0, (u16)colors, palette->data);
    task->paletteCycleMain = PaletteCycle_StartMain(2, 14, 6, 1, PALETTE_ENDLESS);
    screen = task->data->backgrounds[GRAPHICS_MAIN].screen;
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

    chars = task->data->backgrounds[GRAPHICS_HELP].chars;
    request.src = chars->data;
    request.dst = (u8 *)G2_GetBG2CharPtr() + HELP_FIRST_TILE * TILE_BYTES_16;
    request.size = chars->size;
    Video_QueueCopy(&request);
    palette = task->data->backgrounds[GRAPHICS_HELP].palette;
    colors = Palette_GetSize(task->data->backgrounds[GRAPHICS_HELP].paletteFile, palette) / 2;
    Palette_LoadMain(COLORS_BG + HELP_PALETTE * 16, (u16)colors, palette->data);
    screen = task->data->backgrounds[GRAPHICS_HELP].screen;
    copy.bg = 2;
    copy.firstTile = HELP_FIRST_TILE;
    copy.palette = HELP_PALETTE;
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

/* 0x02285ADC clears the video memory and the sprites of both screens, takes the memory banks away from them and switches
 * blending off */
void Inventory_ClearVideo(void)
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

/* 0x02285B84 loads four fonts for each screen */
void Inventory_LoadFonts(void)
{
    Font_LoadMain(FONT_DG, 3, 15);
    Font_LoadMain(FONT_00, 5, 15);
    Font_LoadMain(FONT_S, 10, 16);
    Font_LoadMain(FONT_S2, 11, 16);
    Font_LoadSub(FONT_DG, 2, 15);
    Font_LoadSub(FONT_00, 4, 15);
    Font_LoadSub(FONT_S, 6, 15);
    Font_LoadSub(FONT_S2, 8, 15);
}

/* 0x02285C0C releases them */
void Inventory_ReleaseFonts(void)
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

/* 0x02285C54 writes the selected item on the sub screen */
void Inventory_OpenItemPanel(InventoryTask *task)
{
    ItemPanelSetup setup;

    setup.window = task->infoWindow;
    setup.x = 1;
    setup.y = 7;
    setup.nameY = 1;
    setup.nameX = 3;
    setup.itemId = task->items[task->itemList->top + task->itemList->row] + FIRST_ITEM_ID;
    setup.iconPalette = 0;
    setup.rangePalette = 1;
    setup.rangeLabelPalette = 2;
    setup.bg = 2;
    setup.tile = 81;
    setup.font = FONT_00;
    setup.flags = DRAW_SUB;
    ItemPanel_Open(0, &setup);
}

/* 0x02285CDC takes it away */
void Inventory_CloseItemPanel(void)
{
    ItemPanel_DeleteSprites(0);
    ItemPanel_Close(0);
}

/* 0x02285CF4 writes the list of items on the main screen and keeps the selected one in itemId */
void Inventory_OpenItemList(InventoryTask *task)
{
    ItemListPanelSetup setup;

    setup.window = task->listWindow;
    setup.x = 0;
    setup.y = 0;
    setup.iconPalette = 2;
    setup.rangePalettes[0] = 3;
    setup.rangePalettes[1] = 4;
    setup.rangePalettes[2] = 5;
    setup.rangePalettes[3] = 6;
    setup.rangePalettes[4] = 7;
    setup.rangePalettes[5] = 8;
    setup.unusedPalette = 9;
    setup.bg = 2;
    setup.tile = 1;
    setup.font = FONT_00;
    setup.flags = DRAW_NORMAL;
    setup.first = task->itemList->top;
    ItemListPanel_Open(0, &setup);
    task->items = ItemListPanel_GetItems(0);
    task->itemId = task->items[task->itemList->top + task->itemList->row] + FIRST_ITEM_ID;
}

/* 0x02285DB0 takes the list away */
void Inventory_CloseItemList(void)
{
    ItemListPanel_DeleteSprites(0);
    ItemListPanel_Close(0);
}

/* 0x02285DC8 writes the selected key item on the sub screen, if there is one */
void Inventory_OpenKeyItemPanel(InventoryTask *task)
{
    KeyItemPanelSetup setup;

    if (task->keyItemList->count == 0) {
        return;
    }
    setup.window = task->infoWindow;
    setup.x = 0;
    setup.y = 0;
    setup.itemId = task->keyItems[task->keyItemList->top + task->keyItemList->row] + FIRST_KEY_ITEM_ID;
    setup.iconPalette = 0;
    setup.bg = 2;
    setup.tile = 81;
    setup.font = FONT_00;
    setup.flags = DRAW_SUB;
    KeyItemPanel_Open(0, &setup);
}

/* 0x02285E54 takes it away */
void Inventory_CloseKeyItemPanel(void)
{
    KeyItemPanel_DeleteSprites(0);
    KeyItemPanel_Close(0);
}

/* 0x02285E6C writes the list of key items on the main screen. keyItemId comes from the row of the other list, itemList;
 * nothing reads it before Inventory_OnKeyItemCursor sets it again */
void Inventory_OpenKeyItemList(InventoryTask *task)
{
    KeyItemListPanelSetup setup;
    s16 *keyItems;

    setup.window = task->listWindow;
    setup.x = 0;
    setup.y = 0;
    setup.iconPalette = 2;
    setup.unusedPalette = 3;
    setup.bg = 2;
    setup.tile = 1;
    setup.font = FONT_00;
    setup.flags = DRAW_NORMAL;
    setup.first = task->keyItemList->top;
    KeyItemListPanel_Open(0, &setup);
    keyItems = KeyItemListPanel_GetItems(0);
    task->keyItems = keyItems;
    task->keyItemId = keyItems[task->itemList->top + task->itemList->row] + FIRST_KEY_ITEM_ID;
}

/* 0x02285EFC takes the list away */
void Inventory_CloseKeyItemList(void)
{
    KeyItemListPanel_DeleteSprites(0);
    KeyItemListPanel_Close(0);
}

/* 0x02285F14 starts the cursor over the two tabs */
void Inventory_StartTabCursor(InventoryTask *task)
{
    s32 i;

    task->tabCursor = Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->tab, Inventory_OnTabCursor);
    for (i = 0; i < TABS; i++) {
        Cursor_AddRect(gInventoryTabAreas[i * 4], gInventoryTabAreas[i * 4 + 1], gInventoryTabAreas[i * 4 + 2],
                       gInventoryTabAreas[i * 4 + 3], 0, task->tabCursor);
    }
    Sprite_SetAnimMain(task->tabSprite, task->tab + 1, ANIM_FOREVER);
}

/* 0x02285FA0 ends it */
void Inventory_EndTabCursor(InventoryTask *task)
{
    if (task->tabCursor == NOTHING) {
        return;
    }
    Cursor_End(task->tabCursor);
    task->tabCursor = NOTHING;
}

/* 0x02285FC8 onStep of the cursor over the tabs: brightens the chosen tab; A, a tap or the picture of the button Confirm opens
 * its list */
void Inventory_OnTabCursor(s32 result, s32 place, void *cursor)
{
    s32 cursorId;
    s32 changed;
    InventoryTask *task;

    task = gInventory;
    cursorId = Task_GetId(cursor);
    changed = 0;
    Touch_GetX();
    Touch_GetY();
    switch (result) {
    case TAB_ITEMS:
        if (task->tab != result) {
            task->lastTab = task->tab;
            task->tab = result;
            changed = 1;
        }
        break;
    case TAB_KEY_ITEMS:
        if (task->tab != result) {
            task->lastTab = task->tab;
            task->tab = result;
            changed = 1;
        }
        break;
    }
    if ((Keys_Pressed() & KEY_A) != 0 || Cursor_TakeTap(cursorId) != 0 || Touch_IsTapInside(56, 168, 56, 16) != 0) {
        Sound_PlayEffect(SOUND_CONFIRM);
        switch (task->tab) {
        case TAB_ITEMS:
            changed = 1;
            task->state = ITEMS_CLOSE_TABS;
            break;
        case TAB_KEY_ITEMS:
            changed = 1;
            task->state = KEY_ITEMS_CLOSE_TABS;
            break;
        }
    }
    if (changed == 1) {
        Sprite_SetAnimMain(task->tabSprite, task->tab + 1, ANIM_FOREVER);
    }
}

/* 0x022860CC counts the items of the bag and starts the cursor over the rows of their list, with scroll bar and arrows if
 * there are more than fit. The chosen row shines */
void Inventory_StartItemCursor(InventoryTask *task)
{
    ScrollBarSetup setup;
    ListState *list;
    s32 i;

    task->itemList->count = Bag_CountStacks();
    task->itemList->visible = task->itemList->count;
    task->itemList->topMax = 0;
    if (task->itemList->count > LIST_ROWS) {
        task->itemList->visible = LIST_ROWS;
        list = task->itemList;
        list->topMax = list->count - LIST_ROWS;
        task->knob = Sprite_CreateMain(IMAGE_SCROLL_KNOB, 0, 0, 12, 0);
        Inventory_CreateItemArrows(task);
        setup.value = task->itemList->top;
        setup.visible = LIST_ROWS;
        setup.count = task->itemList->count;
        setup.x = 232;
        setup.y = 40;
        setup.width = 16;
        setup.height = 96;
        setup.knobSprite = task->knob;
        setup.knobOffsetX = 0;
        setup.knobOffsetY = -8;
        task->scrollBar = ScrollBar_Create(0, &setup);
    }
    list = task->itemList;
    if (list->row >= list->count) {
        list->row = list->count - 1;
    }
    list = task->itemList;
    if (list->top > list->topMax) {
        list->top = list->topMax;
    }
    task->itemCursor = Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->itemList->row, Inventory_OnItemCursor);
    for (i = 0; i < task->itemList->visible; i++) {
        Cursor_AddRect(gInventoryItemRowAreas[i * 4], gInventoryItemRowAreas[i * 4 + 1], gInventoryItemRowAreas[i * 4 + 2],
                       gInventoryItemRowAreas[i * 4 + 3], 0, task->itemCursor);
    }
    if (task->itemList->count > 0) {
        Palette_SetBrightnessMain(task->itemList->row + ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
    }
}

/* 0x02286280 ends the cursor, the scroll bar and the arrows and clears the list and the panel of the item */
void Inventory_EndItemCursor(InventoryTask *task)
{
    WindowRecord *window;

    if (task->scrollBar != NOTHING) {
        ScrollBar_Delete(task->scrollBar);
        task->scrollBar = NOTHING;
        Sprite_DeleteMain(task->knob);
        task->knob = NOTHING;
        Inventory_DeleteItemArrows(task);
    }
    Palette_SetBrightnessMain(ROW_COLORS, LIST_ROWS, 0);
    window = Window_Get(task->listWindow);
    Window_FillText(task->listWindow, 0, 0, window->width, window->height, 0);
    Window_Redraw(task->listWindow);
    Window_FillText(task->infoWindow, 3, 1, 9, 2, 0);
    Window_FillText(task->infoWindow, 1, 7, 13, 8, 0);
    Window_Redraw(task->infoWindow);
    if (task->itemCursor != NOTHING) {
        Cursor_End(task->itemCursor);
        task->itemCursor = NOTHING;
    }
}

/* 0x02286378 stops the cursors of the list and hides its scroll bar while something else is in front */
void Inventory_PauseItemCursor(InventoryTask *task)
{
    Cursor_Pause(task->itemCursor);
    if (task->scrollBar == NOTHING) {
        return;
    }
    ScrollBar_Hide(task->scrollBar);
    Cursor_Pause(task->arrowCursor);
}

/* 0x022863A8 lets them go on */
void Inventory_ResumeItemCursor(InventoryTask *task)
{
    Cursor_Resume(task->itemCursor);
    if (task->scrollBar == NOTHING) {
        return;
    }
    ScrollBar_Show(task->scrollBar);
    Cursor_Resume(task->arrowCursor);
}

/* a new row was chosen */
#define SELECT_ROW()                                           \
    {                                                          \
        if (task->itemList->row != result) {                   \
            task->itemList->lastRow = task->itemList->row;     \
            changed = 1;                                       \
            task->itemList->row = (s16)result;                 \
        }                                                      \
    }

/* 0x022863D8 onStep of the cursor over the list of items. Up in the first row and down in the last one scroll by a row, left
 * and right by PAGE_ROWS. The panel on the sub screen follows the chosen item; A or a tap opens the menu of the item. The sound
 * of the scrolling is played with changed, which is still 0 = SOUND_CURSOR there */
void Inventory_OnItemCursor(s32 result, s32 place, void *cursor)
{
    s32 cursorId;
    s32 changed;
    InventoryTask *task;

    task = gInventory;
    cursorId = Task_GetId(cursor);
    changed = 0;
    Touch_GetX();
    Touch_GetY();
    if (task->scrollBar != NOTHING) {
        task->itemList->top = (s16)ScrollBar_GetValue(task->scrollBar);
        switch (task->itemList->row) {
        case 0:
            if (task->itemList->top > 0 && (Keys_Repeated() & KEY_UP) != 0 &&
                Touch_IsInRects(gInventoryItemRowAreas, task->itemList->visible) != 1) {
                task->itemList->top--;
                Sound_PlayEffect(changed);
                ScrollBar_SetValue(task->scrollBar, task->itemList->top);
                changed = 1;
            }
            break;
        case LIST_ROWS - 1:
            if (task->itemList->top < task->itemList->topMax && (Keys_Repeated() & KEY_DOWN) != 0 &&
                Touch_IsInRects(gInventoryItemRowAreas, task->itemList->visible) != 1) {
                task->itemList->top++;
                Sound_PlayEffect(changed);
                ScrollBar_SetValue(task->scrollBar, task->itemList->top);
                changed = 1;
            }
            break;
        }
        if (Keys_Repeated() & KEY_LEFT) {
            if (task->itemList->top > 0) {
                task->itemList->top -= PAGE_ROWS;
                if (task->itemList->top <= 0) {
                    task->itemList->top = 0;
                }
                Sound_PlayEffect(SOUND_CURSOR);
                ScrollBar_SetValue(task->scrollBar, task->itemList->top);
                changed = 1;
            }
        } else if (Keys_Repeated() & KEY_RIGHT) {
            if (task->itemList->top < task->itemList->topMax) {
                task->itemList->top += PAGE_ROWS;
                if (task->itemList->top >= task->itemList->topMax) {
                    task->itemList->top = task->itemList->topMax;
                }
                Sound_PlayEffect(SOUND_CURSOR);
                ScrollBar_SetValue(task->scrollBar, task->itemList->top);
                changed = 1;
            }
        }
        if (task->itemList->top <= 0) {
            Sprite_AddFlagsMain(task->arrowUp, SPRITE_HIDDEN);
        } else {
            Sprite_ClearFlagsMain(task->arrowUp, SPRITE_HIDDEN);
        }
        if (task->itemList->top >= task->itemList->topMax) {
            Sprite_AddFlagsMain(task->arrowDown, SPRITE_HIDDEN);
        } else {
            Sprite_ClearFlagsMain(task->arrowDown, SPRITE_HIDDEN);
        }
    }
    switch (result) {
    case 0:
        SELECT_ROW();
        break;
    case 1:
        SELECT_ROW();
        break;
    case 2:
        SELECT_ROW();
        break;
    case 3:
        SELECT_ROW();
        break;
    case 4:
        SELECT_ROW();
        break;
    case 5:
        SELECT_ROW();
        break;
    }
    if (task->itemList->lastTop != task->itemList->top) {
        ItemListPanel_Refresh(0, 0, task->itemList->top);
        task->itemList->lastTop = task->itemList->top;
        changed = 1;
    }
    if (changed == 1) {
        ItemPanel_SetItem(0, (u16)(task->items[task->itemList->top + task->itemList->row] + FIRST_ITEM_ID));
        task->itemId = (s16)(task->items[task->itemList->top + task->itemList->row] + FIRST_ITEM_ID);
        Palette_SetBrightnessMain(ROW_COLORS, LIST_ROWS, 0);
        Palette_SetBrightnessMain(task->itemList->row + ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
    }
    if ((Keys_Pressed() & KEY_A) == 0 && Cursor_TakeTap(cursorId) == 0) {
        return;
    }
    if (task->itemList->count <= 0) {
        return;
    }
    Sound_PlayEffect(SOUND_CONFIRM);
    task->state = ITEM_MENU_PAUSE_LIST;
}

/* 0x022867E8 makes the two arrows above and below the list, hidden at first, with a cursor for the stylus */
void Inventory_CreateItemArrows(InventoryTask *task)
{
    s32 i;
    ArrowCursor *cursor;

    task->arrowUp = Sprite_CreateMain(IMAGE_ARROW_UP, 120, 32, 13, 0);
    Sprite_AddFlagsMain(task->arrowUp, SPRITE_HIDDEN);
    Sprite_SetOrderMain(task->arrowUp, ORDER_IN_FRONT);
    task->arrowDown = Sprite_CreateMain(IMAGE_ARROW_DOWN, 120, 136, 13, 0);
    Sprite_AddFlagsMain(task->arrowDown, SPRITE_HIDDEN);
    Sprite_SetOrderMain(task->arrowDown, ORDER_IN_FRONT);
    task->arrowCursor = Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, 0, Inventory_OnItemArrows);
    for (i = 0; i < 2; i++) {
        Cursor_AddRect(gInventoryItemArrowAreas[i * 4], gInventoryItemArrowAreas[i * 4 + 1],
                       gInventoryItemArrowAreas[i * 4 + 2], gInventoryItemArrowAreas[i * 4 + 3], 0, task->arrowCursor);
    }
    cursor = Task_GetById(task->arrowCursor);
    cursor->count = ARROW_DELAY;
    cursor->delay = ARROW_DELAY;
}

/* 0x022868E4 takes them away */
void Inventory_DeleteItemArrows(InventoryTask *task)
{
    Sprite_DeleteMain(task->arrowUp);
    task->arrowUp = NOTHING;
    Sprite_DeleteMain(task->arrowDown);
    task->arrowDown = NOTHING;
    if (task->arrowCursor == NOTHING) {
        return;
    }
    Cursor_End(task->arrowCursor);
    task->arrowCursor = NOTHING;
}

/* 0x02286928 onStep of the cursor over the arrows: scrolls as long as the stylus stays on one, faster and faster. An arrow is
 * hidden where the list ends */
void Inventory_OnItemArrows(s32 result, s32 place, ArrowCursor *cursor)
{
    InventoryTask *task;

    task = gInventory;
    if (Touch_IsInRects(gInventoryItemArrowAreas, 2) == 0) {
        return;
    }
    Task_GetId(cursor);
    Touch_GetX();
    Touch_GetY();
    if (result == -1) {
        cursor->count = ARROW_DELAY;
        cursor->delay = ARROW_DELAY;
    }
    switch (result) {
    case 0:
        if (task->itemList->top > 0) {
            cursor->count++;
            if (cursor->count >= cursor->delay) {
                task->itemList->top--;
                ScrollBar_SetValue(task->scrollBar, task->itemList->top);
                cursor->count = 0;
                cursor->delay -= ARROW_DELAY_STEP;
                if (cursor->delay < ARROW_DELAY_LEAST) {
                    cursor->delay = ARROW_DELAY_LEAST;
                }
            }
        }
        break;
    case 1:
        if (task->itemList->top < task->itemList->topMax) {
            cursor->count++;
            if (cursor->count >= cursor->delay) {
                task->itemList->top++;
                ScrollBar_SetValue(task->scrollBar, task->itemList->top);
                cursor->count = 0;
                cursor->delay -= ARROW_DELAY_STEP;
                if (cursor->delay < ARROW_DELAY_LEAST) {
                    cursor->delay = ARROW_DELAY_LEAST;
                }
            }
        }
        break;
    }
    if (task->itemList->top <= 0) {
        Sprite_AddFlagsMain(task->arrowUp, SPRITE_HIDDEN);
    } else {
        Sprite_ClearFlagsMain(task->arrowUp, SPRITE_HIDDEN);
    }
    if (task->itemList->top >= task->itemList->topMax) {
        Sprite_AddFlagsMain(task->arrowDown, SPRITE_HIDDEN);
    } else {
        Sprite_ClearFlagsMain(task->arrowDown, SPRITE_HIDDEN);
    }
}

/* 0x02286AC8 opens the menu Use, Discard, Back below the chosen row */
void Inventory_OpenItemMenu(InventoryTask *task)
{
    s32 i;

    task->menuSprite = Sprite_CreateMain(IMAGE_ITEM_MENU, 48, (task->itemList->row * 2 + 5) * 8, 10, 0);
    Sprite_SetOrderMain(task->menuSprite, ORDER_IN_FRONT);
    task->menuChoice->lastRow = 0;
    task->menuChoice->row = task->menuChoice->lastRow;
    task->menuCursor = Cursor_Create(CURSOR_NO_WRAP_X, 0, Inventory_OnItemMenu);
    for (i = 0; i < ITEM_MENU_ROWS; i++) {
        Cursor_AddRect(gInventoryMenuAreas[i * 4] + 48,
                       gInventoryMenuAreas[i * 4 + 1] + (task->itemList->row * 2 + 5) * 8 + 16,
                       gInventoryMenuAreas[i * 4 + 2], gInventoryMenuAreas[i * 4 + 3], 0, task->menuCursor);
    }
}

/* 0x02286BA8 closes it */
void Inventory_CloseItemMenu(InventoryTask *task)
{
    Sprite_DeleteMain(task->menuSprite);
    task->menuSprite = NOTHING;
    if (task->menuCursor == NOTHING) {
        return;
    }
    Cursor_End(task->menuCursor);
    task->menuCursor = NOTHING;
}

/* 0x02286BDC onStep of the cursor over that menu. Use is refused for items that work only in battle, for the empty shell of a
 * DigiEgg and, with FLAG_NO_GATE_DISK, for the disk that opens a gate */
void Inventory_OnItemMenu(s32 result, s32 place, void *cursor)
{
    s32 changed;
    s32 cursorId;
    InventoryTask *task;
    ItemRecord *item;

    task = gInventory;
    changed = 0;
    cursorId = Task_GetId(cursor);
    Touch_GetX();
    Touch_GetY();
    switch (result) {
    case ITEM_MENU_USE:
        if (task->menuChoice->row != result) {
            task->menuChoice->lastRow = task->menuChoice->row;
            changed = 1;
            task->menuChoice->row = result;
        }
        break;
    case ITEM_MENU_DISCARD:
        if (task->menuChoice->row != result) {
            task->menuChoice->lastRow = task->menuChoice->row;
            changed = 1;
            task->menuChoice->row = result;
        }
        break;
    case ITEM_MENU_BACK_ROW:
        if (task->menuChoice->row != result) {
            task->menuChoice->lastRow = task->menuChoice->row;
            changed = 1;
            task->menuChoice->row = result;
        }
        break;
    }
    if (changed == 1) {
        Sprite_SetAnimMain(task->menuSprite, task->menuChoice->row, ANIM_FOREVER);
    }
    if ((Keys_Pressed() & KEY_A) == 0 && Cursor_TakeTap(cursorId) == 0) {
        return;
    }
    switch (task->menuChoice->row) {
    case ITEM_MENU_USE:
        item = Item_GetRecord(task->itemId);
        if (item != 0 && item->usePlace != USE_PLACE_BATTLE) {
            if (item->kind == ITEM_KIND_EMPTY_SHELL ||
                (item->kind == ITEM_KIND_GATE_DISK && Flag_Test(FLAG_NO_GATE_DISK) != 0)) {
                Sound_PlayEffect(SOUND_ERROR);
                return;
            }
            Sound_PlayEffect(SOUND_CONFIRM);
            task->state = USE_CLOSE_LIST;
            return;
        }
        Sound_PlayEffect(SOUND_ERROR);
        break;
    case ITEM_MENU_DISCARD:
        Sound_PlayEffect(SOUND_CONFIRM);
        task->state = DISCARD_CLOSE_MENU;
        break;
    case ITEM_MENU_BACK_ROW:
        task->state = ITEM_MENU_BACK;
        break;
    }
}

/* 0x02286D78 asks whether the item shall be thrown away; No is chosen at first */
void Inventory_OpenDiscardQuestion(InventoryTask *task)
{
    s32 i;

    task->questionSprite = Sprite_CreateMain(IMAGE_DISCARD, 0, 0, 10, 0);
    Sprite_SetOrderMain(task->questionSprite, ORDER_IN_FRONT);
    task->menuChoice->lastRow = 0;
    task->menuChoice->row = task->menuChoice->lastRow;
    task->menuCursor = Cursor_Create(CURSOR_NO_WRAP_X, 0, Inventory_OnDiscardQuestion);
    for (i = 0; i < DISCARD_ROWS; i++) {
        Cursor_AddRect(gInventoryQuestionAreas[i * 4], gInventoryQuestionAreas[i * 4 + 1],
                       gInventoryQuestionAreas[i * 4 + 2], gInventoryQuestionAreas[i * 4 + 3], 0, task->menuCursor);
    }
    ((QuestionCursor *)Task_GetById(task->menuCursor))->step = QUESTION_ASK;
}

/* 0x02286E3C takes the question away */
void Inventory_CloseDiscardQuestion(InventoryTask *task)
{
    Sprite_DeleteMain(task->questionSprite);
    task->questionSprite = NOTHING;
    if (task->menuCursor == NOTHING) {
        return;
    }
    Cursor_End(task->menuCursor);
    task->menuCursor = NOTHING;
}

/* 0x02286E70 onStep of the cursor over the question: Yes takes the whole stack, shows "Discarded" and waits for one more A or
 * tap */
void Inventory_OnDiscardQuestion(s32 result, s32 place, QuestionCursor *cursor)
{
    s32 changed;
    s32 cursorId;
    InventoryTask *task;

    task = gInventory;
    changed = 0;
    cursorId = Task_GetId(cursor);
    Touch_GetX();
    Touch_GetY();
    switch (cursor->step) {
    case QUESTION_ASK:
        switch (result) {
        case DISCARD_ROW_NO:
            if (task->menuChoice->row != result) {
                task->menuChoice->lastRow = task->menuChoice->row;
                changed = 1;
                task->menuChoice->row = result;
            }
            break;
        case DISCARD_ROW_YES:
            if (task->menuChoice->row != result) {
                task->menuChoice->lastRow = task->menuChoice->row;
                changed = 1;
                task->menuChoice->row = result;
            }
            break;
        }
        if (changed == 1) {
            Sprite_SetAnimMain(task->questionSprite, task->menuChoice->row, ANIM_FOREVER);
        }
        if ((Keys_Pressed() & KEY_A) == 0 && Cursor_TakeTap(cursorId) == 0) {
            return;
        }
        Sound_PlayEffect(SOUND_CONFIRM);
        switch (task->menuChoice->row) {
        case DISCARD_ROW_NO:
            task->state = DISCARD_NO;
            return;
        case DISCARD_ROW_YES:
            Bag_ChangeStack(task->itemId, -WHOLE_STACK);
            MenuButtons_End();
            cursor->step = QUESTION_SHOW_DISCARDED;
            return;
        }
        return;
    case QUESTION_SHOW_DISCARDED:
        Sprite_SetAnimMain(task->questionSprite, ANIM_DISCARDED, ANIM_FOREVER);
        cursor->step++;
        return;
    case QUESTION_DISCARDED_WAIT:
        if ((Keys_Pressed() & KEY_A) == 0 && Cursor_TakeTap(cursorId) == 0) {
            return;
        }
        Sound_PlayEffect(SOUND_CONFIRM);
        task->state = DISCARDED_CLOSE;
        return;
    }
}

/* the zones of an item as bits, ZONE_ */
#define ITEM_ZONES(cursor)                                                                                     \
    ((cursor)->item->use.zone1 << 4) | ((cursor)->item->use.zone2 << 3) | ((cursor)->item->use.zone3 << 2) |   \
        ((cursor)->item->use.zone4 << 1) | (cursor)->item->use.zone5

/* 0x02286FF4 starts the cursor over the places of the party board, in the middle of the active row, with the marks of the zones
 * and HP and MP of the three targets on the sub screen */
void Inventory_StartTargetCursor(InventoryTask *task)
{
    HpMpPanelSetup setup;
    s32 targets[TARGETS];
    TargetCursor *cursor;
    s32 i;

    Inventory_LoadTargetMarks();
    task->targetChoice->lastRow = 2;
    task->targetChoice->row = task->targetChoice->lastRow;
    task->targetCursor =
        Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->targetChoice->row, Inventory_OnTargetCursor);
    for (i = 0; i < BOARD_PLACES; i++) {
        Cursor_AddRect(gInventoryTargetAreas[i * 4], gInventoryTargetAreas[i * 4 + 1], gInventoryTargetAreas[i * 4 + 2],
                       gInventoryTargetAreas[i * 4 + 3], 0, task->targetCursor);
    }
    cursor = Task_GetById(task->targetCursor);
    cursor->step = TARGET_CHOOSE;
    cursor->timer = 0;
    cursor->item = Item_GetRecord(task->itemId);
    cursor->stack = Bag_GetStack(task->itemId);
    cursor->zones = ITEM_ZONES(cursor);
    G2x_SetBlendAlpha_(REG_BLDCNT_ADDR, GX_BLEND_PLANEMASK_BG0, BEHIND_MARKS, 10, 12);
    Inventory_ShowTargetMarks(cursor->zones & ZONE_1, cursor->zones & ZONE_2, cursor->zones & ZONE_3,
                              cursor->zones & ZONE_4, cursor->zones & ZONE_5, 0);
    setup.window = task->hpWindow;
    setup.y = 1;
    setup.labelPalette = 1;
    setup.bg = 2;
    setup.familyPalette = 2;
    setup.gaugePalette = 7;
    setup.flags = DRAW_SUB;
    PartyBoard_GetTargets(targets, cursor->zones, 0);
    setup.digimon = Digimon_Find(targets[0]);
    setup.x = 1;
    setup.tile = 80;
    HpMpPanel_Open(0, &setup);
    setup.digimon = Digimon_Find(targets[1]);
    setup.x = 11;
    setup.tile = 124;
    HpMpPanel_Open(1, &setup);
    setup.digimon = Digimon_Find(targets[2]);
    setup.x = 21;
    setup.tile = 168;
    HpMpPanel_Open(2, &setup);
}

/* 0x022871FC takes the marks, the panels and the cursor away */
void Inventory_EndTargetCursor(InventoryTask *task)
{
    Inventory_ShowTargetMarks(0, 0, 0, 0, 0, 0);
    Inventory_ShowTargetMarks(0, 0, 0, 0, 0, 1);
    HpMpPanel_DeleteSprites(0);
    HpMpPanel_DeleteSprites(1);
    HpMpPanel_DeleteSprites(2);
    HpMpPanel_Close(0);
    HpMpPanel_Close(1);
    HpMpPanel_Close(2);
    ItemCountPanel_Close();
    if (task->targetCursor == NOTHING) {
        return;
    }
    Cursor_End(task->targetCursor);
    task->targetCursor = NOTHING;
}

/* 0x022872A0 onStep of the cursor over the party board. A new place: moves the zones of the item there, but only so far that
 * they do not leave the row; else the cursor stays one or two places beside the edge. Marks, HP and MP follow. A or a tap uses
 * the item on all Digimon in the zones, unless it does nothing to any of them; then the gauges run and the effect of the item
 * plays. After the last one of the stack the screen goes back to the list. (menuSprite gets an animation here, but it was
 * deleted long ago and is NOTHING.) */
void Inventory_OnTargetCursor(s32 result, s32 place, TargetCursor *cursor)
{
    s32 worked[TARGETS];
    InventoryTask *task;
    s32 changed;
    s32 cursorId;
    s32 i;
    u16 *name;
    DigimonData *digimon;

    task = gInventory;
    if (task->state == TARGETS_BACK) {
        return;
    }
    changed = 0;
    PartyBoard_SetPriority(0, 1);
    PartyBoard_SetPriority(1, 1);
    PartyBoard_SetPriority(2, 1);
    PartyBoard_SetPriority(3, 1);
    PartyBoard_SetPriority(4, 1);
    PartyBoard_SetPriority(5, 1);
    cursorId = Task_GetId(cursor);
    Touch_GetX();
    Touch_GetY();
    switch (cursor->step) {
    case TARGET_CHOOSE:
        switch (result) {
        case 0:
            if (task->targetChoice->row == result) {
                break;
            }
            cursor->zones = ITEM_ZONES(cursor);
            for (i = 0; i < 2; i++) {
                if (cursor->zones & ZONE_1) {
                    break;
                }
                cursor->zones <<= 1;
            }
            if (i == 2) {
                task->targetChoice->lastRow = task->targetChoice->row;
                task->targetChoice->row = result;
            } else if (i == 1) {
                Cursor_Select(1, cursorId);
                task->targetChoice->lastRow = task->targetChoice->row;
                task->targetChoice->row = 1;
            } else {
                Cursor_Select(2, cursorId);
                task->targetChoice->lastRow = task->targetChoice->row;
                task->targetChoice->row = 2;
            }
            changed = 1;
            break;
        case 1:
            if (task->targetChoice->row == result) {
                break;
            }
            cursor->zones = ITEM_ZONES(cursor);
            for (i = 0; i < 1; i++) {
                if (cursor->zones & ZONE_1) {
                    break;
                }
                cursor->zones <<= 1;
            }
            if (i == 1) {
                task->targetChoice->lastRow = task->targetChoice->row;
                task->targetChoice->row = result;
            } else {
                Cursor_Select(2, cursorId);
                task->targetChoice->lastRow = task->targetChoice->row;
                task->targetChoice->row = 2;
            }
            changed = 1;
            break;
        case 2:
            if (task->targetChoice->row == result) {
                break;
            }
            cursor->zones = ITEM_ZONES(cursor);
            task->targetChoice->lastRow = task->targetChoice->row;
            task->targetChoice->row = result;
            changed = 1;
            break;
        case 3:
            if (task->targetChoice->row == result) {
                break;
            }
            cursor->zones = ITEM_ZONES(cursor);
            for (i = 0; i < 1; i++) {
                if (cursor->zones & ZONE_5) {
                    break;
                }
                cursor->zones >>= 1;
            }
            if (i == 1) {
                task->targetChoice->lastRow = task->targetChoice->row;
                task->targetChoice->row = result;
            } else {
                Cursor_Select(2, cursorId);
                task->targetChoice->lastRow = task->targetChoice->row;
                task->targetChoice->row = 2;
            }
            changed = 1;
            break;
        case 4:
            if (task->targetChoice->row == result) {
                break;
            }
            cursor->zones = ITEM_ZONES(cursor);
            for (i = 0; i < 2; i++) {
                if (cursor->zones & ZONE_5) {
                    break;
                }
                cursor->zones >>= 1;
            }
            if (i == 2) {
                task->targetChoice->lastRow = task->targetChoice->row;
                task->targetChoice->row = result;
            } else if (i == 1) {
                Cursor_Select(3, cursorId);
                task->targetChoice->lastRow = task->targetChoice->row;
                task->targetChoice->row = 3;
            } else {
                Cursor_Select(2, cursorId);
                task->targetChoice->lastRow = task->targetChoice->row;
                task->targetChoice->row = 2;
            }
            changed = 1;
            break;
        case 5:
            if (task->targetChoice->row == result) {
                break;
            }
            cursor->zones = ITEM_ZONES(cursor);
            for (i = 0; i < 1; i++) {
                if (cursor->zones & ZONE_2) {
                    break;
                }
                cursor->zones <<= 1;
            }
            if (i == 1) {
                task->targetChoice->lastRow = task->targetChoice->row;
                task->targetChoice->row = result;
            } else {
                Cursor_Select(6, cursorId);
                task->targetChoice->lastRow = task->targetChoice->row;
                task->targetChoice->row = 6;
            }
            changed = 1;
            break;
        case 6:
            if (task->targetChoice->row == result) {
                break;
            }
            cursor->zones = ITEM_ZONES(cursor);
            task->targetChoice->lastRow = task->targetChoice->row;
            task->targetChoice->row = result;
            changed = 1;
            break;
        case 7:
            if (task->targetChoice->row == result) {
                break;
            }
            cursor->zones = ITEM_ZONES(cursor);
            for (i = 0; i < 1; i++) {
                if (cursor->zones & ZONE_4) {
                    break;
                }
                cursor->zones >>= 1;
            }
            if (i == 1) {
                task->targetChoice->lastRow = task->targetChoice->row;
                task->targetChoice->row = result;
            } else {
                Cursor_Select(6, cursorId);
                task->targetChoice->lastRow = task->targetChoice->row;
                task->targetChoice->row = 6;
            }
            changed = 1;
            break;
        }
        if (changed == 1) {
            G2x_SetBlendAlpha_(REG_BLDCNT_ADDR, GX_BLEND_PLANEMASK_BG0, BEHIND_MARKS, 10, 12);
            if (task->targetChoice->row < ACTIVE_PLACES) {
                Inventory_ShowTargetMarks(0, 0, 0, 0, 0, 1);
                Inventory_ShowTargetMarks(cursor->zones & ZONE_1, cursor->zones & ZONE_2, cursor->zones & ZONE_3,
                                          cursor->zones & ZONE_4, cursor->zones & ZONE_5, 0);
                PartyBoard_GetTargets(task->data->targets, cursor->zones, 0);
                HpMpPanel_SetDigimon(0, Digimon_Find(task->data->targets[0]));
                HpMpPanel_SetDigimon(1, Digimon_Find(task->data->targets[1]));
                HpMpPanel_SetDigimon(2, Digimon_Find(task->data->targets[2]));
            } else {
                Inventory_ShowTargetMarks(0, 0, 0, 0, 0, 0);
                Inventory_ShowTargetMarks(cursor->zones & ZONE_1, cursor->zones & ZONE_2, cursor->zones & ZONE_3,
                                          cursor->zones & ZONE_4, cursor->zones & ZONE_5, 1);
                PartyBoard_GetTargets(task->data->targets, cursor->zones, 1);
                HpMpPanel_SetDigimon(0, Digimon_Find(task->data->targets[0]));
                HpMpPanel_SetDigimon(1, Digimon_Find(task->data->targets[1]));
                HpMpPanel_SetDigimon(2, Digimon_Find(task->data->targets[2]));
            }
            Sprite_SetAnimMain(task->menuSprite, task->targetChoice->row, ANIM_FOREVER);
        }
        if ((Keys_Pressed() & KEY_A) == 0 && Cursor_TakeTap(cursorId) == 0) {
            return;
        }
        if (cursor->stack->count <= 0) {
            return;
        }
        if (task->targetChoice->row < ACTIVE_PLACES) {
            PartyBoard_GetTargets(task->data->targets, cursor->zones, 0);
            for (i = 0; i < TARGETS; i++) {
                worked[i] = 0;
                task->data->hpBefore[i] = -1;
                task->data->mpBefore[i] = -1;
                if (task->data->targets[i] != 0) {
                    digimon = Digimon_Find(task->data->targets[i]);
                    task->data->hpBefore[i] = digimon->hp;
                    task->data->mpBefore[i] = digimon->mp;
                    worked[i] = Item_UseOnDigimon(task->itemId, digimon);
                }
            }
        } else {
            PartyBoard_GetTargets(task->data->targets, cursor->zones, 1);
            for (i = 0; i < TARGETS; i++) {
                worked[i] = 0;
                task->data->hpBefore[i] = -1;
                task->data->mpBefore[i] = -1;
                if (task->data->targets[i] != 0) {
                    digimon = Digimon_Find(task->data->targets[i]);
                    task->data->hpBefore[i] = digimon->hp;
                    task->data->mpBefore[i] = digimon->mp;
                    worked[i] = Item_UseOnDigimon(task->itemId, digimon);
                }
            }
        }
        if (worked[0] != 0 || worked[1] != 0 || worked[2] != 0) {
            MenuButtons_End();
            cursor->itemLeft = 1;
            if (Bag_ChangeStack(task->itemId, -1) == 0) {
                cursor->itemLeft = 0;
            }
            name = Item_GetName((s16)task->itemId);
            if (cursor->itemLeft == 1) {
                ItemCountPanel_SetItem(name, cursor->stack->count);
            } else {
                ItemCountPanel_SetItem(name, 0);
            }
            Inventory_ShowTargetMarks(0, 0, 0, 0, 0, 0);
            Inventory_ShowTargetMarks(0, 0, 0, 0, 0, 1);
            if (task->targetChoice->row < ACTIVE_PLACES) {
                BgEffect_SetOffset(task->targetChoice->row * 6 - 12, -12);
            } else {
                BgEffect_SetOffset((task->targetChoice->row - ACTIVE_PLACES) * 6, -6);
            }
            EffectScript_Play(cursor->item->script * 2 + 1);
            cursor->flags |= CURSOR_SILENT;
            Sound_PlayEffect(SOUND_CONFIRM);
            cursor->timer = 0;
            cursor->step++;
            return;
        }
        Sound_PlayEffect(SOUND_ERROR);
        return;
    case TARGET_RUN_GAUGES:
        if (task->targetChoice->row < ACTIVE_PLACES) {
            for (i = 0; i < TARGETS; i++) {
                if (task->data->targets[i] != 0) {
                    HpMpPanel_SetDigimon(i, Digimon_Find(task->data->targets[i]));
                    PartyBoard_RunGauges(i, task->data->hpBefore[i], task->data->mpBefore[i]);
                }
            }
        } else {
            for (i = 0; i < TARGETS; i++) {
                if (task->data->targets[i] != 0) {
                    HpMpPanel_SetDigimon(i, Digimon_Find(task->data->targets[i]));
                    PartyBoard_RunGauges(i + 3, task->data->hpBefore[i], task->data->mpBefore[i]);
                }
            }
        }
        cursor->step++;
        return;
    case TARGET_EFFECT_WAIT:
        cursor->timer++;
        if (cursor->timer < USED_FRAMES) {
            return;
        }
        if (EffectScript_IsDone() == 0) {
            return;
        }
        cursor->step = TARGET_CHOOSE;
        Cursor_Select(task->targetChoice->row, cursorId);
        G2x_SetBlendAlpha_(REG_BLDCNT_ADDR, GX_BLEND_PLANEMASK_BG0, BEHIND_MARKS, 10, 12);
        if (task->targetChoice->row < ACTIVE_PLACES) {
            Inventory_ShowTargetMarks(cursor->zones & ZONE_1, cursor->zones & ZONE_2, cursor->zones & ZONE_3,
                                      cursor->zones & ZONE_4, cursor->zones & ZONE_5, 0);
        } else {
            Inventory_ShowTargetMarks(cursor->zones & ZONE_1, cursor->zones & ZONE_2, cursor->zones & ZONE_3,
                                      cursor->zones & ZONE_4, cursor->zones & ZONE_5, 1);
        }
        if (cursor->itemLeft == 0) {
            task->state = TARGETS_BACK;
            return;
        }
        cursor->flags &= ~CURSOR_SILENT;
        MenuButtons_Start(&task->state, TARGETS_BACK, KEY_B, 0, 0);
        return;
    }
}

/* 0x02287F24 loads tiles and palette of the frame that marks a target */
void Inventory_LoadTargetMarks(void)
{
    InventoryTask *task;
    GraphicsData *graphics;
    MarkVramRequest request = {0};

    task = gInventory;
    graphics = task->data->backgrounds[GRAPHICS_MARK].chars;
    request.src = graphics->chars;
    request.dst = (u8 *)G2_GetBG0CharPtr() + MARK_FIRST_TILE * TILE_BYTES_16;
    request.size = graphics->charsSize;
    if (request.size >= MARK_TILES * TILE_BYTES_16) {
        request.size = MARK_TILES * TILE_BYTES_16;
    }
    Video_QueueCopy(&request);
    graphics = task->data->backgrounds[GRAPHICS_MARK].palette;
    Palette_LoadMain(COLORS_BG + MARK_PALETTE * 16,
                     (u16)(Palette_GetSize(task->data->backgrounds[GRAPHICS_MARK].paletteFile, graphics) / 2),
                     graphics->palette);
}

/* 0x02287FC4 draws or (0) clears the frames of the marked places: the five of the active row, or with reserve != 0 the three
 * of the reserve, for which zone1 and zone5 are not used */
void Inventory_ShowTargetMarks(u8 zone1, u8 zone2, u8 zone3, u8 zone4, u8 zone5, u8 reserve)
{
    MarkScreenCopy copy;
    u8 marks[ACTIVE_PLACES];
    s32 i;
    ScreenData *screen;
    InventoryTask *task;

    task = gInventory;
    marks[1] = zone2;
    marks[2] = zone3;
    marks[3] = zone4;
    marks[4] = zone5;
    marks[0] = zone1;
    __builtin__clear(&copy, sizeof(copy));
    screen = task->data->backgrounds[GRAPHICS_MARK].screen;
    copy.bg = 0;
    copy.firstTile = MARK_FIRST_TILE;
    copy.palette = MARK_PALETTE;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    if (reserve == 0) {
        for (i = 0; i < ACTIVE_PLACES; i++) {
            copy.x = gInventoryMarkPlaces[i * 2];
            copy.y = gInventoryMarkPlaces[i * 2 + 1];
            copy.srcX = 0;
            copy.srcY = 0;
            copy.width = 6;
            copy.height = 8;
            if (marks[i] != 0) {
                copy.src = screen->data;
            } else {
                copy.src = 0;
            }
            Background_CopyScreenMain(&copy);
        }
    } else {
        for (i = 1; i < 4; i++) {
            copy.x = gInventoryMarkPlaces[(i - 1) * 2 + ACTIVE_PLACES * 2];
            copy.y = gInventoryMarkPlaces[(i - 1) * 2 + ACTIVE_PLACES * 2 + 1];
            copy.srcX = 0;
            copy.srcY = 0;
            copy.width = 6;
            copy.height = 8;
            if (marks[i] != 0) {
                copy.src = screen->data;
            } else {
                copy.src = 0;
            }
            Background_CopyScreenMain(&copy);
        }
    }
}

/* 0x02288138 Inventory_StartItemCursor for the key items */
void Inventory_StartKeyItemCursor(InventoryTask *task)
{
    ScrollBarSetup setup;
    ListState *list;
    s32 i;

    task->keyItemList->count = Bag_CountKeyItems();
    task->keyItemList->visible = task->keyItemList->count;
    task->keyItemList->topMax = 0;
    if (task->keyItemList->count > LIST_ROWS) {
        task->keyItemList->visible = LIST_ROWS;
        list = task->keyItemList;
        list->topMax = list->count - LIST_ROWS;
        task->knob = Sprite_CreateMain(IMAGE_SCROLL_KNOB, 0, 0, 12, 0);
        Inventory_CreateKeyItemArrows(task);
        setup.value = task->keyItemList->top;
        setup.visible = LIST_ROWS;
        setup.count = task->keyItemList->count;
        setup.x = 232;
        setup.y = 40;
        setup.width = 16;
        setup.height = 96;
        setup.knobSprite = task->knob;
        setup.knobOffsetX = 0;
        setup.knobOffsetY = -8;
        task->scrollBar = ScrollBar_Create(0, &setup);
    }
    list = task->keyItemList;
    if (list->row >= list->count) {
        list->row = list->count - 1;
    }
    list = task->keyItemList;
    if (list->top > list->topMax) {
        list->top = list->topMax;
    }
    task->keyItemCursor =
        Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, task->keyItemList->row, Inventory_OnKeyItemCursor);
    for (i = 0; i < task->keyItemList->visible; i++) {
        Cursor_AddRect(gInventoryKeyItemRowAreas[i * 4], gInventoryKeyItemRowAreas[i * 4 + 1],
                       gInventoryKeyItemRowAreas[i * 4 + 2], gInventoryKeyItemRowAreas[i * 4 + 3], 0,
                       task->keyItemCursor);
    }
    if (task->keyItemList->count > 0) {
        Palette_SetBrightnessMain(task->keyItemList->row + ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
    }
}

/* 0x022882EC Inventory_EndItemCursor for the key items */
void Inventory_EndKeyItemCursor(InventoryTask *task)
{
    WindowRecord *window;

    if (task->scrollBar != NOTHING) {
        ScrollBar_Delete(task->scrollBar);
        task->scrollBar = NOTHING;
        Sprite_DeleteMain(task->knob);
        task->knob = NOTHING;
        Inventory_DeleteKeyItemArrows(task);
    }
    Palette_SetBrightnessMain(ROW_COLORS, LIST_ROWS, 0);
    window = Window_Get(task->listWindow);
    Window_FillText(task->listWindow, 0, 0, window->width, window->height, 0);
    Window_Redraw(task->listWindow);
    window = Window_Get(task->infoWindow);
    Window_FillText(task->infoWindow, 0, 0, window->width, window->height, 0);
    Window_Redraw(task->infoWindow);
    if (task->keyItemCursor != NOTHING) {
        Cursor_End(task->keyItemCursor);
        task->keyItemCursor = NOTHING;
    }
}

/* 0x022883C4 Inventory_PauseItemCursor for the key items */
void Inventory_PauseKeyItemCursor(InventoryTask *task)
{
    Cursor_Pause(task->keyItemCursor);
    if (task->scrollBar == NOTHING) {
        return;
    }
    ScrollBar_Hide(task->scrollBar);
    Cursor_Pause(task->arrowCursor);
}

/* 0x022883F4 Inventory_ResumeItemCursor for the key items */
void Inventory_ResumeKeyItemCursor(InventoryTask *task)
{
    Cursor_Resume(task->keyItemCursor);
    if (task->scrollBar == NOTHING) {
        return;
    }
    ScrollBar_Show(task->scrollBar);
    Cursor_Resume(task->arrowCursor);
}

/* 0x02288424 onStep of the cursor over the list of key items, as Inventory_OnItemCursor, but A and a tap do nothing. The id of a
 * key item is FIRST_KEY_ITEM_ID + its number, here added in two parts */
void Inventory_OnKeyItemCursor(s32 result, s32 place, void *cursor)
{
    s32 cursorId;
    s32 changed;
    InventoryTask *task;

    task = gInventory;
    cursorId = Task_GetId(cursor);
    changed = 0;
    Touch_GetX();
    Touch_GetY();
    if (task->scrollBar != NOTHING) {
        task->keyItemList->top = ScrollBar_GetValue(task->scrollBar);
        switch (task->keyItemList->row) {
        case 0:
            if (task->keyItemList->top > 0 && (Keys_Repeated() & KEY_UP) != 0 &&
                Touch_IsInRects(gInventoryKeyItemRowAreas, task->keyItemList->visible) != 1) {
                task->keyItemList->top--;
                Sound_PlayEffect(SOUND_CURSOR);
                ScrollBar_SetValue(task->scrollBar, task->keyItemList->top);
                changed = 1;
            }
            break;
        case LIST_ROWS - 1:
            if (task->keyItemList->top < task->keyItemList->topMax && (Keys_Repeated() & KEY_DOWN) != 0 &&
                Touch_IsInRects(gInventoryKeyItemRowAreas, task->keyItemList->visible) != 1) {
                task->keyItemList->top++;
                Sound_PlayEffect(SOUND_CURSOR);
                ScrollBar_SetValue(task->scrollBar, task->keyItemList->top);
                changed = 1;
            }
            break;
        }
        if ((Keys_Repeated() & KEY_LEFT) != 0) {
            if (task->keyItemList->top > 0) {
                task->keyItemList->top -= PAGE_ROWS;
                if (task->keyItemList->top <= 0) {
                    task->keyItemList->top = 0;
                }
                Sound_PlayEffect(SOUND_CURSOR);
                ScrollBar_SetValue(task->scrollBar, task->keyItemList->top);
                changed = 1;
            }
        } else if ((Keys_Repeated() & KEY_RIGHT) != 0) {
            if (task->keyItemList->top < task->keyItemList->topMax) {
                task->keyItemList->top += PAGE_ROWS;
                if (task->keyItemList->top >= task->keyItemList->topMax) {
                    task->keyItemList->top = task->keyItemList->topMax;
                }
                Sound_PlayEffect(SOUND_CURSOR);
                ScrollBar_SetValue(task->scrollBar, task->keyItemList->top);
                changed = 1;
            }
        }
        if (task->keyItemList->top <= 0) {
            Sprite_AddFlagsMain(task->arrowUp, SPRITE_HIDDEN);
        } else {
            Sprite_ClearFlagsMain(task->arrowUp, SPRITE_HIDDEN);
        }
        if (task->keyItemList->top >= task->keyItemList->topMax) {
            Sprite_AddFlagsMain(task->arrowDown, SPRITE_HIDDEN);
        } else {
            Sprite_ClearFlagsMain(task->arrowDown, SPRITE_HIDDEN);
        }
    }
    switch (result) {
    case 0:
        if (task->keyItemList->row != result) {
            task->keyItemList->lastRow = task->keyItemList->row;
            changed = 1;
            task->keyItemList->row = result;
        }
        break;
    case 1:
        if (task->keyItemList->row != result) {
            task->keyItemList->lastRow = task->keyItemList->row;
            changed = 1;
            task->keyItemList->row = result;
        }
        break;
    case 2:
        if (task->keyItemList->row != result) {
            task->keyItemList->lastRow = task->keyItemList->row;
            changed = 1;
            task->keyItemList->row = result;
        }
        break;
    case 3:
        if (task->keyItemList->row != result) {
            task->keyItemList->lastRow = task->keyItemList->row;
            changed = 1;
            task->keyItemList->row = result;
        }
        break;
    case 4:
        if (task->keyItemList->row != result) {
            task->keyItemList->lastRow = task->keyItemList->row;
            changed = 1;
            task->keyItemList->row = result;
        }
        break;
    case 5:
        if (task->keyItemList->row != result) {
            task->keyItemList->lastRow = task->keyItemList->row;
            changed = 1;
            task->keyItemList->row = result;
        }
        break;
    }
    if (task->keyItemList->lastTop != task->keyItemList->top) {
        KeyItemListPanel_Refresh(0, 0, task->keyItemList->top);
        changed = 1;
        task->keyItemList->lastTop = task->keyItemList->top;
    }
    if (changed == 1) {
        KeyItemPanel_SetItem(0, task->keyItems[task->keyItemList->top + task->keyItemList->row] + 0x21 + 0x100);
        task->keyItemId = task->keyItems[task->keyItemList->top + task->keyItemList->row] + 0x21 + 0x100;
        Palette_SetBrightnessMain(ROW_COLORS, LIST_ROWS, 0);
        Palette_SetBrightnessMain(task->keyItemList->row + ROW_COLORS, 1, CHOSEN_BRIGHTNESS);
    }
    if ((Keys_Pressed() & KEY_A) == 0) {
        Cursor_TakeTap(cursorId);
    }
}

/* 0x02288814 Inventory_CreateItemArrows for the key items */
void Inventory_CreateKeyItemArrows(InventoryTask *task)
{
    s32 i;
    ArrowCursor *cursor;

    task->arrowUp = Sprite_CreateMain(IMAGE_ARROW_UP, 120, 32, 13, 0);
    Sprite_AddFlagsMain(task->arrowUp, SPRITE_HIDDEN);
    Sprite_SetOrderMain(task->arrowUp, ORDER_IN_FRONT);
    task->arrowDown = Sprite_CreateMain(IMAGE_ARROW_DOWN, 120, 136, 13, 0);
    Sprite_AddFlagsMain(task->arrowDown, SPRITE_HIDDEN);
    Sprite_SetOrderMain(task->arrowDown, ORDER_IN_FRONT);
    task->arrowCursor = Cursor_Create(CURSOR_NO_WRAP_X | CURSOR_NO_WRAP_Y, 0, Inventory_OnKeyItemArrows);
    for (i = 0; i < 2; i++) {
        Cursor_AddRect(gInventoryKeyItemArrowAreas[i * 4], gInventoryKeyItemArrowAreas[i * 4 + 1],
                       gInventoryKeyItemArrowAreas[i * 4 + 2], gInventoryKeyItemArrowAreas[i * 4 + 3], 0,
                       task->arrowCursor);
    }
    cursor = Task_GetById(task->arrowCursor);
    cursor->count = ARROW_DELAY;
    cursor->delay = ARROW_DELAY;
}

/* 0x02288910 Inventory_DeleteItemArrows for the key items */
void Inventory_DeleteKeyItemArrows(InventoryTask *task)
{
    Sprite_DeleteMain(task->arrowUp);
    task->arrowUp = NOTHING;
    Sprite_DeleteMain(task->arrowDown);
    task->arrowDown = NOTHING;
    if (task->arrowCursor == NOTHING) {
        return;
    }
    Cursor_End(task->arrowCursor);
    task->arrowCursor = NOTHING;
}

/* 0x02288954 Inventory_OnItemArrows for the key items */
void Inventory_OnKeyItemArrows(s32 result, s32 place, ArrowCursor *cursor)
{
    InventoryTask *task;

    task = gInventory;
    if (Touch_IsInRects(gInventoryKeyItemArrowAreas, 2) == 0) {
        return;
    }
    Task_GetId(cursor);
    Touch_GetX();
    Touch_GetY();
    if (result == -1) {
        cursor->count = ARROW_DELAY;
        cursor->delay = ARROW_DELAY;
    }
    switch (result) {
    case 0:
        if (task->keyItemList->top > 0) {
            cursor->count++;
            if (cursor->count >= cursor->delay) {
                task->keyItemList->top--;
                ScrollBar_SetValue(task->scrollBar, task->keyItemList->top);
                cursor->count = 0;
                cursor->delay -= ARROW_DELAY_STEP;
                if (cursor->delay < ARROW_DELAY_LEAST) {
                    cursor->delay = ARROW_DELAY_LEAST;
                }
            }
        }
        break;
    case 1:
        if (task->keyItemList->top < task->keyItemList->topMax) {
            cursor->count++;
            if (cursor->count >= cursor->delay) {
                task->keyItemList->top++;
                ScrollBar_SetValue(task->scrollBar, task->keyItemList->top);
                cursor->count = 0;
                cursor->delay -= ARROW_DELAY_STEP;
                if (cursor->delay < ARROW_DELAY_LEAST) {
                    cursor->delay = ARROW_DELAY_LEAST;
                }
            }
        }
        break;
    }
    if (task->keyItemList->top <= 0) {
        Sprite_AddFlagsMain(task->arrowUp, SPRITE_HIDDEN);
    } else {
        Sprite_ClearFlagsMain(task->arrowUp, SPRITE_HIDDEN);
    }
    if (task->keyItemList->top >= task->keyItemList->topMax) {
        Sprite_AddFlagsMain(task->arrowDown, SPRITE_HIDDEN);
    } else {
        Sprite_ClearFlagsMain(task->arrowDown, SPRITE_HIDDEN);
    }
}

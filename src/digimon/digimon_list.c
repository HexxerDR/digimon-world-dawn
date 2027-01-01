/* arm9 0x020E8F24-0x020EB2F8, 29 functions: the list of Digimon. Many screens open it to let the player choose one: all
 * Digimon or those of one place (party, a farm, DigiBank), page by page, in one of four orders. It stands on the sub screen,
 * which is the lower one there, and takes keys and pen. The screen that opened it waits for DigimonList_GetAnswer, asks
 * DigimonList_GetDigimon and closes it. */
#include "types.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* rows of gDigimonListSprites and gDigimonListOkSprites */
enum {
    LIST_SPRITE_TITLE = 0,          /* no function touches it */
    LIST_SPRITE_BACK = 1,           /* in the second table the OK button */
    LIST_SPRITE_SORT = 2,
    LIST_SPRITE_CURSOR_LEFT = 3,
    LIST_SPRITE_CURSOR_RIGHT = 4,
    LIST_SPRITE_UP = 5,
    LIST_SPRITE_DOWN = 6,
    LIST_SPRITE_SCROLL_BAR = 7,
    LIST_SPRITE_PREVIOUS_PAGE = 8,
    LIST_SPRITE_NEXT_PAGE = 9,
    LIST_SPRITE_FAMILIES = 10,      /* one for each visible row, the next two too */
    LIST_SPRITE_STAGES = 16,        /* or the state: quest client, guest, away */
    LIST_SPRITE_LEVELS = 22,        /* "LV" */
    LIST_SPRITE_RATE_TITLE = 28,    /* "Growth Rate"; shown with them only */
    LIST_SPRITE_COUNT = 29
};

/* animations of the two cursors */
enum {
    CURSOR_LEFT = 0,
    CURSOR_LEFT_CHOSEN = 1,
    CURSOR_RIGHT = 2,
    CURSOR_RIGHT_CHOSEN = 3
};

/* what the player does, bits */
enum {
    DO_CHOOSE = 1,
    DO_BACK = 2,
    DO_SORT = 4,
    DO_UP = 8,
    DO_DOWN = 0x10,
    DO_ROWS_UP = 0x20,              /* six rows */
    DO_ROWS_DOWN = 0x40,
    DO_ROW = 0x100,                 /* the pen is on a row: the cursor is there already */
    DO_SCROLL = 0x200,              /* the pen has scrolled: draw again */
    DO_NEXT_PAGE = 0x400,
    DO_PREVIOUS_PAGE = 0x800,
    DO_OTHER_PAGE = 0xc00
};

/* DigimonListRow.place, by which the list is sorted; below 100 the place in the party */
enum {
    PLACE_FARM = 100,               /* plus the number of the farm */
    PLACE_BANK = 200
};

enum {
    VISIBLE_ROWS = 6,
    ROW_HEIGHT = 16,                /* pixels */
    FIRST_ROW_Y = 48,
    SCROLL_BAR_Y = 40,
    ICONS_X = 96,
    STATE_ICON_X = 92,

    HOLD_FRAMES = 10,               /* so long the panels wait after the last key */
    HOLD_FRAMES_PLACE = 6,          /* the panel of the target waits only until this number */

    SORT_MEMORY_COUNT = 40,         /* the most rows; for the size of MATH_QSort's work memory */
    PARTY_PLACES = 6,
    NO_STATE = -1,                  /* Digimon_GetStateIconAnim */

    TASK_PRIORITY = 0x110,
    GRAPHIC_LIST = 0xa0,

    TEXT_ALL_DIGIMON = 20           /* number of gSystemTexts, as TEXT_PARTY and TEXT_BANK */
};

/* ---- types ---- */

/* animations of the sort button, by DIGIMON_LIST_BY_... */
typedef struct {
    u32 anims[DIGIMON_LIST_ORDERS];
} SortAnims;

/* one row of the list: what DigimonList_Sort sorts */
typedef struct {
    DigimonData *digimon;       /* 0 = a free place */
    u8 growthRate;              /* percent, from its farm; 0 on none */
    u8 place;                   /* PLACE_ */
} DigimonListRow;

/* the task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    DigimonData *digimon;       /* 0x1c: the Digimon to show, MAX_DIGIMON of them */
    SaveFarm *farms;            /* 0x20 */
    SaveItem *goods;            /* 0x24: farm goods, for the growth rates */
    u8 sort;                    /* 0x28: DIGIMON_LIST_BY_ */
    u8 pad29;
    u16 pages;                  /* 0x2a: bit n = page n can be chosen */
    u16 startPage;              /* 0x2c */
    s8 palette;                 /* 0x2e: first of the two palettes of the windows */
    u8 spritePalette;           /* 0x2f: the same for the sprites */
    u32 flags;                  /* 0x30: DIGIMON_LIST_ */
    DigimonData *marked;        /* 0x34: its name has the other colour, 0 = none */
    s32 unread38;               /* 0x38: set to 0 and never read */
    u32 answer;                 /* 0x3c: DIGIMON_LIST_NOTHING, _CHOSEN, _BACK; good for one frame */
    s32 active;                 /* 0x40: 0 = DIGIMON_LIST_PAUSED */
    s32 holdTimer;              /* 0x44: frames until the panels follow the cursor */
    DigimonData *shown;         /* 0x48: the Digimon that the panel of the other screen shows */
    s8 graphic;                 /* 0x4c: slot of the frame graphic of all three windows */
    u8 listWindow;              /* 0x4d */
    u8 titleWindow;             /* 0x4e */
    u8 countWindow;             /* 0x4f */
    s32 sprites;                /* 0x50: SpriteGroup, -1 = none */
    DigimonListRow *rows;       /* 0x54: block of the heap */
    s32 count;                  /* 0x58: rows, with the free places */
    s32 digimonCount;           /* 0x5c: without them */
    s16 cursor;                 /* 0x60: number of the row with the cursor */
    s16 top;                    /* 0x62: first visible row */
    s16 row;                    /* 0x64: cursor - top */
    u16 page;                   /* 0x66: DIGIMON_LIST_ALL ... DIGIMON_LIST_BANK */
} DigimonListTask;

/* ---- the functions of this file ---- */

void *DigimonList_GetTask(void);
u16 DigimonList_GetFirstPage(u32 pages);
s32 DigimonList_GetNextPage(s32 pages, s32 page);
s32 DigimonList_GetPreviousPage(s32 pages, s32 page);
void DigimonList_Init(DigimonListTask *task, DigimonListState state);
void DigimonList_OnEnd(void);
void DigimonList_UpdatePanels(DigimonListTask *task);
s32 DigimonList_CanChoose(DigimonListTask *task);
void DigimonList_Task(void);
u16 *DigimonList_GetPlaceName(DigimonData *digimon, SaveFarm *farms);
u8 DigimonList_GetGrowthRate(DigimonData digimon, SaveFarm *farms, DigimonData *digimonList, SaveItem *goods);
u8 DigimonList_GetPlaceOrder(DigimonData digimon, SaveFarm *farms);
s32 DigimonList_IsOnPage(s32 id, SaveFarm *farms, u32 page);
s32 DigimonList_Fill(DigimonListTask *task, s32 page);
void DigimonList_Sort(DigimonListRow *rows, s32 count, u32 sort);
void DigimonList_DrawTitle(DigimonListTask *task);
void DigimonList_Draw(DigimonListTask *task);
s32 DigimonList_CompareByPlace(DigimonListRow *a, DigimonListRow *b);
s32 DigimonList_CompareByLevel(DigimonListRow *a, DigimonListRow *b);
s32 DigimonList_CompareByFamily(DigimonListRow *a, DigimonListRow *b);
s32 DigimonList_CompareByName(DigimonListRow *a, DigimonListRow *b);

/* ---- tables and variables ---- */

/* Boxes of the first row, in tiles, and two parts of the graphic. (The compiler puts tables of one size in its own order.) */
/* 0x0211CD3C the row for the pen, on the screen */
const Box8 gDigimonListTouchRow = { 2, 6, 26, 2 };
/* 0x0211CD40 the next three in the window */
const Box8 gDigimonListLevelBox = { 14, 1, 2, 2 };
/* 0x0211CD34 */
const Box8 gDigimonListNameBox = { 2, 1, 8, 2 };
/* 0x0211CD38 name of the place, or growth rate */
const Box8 gDigimonListPlaceBox = { 16, 1, 10, 2 };
/* 0x0211CD44 behind the rows */
const Rect16 gDigimonListFrame = { 0, 0, 31, 14 };
/* 0x0211CD4C behind the title */
const Rect16 gDigimonListTitleFrame = { 0, 22, 32, 4 };

/* 0x0211CD54 DigimonList_Task reads only the first row */
const SortAnims gDigimonListSortAnims[3] = { { { 0, 1, 2, 3 } }, { { 0, 1, 2, 3 } }, { { 4, 5, 6, 7 } } };

/* 0x02130464 one space: the place of no Digimon */
u16 gDigimonListEmptyText[2] = { LETTER_SPACE, LETTER_END };

/* 0x02130468 the sprites: LIST_SPRITE_... */
SpriteEntry gDigimonListSprites[29] = {
    { 241, 0, 0, 0, 0, 0, 1, 0, -1, 0 },
    { 366, 8, 192, 1, 0, 0, 1, 0, -1, 0 },
    { 375, 44, 160, 1, 0, 0, 1, 0, -1, 0 },
    { 351, 24, 48, 1, 0, 0, 1, 0, -1, 0 },
    { 351, 216, 48, 1, 0, 0, 1, 2, -1, 0 },
    { 353, 120, 40, 1, 0, 0, 1, 0, -1, 0 },
    { 353, 120, 144, 1, 0, 0, 1, 1, -1, 0 },
    { 348, 232, 40, 1, 0, 0, 1, 0, -1, 0 },
    { 357, 120, 8, 1, 0, 0, 1, 0, -1, 0 },
    { 357, 216, 8, 1, 0, 0, 1, 1, -1, 0 },
    { 147, 96, 64, 2, 0, 1, 1, 0, -1, 0 },
    { 147, 96, 80, 2, 0, 1, 1, 1, -1, 0 },
    { 147, 96, 96, 2, 0, 1, 1, 2, -1, 0 },
    { 147, 96, 112, 2, 0, 1, 1, 3, -1, 0 },
    { 147, 96, 128, 2, 0, 1, 1, 4, -1, 0 },
    { 147, 96, 144, 2, 0, 1, 1, 5, -1, 0 },
    { 147, 96, 64, 2, 0, 0, 1, 18, -1, 0 },
    { 147, 96, 80, 2, 0, 0, 1, 19, -1, 0 },
    { 147, 96, 96, 2, 0, 0, 1, 20, -1, 0 },
    { 147, 96, 112, 2, 0, 0, 1, 21, -1, 0 },
    { 147, 96, 128, 2, 0, 0, 1, 22, -1, 0 },
    { 147, 96, 144, 2, 0, 0, 1, 23, -1, 0 },
    { 495, 96, 64, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 80, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 96, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 112, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 128, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 144, 2, 0, 1, 1, 0, 1, 0 },
    { 399, 156, 48, 2, 0, 1, 1, 0, -1, 0 },
};

/* 0x02130638 the same with DIGIMON_LIST_OK_BUTTON: another title, and the OK button on the right */
SpriteEntry gDigimonListOkSprites[29] = {
    { 229, 12, 8, 0, 0, 0, 1, 0, -1, 0 },
    { 1625, 208, 192, 1, 0, 0, 1, 0, -1, 0 },
    { 375, 44, 160, 1, 0, 0, 1, 0, -1, 0 },
    { 351, 24, 48, 1, 0, 0, 1, 0, -1, 0 },
    { 351, 216, 48, 1, 0, 0, 1, 2, -1, 0 },
    { 353, 120, 40, 1, 0, 0, 1, 0, -1, 0 },
    { 353, 120, 144, 1, 0, 0, 1, 1, -1, 0 },
    { 348, 232, 40, 1, 0, 0, 1, 0, -1, 0 },
    { 357, 120, 8, 1, 0, 0, 1, 0, -1, 0 },
    { 357, 216, 8, 1, 0, 0, 1, 1, -1, 0 },
    { 147, 96, 64, 2, 0, 1, 1, 0, -1, 0 },
    { 147, 96, 80, 2, 0, 1, 1, 1, -1, 0 },
    { 147, 96, 96, 2, 0, 1, 1, 2, -1, 0 },
    { 147, 96, 112, 2, 0, 1, 1, 3, -1, 0 },
    { 147, 96, 128, 2, 0, 1, 1, 4, -1, 0 },
    { 147, 96, 144, 2, 0, 1, 1, 5, -1, 0 },
    { 147, 96, 64, 2, 0, 0, 1, 18, -1, 0 },
    { 147, 96, 80, 2, 0, 0, 1, 19, -1, 0 },
    { 147, 96, 96, 2, 0, 0, 1, 20, -1, 0 },
    { 147, 96, 112, 2, 0, 0, 1, 21, -1, 0 },
    { 147, 96, 128, 2, 0, 0, 1, 22, -1, 0 },
    { 147, 96, 144, 2, 0, 0, 1, 23, -1, 0 },
    { 495, 96, 64, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 80, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 96, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 112, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 128, 2, 0, 1, 1, 0, 1, 0 },
    { 495, 96, 144, 2, 0, 1, 1, 0, 1, 0 },
    { 399, 156, 48, 2, 0, 1, 1, 0, -1, 0 },
};

/* 0x021FA8E4 number of the task, 0 = closed */
u32 gDigimonListTask;

/* ---- functions ---- */

static inline u32 Clz(u32 x)
{
    asm {
        clz x, x
    }
    return x;
}

static inline s32 Log2(u32 x)
{
    return 31 - Clz(x);
}

/* 0x020E8F24 the task of the list, 0 = closed */
void *DigimonList_GetTask(void)
{
    u32 id = gDigimonListTask;

    if (id != 0) {
        return Task_GetById(id);
    }
    return 0;
}

/* 0x020E8F48 the first page of a set, 0 if it is empty */
u16 DigimonList_GetFirstPage(u32 pages)
{
    s32 page;

    for (page = 0; page < DIGIMON_LIST_PAGES; page++) {
        if (pages & (1 << page)) {
            return (u16)page;
        }
    }
    return 0;
}

/* 0x020E8F74 the next page of a set, after the last the first again. (It counts up to 7, which is no page.) */
s32 DigimonList_GetNextPage(s32 pages, s32 page)
{
    s32 next = page;

    for (;;) {
        if (next == DIGIMON_LIST_PAGES) {
            next = 0;
        } else {
            next = (u16)(next + 1);
        }
        if (pages & (1 << next)) {
            return next;
        }
        if (next == page) {
            return page;
        }
    }
}

/* 0x020E8FB0 the same backwards */
s32 DigimonList_GetPreviousPage(s32 pages, s32 page)
{
    s32 next = page;

    for (;;) {
        if (next == 0) {
            next = DIGIMON_LIST_BANK;
        } else {
            next = (u16)(next - 1);
        }
        if (pages & (1 << next)) {
            return next;
        }
        if (next == page) {
            return page;
        }
    }
}

/* 0x020E8FEC opens the list with the Digimon of the player. state: pages, order and cursor to start with; palette,
 * spritePalette: first palettes of the windows and of the sprites; flags: DIGIMON_LIST_LOOK_ONLY ... */
void DigimonList_Open(DigimonListState state, s32 palette, s32 spritePalette, s32 flags)
{
    DigimonList_OpenFor(gSaveData.digimon, gSaveData.farms, gSaveData.farmGoods, state, palette, spritePalette, flags);
}

/* 0x020E905C the same for any Digimon, farms and farm goods. Farms that do not exist lose their page; if nothing is left, the
 * list has the page of all Digimon. */
void DigimonList_OpenFor(void *digimon, void *farmList, void *goods, DigimonListState state, s32 palette, s32 spritePalette,
                         u32 flags)
{
    SaveFarm *farms = farmList;
    DigimonListTask *task;

    task = Task_Create(DigimonList_Task, TASK_PRIORITY);
    task->onEnd = DigimonList_OnEnd;
    task->unread38 = 0;
    task->digimon = digimon;
    task->farms = farms;
    task->goods = goods;
    task->pages = state.pages;
    task->startPage = state.page;
    task->sort = state.sort;
    task->marked = state.marked;
    if (task->startPage == DIGIMON_LIST_ALL && (task->pages & (1 << DIGIMON_LIST_ALL)) == 0) {
        task->pages &= ~(1 << DIGIMON_LIST_ALL);
        task->startPage = DigimonList_GetFirstPage(task->pages);
    }
    if (task->startPage == DIGIMON_LIST_PARTY && (task->pages & (1 << DIGIMON_LIST_PARTY)) == 0) {
        task->pages &= ~(1 << DIGIMON_LIST_PARTY);
        task->startPage = DigimonList_GetFirstPage(task->pages);
    }
    if (farms[3].id == 0) {
        task->pages &= ~(1 << (DIGIMON_LIST_FARM + 3));
        if (task->startPage == DIGIMON_LIST_FARM + 3) {
            task->startPage = DigimonList_GetFirstPage(task->pages);
        }
    }
    if (farms[2].id == 0) {
        task->pages &= ~(1 << (DIGIMON_LIST_FARM + 2));
        if (task->startPage == DIGIMON_LIST_FARM + 2) {
            task->startPage = DigimonList_GetFirstPage(task->pages);
        }
    }
    if (farms[1].id == 0) {
        task->pages &= ~(1 << (DIGIMON_LIST_FARM + 1));
        if (task->startPage == DIGIMON_LIST_FARM + 1) {
            task->startPage = DigimonList_GetFirstPage(task->pages);
        }
    }
    if (farms[0].id == 0) {
        task->pages &= ~(1 << DIGIMON_LIST_FARM);
        if (task->startPage == DIGIMON_LIST_FARM) {
            task->startPage = DigimonList_GetFirstPage(task->pages);
        }
    }
    if (task->startPage == DIGIMON_LIST_BANK && (task->pages & (1 << DIGIMON_LIST_BANK)) == 0) {
        task->pages &= ~(1 << DIGIMON_LIST_BANK);
        task->startPage = DigimonList_GetFirstPage(task->pages);
    }
    if (MATH_CountPopulation(task->pages) == 0) {
        task->pages = 1 << DIGIMON_LIST_ALL;
        task->startPage = DIGIMON_LIST_ALL;
    }
    if (MATH_CountPopulation(task->pages) == 1) {
        flags |= DIGIMON_LIST_ONE_PAGE;
    }
    task->palette = palette;
    task->spritePalette = spritePalette;
    task->flags = flags;
    task->graphic = -1;
    task->listWindow = NO_WINDOW;
    task->titleWindow = NO_WINDOW;
    task->countWindow = NO_WINDOW;
    task->sprites = -1;
    task->rows = 0;
    task->count = 0;
    task->digimonCount = 0;
    task->active = 1;
    task->holdTimer = 0;
    task->shown = 0;
    DigimonList_Init(task, state);
    gDigimonListTask = Task_GetId(task);
}

/* 0x020E92E4 closes the list, if it is open */
void DigimonList_Close(void)
{
    if (gDigimonListTask != 0) {
        Task_EndById(gDigimonListTask);
    }
}

/* 0x020E9304 is the list closed? */
s32 DigimonList_IsClosed(void)
{
    return gDigimonListTask == 0;
}

/* 0x020E9320 what the player has done in this frame: DIGIMON_LIST_NOTHING, DIGIMON_LIST_CHOSEN or DIGIMON_LIST_BACK */
u32 DigimonList_GetAnswer(void)
{
    DigimonListTask *task = DigimonList_GetTask();

    return task->answer;
}

/* 0x020E9330 DIGIMON_LIST_PAUSED: the list stands still, without its buttons; DIGIMON_LIST_ACTIVE: it takes keys and pen
 * again */
void DigimonList_SetMode(s32 mode)
{
    DigimonListTask *task = DigimonList_GetTask();

    if (mode == DIGIMON_LIST_PAUSED) {
        task->active = 0;
        SpriteGroup_SetAnim(task->sprites, LIST_SPRITE_CURSOR_LEFT, CURSOR_LEFT_CHOSEN, 1);
        SpriteGroup_SetAnim(task->sprites, LIST_SPRITE_CURSOR_RIGHT, CURSOR_RIGHT_CHOSEN, 1);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_BACK);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_SORT);
    } else if (mode == DIGIMON_LIST_ACTIVE) {
        task->active = 1;
        SpriteGroup_SetAnim(task->sprites, LIST_SPRITE_CURSOR_LEFT, CURSOR_LEFT, ANIM_FOREVER);
        SpriteGroup_SetAnim(task->sprites, LIST_SPRITE_CURSOR_RIGHT, CURSOR_RIGHT, ANIM_FOREVER);
        if ((task->flags & DIGIMON_LIST_NO_BACK) == 0) {
            SpriteGroup_Show(task->sprites, LIST_SPRITE_BACK);
        }
        if ((task->flags & DIGIMON_LIST_NO_SORT) == 0) {
            SpriteGroup_Show(task->sprites, LIST_SPRITE_SORT);
        }
    }
}

/* 0x020E9400 the Digimon (DigimonData) under the cursor, 0 for a free place or an empty list */
void *DigimonList_GetDigimon(void)
{
    DigimonListTask *task = DigimonList_GetTask();

    if (task->count == 0) {
        return 0;
    }
    return task->rows[task->cursor].digimon;
}

/* 0x020E9424 writes pages, page, order and cursor into a DigimonListState, so that the list can be opened again as it is. The
 * marked Digimon stays as it is there. */
void DigimonList_GetState(void *state)
{
    DigimonListState *out = state;
    DigimonListTask *task = DigimonList_GetTask();

    if (out == 0) {
        return;
    }
    out->pages = task->pages;
    out->page = task->page;
    out->sort = task->sort;
    out->cursor = task->cursor;
    out->top = task->top;
    out->row = task->row;
}

/* 0x020E946C opens the windows for the rows, the title and the count, makes the sprites and fills the list. Cursor, arrows and
 * scroll bar stay hidden until DigimonList_Task runs.
 * The bytes need the s32 result of WindowGraphic_LoadSub (0x0204E95C); other functions of the ROM show that
 * palette is an s8 and that the other prototypes are right. */
void DigimonList_Init(DigimonListTask *task, DigimonListState state)
{
    WindowDesc listDesc;
    WindowDesc titleDesc;
    WindowDesc countDesc;
    s32 barY;

    task->unread38 = 0;
    task->graphic = WindowGraphic_LoadSub(GRAPHIC_LIST, NEW_TILES, task->palette);
    listDesc.flags = WINDOW_SUB | WINDOW_NO_TEXT;
    listDesc.x = 1;
    listDesc.y = 5;
    listDesc.graphic = task->graphic;
    listDesc.graphicX = 0;
    listDesc.graphicY = 0;
    listDesc.width = 31;
    listDesc.height = 14;
    listDesc.textFill = 0;
    listDesc.frameFill = 0;
    listDesc.textTiles = NO_TILES;
    listDesc.frameTiles = 288;
    listDesc.objTiles = NO_TILES;
    listDesc.callback = 0;
    task->listWindow = Window_Open(&listDesc);

    titleDesc.flags = WINDOW_SUB | WINDOW_NO_TEXT;
    titleDesc.x = 0;
    titleDesc.y = 0;
    titleDesc.graphic = task->graphic;
    titleDesc.graphicX = 0;
    titleDesc.graphicY = 22;
    titleDesc.width = 32;
    titleDesc.height = 4;
    titleDesc.textFill = 0;
    titleDesc.frameFill = 0;
    titleDesc.textTiles = NO_TILES;
    titleDesc.frameTiles = 18;
    titleDesc.objTiles = NO_TILES;
    titleDesc.callback = 0;
    task->titleWindow = Window_Open(&titleDesc);

    countDesc.flags = WINDOW_SUB | WINDOW_NO_TEXT;
    countDesc.x = 25;
    countDesc.y = 19;
    countDesc.graphic = task->graphic;
    countDesc.graphicX = 25;
    countDesc.graphicY = 19;
    countDesc.width = 9;
    countDesc.height = 2;
    countDesc.textFill = 0;
    countDesc.frameFill = 0;
    countDesc.textTiles = NO_TILES;
    countDesc.frameTiles = 18;
    countDesc.objTiles = NO_TILES;
    countDesc.callback = 0;
    task->countWindow = Window_Open(&countDesc);

    if ((task->flags & DIGIMON_LIST_OK_BUTTON) == 0) {
        task->sprites = SpriteGroup_Create(gDigimonListSprites, LIST_SPRITE_COUNT, task->spritePalette, GROUP_SCREEN_SUB);
    } else {
        task->sprites = SpriteGroup_Create(gDigimonListOkSprites, LIST_SPRITE_COUNT, task->spritePalette, GROUP_SCREEN_SUB);
        task->flags &= ~(DIGIMON_LIST_LOOK_ONLY | DIGIMON_LIST_NO_BACK);
    }
    if ((task->flags & DIGIMON_LIST_NO_BACK) != 0) {
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_BACK);
    }
    if ((task->flags & DIGIMON_LIST_ONE_PAGE) != 0) {
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_PREVIOUS_PAGE);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_NEXT_PAGE);
    }
    if ((task->flags & DIGIMON_LIST_NO_SORT) != 0) {
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_SORT);
    }

    task->cursor = state.cursor;
    task->top = state.top;
    task->row = state.row;
    task->rows = HeapAlloc(MAX_DIGIMON * sizeof(DigimonListRow), 4);
    MI_CpuFill8(task->rows, 0, MAX_DIGIMON * sizeof(DigimonListRow));
    task->page = task->startPage;
    task->count = DigimonList_Fill(task, task->page);
    DigimonList_Sort(task->rows, task->count, task->sort);
    DigimonList_Draw(task);
    SpriteGroup_Hide(task->sprites, LIST_SPRITE_UP);
    SpriteGroup_Hide(task->sprites, LIST_SPRITE_DOWN);
    if (task->cursor > task->count) {
        task->cursor = 0;
        task->top = 0;
        task->row = 0;
    }
    SpriteGroup_Hide(task->sprites, LIST_SPRITE_CURSOR_LEFT);
    SpriteGroup_Hide(task->sprites, LIST_SPRITE_CURSOR_RIGHT);
    SpriteGroup_MoveY(task->sprites, LIST_SPRITE_CURSOR_LEFT, task->row * ROW_HEIGHT + FIRST_ROW_Y, MOVE_AT_ONCE);
    SpriteGroup_MoveY(task->sprites, LIST_SPRITE_CURSOR_RIGHT, task->row * ROW_HEIGHT + FIRST_ROW_Y, MOVE_AT_ONCE);
    barY = (s32)((96.0f * (float)task->top) / (float)(task->count - VISIBLE_ROWS));
    SpriteGroup_MoveY(task->sprites, LIST_SPRITE_SCROLL_BAR, barY + SCROLL_BAR_Y, MOVE_AT_ONCE);
    SpriteGroup_Hide(task->sprites, LIST_SPRITE_SCROLL_BAR);
}

/* 0x020E9804 end function of the task */
void DigimonList_OnEnd(void)
{
    DigimonListTask *task;
    u8 textLayer;
    u8 frameLayer;

    task = Task_GetCurrent();
    if (task->rows != 0) {
        HeapFree(task->rows);
        task->rows = 0;
    }
    if (task->sprites >= 0) {
        SpriteGroup_Delete(task->sprites);
        task->sprites = -1;
    }
    if (task->listWindow != NO_WINDOW) {
        Window_Close(task->listWindow);
        task->listWindow = NO_WINDOW;
    }
    if (task->titleWindow != NO_WINDOW) {
        Window_Close(task->titleWindow);
        task->titleWindow = NO_WINDOW;
    }
    if (task->countWindow != NO_WINDOW) {
        Window_Close(task->countWindow);
        task->countWindow = NO_WINDOW;
    }
    if (task->graphic >= 0) {
        Graphic_Release(task->graphic);
        task->graphic = -1;
    }
    Window_GetLayersMain(&textLayer, &frameLayer);
    Background_FillSub(frameLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    gDigimonListTask = 0;
}

/* 0x020E98FC lets the panels of the other screen follow the cursor, but only after the player has held still for a moment: the
 * panel with the Digimon (overlay 6), and the TargetPanel with the page */
void DigimonList_UpdatePanels(DigimonListTask *task)
{
    s32 changed = 0;
    DigimonData *digimon;

    if (Screen_IsFading(SCREEN_MAIN) == 1) {
        return;
    }
    if (Screen_IsFading(changed) == 1) {        /* SCREEN_SUB */
        return;
    }
    if (Input_IsHeld(INPUT_PEN | INPUT_DIRECTIONS | INPUT_L_R) != 0) {
        task->holdTimer = HOLD_FRAMES;
    } else if (task->holdTimer > 0) {
        task->holdTimer--;
    }
    if (task->holdTimer <= 0) {
        if (task->count == 0) {
            digimon = 0;
        } else {
            digimon = task->rows[task->cursor].digimon;
        }
        if (task->shown != digimon) {
            task->shown = digimon;
            changed = 1;
        }
    }
    if (gDigimonInfoTaskIdMain != 0 && changed == 1) {
        DigimonInfo_ShowMain(task->shown);
    }
    if (TargetPanel_IsOpen() != 0 && task->holdTimer < HOLD_FRAMES_PLACE) {
        TargetPanel_ShowTarget(task->page);
    }
}

/* 0x020E99CC may the player choose this row? Always yes. */
s32 DigimonList_CanChoose(DigimonListTask *task)
{
    return 1;
}

/* 0x020E99D4 run function of the task: reads pen and keys, moves the cursor, scrolls, changes page and order, sets the answer */
void DigimonList_Task(void)
{
    DigimonListTask *task;
    s32 oldRow;
    u32 action;
    s32 touchedRow;
    u32 y;
    u32 x;
    s32 oldTop;
    s32 oldCursor;
    s32 n;                      /* the largest top row; then the distance from the top row to the cursor */
    s16 newTop;
    float step;                 /* pixels on the scroll bar for one row */

    task = Task_GetCurrent();
    action = 0;
    task->answer = DIGIMON_LIST_NOTHING;
    if (task->active == 0) {
        DigimonList_UpdatePanels(task);
        return;
    }
    if (task->count <= VISIBLE_ROWS) {
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_SCROLL_BAR);
    } else {
        SpriteGroup_Show(task->sprites, LIST_SPRITE_SCROLL_BAR);
    }
    if (task->count == 0) {
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_CURSOR_LEFT);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_CURSOR_RIGHT);
    } else {
        SpriteGroup_Show(task->sprites, LIST_SPRITE_CURSOR_LEFT);
        SpriteGroup_Show(task->sprites, LIST_SPRITE_CURSOR_RIGHT);
    }
    oldRow = task->row;
    oldTop = task->top;
    oldCursor = task->cursor;
    if (Touch_IsHeld() != 0) {
        x = Touch_GetX();
        y = Touch_GetY();
        touchedRow = Rows_FindAt(gDigimonListTouchRow, VISIBLE_ROWS, x, y);
        if (task->count < VISIBLE_ROWS && touchedRow >= task->count) {
            touchedRow = -1;
        }
        if (Touch_IsPressed() != 0) {
            switch (SpriteGroup_FindAt(task->sprites, -1, x, y)) {
            case LIST_SPRITE_BACK:
                if (!(task->flags & DIGIMON_LIST_OK_BUTTON)) {
                    action |= DO_BACK;
                } else {
                    action |= DO_CHOOSE;
                }
                break;
            case LIST_SPRITE_SORT:
                action |= DO_SORT;
                break;
            case LIST_SPRITE_UP:
                if (task->top > 0 && task->count > 0) {
                    task->top--;
                    task->cursor--;
                    action |= DO_SCROLL;
                }
                break;
            case LIST_SPRITE_DOWN:
                if (task->top < task->count - VISIBLE_ROWS && task->count > 0) {
                    task->top++;
                    task->cursor++;
                    action |= DO_SCROLL;
                }
                break;
            case LIST_SPRITE_NEXT_PAGE:
                action = DO_NEXT_PAGE;
                break;
            case LIST_SPRITE_PREVIOUS_PAGE:
                action = DO_PREVIOUS_PAGE;
                break;
            case -1:
                if (task->cursor == task->top + touchedRow && task->count > 0) {
                    action |= DO_CHOOSE;
                }
                break;
            }
        }
        if (action == 0 && task->count > 0 && touchedRow >= 0) {
            task->cursor = task->top + touchedRow;
            action |= DO_ROW;
        }
        if (action == 0 && task->count > VISIBLE_ROWS && x >= 232 && x <= 248 && y >= 40 && y <= 152) {
            n = task->count - VISIBLE_ROWS;
            step = 96.0f / n;
            newTop = (s32)(y - 48) / step;
            if (newTop < 0) {
                newTop = 0;
            }
            if (newTop > n) {
                newTop = n;
            }
            n = task->cursor - task->top;
            task->top = newTop;
            task->cursor = newTop + n;
            action |= DO_SCROLL;
        }
    } else if (Keys_Pressed() & KEY_A) {
        if (!(task->flags & DIGIMON_LIST_OK_BUTTON)) {
            if (task->count > 0) {
                action |= DO_CHOOSE;
            }
        } else {
            action |= DO_CHOOSE;
        }
    } else if (Keys_Pressed() & KEY_B) {
        if (!(task->flags & DIGIMON_LIST_OK_BUTTON)) {
            action |= DO_BACK;
        }
    } else if (Keys_Pressed() & KEY_X) {
        action |= DO_SORT;
    } else if (Keys_RepeatedUntilEnd(KEY_UP, task->cursor == 0) != 0 && task->count > 0) {
        action |= DO_UP;
    } else if (Keys_RepeatedUntilEnd(KEY_DOWN, task->cursor == task->count - 1) != 0 && task->count > 0) {
        action |= DO_DOWN;
    } else if ((Keys_Repeated() & KEY_LEFT) && task->count > 0) {
        action |= DO_ROWS_UP;
    } else if ((Keys_Repeated() & KEY_RIGHT) && task->count > 0) {
        action |= DO_ROWS_DOWN;
    } else if (Keys_Pressed() & KEY_R) {
        action = DO_NEXT_PAGE;
    } else if (Keys_Pressed() & KEY_L) {
        action = DO_PREVIOUS_PAGE;
    }

    if (task->flags & DIGIMON_LIST_LOOK_ONLY) {
        action &= ~DO_CHOOSE;
    }
    if (task->flags & DIGIMON_LIST_NO_BACK) {
        action &= ~DO_BACK;
    }
    if (task->flags & DIGIMON_LIST_ONE_PAGE) {
        action &= ~DO_OTHER_PAGE;
    }
    if (task->flags & DIGIMON_LIST_NO_SORT) {
        action &= ~DO_SORT;
    }
    if (action & DO_BACK) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->answer = DIGIMON_LIST_BACK;
        return;
    }
    if (action & DO_SORT) {
        SortAnims sortAnims = gDigimonListSortAnims[0];

        task->sort = (task->sort + DIGIMON_LIST_ORDERS + 1) % DIGIMON_LIST_ORDERS;
        SpriteGroup_SetAnim(task->sprites, LIST_SPRITE_SORT, sortAnims.anims[task->sort], ANIM_FOREVER);
        DigimonList_Sort(task->rows, task->count, task->sort);
        DigimonList_Draw(task);
        Sound_PlayEffect(SOUND_SORT);
    } else if (action & DO_CHOOSE) {
        if (DigimonList_CanChoose(task) != 0) {
            Sound_PlayEffect(SOUND_CONFIRM);
            task->answer = DIGIMON_LIST_CHOSEN;
        }
    }

    if (action != 0) {
        if (action & DO_UP) {
            task->cursor = (task->cursor + task->count - 1) % task->count;
        } else if (action & DO_DOWN) {
            task->cursor = (task->cursor + task->count + 1) % task->count;
        } else if (action & DO_ROWS_UP) {
            if (task->count <= VISIBLE_ROWS) {
                if (task->cursor != 0) {
                    task->cursor = 0;
                }
            } else {
                n = task->cursor - task->top;
                if (task->top == 0) {
                    n = 0;
                } else {
                    task->top -= VISIBLE_ROWS;
                    if (task->top < 0) {
                        task->top = 0;
                    }
                }
                task->cursor = task->top + n;
            }
        } else if (action & DO_ROWS_DOWN) {
            if (task->count <= VISIBLE_ROWS) {
                if (task->cursor != task->count - 1) {
                    task->cursor = task->count - 1;
                }
            } else {
                n = task->cursor - task->top;
                if (task->top == task->count - VISIBLE_ROWS) {
                    n = VISIBLE_ROWS - 1;
                } else {
                    task->top += VISIBLE_ROWS;
                    if (task->top >= task->count - VISIBLE_ROWS) {
                        task->top = task->count - VISIBLE_ROWS;
                    }
                }
                task->cursor = task->top + n;
            }
        }

        if (task->cursor < task->top || task->cursor >= task->top + VISIBLE_ROWS) {
            if (task->cursor < task->top) {
                task->top = task->cursor;
            } else if (task->cursor >= task->top + VISIBLE_ROWS) {
                task->top = task->cursor - (VISIBLE_ROWS - 1);
            }
        }
        if (task->cursor < task->top || task->cursor >= task->top + VISIBLE_ROWS) {
            if (task->cursor < task->top) {
                task->row = 0;
            } else if (task->cursor >= task->top + VISIBLE_ROWS) {
                task->row = VISIBLE_ROWS - 1;
            }
        } else {
            task->row = task->cursor - task->top;
        }
        if (oldRow != task->row) {
            SpriteGroup_MoveY(task->sprites, LIST_SPRITE_CURSOR_LEFT, task->row * ROW_HEIGHT + FIRST_ROW_Y, MOVE_HALFWAY);
            SpriteGroup_MoveY(task->sprites, LIST_SPRITE_CURSOR_RIGHT, task->row * ROW_HEIGHT + FIRST_ROW_Y, MOVE_HALFWAY);
        }
        if (oldTop != task->top || (action & DO_SCROLL)) {
            DigimonList_Draw(task);
        }
        if (oldRow != task->row || oldCursor != task->cursor) {
            Sound_PlayEffect(SOUND_CURSOR);
        }
        if (task->count > VISIBLE_ROWS) {
            SpriteGroup_MoveY(task->sprites, LIST_SPRITE_SCROLL_BAR,
                              (s32)(96.0f * task->top / (task->count - VISIBLE_ROWS)) + SCROLL_BAR_Y, MOVE_HALFWAY);
        }
    }

    if (task->top == 0) {
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_UP);
    } else {
        SpriteGroup_Show(task->sprites, LIST_SPRITE_UP);
    }
    if (task->top >= task->count - VISIBLE_ROWS) {
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_DOWN);
    } else {
        SpriteGroup_Show(task->sprites, LIST_SPRITE_DOWN);
    }

    if (action & DO_NEXT_PAGE) {
        task->page = DigimonList_GetNextPage(task->pages, task->page);
        task->count = DigimonList_Fill(task, task->page);
        DigimonList_Sort(task->rows, task->count, task->sort);
        DigimonList_Draw(task);
        task->cursor = 0;
        task->top = 0;
        task->row = 0;
        SpriteGroup_MoveY(task->sprites, LIST_SPRITE_CURSOR_LEFT, task->row * ROW_HEIGHT + FIRST_ROW_Y, MOVE_AT_ONCE);
        SpriteGroup_MoveY(task->sprites, LIST_SPRITE_CURSOR_RIGHT, task->row * ROW_HEIGHT + FIRST_ROW_Y, MOVE_AT_ONCE);
        SpriteGroup_MoveY(task->sprites, LIST_SPRITE_SCROLL_BAR, SCROLL_BAR_Y, MOVE_AT_ONCE);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_CURSOR_LEFT);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_CURSOR_RIGHT);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_SCROLL_BAR);
        DigimonList_Draw(task);
        Sound_PlayEffect(SOUND_TURN_PAGE);
    } else if (action & DO_PREVIOUS_PAGE) {
        task->page = DigimonList_GetPreviousPage(task->pages, task->page);
        task->count = DigimonList_Fill(task, task->page);
        DigimonList_Sort(task->rows, task->count, task->sort);
        DigimonList_Draw(task);
        task->cursor = 0;
        task->top = 0;
        task->row = 0;
        SpriteGroup_MoveY(task->sprites, LIST_SPRITE_CURSOR_LEFT, task->row * ROW_HEIGHT + FIRST_ROW_Y, MOVE_AT_ONCE);
        SpriteGroup_MoveY(task->sprites, LIST_SPRITE_CURSOR_RIGHT, task->row * ROW_HEIGHT + FIRST_ROW_Y, MOVE_AT_ONCE);
        SpriteGroup_MoveY(task->sprites, LIST_SPRITE_SCROLL_BAR, SCROLL_BAR_Y, MOVE_AT_ONCE);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_CURSOR_LEFT);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_CURSOR_RIGHT);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_SCROLL_BAR);
        DigimonList_Draw(task);
        Sound_PlayEffect(SOUND_TURN_PAGE);
    }
    DigimonList_UpdatePanels(task);
}

/* 0x020EA304 the text for the place of a Digimon: "Party", the name of its farm or "DigiBank" */
u16 *DigimonList_GetPlaceName(DigimonData *digimon, SaveFarm *farms)
{
    s32 farm;

    if (digimon == 0) {
        return gDigimonListEmptyText;
    }
    if (Party_Find(digimon->id) != -1) {
        return Text_GetSystemText(TEXT_PARTY);
    }
    farm = Farm_FindIndexByMember(digimon->id, farms);
    if (farm >= 0) {
        return Farm_GetName(&farms[farm]);
    }
    return Text_GetSystemText(TEXT_BANK);
}

/* 0x020EA36C how well a Digimon grows on its farm, in percent for its family; 0 if it is on none. The rates come from the farm
 * of the save data, whatever list farms is. */
u8 DigimonList_GetGrowthRate(DigimonData digimon, SaveFarm *farms, DigimonData *digimonList, SaveItem *goods)
{
    s32 rates[8];
    s32 farm = Farm_FindIndexByMember(digimon.id, farms);

    if (farm < 0) {
        return 0;
    }
    Farm_GetGrowthRates(Farm_Get(farm), digimonList, goods, rates);
    return rates[digimon.family];
}

/* 0x020EA3D0 number for sorting by place: the place in the party, then the farms, then the DigiBank */
u8 DigimonList_GetPlaceOrder(DigimonData digimon, SaveFarm *farms)
{
    s32 place = Party_Find(digimon.id);

    if (place != -1) {
        return place;
    }
    place = Farm_FindIndexByMember(digimon.id, farms);
    if (place >= 0) {
        return place + PLACE_FARM;
    }
    return PLACE_BANK;
}

/* 0x020EA420 does the Digimon with this id belong to the page? */
s32 DigimonList_IsOnPage(s32 id, SaveFarm *farms, u32 page)
{
    switch (page) {
    default:
    case DIGIMON_LIST_ALL:
        return 1;
    case DIGIMON_LIST_PARTY:
        if (Party_Find(id) != -1) {
            return 1;
        }
        break;
    case DIGIMON_LIST_FARM:
        if (Farm_FindIndexByMember(id, farms) == 0) {
            return 1;
        }
        break;
    case DIGIMON_LIST_FARM + 1:
        if (Farm_FindIndexByMember(id, farms) == 1) {
            return 1;
        }
        break;
    case DIGIMON_LIST_FARM + 2:
        if (Farm_FindIndexByMember(id, farms) == 2) {
            return 1;
        }
        break;
    case DIGIMON_LIST_FARM + 3:
        if (Farm_FindIndexByMember(id, farms) == 3) {
            return 1;
        }
        break;
    case DIGIMON_LIST_BANK:
        if (Party_Find(id) == -1 && Farm_FindIndexByMember(id, farms) == -1) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 0x020EA4F8 puts the Digimon of a page into the rows and returns the number of rows. With DIGIMON_LIST_FREE_PLACES a row without Digimon
 * follows for every place that is free: six in the party, as many as the farm can take, always one for the DigiBank. Digimon with the
 * flag DIGIMON_NOT_IN_LIST are left out. */
s32 DigimonList_Fill(DigimonListTask *task, s32 page)
{
    s32 n;
    DigimonListRow *rows;
    DigimonData *digimon;
    s32 i;
    u32 freePlaces;
    u32 farm;

    n = 0;
    rows = task->rows;
    digimon = task->digimon;
    for (i = 0; i < MAX_DIGIMON; i++, digimon++) {
        if (digimon->id != 0 && (Digimon_GetFlags(digimon) & DIGIMON_NOT_IN_LIST) == 0
            && DigimonList_IsOnPage(digimon->id, task->farms, page) != 0) {
            rows[n].digimon = digimon;
            rows[n].growthRate = DigimonList_GetGrowthRate(*digimon, task->farms, task->digimon, task->goods);
            rows[n].place = DigimonList_GetPlaceOrder(*digimon, task->farms);
            n++;
        }
    }
    task->digimonCount = n;
    if ((task->flags & DIGIMON_LIST_FREE_PLACES) == 0) {
        return n;
    }
    freePlaces = 0;
    if (page == DIGIMON_LIST_PARTY) {
        freePlaces = PARTY_PLACES - Party_Count();
    } else if (page == DIGIMON_LIST_BANK) {
        freePlaces = 1;
    } else if ((u16)(page + 0x10000 - DIGIMON_LIST_FARM) <= 3) {     /* one of the farms, tested in u16 */
        farm = freePlaces;
        if (page != DIGIMON_LIST_FARM) {
            if (page == DIGIMON_LIST_FARM + 1) {
                farm = 1;
            } else if (page == DIGIMON_LIST_FARM + 2) {
                farm = 2;
            } else if (page == DIGIMON_LIST_FARM + 3) {
                farm = 3;
            }
        }

        if (task->farms[farm].id != 0) {
            freePlaces = Farm_GetMaxMembers(&task->farms[farm]) - Farm_CountMembers(&task->farms[farm]);
        }
    }
    for (i = 0; i < (s32)freePlaces; i++) {
        rows[n].digimon = 0;
        rows[n].growthRate = 0;
        n++;
    }
    return n;
}

/* 0x020EA6DC sorts the rows. sort: DIGIMON_LIST_BY_... The size of the work memory is what MATH_QSort asks for: (log2 of the
 * number + 1) * 8 */
void DigimonList_Sort(DigimonListRow *rows, s32 count, u32 sort)
{
    s32 bits;
    u32 most;
    u32 size;
    s16 *memory;

    most = SORT_MEMORY_COUNT;
    bits = Log2(most);
    if (bits <= 0) {
        size = 4;
    } else {
        size = (u32)((Log2(most) + 1) * 4) * 2;     /* not * 8: the ROM multiplies in two steps */
    }
    memory = Video_AllocForFrame(size);
    switch (sort) {
    case DIGIMON_LIST_BY_PLACE:
        MATH_QSort(rows, count, sizeof(DigimonListRow), DigimonList_CompareByPlace, memory);
        break;
    case DIGIMON_LIST_BY_LEVEL:
        MATH_QSort(rows, count, sizeof(DigimonListRow), DigimonList_CompareByLevel, memory);
        break;
    case DIGIMON_LIST_BY_FAMILY:
        MATH_QSort(rows, count, sizeof(DigimonListRow), DigimonList_CompareByFamily, memory);
        break;
    case DIGIMON_LIST_BY_NAME:
        MATH_QSort(rows, count, sizeof(DigimonListRow), DigimonList_CompareByName, memory);
        break;
    default:
        break;
    }
}

/* 0x020EA7D8 the name of the page: "All Digimon", "Party", a farm or "DigiBank" */
void DigimonList_DrawTitle(DigimonListTask *task)
{
    u16 *text;

    Window_DrawFrameGraphic(task->titleWindow, task->graphic, gDigimonListTitleFrame, 0, 0);
    switch (task->page) {
    case DIGIMON_LIST_ALL:
        text = Text_GetSystemText(TEXT_ALL_DIGIMON);
        break;
    case DIGIMON_LIST_PARTY:
        text = Text_GetSystemText(TEXT_PARTY);
        break;
    case DIGIMON_LIST_FARM:
        text = Farm_GetName(&task->farms[0]);
        break;
    case DIGIMON_LIST_FARM + 1:
        text = Farm_GetName(&task->farms[1]);
        break;
    case DIGIMON_LIST_FARM + 2:
        text = Farm_GetName(&task->farms[2]);
        break;
    case DIGIMON_LIST_FARM + 3:
        text = Farm_GetName(&task->farms[3]);
        break;
    case DIGIMON_LIST_BANK:
        text = Text_GetSystemText(TEXT_BANK);
        break;
    }
    Window_DrawFrameTextColored(task->titleWindow, 18, 1, 9, 2, text, 0, (u8)task->palette, 3, FONT_00, DRAW_CENTERED);
    Window_Redraw(task->titleWindow);
}

/* 0x020EA920 draws the title, the six visible rows and the count "12/40". A row has the name, the level or the icon of the
 * state, the icons of stage and family, and the place, or on the page of a farm the growth rate: red above 100 percent, cyan
 * below. */
void DigimonList_Draw(DigimonListTask *task)
{
    u16 rateText[8];
    u16 countText[8];
    Box8 name = gDigimonListNameBox;
    Box8 level = gDigimonListLevelBox;
    Box8 place = gDigimonListPlaceBox;
    u16 levelText[4];
    DigimonListRow *row;
    u16 tile = 0;
    u8 window;
    s32 number;
    s32 i;
    s32 top;
    s32 showRates;
    u16 *out;

    DigimonList_DrawTitle(task);
    if (task->page == DIGIMON_LIST_FARM || task->page == DIGIMON_LIST_FARM + 1 || task->page == DIGIMON_LIST_FARM + 2
        || task->page == DIGIMON_LIST_FARM + 3) {
        SpriteGroup_Show(task->sprites, LIST_SPRITE_RATE_TITLE);
        showRates = 1;
    } else {
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_RATE_TITLE);
        showRates = 0;
    }

    window = task->listWindow;
    Window_DrawFrameGraphic(window, task->graphic, gDigimonListFrame, 0, 0);

    for (i = 0; i < VISIBLE_ROWS; i++) {
        SpriteGroup_MoveX(task->sprites, i + LIST_SPRITE_FAMILIES, OFF_SCREEN, MOVE_AT_ONCE);
        SpriteGroup_MoveX(task->sprites, i + LIST_SPRITE_STAGES, OFF_SCREEN, MOVE_AT_ONCE);
        SpriteGroup_MoveX(task->sprites, i + LIST_SPRITE_LEVELS, OFF_SCREEN, MOVE_AT_ONCE);
    }

    top = task->top;
    for (i = 0; i < VISIBLE_ROWS && top + i < task->count; i++) {
        s32 stateAnim;

        number = top + i;
        row = &task->rows[number];
        stateAnim = Digimon_GetStateIconAnim(row->digimon);
        if (row->digimon == 0) {
            Window_DrawFrameTextColored(window, name.x, name.y, name.w, name.h, Text_GetSystemText(TEXT_FREE_PLACE), tile,
                                        (u8)(task->palette + 1), 3, FONT_DG, DRAW_NORMAL);
        } else {
            s32 paletteOffset = 1;

            if (row->digimon == task->marked) {
                paletteOffset = 0;
            }
            Window_DrawFrameTextColored(window, name.x, name.y, name.w, name.h, Digimon_GetNameOrNone(row->digimon), tile,
                                        (u8)(task->palette + paletteOffset), 3, FONT_DG, DRAW_NORMAL);
        }
        tile += name.w * name.h;
        name.y += name.h;

        if (row->digimon != 0 && stateAnim == NO_STATE) {
            out = Text_FromNumber(row->digimon->level, 2, levelText, 0);
            *out = LETTER_END;
            Window_DrawFrameTextColored(window, level.x, (s16)(level.y + 1), level.w, (s16)(level.h - 1), levelText, tile,
                                        (u8)(task->palette + 1), 3, FONT_S2, DRAW_FIXED_WIDTH);
            tile += level.w * level.h;
        }
        level.y += level.h;

        if (row->digimon != 0) {
            if (!showRates) {
                Window_DrawFrameTextColored(window, place.x, place.y, place.w, place.h,
                                            DigimonList_GetPlaceName(row->digimon, task->farms), tile, (u8)task->palette, 3,
                                            FONT_00, DRAW_RIGHT);
            } else {
                s32 color = DRAW_WHITE;
                s32 rate = row->growthRate;

                if (rate > 100) {
                    color = DRAW_RED;
                }
                if (rate < 100) {
                    color = DRAW_CYAN;
                }
                out = Text_FromNumber(rate, 3, rateText, NUMBER_PERCENT);
                *out = LETTER_END;
                Window_DrawFrameTextColored(window, place.x, place.y, place.w, place.h, rateText, tile,
                                            (u8)(task->palette + 1), 3, FONT_00, color | DRAW_RIGHT | DRAW_FIXED_WIDTH);
            }
            tile += place.w * place.h;
        }
        place.y += place.h;

        if (row->digimon != 0) {
            SpriteGroup_SetAnim(task->sprites, i + LIST_SPRITE_STAGES, Stage_GetIconAnim(row->digimon->stage, row->digimon), ANIM_FOREVER);
            SpriteGroup_MoveX(task->sprites, i + LIST_SPRITE_STAGES, ICONS_X, MOVE_AT_ONCE);
            SpriteGroup_SetAnim(task->sprites, i + LIST_SPRITE_FAMILIES, Family_GetIconAnim(row->digimon->family), ANIM_FOREVER);
            SpriteGroup_MoveX(task->sprites, i + LIST_SPRITE_FAMILIES, ICONS_X, MOVE_AT_ONCE);
            SpriteGroup_MoveX(task->sprites, i + LIST_SPRITE_LEVELS, ICONS_X, MOVE_AT_ONCE);
            if (stateAnim != NO_STATE) {
                SpriteGroup_SetAnim(task->sprites, i + LIST_SPRITE_STAGES, stateAnim, ANIM_FOREVER);
                SpriteGroup_MoveX(task->sprites, i + LIST_SPRITE_STAGES, STATE_ICON_X, MOVE_AT_ONCE);
            }
        }
    }

    out = countText;
    switch (task->page) {
    case DIGIMON_LIST_ALL:
        out = Text_FromNumber(task->digimonCount, 2, out, 0);
        out[0] = LETTER_SLASH;
        out[1] = LETTER_SPACE;
        out = Text_FromNumber(MAX_DIGIMON, 2, out + 2, 0);
        *out = LETTER_END;
        break;
    case DIGIMON_LIST_PARTY:
        out = Text_FromNumber(task->digimonCount, 2, out, 0);
        out[0] = LETTER_SLASH;
        out[1] = LETTER_SPACE;
        out = Text_FromNumber(PARTY_PLACES, 2, out + 2, 0);
        *out = LETTER_END;
        break;
    case DIGIMON_LIST_FARM:
        out = Text_FromNumber(task->digimonCount, 2, out, 0);
        out[0] = LETTER_SLASH;
        out[1] = LETTER_SPACE;
        out = Text_FromNumber(Farm_GetMaxMembers(&task->farms[0]), 2, out + 2, 0);
        *out = LETTER_END;
        break;
    case DIGIMON_LIST_FARM + 1:
        out = Text_FromNumber(task->digimonCount, 2, out, 0);
        out[0] = LETTER_SLASH;
        out[1] = LETTER_SPACE;
        out = Text_FromNumber(Farm_GetMaxMembers(&task->farms[1]), 2, out + 2, 0);
        *out = LETTER_END;
        break;
    case DIGIMON_LIST_FARM + 2:
        out = Text_FromNumber(task->digimonCount, 2, out, 0);
        out[0] = LETTER_SLASH;
        out[1] = LETTER_SPACE;
        out = Text_FromNumber(Farm_GetMaxMembers(&task->farms[2]), 2, out + 2, 0);
        *out = LETTER_END;
        break;
    case DIGIMON_LIST_FARM + 3:
        out = Text_FromNumber(task->digimonCount, 2, out, 0);
        out[0] = LETTER_SLASH;
        out[1] = LETTER_SPACE;
        out = Text_FromNumber(Farm_GetMaxMembers(&task->farms[3]), 2, out + 2, 0);
        *out = LETTER_END;
        break;
    case DIGIMON_LIST_BANK:
        out[0] = LETTER_SPACE;
        out[1] = LETTER_END;
        break;
    }
    Window_DrawFrameText(task->countWindow, 0, 0, 6, 2, countText, 0, FONT_S, DRAW_FIXED_WIDTH);
    Window_Redraw(window);
}

/* The four compare functions for MATH_QSort. Free places come last; higher levels come first. */
/* 0x020EB084 place, then level, then name */
s32 DigimonList_CompareByPlace(DigimonListRow *a, DigimonListRow *b)
{
    s32 order;

    if (a->digimon == 0 && b->digimon == 0) {
        return 0;
    }
    if (a->digimon == 0) {
        return 1;
    }
    if (b->digimon == 0) {
        return -1;
    }
    if (a->place < b->place) {
        return -1;
    }
    if (a->place > b->place) {
        return 1;
    }
    if (a->digimon->level > b->digimon->level) {
        return -1;
    }
    if (a->digimon->level < b->digimon->level) {
        return 1;
    }
    order = Text_Compare(Digimon_GetNameOrNone(a->digimon), Digimon_GetNameOrNone(b->digimon));
    if (order != 0) {
        return order;
    }
    return 0;
}

/* 0x020EB120 level, then place, then name */
s32 DigimonList_CompareByLevel(DigimonListRow *a, DigimonListRow *b)
{
    s32 order;

    if (a->digimon == 0 && b->digimon == 0) {
        return 0;
    }
    if (a->digimon == 0) {
        return 1;
    }
    if (b->digimon == 0) {
        return -1;
    }
    if (a->digimon->level > b->digimon->level) {
        return -1;
    }
    if (a->digimon->level < b->digimon->level) {
        return 1;
    }
    if (a->place < b->place) {
        return -1;
    }
    if (a->place > b->place) {
        return 1;
    }
    order = Text_Compare(Digimon_GetNameOrNone(a->digimon), Digimon_GetNameOrNone(b->digimon));
    if (order != 0) {
        return order;
    }
    return 0;
}

/* 0x020EB1BC family, then level, then place */
s32 DigimonList_CompareByFamily(DigimonListRow *a, DigimonListRow *b)
{
    DigimonData *digimonA = a->digimon;
    DigimonData *digimonB;
    if (digimonA == 0 && b->digimon == 0) {
        return 0;
    }
    if (digimonA == 0) {
        return 1;
    }
    digimonB = b->digimon;
    if (digimonB == 0) {
        return -1;
    }
    if (digimonA->family < digimonB->family) {
        return -1;
    }
    if (digimonA->family > digimonB->family) {
        return 1;
    }
    if (digimonA->level > digimonB->level) {
        return -1;
    }
    if (digimonA->level < digimonB->level) {
        return 1;
    }
    if (a->place < b->place) {
        return -1;
    }
    if (a->place > b->place) {
        return 1;
    }
    return 0;
}

/* 0x020EB24C name, then place, then level */
s32 DigimonList_CompareByName(DigimonListRow *a, DigimonListRow *b)
{
    s32 order;

    if (a->digimon == 0 && b->digimon == 0) {
        return 0;
    }
    if (a->digimon == 0) {
        return 1;
    }
    if (b->digimon == 0) {
        return -1;
    }
    order = Text_Compare(Digimon_GetNameOrNone(a->digimon), Digimon_GetNameOrNone(b->digimon));
    if (order != 0) {
        return order;
    }
    if (a->place < b->place) {
        return -1;
    }
    if (a->place > b->place) {
        return 1;
    }
    if (a->digimon->level > b->digimon->level) {
        return -1;
    }
    if (a->digimon->level < b->digimon->level) {
        return 1;
    }
    return 0;
}

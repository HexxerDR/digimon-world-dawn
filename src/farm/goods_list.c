/* ov06 0x02290DCC-0x02292DC4, 21 functions. Tables at 0x02297E80-0x02297EB8 and 0x02298834, variable at 0x02298B48.
 * GoodsList_: the list of all farm goods that the player owns, up to 50, on the sub screen: scrolling, three orders, and for a farm a
 * menu with Set, Remove, Destroy and Back, with questions and with the space that the farm would have then.
 *
 * It only asks; FarmGoodsScreen_ (farm_goods_screen.c) changes the farm. BoardList_ (farm_boards.c) is nearly the same list for the
 * boards. */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/nitro_sdk.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* GoodsListTask.state */
enum {
    LIST_CHOOSE = 0,
    LIST_OPEN_MENU = 1,
    LIST_MENU_OPENING = 2,
    LIST_MENU = 3,
    LIST_ANSWER = 4,
    LIST_ASK_AGAIN = 5,                 /* before the goods are destroyed */
    LIST_SECOND_ANSWER = 6,
    LIST_TELL = 7,                      /* what was done */
    LIST_BACK_TO_CHOOSE = 8,
    LIST_TOLD = 9,
    LIST_EMPTY = 10,
    LIST_EMPTY_TOLD = 11,
    LIST_OVER = 12
};

/* what the player does in GoodsList_Task; bits */
enum {
    ACT_CONFIRM = 1,
    ACT_CANCEL = 2,
    ACT_SORT = 4,
    ACT_UP = 8,
    ACT_DOWN = 0x10,
    ACT_PAGE_UP = 0x20,
    ACT_PAGE_DOWN = 0x40,
    ACT_SORTED = 0x80,
    ACT_TOUCHED_ROW = 0x100,
    ACT_SCROLLED = 0x200
};

/* rows of the menu */
enum {
    MENU_SET = 0,
    MENU_REMOVE = 1,
    MENU_DESTROY = 2,
    MENU_BACK = 3,
    MENU_ROWS = 4
};

/* sprites, places of sGoodsListSprites */
enum {
    LIST_TITLE = 0,                     /* as in the list of the boards */
    LIST_BUTTON_BACK = 1,
    LIST_BUTTON_SORT = 2,               /* its animation shows the order */
    LIST_MARK_LEFT = 3,                 /* at the chosen row */
    LIST_MARK_RIGHT = 4,
    LIST_ARROW_UP = 5,
    LIST_ARROW_DOWN = 6,
    LIST_SCROLL_KNOB = 7,
    LIST_ROW_ICONS = 8,                 /* 8 to 13; animation 1 = on a farm */
    LIST_MENU_MARK_LEFT = 14,
    LIST_MENU_MARK_RIGHT = 15,
    LIST_SPACE_FITS = 16,               /* beside the space: there is enough */
    LIST_SPACE_TOO_MUCH = 17,
    LIST_SPRITES = 18
};

/* GoodsList_DrawSpace, GoodsListTask.spaceState */
enum {
    SPACE_NOT_NEEDED = 0,               /* the goods are not set but removed or destroyed */
    SPACE_FITS = 1,
    SPACE_TOO_MUCH = 2
};

/* where the goods stand, in GoodsList_DrawSpace */
enum {
    ON_OTHER_FARM = 0,
    ON_NO_FARM = 1,
    ON_THIS_FARM = 2
};

enum {
    TASK_PRIORITY = 0x110,

    ROWS = 6,                           /* rows on the screen */
    ROW_HEIGHT = 16,                    /* pixels */
    FIRST_ROW_Y = 40,
    SCROLL_KNOB_Y = 32,
    ROW_ICON_X = 24,

    MENU_X = 22,                        /* the menu window in tiles, */
    MENU_Y = 6,
    MENU_HIDDEN_X = 38,                 /* and right of the screen */
    SPACE_X = 14,                       /* the window with the space, */
    SPACE_Y = 19,
    SPACE_HIDDEN_Y = 27,                /* and below the screen */
    FIRST_MENU_ROW_Y = 56,              /* pixels, for the marks */
    SPACE_SIGN_Y = 150,
    SPACE_SIGN_HIDDEN_Y = 214,

    /* system texts; insert 0 = name of the goods */
    TEXT_ASK_SET = 0x147,
    TEXT_ASK_REMOVE = 0x148,
    TEXT_ASK_DESTROY = 0x149,
    TEXT_ASK_DESTROY_AGAIN = 0x14a,
    TEXT_SET_DONE = 0x14b,
    TEXT_REMOVE_DONE = 0x14c,
    TEXT_DESTROY_DONE = 0x14d,
    TEXT_NO_SPACE = 0x14e,
    TEXT_NO_GOODS = 0x14f,
    TEXT_CAPACITY = 0x150,

    GRAPHIC_LIST = 0x99,
    GRAPHIC_MENU = 0x9f,                /* for the menu and the window with the space */
    IMAGE_TITLE = 0xf1,
    IMAGE_SORT = 0x176,
    IMAGE_ARROW = 0x161,
    IMAGE_GOODS = 0xf9,
    IMAGE_SPACE_FITS = 0x228,
    IMAGE_SPACE_TOO_MUCH = 0x229
};

/* ---- types ---- */

/* One entry of the list; there are SAVE_GOODS_COUNT of them */
typedef struct {
    s32 id;                             /* SaveItem.id, 0 = no entry */
    u16 kind;                           /* 0x04 */
    u8 pad6[2];
    u16 *name;                          /* 0x08 */
    s32 space;                          /* 0x0c: what the goods take on a farm */
    void *farm;                         /* 0x10: SaveFarm on which they stand, 0 = none */
    u16 color;                          /* 0x14: DRAW_WHITE, or DRAW_GREY if they stand on another farm and cannot be chosen */
    s8 farmNumber;                      /* 0x16: number of this farm, -1 */
    s8 ownFarmNumber;                   /* 0x17: number of the farm that the list is for, the same in all entries */
} GoodsEntry;

/* The task */
typedef struct {
    u8 pad0[0x10];
    void *onEnd;                        /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 state;                          /* 0x1c: LIST_CHOOSE... */
    s32 result;                         /* 0x20: GOODS_LIST_... */
    s32 active;                         /* 0x24: always 1, else the list would stand still */
    u8 pad28[4];
    s32 unused2c;                       /* 0x2c: only set to 0 */
    void *farm;                         /* 0x30: SaveFarm, 0 = the goods can only be looked at */
    u8 textLayer;                       /* 0x34 */
    u8 frameLayer;
    s8 listGraphic;                     /* 0x36 */
    u8 listWindow;
    s8 menuGraphic;                     /* 0x38 */
    u8 menuWindow;
    u8 spaceWindow;
    u8 pad3b;
    s32 sprites;                        /* 0x3c: sprite group */
    s32 order;                          /* 0x40: GOODS_BY_... */
    s16 cursor;                         /* 0x44: chosen entry */
    s16 top;                            /* 0x46: entry in the first row */
    s16 row;                            /* 0x48: row of the cursor */
    u8 pad4a[2];
    GoodsEntry *entries;                /* 0x4c */
    s32 count;                          /* 0x50 */
    s32 forbiddenRows;                  /* 0x54: one bit for each row of the menu */
    s32 menuRow;                        /* 0x58 */
    s32 spaceState;                     /* 0x5c: SPACE_... */
    u16 doneText;                       /* 0x60: TEXT_SET_DONE... */
} GoodsListTask;

typedef struct {
    u16 texts[MENU_ROWS];
} MenuTexts;

/* ---- tables and variable ---- */

/* The compiler sorts the constant ones by size; among equal sizes this order gives the ROM's, it is not proven to be the
 * original's. */

/* 0x02297E88 the first of the six list rows on the touch screen */
const Box8 sGoodsRowTouch = { 3, 5, 24, 2 };

/* 0x02297E8C first row: name of the farm */
const Box8 sGoodsFarmBox = { 17, 5, 10, 2 };

/* 0x02297EA8 the rows in the picture of the list */
const Rect16 sGoodsRowsRect = { 5, 5, 27, 12 };

/* 0x02297E84 first row of the menu */
const Box8 sGoodsMenuBox = { 2, 1, 3, 2 };

/* 0x02297E94 first row: name of the goods */
const Box8 sGoodsNameBox = { 5, 5, 8, 2 };

/* 0x02297E90 first row: size */
const Box8 sGoodsSizeBox = { 13, 5, 4, 2 };

/* 0x02297EA0 the menu in its picture */
const Rect16 sGoodsMenuRect = { 0, 8, 7, 10 };

/* 0x02297E80 the first of the four menu rows on the touch screen */
const Box8 sGoodsMenuTouch = { 23, 7, 5, 2 };

/* 0x02297E98 system texts: Set, Rmve, Destroy, Back */
const MenuTexts sGoodsMenuTexts = { { 323, 324, 325, 326 } };

/* 0x02297EB0 the place of the numbers in the picture of the space */
const Rect16 sGoodsSpaceRect = { 10, 2, 5, 2 };

/* 0x02298834 */
SpriteEntry sGoodsListSprites[LIST_SPRITES] = {
    { IMAGE_TITLE, 128, 96, 3, 0, 0, 1, 1, ANIM_FOREVER, 0 },
    { IMAGE_BACK, 8, 192, 4, 0, 0, 1, 0, 1, 0 },
    { IMAGE_SORT, 28, 144, 4, 0, 0, 1, 0, 1, 0 },
    { IMAGE_MARK, 24, 40, 4, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { IMAGE_MARK, 216, 40, 4, 0, 0, 1, 2, ANIM_FOREVER, 0 },
    { IMAGE_ARROW, 120, 32, 4, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { IMAGE_ARROW, 120, 136, 4, 0, 0, 1, 1, ANIM_FOREVER, 0 },
    { IMAGE_SCROLL_KNOB, 232, 32, 4, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { IMAGE_GOODS, 24, 40, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_GOODS, 24, 56, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_GOODS, 24, 72, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_GOODS, 24, 88, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_GOODS, 24, 104, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_GOODS, 24, 120, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_MARK, 188, OFF_SCREEN, 4, 0, 0, 0, 0, ANIM_FOREVER, 0 },
    { IMAGE_MARK, 220, OFF_SCREEN, 4, 0, 0, 0, 2, ANIM_FOREVER, 0 },
    { IMAGE_SPACE_FITS, 208, 214, 5, 0, 0, 0, 0, ANIM_FOREVER, 0 },
    { IMAGE_SPACE_TOO_MUCH, 208, 214, 5, 0, 0, 0, 0, ANIM_FOREVER, 0 }
};

/* 0x02298B48 id of the task, 0 = no list */
s32 sGoodsListTaskId;

/* ---- functions of this file (the others stand in the shared headers) ---- */

GoodsListTask *GoodsList_GetTask(void);
void GoodsList_Init(GoodsListTask *task);
void GoodsList_End(void);
s8 GoodsList_GetFarmNumber(SaveFarm *farm);
void GoodsList_Fill(GoodsListTask *task);
void GoodsList_Free(GoodsListTask *task);
void GoodsList_Sort(GoodsListTask *task, s32 order);
void GoodsList_Draw(GoodsListTask *task);
s32 GoodsList_DrawMenu(GoodsListTask *task, u32 forbiddenRows);
s32 GoodsList_DrawSpace(GoodsListTask *task);
s32 GoodsList_CompareByFarm(GoodsEntry *a, GoodsEntry *b);
s32 GoodsList_CompareBySize(GoodsEntry *a, GoodsEntry *b);
s32 GoodsList_CompareByName(GoodsEntry *a, GoodsEntry *b);

/* ---- functions ---- */

static inline int IsSame(void *a, void *b)
{
    return a == b;
}

/* The SDK's integer logarithm, used by its macro for the work space of its sort */
static inline s32 ilog2(s32 x)
{
    s32 r;

    asm { clz x, x }
    r = 31 - x;
    return r;
}

/* 0x02290DCC the task, 0 if there is none */
GoodsListTask *GoodsList_GetTask(void)
{
    if (sGoodsListTaskId != 0) {
        return Task_GetById(sGoodsListTaskId);
    }
    return 0;
}

/* 0x02290DF0 opens the list. farm: SaveFarm, or 0 to look only; order: GOODS_BY_...; lastGoodsId: the goods that were chosen before;
 * nobody reads it, the cursor starts at the top */
void GoodsList_Open(void *farm, s32 order, s32 lastGoodsId)
{
    GoodsListTask *task = Task_Create(GoodsList_Task, TASK_PRIORITY);

    task->onEnd = GoodsList_End;
    task->farm = farm;
    task->result = GOODS_LIST_WAITING;
    task->active = 1;
    Window_GetLayersMain(&task->textLayer, &task->frameLayer);
    task->unused2c = 0;
    task->listGraphic = -1;
    task->listWindow = NO_WINDOW;
    task->menuGraphic = -1;
    task->menuWindow = NO_WINDOW;
    task->spaceWindow = NO_WINDOW;
    task->entries = 0;
    task->count = 0;
    task->sprites = -1;
    task->order = order;
    if (order >= GOODS_BY_NAME) {
        task->order = GOODS_BY_NAME;
    } else if (order <= GOODS_BY_FARM) {
        task->order = GOODS_BY_FARM;
    }
    GoodsList_Init(task);
    sGoodsListTaskId = Task_GetId(task);
}

/* 0x02290EA8 closes the list */
void GoodsList_Close(void)
{
    if (sGoodsListTaskId != 0) {
        Task_EndById(sGoodsListTaskId);
    }
}

/* 0x02290EC8 1 when the list is gone */
s32 GoodsList_IsClosed(void)
{
    return sGoodsListTaskId == 0;
}

/* 0x02290EE4 GOODS_LIST_... */
s32 GoodsList_GetResult(void)
{
    return GoodsList_GetTask()->result;
}

/* 0x02290EF4 kind of the goods under the cursor, -1 = the list is empty */
s32 GoodsList_GetKind(void)
{
    GoodsListTask *task = GoodsList_GetTask();

    if (task->entries == 0) {
        return -1;
    }
    if (task->count == 0) {
        return -1;
    }
    return task->entries[task->cursor].kind;
}

/* 0x02290F30 SaveItem.id of the goods under the cursor, 0 = none */
s32 GoodsList_GetGoodsId(void)
{
    GoodsListTask *task = GoodsList_GetTask();

    if (task->entries == 0) {
        return 0;
    }
    return task->entries[task->cursor].id;
}

/* 0x02290F5C GOODS_BY_..., for the next time the list is opened */
s32 GoodsList_GetOrder(void)
{
    return GoodsList_GetTask()->order;
}

/* 0x02290F6C opens the list and, outside the screen, the windows of the menu and of the space; an empty list gets no marks and arrows */
void GoodsList_Init(GoodsListTask *task)
{
    WindowDesc listDesc;
    WindowDesc menuDesc;
    WindowDesc spaceDesc;

    task->state = LIST_CHOOSE;
    task->cursor = 0;
    task->top = 0;
    task->row = 0;
    task->listGraphic = WindowGraphic_LoadSub(GRAPHIC_LIST, -1, 8);
    listDesc.flags = WINDOW_SUB | WINDOW_NO_TEXT;
    listDesc.x = 0;
    listDesc.y = 0;
    listDesc.graphic = task->listGraphic;
    listDesc.graphicX = 0;
    listDesc.graphicY = 0;
    listDesc.width = SCREEN_TILES_X;
    listDesc.height = SCREEN_TILES_Y;
    listDesc.textFill = 0;
    listDesc.frameFill = 0;
    listDesc.textTiles = NO_TILES;
    listDesc.frameTiles = 264;
    listDesc.objTiles = NO_TILES;
    listDesc.callback = 0;
    task->listWindow = Window_Open(&listDesc);
    task->menuGraphic = WindowGraphic_LoadTextLayerSub(GRAPHIC_MENU, -1, 11);
    menuDesc.flags = WINDOW_SUB | WINDOW_NO_FRAME | WINDOW_GRAPHIC_AS_TEXT;
    menuDesc.x = MENU_HIDDEN_X;
    menuDesc.y = MENU_Y;
    menuDesc.graphic = task->menuGraphic;
    menuDesc.graphicX = 0;
    menuDesc.graphicY = 8;
    menuDesc.width = 7;
    menuDesc.height = 10;
    menuDesc.textFill = 0;
    menuDesc.frameFill = 0;
    menuDesc.textTiles = 64;
    menuDesc.frameTiles = NO_TILES;
    menuDesc.objTiles = NO_TILES;
    menuDesc.callback = 0;
    task->menuWindow = Window_Open(&menuDesc);
    spaceDesc.flags = WINDOW_SUB | WINDOW_NO_FRAME | WINDOW_GRAPHIC_AS_TEXT;
    spaceDesc.x = SPACE_X;
    spaceDesc.y = SPACE_HIDDEN_Y;
    spaceDesc.graphic = task->menuGraphic;
    spaceDesc.graphicX = 0;
    spaceDesc.graphicY = 0;
    spaceDesc.width = 17;
    spaceDesc.height = 6;
    spaceDesc.textFill = 0;
    spaceDesc.frameFill = 0;
    spaceDesc.textTiles = 16;
    spaceDesc.frameTiles = NO_TILES;
    spaceDesc.objTiles = NO_TILES;
    spaceDesc.callback = 0;
    task->spaceWindow = Window_Open(&spaceDesc);
    task->sprites = SpriteGroup_Create(sGoodsListSprites, LIST_SPRITES, 0, GROUP_SCREEN_SUB);
    GoodsList_Fill(task);
    GoodsList_Sort(task, task->order);
    GoodsList_Draw(task);
    SpriteGroup_SetAnim(task->sprites, LIST_BUTTON_SORT, task->order, 1);
    if (task->count == 0) {
        SpriteGroup_MoveX(task->sprites, LIST_MARK_LEFT, OFF_SCREEN, MOVE_AT_ONCE);
        SpriteGroup_MoveX(task->sprites, LIST_MARK_RIGHT, OFF_SCREEN, MOVE_AT_ONCE);
        SpriteGroup_MoveX(task->sprites, LIST_ARROW_UP, OFF_SCREEN, MOVE_AT_ONCE);
        SpriteGroup_MoveX(task->sprites, LIST_ARROW_DOWN, OFF_SCREEN, MOVE_AT_ONCE);
    }
}

/* 0x022911A4 runs when the task ends */
void GoodsList_End(void)
{
    GoodsListTask *task = Task_GetCurrent();

    if (task->sprites >= 0) {
        SpriteGroup_Delete(task->sprites);
    }
    if (task->listWindow != NO_WINDOW) {
        Window_Close(task->listWindow);
        task->listWindow = NO_WINDOW;
    }
    if (task->listGraphic >= 0) {
        WindowGraphic_Release(task->listGraphic);
        task->listGraphic = -1;
    }
    if (task->menuWindow != NO_WINDOW) {
        Window_Close(task->menuWindow);
        task->menuWindow = NO_WINDOW;
    }
    if (task->spaceWindow != NO_WINDOW) {
        Window_Close(task->spaceWindow);
        task->spaceWindow = NO_WINDOW;
    }
    if (task->menuGraphic >= 0) {
        WindowGraphic_Release(task->menuGraphic);
        task->menuGraphic = -1;
    }
    Background_FillSub(task->textLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillSub(task->frameLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    GoodsList_Free(task);
    sGoodsListTaskId = 0;
}

/* 0x02291294 the list: keys and pen, scrolling, order; for the chosen goods the menu, its questions and the message at the end. The
 * scroll bar at the right edge can be dragged */
void GoodsList_Task(void)
{
    GoodsListTask *task;
    s32 action;                         /* ACT_... */
    s32 offset;                         /* row of the cursor while the page changes */
    float step;                         /* pixels on the scroll bar for one row */
    s32 answer;
    s16 newTop;
    s16 oldRow;
    s16 oldTop;
    s16 oldCursor;
    s32 oldMenuRow;
    s32 touchedRow;
    s32 question;                       /* TEXT_ASK_... */
    u32 y;
    u32 x;

    task = GoodsList_GetTask();
    action = 0;
    task->result = GOODS_LIST_WAITING;
    if (task->active != 1) {
        return;
    }
    if (task->count <= ROWS) {
        SpriteGroup_Hide(task->sprites, LIST_SCROLL_KNOB);
    } else {
        SpriteGroup_Show(task->sprites, LIST_SCROLL_KNOB);
    }

    switch (task->state) {
    case LIST_CHOOSE:
        if (task->count == 0) {
            task->state = LIST_EMPTY;
            return;
        }
        oldRow = task->row;
        oldTop = task->top;
        oldCursor = task->cursor;
        if (Touch_IsHeld() != 0) {
            x = Touch_GetX();
            y = Touch_GetY();
            touchedRow = Rows_FindAt(sGoodsRowTouch, ROWS, x, y);
            if (task->count < ROWS && touchedRow >= task->count) {
                touchedRow = -1;
            }
            if (Touch_IsPressed() != 0) {
                switch (SpriteGroup_FindAt(task->sprites, -1, x, y)) {
                case LIST_BUTTON_BACK:
                    action |= ACT_CANCEL;
                    break;
                case LIST_BUTTON_SORT:
                    action |= ACT_SORT;
                    break;
                case LIST_ARROW_UP:
                    if (task->top > 0) {
                        task->top--;
                        action |= ACT_SCROLLED;
                        task->cursor--;
                    }
                    break;
                case LIST_ARROW_DOWN:
                    if (task->top < task->count - ROWS) {
                        task->top++;
                        action |= ACT_SCROLLED;
                        task->cursor++;
                    }
                    break;
                case -1:
                    if (task->cursor == task->top + touchedRow) {
                        action |= ACT_CONFIRM;
                    }
                    break;
                }
            }
            if (action == 0 && touchedRow >= 0) {
                action |= ACT_TOUCHED_ROW;
                task->cursor = task->top + touchedRow;
            }
            if (action == 0 && task->count > ROWS && x >= 232 && x <= 248 && y >= 32 && y <= 144) {
                step = 96.0f / (task->count - ROWS);
                newTop = (s32)((s32)(y - 40) / step);
                if (newTop < 0) {
                    newTop = 0;
                }
                if (newTop > task->count - ROWS) {
                    newTop = task->count - ROWS;
                }
                action |= ACT_SCROLLED;
                offset = task->cursor - task->top;
                task->top = newTop;
                task->cursor = newTop + offset;
            }
        } else if (Keys_Pressed() & KEY_A) {
            action |= ACT_CONFIRM;
        } else if (Keys_Pressed() & KEY_B) {
            action |= ACT_CANCEL;
        } else if (Keys_Pressed() & KEY_X) {
            action |= ACT_SORT;
        } else if (Keys_RepeatedUntilEnd(KEY_UP, task->cursor == 0)) {
            action |= ACT_UP;
        } else if (Keys_RepeatedUntilEnd(KEY_DOWN, task->cursor == task->count - 1)) {
            action |= ACT_DOWN;
        } else if (Keys_Repeated() & KEY_LEFT) {
            action |= ACT_PAGE_UP;
        } else if (Keys_Repeated() & KEY_RIGHT) {
            action |= ACT_PAGE_DOWN;
        }

        if (task->farm == 0) {
            action &= ~ACT_CONFIRM;
        }
        if (action & ACT_CANCEL) {
            Sound_PlayEffect(SOUND_CANCEL);
            task->result = GOODS_LIST_BACK;
            return;
        }
        if (action & ACT_SORT) {
            task->order = (task->order + 1) % GOODS_ORDERS;
            if (task->entries != 0 && task->count > 1) {
                GoodsList_Sort(task, task->order);
                GoodsList_Draw(task);
                action |= ACT_SORTED;
                SpriteGroup_SetAnim(task->sprites, LIST_BUTTON_SORT, task->order, 1);
                Sound_PlayEffect(SOUND_SORT);
            }
        } else if (action & ACT_CONFIRM) {
            if (task->entries[task->cursor].color == DRAW_WHITE) {
                Sound_PlayEffect(SOUND_CONFIRM);
                SpriteGroup_SetAnim(task->sprites, LIST_MARK_LEFT, 1, 1);
                SpriteGroup_SetAnim(task->sprites, LIST_MARK_RIGHT, 3, 1);
                SpriteGroup_Hide(task->sprites, LIST_BUTTON_BACK);
                SpriteGroup_Hide(task->sprites, LIST_BUTTON_SORT);
                task->state = LIST_OPEN_MENU;
                return;
            }
            Sound_PlayEffect(SOUND_ERROR);
        }

        if (action != 0) {
            if (action & ACT_UP) {
                task->cursor = (task->cursor + task->count - 1) % task->count;
            } else if (action & ACT_DOWN) {
                task->cursor = (task->cursor + task->count + 1) % task->count;
            } else if (action & ACT_PAGE_UP) {
                if (task->count <= ROWS) {
                    if (task->cursor != 0) {
                        task->cursor = 0;
                    }
                } else {
                    offset = task->cursor - task->top;
                    if (task->top == 0) {
                        offset = 0;
                    } else {
                        task->top -= ROWS;
                        if (task->top < 0) {
                            task->top = 0;
                        }
                    }
                    task->cursor = task->top + offset;
                }
            } else if (action & ACT_PAGE_DOWN) {
                if (task->count <= ROWS) {
                    if (task->cursor != task->count - 1) {
                        task->cursor = task->count - 1;
                    }
                } else {
                    offset = task->cursor - task->top;
                    if (task->top == task->count - ROWS) {
                        offset = ROWS - 1;
                    } else {
                        task->top += ROWS;
                        if (task->top >= task->count - ROWS) {
                            task->top = task->count - ROWS;
                        }
                    }
                    task->cursor = task->top + offset;
                }
            }

            if (task->cursor < task->top || task->cursor >= task->top + ROWS) {
                if (task->cursor < task->top) {
                    task->top = task->cursor;
                } else if (task->cursor >= task->top + ROWS) {
                    task->top = task->cursor - (ROWS - 1);
                }
            }

            if (task->cursor < task->top || task->cursor >= task->top + ROWS) {
                if (task->cursor < task->top) {
                    task->row = 0;
                } else if (task->cursor >= task->top + ROWS) {
                    task->row = ROWS - 1;
                }
            } else {
                task->row = task->cursor - task->top;
            }

            if (oldRow != task->row) {
                SpriteGroup_MoveY(task->sprites, LIST_MARK_LEFT, task->row * ROW_HEIGHT + FIRST_ROW_Y, MOVE_HALFWAY);
                SpriteGroup_MoveY(task->sprites, LIST_MARK_RIGHT, task->row * ROW_HEIGHT + FIRST_ROW_Y, MOVE_HALFWAY);
            }
            if (oldTop != task->top || (action & ACT_SCROLLED)) {
                GoodsList_Draw(task);
            }
            if (oldRow != task->row || oldCursor != task->cursor) {
                Sound_PlayEffect(SOUND_CURSOR);
            }
            if (task->count > ROWS) {
                SpriteGroup_MoveY(task->sprites, LIST_SCROLL_KNOB,
                                  (s32)(96.0f * task->top / (task->count - ROWS)) + SCROLL_KNOB_Y, MOVE_HALFWAY);
            }
        }

        if (task->top == 0) {
            SpriteGroup_Hide(task->sprites, LIST_ARROW_UP);
        } else {
            SpriteGroup_Show(task->sprites, LIST_ARROW_UP);
        }
        if (task->top >= task->count - ROWS) {
            SpriteGroup_Hide(task->sprites, LIST_ARROW_DOWN);
        } else {
            SpriteGroup_Show(task->sprites, LIST_ARROW_DOWN);
        }
        break;

    case LIST_OPEN_MENU:
        task->forbiddenRows = 0;
        if (task->farm == 0) {
            task->forbiddenRows = 1 << MENU_SET | 1 << MENU_REMOVE;
        } else if (task->entries[task->cursor].farm == 0) {
            task->forbiddenRows = 1 << MENU_REMOVE;
        } else {
            task->forbiddenRows = 1 << MENU_SET | 1 << MENU_DESTROY;
        }
        task->menuRow = GoodsList_DrawMenu(task, task->forbiddenRows);
        task->spaceState = GoodsList_DrawSpace(task);
        Window_SlideTo(task->menuWindow, MENU_X, MENU_Y, 4, 4);
        if (task->farm != 0) {
            Window_SlideTo(task->spaceWindow, SPACE_X, SPACE_Y, 2, 2);
        }
        task->state = LIST_MENU_OPENING;
        break;

    case LIST_MENU_OPENING:
        if (Window_IsMoving(task->menuWindow) == 1 || Window_IsMoving(task->spaceWindow) == 1) {
            return;
        }
        SpriteGroup_MoveX(task->sprites, LIST_MENU_MARK_LEFT, 188, MOVE_AT_ONCE);
        SpriteGroup_MoveX(task->sprites, LIST_MENU_MARK_RIGHT, 220, MOVE_AT_ONCE);
        SpriteGroup_MoveY(task->sprites, LIST_MENU_MARK_LEFT, task->menuRow * ROW_HEIGHT + FIRST_MENU_ROW_Y, MOVE_AT_ONCE);
        SpriteGroup_MoveY(task->sprites, LIST_MENU_MARK_RIGHT, task->menuRow * ROW_HEIGHT + FIRST_MENU_ROW_Y, MOVE_AT_ONCE);
        SpriteGroup_MoveY(task->sprites, LIST_SPACE_FITS,
                          task->spaceState == SPACE_FITS ? SPACE_SIGN_Y : SPACE_SIGN_HIDDEN_Y, MOVE_AT_ONCE);
        SpriteGroup_MoveY(task->sprites, LIST_SPACE_TOO_MUCH,
                          task->spaceState == SPACE_TOO_MUCH ? SPACE_SIGN_Y : SPACE_SIGN_HIDDEN_Y, MOVE_AT_ONCE);
        task->state = LIST_MENU;
        break;

    case LIST_MENU:
        oldMenuRow = task->menuRow;
        if (Touch_IsHeld() != 0) {
            x = Touch_GetX();
            y = Touch_GetY();
            touchedRow = Rows_FindAt(sGoodsMenuTouch, MENU_ROWS, x, y);
            if (Touch_IsPressed() != 0 && touchedRow == task->menuRow) {
                action |= ACT_CONFIRM;
            }
            if (action == 0 && touchedRow >= 0) {
                task->menuRow = touchedRow;
                action |= ACT_TOUCHED_ROW;
            }
        } else if (Keys_RepeatedUntilEnd(KEY_UP, task->menuRow == 0)) {
            task->menuRow = (task->menuRow + MENU_ROWS - 1) % MENU_ROWS;
            action |= ACT_TOUCHED_ROW;
        } else if (Keys_RepeatedUntilEnd(KEY_DOWN, task->menuRow == MENU_ROWS - 1)) {
            task->menuRow = (task->menuRow + MENU_ROWS + 1) % MENU_ROWS;
            action |= ACT_TOUCHED_ROW;
        } else if (Keys_Pressed() & KEY_B) {
            action |= ACT_CANCEL;
        } else if (Keys_Pressed() & KEY_A) {
            action |= ACT_CONFIRM;
        }
        if ((action & ACT_CONFIRM) && (task->forbiddenRows & (1 << task->menuRow))) {
            action &= ~ACT_CONFIRM;
        }
        if (action & (ACT_CONFIRM | ACT_CANCEL)) {
            SpriteGroup_MoveY(task->sprites, LIST_MENU_MARK_LEFT, OFF_SCREEN, MOVE_AT_ONCE);
            SpriteGroup_MoveY(task->sprites, LIST_MENU_MARK_RIGHT, OFF_SCREEN, MOVE_AT_ONCE);
            Window_MoveTo(task->menuWindow, MENU_HIDDEN_X, MENU_Y);
            Window_MoveTo(task->spaceWindow, SPACE_X, SPACE_HIDDEN_Y);
            SpriteGroup_MoveY(task->sprites, LIST_SPACE_FITS, SPACE_SIGN_HIDDEN_Y, MOVE_AT_ONCE);
            SpriteGroup_MoveY(task->sprites, LIST_SPACE_TOO_MUCH, SPACE_SIGN_HIDDEN_Y, MOVE_AT_ONCE);
            Sound_PlayEffect(SOUND_CANCEL);
        }
        if (action & ACT_TOUCHED_ROW) {
            SpriteGroup_MoveY(task->sprites, LIST_MENU_MARK_LEFT, task->menuRow * ROW_HEIGHT + FIRST_MENU_ROW_Y, MOVE_HALFWAY);
            SpriteGroup_MoveY(task->sprites, LIST_MENU_MARK_RIGHT, task->menuRow * ROW_HEIGHT + FIRST_MENU_ROW_Y, MOVE_HALFWAY);
        } else if (action & ACT_CANCEL) {
            Sound_PlayEffect(SOUND_CANCEL);
            task->state = LIST_BACK_TO_CHOOSE;
        } else if (action & ACT_CONFIRM) {
            TextInsert_SetText(0, task->entries[task->cursor].name);
            Sound_PlayEffect(SOUND_CONFIRM);
            if (task->menuRow == MENU_SET) {
                question = TEXT_ASK_SET;
                if (task->spaceState == SPACE_TOO_MUCH) {
                    Sound_PlayEffect(SOUND_ERROR);
                    Dialog_OpenSystemText(TEXT_NO_SPACE, 1, 0, 12, 7, DIALOG_NO_QUESTION);
                    task->state = LIST_BACK_TO_CHOOSE;
                    return;
                }
            } else if (task->menuRow == MENU_REMOVE) {
                question = TEXT_ASK_REMOVE;
            } else if (task->menuRow == MENU_DESTROY) {
                question = TEXT_ASK_DESTROY;
            } else if (task->menuRow == MENU_BACK) {
                task->state = LIST_BACK_TO_CHOOSE;
                return;
            }
            Dialog_OpenSystemText(question, 1, 0, 12, 7, 0);
            task->state = LIST_ANSWER;
        }
        if (oldMenuRow != task->menuRow) {
            Sound_PlayEffect(SOUND_CURSOR);
        }
        break;

    case LIST_ANSWER:
        if (Dialog_IsWindowMoving() == 1) {
            return;
        }
        answer = Dialog_GetAnswer();
        if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            answer = ANSWER_NO;
        }
        if (answer < 0) {
            return;
        }
        Dialog_Close();
        switch (answer) {
        case ANSWER_YES:
            if (task->menuRow == MENU_DESTROY) {
                task->state = LIST_ASK_AGAIN;
            } else if (task->menuRow == MENU_SET) {
                task->doneText = TEXT_SET_DONE;
                task->state = LIST_TELL;
            } else if (task->menuRow == MENU_REMOVE) {
                task->doneText = TEXT_REMOVE_DONE;
                task->state = LIST_TELL;
            }
            break;
        case ANSWER_NO:
            Dialog_Close();
            task->state = LIST_BACK_TO_CHOOSE;
            break;
        }
        break;

    case LIST_ASK_AGAIN:
        TextInsert_SetText(0, task->entries[task->cursor].name);
        Dialog_OpenSystemText(TEXT_ASK_DESTROY_AGAIN, 1, 0, 12, 7, 0);
        task->state = LIST_SECOND_ANSWER;
        break;

    case LIST_SECOND_ANSWER:
        if (Dialog_IsWindowMoving() == 1) {
            return;
        }
        answer = Dialog_GetAnswer();
        if (Keys_Pressed() & KEY_B) {
            Sound_PlayEffect(SOUND_CANCEL);
            answer = ANSWER_NO;
        }
        if (answer < 0) {
            return;
        }
        Dialog_Close();
        switch (answer) {
        case ANSWER_YES:
            task->doneText = TEXT_DESTROY_DONE;
            task->state = LIST_TELL;
            break;
        case ANSWER_NO:
            task->state = LIST_BACK_TO_CHOOSE;
            break;
        }
        break;

    case LIST_TELL:
        TextInsert_SetText(0, task->entries[task->cursor].name);
        Dialog_OpenSystemText(task->doneText, 1, 0, 12, 7, DIALOG_NO_QUESTION);
        task->state = LIST_TOLD;
        break;

    case LIST_BACK_TO_CHOOSE:
        if (Dialog_GetAnswer() < 0) {
            return;
        }
        Dialog_Close();
        SpriteGroup_SetAnim(task->sprites, LIST_MARK_LEFT, 0, ANIM_FOREVER);
        SpriteGroup_SetAnim(task->sprites, LIST_MARK_RIGHT, 2, ANIM_FOREVER);
        SpriteGroup_Show(task->sprites, LIST_BUTTON_BACK);
        SpriteGroup_Show(task->sprites, LIST_BUTTON_SORT);
        task->state = LIST_CHOOSE;
        break;

    case LIST_TOLD:
        if (Dialog_GetAnswer() < 0) {
            return;
        }
        Dialog_Close();
        switch (task->doneText) {
        case TEXT_SET_DONE:
            task->result = GOODS_LIST_SET;
            break;
        case TEXT_REMOVE_DONE:
            task->result = GOODS_LIST_REMOVE;
            break;
        case TEXT_DESTROY_DONE:
            task->result = GOODS_LIST_DESTROY;
            break;
        }
        task->state = LIST_OVER;
        break;

    case LIST_EMPTY:
        Sound_PlayEffect(SOUND_ERROR);
        Dialog_OpenSystemText(TEXT_NO_GOODS, 1, 0, 12, 7, DIALOG_NO_QUESTION);
        task->state = LIST_EMPTY_TOLD;
        break;

    case LIST_EMPTY_TOLD:
        if (Dialog_GetAnswer() < 0) {
            return;
        }
        Dialog_Close();
        task->result = GOODS_LIST_BACK;
        task->state = LIST_OVER;
        break;
    }
}

/* 0x02292188 number of a farm in the save data, -1 = none of them */
s8 GoodsList_GetFarmNumber(SaveFarm *farm)
{
    s32 i;

    for (i = 0; i < SAVE_FARM_COUNT; i++) {
        if (&gSaveData.farms[i] == farm) {
            return i;
        }
    }
    return -1;
}

/* 0x022921BC makes an entry for every farm goods of the player and puts the cursor to the top */
void GoodsList_Fill(GoodsListTask *task)
{
    s32 n;

    task->count = 0;
    task->entries = HeapAlloc(SAVE_GOODS_COUNT * sizeof(GoodsEntry), 4);
    for (n = 0; n < SAVE_GOODS_COUNT; n++) {
        task->entries[n].id = 0;
    }
    for (n = 0; n < SAVE_GOODS_COUNT; n++) {
        task->entries[n].id = gSaveData.farmGoods[n].id;
        if (task->entries[n].id == 0) {
            break;
        }
        task->entries[n].kind = gSaveData.farmGoods[n].kind;
        task->entries[n].name = Goods_GetName(Goods_GetNameNumber(task->entries[n].kind));
        task->entries[n].space = Goods_GetSpace(task->entries[n].kind);
        task->entries[n].farm = Farm_FindByGoods(task->entries[n].id);
        if (task->entries[n].farm == 0 || IsSame(task->entries[n].farm, task->farm)) {
            task->entries[n].color = DRAW_WHITE;
        } else {
            task->entries[n].color = DRAW_GREY;
        }
        if (task->farm == 0) {
            task->entries[n].color = DRAW_WHITE;
        }
        task->entries[n].farmNumber = GoodsList_GetFarmNumber(task->entries[n].farm);
        task->entries[n].ownFarmNumber = GoodsList_GetFarmNumber(task->farm);
        task->count++;
    }
    task->cursor = 0;
    task->top = 0;
    task->row = 0;
}

/* 0x02292380 frees the entries */
void GoodsList_Free(GoodsListTask *task)
{
    GoodsEntry *entries = task->entries;

    if (entries != 0) {
        HeapFree(entries);
        task->entries = 0;
    }
    task->count = 0;
    task->cursor = 0;
    task->top = 0;
    task->row = 0;
}

/* 0x022923D0 sorts the entries. order: GOODS_BY_... */
void GoodsList_Sort(GoodsListTask *task, s32 order)
{
    s32 workSize;
    s32 count;
    GoodsEntry *entries;
    void *work;
    s32 most;

    if (task->count == 0) {
        return;
    }
    most = SAVE_GOODS_COUNT;
    if (ilog2(most) <= 0) {
        workSize = 4;
    } else {
        workSize = (ilog2(most) + 1) * 4 * 2;
    }
    work = Video_AllocForFrame(workSize);
    entries = task->entries;
    count = task->count;
    switch (order) {
    case GOODS_BY_FARM:
        MATH_QSort(entries, count, sizeof(GoodsEntry), GoodsList_CompareByFarm, work);
        break;
    case GOODS_BY_SIZE:
        MATH_QSort(entries, count, sizeof(GoodsEntry), GoodsList_CompareBySize, work);
        break;
    case GOODS_BY_NAME:
        MATH_QSort(entries, count, sizeof(GoodsEntry), GoodsList_CompareByName, work);
        break;
    }
}

/* 0x0229249C draws the six rows from GoodsListTask.top on: name, size, the farm on which the goods stand, icon */
void GoodsList_Draw(GoodsListTask *task)
{
    Box8 nameBox = sGoodsNameBox;
    Box8 sizeBox = sGoodsSizeBox;
    Box8 farmBox = sGoodsFarmBox;
    u16 buf[8];
    s32 i;
    u16 tile = 0;
    s32 top;
    u16 *text;                          /* also the end of the size */

    Window_DrawFrameGraphic(task->listWindow, task->listGraphic, sGoodsRowsRect, 5, 5);
    if (task->entries == 0) {
        return;
    }
    top = task->top;
    for (i = 0; i < ROWS && top + i < task->count; i++) {
        if (task->entries[top + i].id == 0) {
            break;
        }
        Window_DrawFrameTextColored(task->listWindow, nameBox.x, nameBox.y, nameBox.w, nameBox.h,
                                    task->entries[top + i].name, tile, 8, 3, FONT_00, task->entries[top + i].color);
        tile += nameBox.w * nameBox.h;

        text = Text_FromNumberShort(task->entries[top + i].space, buf, 0);
        text[0] = LETTER_A + 'G' - 'A';
        text[1] = LETTER_END;
        Window_DrawFrameTextColored(task->listWindow, sizeBox.x, sizeBox.y, sizeBox.w, sizeBox.h, buf, tile, 8, 3, FONT_00,
                                    task->entries[top + i].color | DRAW_FIXED_WIDTH | DRAW_RIGHT);
        tile += sizeBox.w * sizeBox.h;

        MI_CpuFill8(buf, 0, sizeof(buf));
        buf[0] = LETTER_SPACE;
        buf[1] = LETTER_END;
        if (task->entries[top + i].farm != 0) {
            text = Farm_GetName(task->entries[top + i].farm);
            SpriteGroup_SetAnim(task->sprites, i + LIST_ROW_ICONS, 1, 1);
            SpriteGroup_MoveX(task->sprites, i + LIST_ROW_ICONS, ROW_ICON_X, MOVE_AT_ONCE);
        } else {
            text = buf;
            SpriteGroup_SetAnim(task->sprites, i + LIST_ROW_ICONS, 0, 1);
            SpriteGroup_MoveX(task->sprites, i + LIST_ROW_ICONS, ROW_ICON_X, MOVE_AT_ONCE);
        }
        if (text != 0) {
            Window_DrawFrameTextColored(task->listWindow, farmBox.x, farmBox.y, farmBox.w, farmBox.h, text, tile, 8, 3, FONT_00,
                                        task->entries[top + i].color | DRAW_RIGHT);
        }
        tile += farmBox.w * farmBox.h;

        nameBox.y += nameBox.h;
        sizeBox.y += sizeBox.h;
        farmBox.y += farmBox.h;
    }
    for (; i < ROWS; i++) {
        SpriteGroup_MoveX(task->sprites, i + LIST_ROW_ICONS, OFF_SCREEN, MOVE_AT_ONCE);
    }
}

/* 0x02292818 writes the menu, forbidden rows grey. forbiddenRows: one bit for each row. Answer: the first row that is allowed */
s32 GoodsList_DrawMenu(GoodsListTask *task, u32 forbiddenRows)
{
    Box8 box = sGoodsMenuBox;
    MenuTexts texts = sGoodsMenuTexts;
    u16 tile;
    s32 i;
    s32 color;
    s32 row;

    tile = 0;
    Window_DrawTextGraphic(task->menuWindow, task->menuGraphic, sGoodsMenuRect, 0, 0);
    for (i = 0; i < MENU_ROWS; i++) {
        if (forbiddenRows & (1 << i)) {
            color = DRAW_GREY;
        } else {
            color = DRAW_WHITE;
        }
        Window_DrawTextColored(task->menuWindow, box.x, box.y, box.w, box.h, Text_GetSystemText(texts.texts[i]), tile, 11, 3,
                               FONT_00, color);
        box.y += box.h;
        tile += box.w * box.h;
    }
    row = MENU_SET;
    if (forbiddenRows & (1 << MENU_SET)) {
        row = MENU_REMOVE;
        if (forbiddenRows & (1 << MENU_REMOVE)) {
            row = MENU_DESTROY;
            if (forbiddenRows & (1 << MENU_DESTROY)) {
                row = MENU_BACK;
                if (forbiddenRows & (1 << MENU_BACK)) {
                    row = MENU_SET;
                }
            }
        }
    }
    return row;
}

/* 0x0229298C writes "Capacity n/n": the space that the farm would use after the goods under the cursor were set (red if it is too
 * much) or removed (cyan), and its largest space. Answer: SPACE_...
 * tile is the first tile of the next text in the window: each text takes width * height tiles. It must be counted with "tile += n":
 * "tile = tile + n" becomes a constant, and the ROM really adds. */
s32 GoodsList_DrawSpace(GoodsListTask *task)
{
    u16 *buf;
    u16 tile;
    u16 color;
    u32 used;
    u32 most;
    s32 place;                          /* ON_... */
    u16 *end;

    buf = Video_AllocForFrame(16 * sizeof(u16));
    tile = 0;
    if (task->farm == 0) {
        return SPACE_NOT_NEEDED;
    }
    used = Farm_GetUsedSpace(task->farm, gSaveData.farmGoods);
    most = Farm_GetMaxSpace(task->farm);
    if (task->entries[task->cursor].farm == 0) {
        place = ON_NO_FARM;
    } else if (task->entries[task->cursor].farm == task->farm) {
        place = ON_THIS_FARM;
    } else {
        place = ON_OTHER_FARM;
    }
    if (place == ON_NO_FARM) {
        used += Goods_GetSpace(task->entries[task->cursor].kind);
    } else if (place == ON_THIS_FARM) {
        used -= Goods_GetSpace(task->entries[task->cursor].kind);
    }
    Window_DrawTextGraphic(task->spaceWindow, task->menuGraphic, sGoodsSpaceRect, 1, 2);
    Window_DrawTextColored(task->spaceWindow, 2, 2, 7, 2, Text_GetSystemText(TEXT_CAPACITY), tile, 11, 3, FONT_00, DRAW_WHITE);
    tile += 7 * 2;
    end = Text_FromNumber(used, 2, buf, 0);
    *end = LETTER_END;
    color = DRAW_WHITE;
    if (place == ON_NO_FARM) {
        if (used > most) {
            color = DRAW_RED;
        }
    } else if (place == ON_THIS_FARM) {
        if (used < most) {
            color = DRAW_CYAN;
        }
    }
    Window_DrawTextColored(task->spaceWindow, 10, 2, 2, 2, buf, tile, 11, 3, FONT_00, color | DRAW_FIXED_WIDTH);
    *buf = LETTER_SLASH;
    end = Text_FromNumber(most, 2, buf + 1, 0);
    *end = LETTER_END;
    tile += 2 * 2;
    Window_DrawTextColored(task->spaceWindow, 12, 2, 3, 2, buf, tile, 11, 3, FONT_00, DRAW_WHITE | DRAW_FIXED_WIDTH);
    if (place == ON_NO_FARM) {
        return (used > most) ? SPACE_TOO_MUCH : SPACE_FITS;
    }
    return SPACE_NOT_NEEDED;
}

/* 0x02292BF0 GOODS_BY_FARM: the own farm, the other farms, no farm; then by size and name */
s32 GoodsList_CompareByFarm(GoodsEntry *a, GoodsEntry *b)
{
    s8 ownFarm;
    s8 farm;
    s32 result;
    s32 spaceB;
    s32 spaceA;

    farm = a->farmNumber;
    ownFarm = a->ownFarmNumber;
    if (farm == -1 && b->farmNumber != -1) {
        return 1;
    }
    if (farm != -1 && b->farmNumber == -1) {
        return -1;
    }
    if (ownFarm >= 0) {
        if (farm == ownFarm && b->farmNumber != ownFarm) {
            return -1;
        }
        if (farm != ownFarm && b->farmNumber == ownFarm) {
            return 1;
        }
    }
    if (farm > b->farmNumber) {
        return 1;
    }
    if (farm < b->farmNumber) {
        return -1;
    }
    spaceB = b->space;
    spaceA = a->space;
    if (spaceA > spaceB) {
        return -1;
    }
    if (spaceA < spaceB) {
        return 1;
    }
    result = Text_Compare(a->name, b->name);
    if (result == 0) {
        result = 0;
    }
    return result;
}

/* 0x02292CB8 GOODS_BY_SIZE: large ones first; then by name and farm */
s32 GoodsList_CompareBySize(GoodsEntry *a, GoodsEntry *b)
{
    s32 result;
    s8 farm;

    if (a->space > b->space) {
        return -1;
    }
    if (a->space < b->space) {
        return 1;
    }
    result = Text_Compare(a->name, b->name);
    if (result != 0) {
        return result;
    }
    farm = a->farmNumber;
    if (farm == -1 && b->farmNumber != -1) {
        return 1;
    }
    if (farm != -1 && b->farmNumber == -1) {
        return -1;
    }
    if (farm > b->farmNumber) {
        return 1;
    }
    return -(farm < b->farmNumber);
}

/* 0x02292D4C GOODS_BY_NAME; then by farm */
s32 GoodsList_CompareByName(GoodsEntry *a, GoodsEntry *b)
{
    s32 result = Text_Compare(a->name, b->name);
    s8 farm;

    if (result != 0) {
        return result;
    }
    farm = a->farmNumber;
    if (farm == -1 && b->farmNumber != -1) {
        return 1;
    }
    if (farm != -1 && b->farmNumber == -1) {
        return -1;
    }
    if (farm > b->farmNumber) {
        return 1;
    }
    return -(farm < b->farmNumber);
}

/* ov14 0x022A5570-0x022A67EC, 16 functions. Tables at 0x022A7384-0x022A73A0 and 0x022A73C8, variable at 0x022A7548.
 * TrainingGoodsList_: the touch screen of the second report after farm training: the list of what the Digimon did with the farm goods,
 * one row for each entry of SaveData.farmActions (8 at most, 6 rows on the screen): name of the goods, picture for the result, name of
 * the Digimon. Page 0 "All Farm Is.", then one page for each farm of the player. It works like DigimonList_ (digimon_list.c), without
 * sorting. */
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

/* rows of gTrainingGoodsListSprites */
enum {
    LIST_SPRITE_TITLE = 0,          /* no function touches it */
    LIST_SPRITE_BACK = 1,
    LIST_SPRITE_OK = 2,
    LIST_SPRITE_CURSOR_LEFT = 3,
    LIST_SPRITE_CURSOR_RIGHT = 4,
    LIST_SPRITE_UP = 5,
    LIST_SPRITE_DOWN = 6,
    LIST_SPRITE_SCROLL_BAR = 7,
    LIST_SPRITE_PREVIOUS_PAGE = 8,
    LIST_SPRITE_NEXT_PAGE = 9,
    LIST_SPRITE_RESULTS = 10,       /* one for each visible row */
    LIST_SPRITE_COUNT = 16
};

/* animations of the two cursors */
enum {
    CURSOR_LEFT = 0,
    CURSOR_LEFT_PAUSED = 1,
    CURSOR_RIGHT = 2,
    CURSOR_RIGHT_PAUSED = 3
};

/* animations of the pictures for the results; the rows of TRAINING_... */
enum {
    RESULT_SUCCESS = 0,
    RESULT_FAILED = 1,
    RESULT_NONE = 2,                /* FarmAction.result -1: goods that play an event, or none */
    RESULT_GREAT_SUCCESS = 3,
    RESULT_FAILED_BADLY = 4
};

/* what the player does, bits */
enum {
    DO_OK = 1,
    DO_BACK = 2,
    DO_UP = 8,
    DO_DOWN = 0x10,
    DO_ROWS_UP = 0x20,              /* six rows */
    DO_ROWS_DOWN = 0x40,
    DO_ROW = 0x100,                 /* the pen is on a row: the cursor is there already */
    DO_SCROLL = 0x200,              /* the pen has scrolled: draw again */
    DO_NEXT_PAGE = 0x400,
    DO_PREVIOUS_PAGE = 0x800
};

/* the pages, TrainingGoodsListTask.page */
enum {
    PAGE_ALL = 0,
    PAGE_FARM_1 = 1,
    PAGE_FARM_2 = 2,
    PAGE_FARM_3 = 3,
    PAGE_FARM_4 = 4,
    PAGE_NONE = 5                   /* TrainingGoodsList_GetNextPage counts up to it; the bit is never set */
};

enum {
    TASK_PRIORITY = 0x110,
    VISIBLE_ROWS = 6,
    ROW_HEIGHT = 16,                /* pixels */
    FIRST_ROW_Y = 48,
    SCROLL_BAR_Y = 40,
    RESULT_X = 96,
    GRAPHIC_LIST = 0xa0,
    TEXT_ALL_FARMS = 0x192          /* number of gSystemTexts: "All Farm Is." */
};

/* ---- types ---- */

/* Line of the list: 8 of them at TrainingGoodsListTask.rows */
typedef struct {
    s32 farm;                       /* 0 to 3 */
    s32 goodsKind;
    s32 result;                     /* TRAINING_..., -1 = none */
    void *digimon;                  /* DigimonData */
} TrainingGoodsRow;

/* The task */
typedef struct TrainingGoodsListTask {
    u8 pad00[0x10];
    void (*onEnd)(void);            /* 0x10: called when the task ends */
    u8 pad14[8];
    u16 pages;                      /* 0x1c: bit n = page n can be chosen */
    u16 startPage;                  /* 0x1e: always PAGE_ALL */
    s8 palette;                     /* 0x20: first of the two palettes of the windows */
    u8 spritePalette;               /* 0x21: the same for the sprites */
    u8 pad22[2];
    s32 unused24;                   /* 0x24: only set to 0 */
    s32 answer;                     /* 0x28: TRAINING_LIST_NOTHING, _OK, _BACK; good for one frame */
    s32 active;                     /* 0x2c: 0 = TRAINING_LIST_PAUSED */
    s32 unused30;                   /* 0x30: only set to 0 */
    s32 unused34;                   /* 0x34: only set to 0 */
    s8 graphic;                     /* 0x38: slot of the frame graphic of both windows, -1 = none */
    u8 listWindow;                  /* 0x39 */
    u8 titleWindow;                 /* 0x3a */
    u8 pad3b;
    s32 sprites;                    /* 0x3c: sprite group, -1 = none */
    TrainingGoodsRow *rows;         /* 0x40: block of the heap */
    s32 count;                      /* 0x44: rows of the page */
    s32 unreadCount;                /* 0x48: the same number, nobody reads it */
    s16 cursor;                     /* 0x4c: number of the row with the cursor */
    s16 top;                        /* 0x4e: first visible row */
    s16 row;                        /* 0x50: cursor - top */
    u16 page;                       /* 0x52: PAGE_... */
} TrainingGoodsListTask;

/* ---- functions of this file (the others stand in the shared headers) ---- */

TrainingGoodsListTask *TrainingGoodsList_GetTask(void);
u16 TrainingGoodsList_GetNextPage(u32 pages, u16 page);
u16 TrainingGoodsList_GetPreviousPage(u32 pages, u16 page);
void TrainingGoodsList_Init(TrainingGoodsListTask *task);
void TrainingGoodsList_OnEnd(void);
BOOL TrainingGoodsList_IsOnPage(s32 farm, s32 page);
s32 TrainingGoodsList_Fill(TrainingGoodsListTask *task, s32 page);
void TrainingGoodsList_DrawTitle(TrainingGoodsListTask *task);
void TrainingGoodsList_Draw(TrainingGoodsListTask *task);

/* ---- tables and variable ---- */

/* 0x022A7384 first row: name of the goods (tiles in the window) */
const Box8 gTrainingGoodsListNameBox = { 2, 1, 9, 2 };
/* 0x022A7388 first row: name of the Digimon */
const Box8 gTrainingGoodsListDigimonBox = { 18, 1, 9, 2 };
/* 0x022A738C the first row for the pen, tiles on the screen */
const Box8 gTrainingGoodsListTouchRow = { 2, 6, 26, 2 };
/* 0x022A7390 part of the graphic behind the rows */
const Rect16 gTrainingGoodsListFrame = { 0, 0, 31, 14 };
/* 0x022A7398 part of the graphic behind the title */
const Rect16 gTrainingGoodsListTitleFrame = { 0, 22, 32, 4 };

/* 0x022A73C8 the sprites, LIST_SPRITE_... */
SpriteEntry gTrainingGoodsListSprites[LIST_SPRITE_COUNT] = {
    { 229, 12, 8, 0, 0, 0, 1, 5, ANIM_FOREVER, 0 },
    { 366, 8, 192, 1, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { 1625, 208, 192, 1, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { 351, 24, 48, 1, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { 351, 216, 48, 1, 0, 0, 1, 2, ANIM_FOREVER, 0 },
    { 353, 120, 40, 1, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { 353, 120, 144, 1, 0, 0, 1, 1, ANIM_FOREVER, 0 },
    { 348, 232, 40, 1, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { 357, 120, 8, 1, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { 357, 216, 8, 1, 0, 0, 1, 1, ANIM_FOREVER, 0 },
    { 228, 96, 48, 3, 0, 1, 1, 0, ANIM_FOREVER, 0 },
    { 228, 96, 64, 3, 0, 1, 1, 1, ANIM_FOREVER, 0 },
    { 228, 96, 80, 3, 0, 1, 1, 2, ANIM_FOREVER, 0 },
    { 228, 96, 96, 3, 0, 1, 1, 3, ANIM_FOREVER, 0 },
    { 228, 96, 112, 3, 0, 1, 1, 4, ANIM_FOREVER, 0 },
    { 228, 96, 128, 3, 0, 1, 1, 5, ANIM_FOREVER, 0 },
};

/* 0x022A7548 id of the task, 0 = closed */
s32 gTrainingGoodsListTask;

/* ---- functions ---- */

/* 0x022A5570 the task of the list, 0 = closed */
TrainingGoodsListTask *TrainingGoodsList_GetTask(void)
{
    if (gTrainingGoodsListTask == 0) {
        return 0;
    }
    return Task_GetById(gTrainingGoodsListTask);
}

/* 0x022A5594 the next page of a set, after the last the first again */
u16 TrainingGoodsList_GetNextPage(u32 pages, u16 page)
{
    u16 next = page;

    for (;;) {
        if (next == PAGE_NONE) {
            next = PAGE_ALL;
        } else {
            next++;
        }
        if (pages & (1 << next)) {
            return next;
        }
        if (next == page) {
            return page;
        }
    }
}

/* 0x022A55D0 the same backwards */
u16 TrainingGoodsList_GetPreviousPage(u32 pages, u16 page)
{
    u16 next = page;

    for (;;) {
        if (next == PAGE_ALL) {
            next = PAGE_FARM_4;
        } else {
            next--;
        }
        if (pages & (1 << next)) {
            return next;
        }
        if (next == page) {
            return page;
        }
    }
}

/* 0x022A560C opens the list. palette, spritePalette: first palettes of the windows and of the sprites */
void TrainingGoodsList_Open(u8 palette, u8 spritePalette)
{
    TrainingGoodsListTask *task = Task_Create(TrainingGoodsList_Task, TASK_PRIORITY);

    task->onEnd = TrainingGoodsList_OnEnd;
    task->unused24 = 0;
    task->pages = 0;
    task->startPage = PAGE_ALL;
    task->palette = palette;
    task->spritePalette = spritePalette;
    task->graphic = -1;
    task->listWindow = NO_WINDOW;
    task->titleWindow = NO_WINDOW;
    task->sprites = -1;
    task->rows = NULL;
    task->count = 0;
    task->unreadCount = 0;
    task->active = 1;
    task->unused30 = 0;
    task->unused34 = 0;
    TrainingGoodsList_Init(task);
    gTrainingGoodsListTask = Task_GetId(task);
}

/* 0x022A56A0 closes the list */
void TrainingGoodsList_Close(void)
{
    if (gTrainingGoodsListTask == 0) {
        return;
    }
    Task_EndById(gTrainingGoodsListTask);
}

/* 0x022A56C0 is it closed? */
BOOL TrainingGoodsList_IsClosed(void)
{
    return gTrainingGoodsListTask == 0;
}

/* 0x022A56DC TRAINING_LIST_NOTHING, _OK or _BACK; only while the list is open */
s32 TrainingGoodsList_GetAnswer(void)
{
    TrainingGoodsListTask *task = TrainingGoodsList_GetTask();

    return task->answer;
}

/* 0x022A56EC mode: TRAINING_LIST_PAUSED takes no input, the cursor stands still and both buttons are hidden; TRAINING_LIST_ACTIVE */
void TrainingGoodsList_SetMode(s32 mode)
{
    TrainingGoodsListTask *task = TrainingGoodsList_GetTask();

    if (mode == TRAINING_LIST_PAUSED) {
        task->active = 0;
        SpriteGroup_SetAnim(task->sprites, LIST_SPRITE_CURSOR_LEFT, CURSOR_LEFT_PAUSED, 1);
        SpriteGroup_SetAnim(task->sprites, LIST_SPRITE_CURSOR_RIGHT, CURSOR_RIGHT_PAUSED, 1);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_BACK);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_OK);
        return;
    }
    if (mode != TRAINING_LIST_ACTIVE) {
        return;
    }
    task->active = 1;
    SpriteGroup_SetAnim(task->sprites, LIST_SPRITE_CURSOR_LEFT, CURSOR_LEFT, ANIM_FOREVER);
    SpriteGroup_SetAnim(task->sprites, LIST_SPRITE_CURSOR_RIGHT, CURSOR_RIGHT, ANIM_FOREVER);
    SpriteGroup_Show(task->sprites, LIST_SPRITE_BACK);
    SpriteGroup_Show(task->sprites, LIST_SPRITE_OK);
}

/* 0x022A57A4 kind of the goods in the row with the cursor, -1 = the page is empty */
s32 TrainingGoodsList_GetGoods(void)
{
    TrainingGoodsListTask *task = TrainingGoodsList_GetTask();

    if (task->count != 0) {
        return task->rows[task->cursor].goodsKind;
    }
    return -1;
}

/* 0x022A57D0 opens windows and sprites and draws page 0. The pages are "All Farm Is." and one for each farm that the player has. */
void TrainingGoodsList_Init(TrainingGoodsListTask *task)
{
    WindowDesc listDesc;
    WindowDesc titleDesc;
    s32 farmCount;
    TrainingGoodsRow *rows;

    task->unused24 = 0;
    task->startPage = PAGE_ALL;
    farmCount = Farm_Count();
    task->pages = 1 << PAGE_ALL;
    switch (farmCount) {
    case 4:
        task->pages |= 1 << PAGE_FARM_4;
        /* fall through */
    case 3:
        task->pages |= 1 << PAGE_FARM_3;
        /* fall through */
    case 2:
        task->pages |= 1 << PAGE_FARM_2;
        /* fall through */
    case 1:
        task->pages |= 1 << PAGE_FARM_1;
        /* fall through */
    case 0:
    default:
        break;
    }
    task->graphic = WindowGraphic_LoadSub(GRAPHIC_LIST, -1, task->palette);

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
    titleDesc.width = SCREEN_TILES_X;
    titleDesc.height = 4;
    titleDesc.textFill = 0;
    titleDesc.frameFill = 0;
    titleDesc.textTiles = NO_TILES;
    titleDesc.frameTiles = 18;
    titleDesc.objTiles = NO_TILES;
    titleDesc.callback = 0;
    task->titleWindow = Window_Open(&titleDesc);

    task->sprites = SpriteGroup_Create(gTrainingGoodsListSprites, LIST_SPRITE_COUNT, task->spritePalette, GROUP_SCREEN_SUB);
    task->cursor = 0;
    task->top = 0;
    task->row = 0;
    rows = HeapAlloc(FARM_ACTION_COUNT * sizeof(TrainingGoodsRow), 4);
    task->rows = rows;
    MI_CpuFill8(rows, 0, FARM_ACTION_COUNT * sizeof(TrainingGoodsRow));
    task->page = task->startPage;
    task->count = TrainingGoodsList_Fill(task, task->page);
    TrainingGoodsList_Draw(task);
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
    SpriteGroup_MoveY(task->sprites, LIST_SPRITE_SCROLL_BAR,
                      (s32)(96.0f * task->top / (task->count - VISIBLE_ROWS)) + SCROLL_BAR_Y, MOVE_AT_ONCE);
    SpriteGroup_Hide(task->sprites, LIST_SPRITE_SCROLL_BAR);
}

/* 0x022A5AC0 end function of the task. It asks for the layers of the main screen but clears a background of the sub screen; both
 * screens use the same numbers here. */
void TrainingGoodsList_OnEnd(void)
{
    TrainingGoodsListTask *task = Task_GetCurrent();
    TrainingGoodsRow *rows = task->rows;
    u8 layers[4];                   /* [0] frames, [1] texts */

    if (rows != 0) {
        HeapFree(rows);
        task->rows = NULL;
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
    if (task->graphic >= 0) {
        Graphic_Release(task->graphic);
        task->graphic = -1;
    }
    Window_GetLayersMain(&layers[1], &layers[0]);
    Background_FillSub(layers[0], 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    gTrainingGoodsListTask = 0;
}

/* 0x022A5BA0 the task: input and cursor.
 *   A or OK goes on, B or back goes back, also from an empty page.
 *   UP and DOWN one row, from one end to the other only with a fresh press; LEFT and RIGHT six rows; the pen takes the row that it
 *   touches. The two arrows scroll by one row, the bar at the right edge to the place of the pen; both only with more than six rows.
 *   R or its arrow shows the next page, L the one before. */
void TrainingGoodsList_Task(void)
{
    TrainingGoodsListTask *task;
    s32 oldRow;
    u32 action;
    s32 touchedRow;
    u32 y;
    u32 x;
    s32 oldTop;
    s32 oldCursor;
    s32 n;                          /* the largest top row; then the distance from the top row to the cursor */
    s16 newTop;
    float step;                     /* pixels on the scroll bar for one row */

    task = Task_GetCurrent();
    action = 0;
    task->answer = TRAINING_LIST_NOTHING;
    if (task->active == 0) {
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
        touchedRow = Rows_FindAt(gTrainingGoodsListTouchRow, VISIBLE_ROWS, x, y);
        if (task->count < VISIBLE_ROWS && touchedRow >= task->count) {
            touchedRow = -1;
        }
        if (Touch_IsPressed() != 0) {
            switch (SpriteGroup_FindAt(task->sprites, -1, x, y)) {
            case LIST_SPRITE_BACK:
                action |= DO_BACK;
                break;
            case LIST_SPRITE_OK:
                action |= DO_OK;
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
            }
        }
        if (action == 0 && task->count > 0 && touchedRow >= 0) {
            task->cursor = task->top + touchedRow;
            action |= DO_ROW;
        }
        /* the pen is on the scroll bar: the way of 96 pixels is shared out among the possible top rows */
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
        action |= DO_OK;
    } else if (Keys_Pressed() & KEY_B) {
        action |= DO_BACK;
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

    if (action & DO_BACK) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->answer = TRAINING_LIST_BACK;
        return;
    }
    if (action & DO_OK) {
        Sound_PlayEffect(SOUND_CONFIRM);
        task->answer = TRAINING_LIST_OK;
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
            TrainingGoodsList_Draw(task);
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
        task->page = TrainingGoodsList_GetNextPage(task->pages, task->page);
        task->count = TrainingGoodsList_Fill(task, task->page);
        TrainingGoodsList_Draw(task);
        task->cursor = 0;
        task->top = 0;
        task->row = 0;
        SpriteGroup_MoveY(task->sprites, LIST_SPRITE_CURSOR_LEFT, task->row * ROW_HEIGHT + FIRST_ROW_Y, MOVE_AT_ONCE);
        SpriteGroup_MoveY(task->sprites, LIST_SPRITE_CURSOR_RIGHT, task->row * ROW_HEIGHT + FIRST_ROW_Y, MOVE_AT_ONCE);
        SpriteGroup_MoveY(task->sprites, LIST_SPRITE_SCROLL_BAR, SCROLL_BAR_Y, MOVE_AT_ONCE);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_CURSOR_LEFT);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_CURSOR_RIGHT);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_SCROLL_BAR);
        TrainingGoodsList_Draw(task);
        Sound_PlayEffect(SOUND_TURN_PAGE);
    } else if (action & DO_PREVIOUS_PAGE) {
        task->page = TrainingGoodsList_GetPreviousPage(task->pages, task->page);
        task->count = TrainingGoodsList_Fill(task, task->page);
        TrainingGoodsList_Draw(task);
        task->cursor = 0;
        task->top = 0;
        task->row = 0;
        SpriteGroup_MoveY(task->sprites, LIST_SPRITE_CURSOR_LEFT, task->row * ROW_HEIGHT + FIRST_ROW_Y, MOVE_AT_ONCE);
        SpriteGroup_MoveY(task->sprites, LIST_SPRITE_CURSOR_RIGHT, task->row * ROW_HEIGHT + FIRST_ROW_Y, MOVE_AT_ONCE);
        SpriteGroup_MoveY(task->sprites, LIST_SPRITE_SCROLL_BAR, SCROLL_BAR_Y, MOVE_AT_ONCE);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_CURSOR_LEFT);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_CURSOR_RIGHT);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_SCROLL_BAR);
        TrainingGoodsList_Draw(task);
        Sound_PlayEffect(SOUND_TURN_PAGE);
    }
}

/* 0x022A6378 does this farm belong to the page? */
BOOL TrainingGoodsList_IsOnPage(s32 farm, s32 page)
{
    switch (page) {
    case PAGE_ALL:
    default:
        return 1;
    case PAGE_FARM_1:
        if (farm == 0) {
            return 1;
        }
        break;
    case PAGE_FARM_2:
        if (farm == 1) {
            return 1;
        }
        break;
    case PAGE_FARM_3:
        if (farm == 2) {
            return 1;
        }
        break;
    case PAGE_FARM_4:
        if (farm == 3) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 0x022A63E4 takes the rows of a page from SaveData.farmActions and returns their number. It leaves out what a Digimon did that the
 * player does not have any more. */
s32 TrainingGoodsList_Fill(TrainingGoodsListTask *task, s32 page)
{
    s32 i;
    s32 count;
    TrainingGoodsRow *rows;
    FarmAction *action;
    void *digimon;

    rows = task->rows;
    count = 0;
    MI_CpuFill8(rows, 0, FARM_ACTION_COUNT * sizeof(TrainingGoodsRow));
    for (i = 0; i < FARM_ACTION_COUNT; i++) {
        action = FarmActions_Get(i);
        if (action == NULL) {
            break;
        }
        digimon = Digimon_Find(action->digimonId);
        if (digimon != 0 && TrainingGoodsList_IsOnPage(action->farm, page) != 0) {
            rows[count].farm = action->farm;
            rows[count].goodsKind = action->goodsKind;
            rows[count].result = action->result;
            rows[count].digimon = digimon;
            count++;
        }
    }
    task->unreadCount = count;
    return count;
}

/* 0x022A647C writes "All Farm Is." or the name of the farm */
void TrainingGoodsList_DrawTitle(TrainingGoodsListTask *task)
{
    u16 *title;

    Window_DrawFrameGraphic(task->titleWindow, task->graphic, gTrainingGoodsListTitleFrame, 0, 0);
    switch (task->page) {
    case PAGE_ALL:
        title = Text_GetSystemText(TEXT_ALL_FARMS);
        break;
    case PAGE_FARM_1:
        title = Farm_GetName(&gSaveData.farms[0]);
        break;
    case PAGE_FARM_2:
        title = Farm_GetName(&gSaveData.farms[1]);
        break;
    case PAGE_FARM_3:
        title = Farm_GetName(&gSaveData.farms[2]);
        break;
    case PAGE_FARM_4:
        title = Farm_GetName(&gSaveData.farms[3]);
        break;
    }
    Window_DrawFrameTextColored(task->titleWindow, 18, 1, 9, 2, title, 0, (u8)task->palette, 3, FONT_00, DRAW_CENTERED);
    Window_Redraw(task->titleWindow);
}

/* 0x022A65A4 writes the title and the visible rows */
void TrainingGoodsList_Draw(TrainingGoodsListTask *task)
{
    TrainingGoodsRow *row;
    Box8 nameBox;
    Box8 digimonBox;
    u16 tile;
    s32 i;
    s32 top;
    s32 window;

    nameBox = gTrainingGoodsListNameBox;
    digimonBox = gTrainingGoodsListDigimonBox;
    tile = 0;
    TrainingGoodsList_DrawTitle(task);
    window = task->listWindow;
    Window_DrawFrameGraphic(window, task->graphic, gTrainingGoodsListFrame, 0, 0);
    for (i = 0; i < VISIBLE_ROWS; i++) {
        SpriteGroup_MoveX(task->sprites, i + LIST_SPRITE_RESULTS, OFF_SCREEN, MOVE_AT_ONCE);
    }
    top = task->top;
    for (i = 0; i < VISIBLE_ROWS && top + i < task->count; i++) {
        s32 result;
        s32 anim;

        row = &task->rows[top + i];
        Window_DrawFrameTextColored(window, nameBox.x, nameBox.y, nameBox.w, nameBox.h, Goods_GetName(row->goodsKind), tile,
                                    (u8)task->palette, 3, FONT_00, DRAW_NORMAL);
        tile += nameBox.w * nameBox.h;
        nameBox.y += nameBox.h;
        result = row->result;
        anim = RESULT_NONE;
        if (result == TRAINING_FAILED_BADLY) {
            anim = RESULT_FAILED_BADLY;
        }
        if (result == TRAINING_FAILED) {
            anim = RESULT_FAILED;
        }
        if (result == TRAINING_SUCCESS) {
            anim = RESULT_SUCCESS;
        }
        if (result == TRAINING_GREAT_SUCCESS) {
            anim = RESULT_GREAT_SUCCESS;
        }
        SpriteGroup_SetAnim(task->sprites, i + LIST_SPRITE_RESULTS, anim, ANIM_FOREVER);
        SpriteGroup_MoveX(task->sprites, i + LIST_SPRITE_RESULTS, RESULT_X, MOVE_AT_ONCE);
        if (row->digimon != 0) {
            Window_DrawFrameTextColored(window, digimonBox.x, digimonBox.y, digimonBox.w, digimonBox.h,
                                        Digimon_GetNameOrNone(row->digimon), tile, (u8)(task->palette + 1), 3, FONT_DG, DRAW_NORMAL);
            tile += digimonBox.w * digimonBox.h;
        }
        digimonBox.y += digimonBox.h;
    }
    Window_Redraw(window);
}

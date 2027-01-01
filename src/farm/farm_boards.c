/* ov06 0x02288CD8-0x0228A2B0, 18 functions. Tables at 0x02297DDC-0x02297DEC and 0x02297F18-0x022980B8, variables at 0x02298A60.
 * The boards of a farm: choose a Terrain Board (the look of the farm) or a BGM Board (its music). On the sub screen a list, on the main
 * screen the experience that the chosen board brings.
 *   BoardList_    the list with its questions
 *   BoardScreen_  the task around it: opens list and FarmStats_ and draws the farm anew when its terrain has changed */
#include "types.h"
#include "shared/common.h"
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

/* BoardListTask.state */
enum {
    LIST_CHOOSE = 0,
    LIST_CONFIRM = 1,
    LIST_ANSWER = 2,
    LIST_REFUSED = 3,                   /* the board is in use already */
    LIST_BACK = 4,
    LIST_DONE = 5,
    LIST_EMPTY = 7,
    LIST_EMPTY_TOLD = 8,
    LIST_OVER = 9
};

/* BoardList_GetResult */
enum {
    LIST_WAITING = 0,
    LIST_CHOSEN = 1,
    LIST_CANCELLED = 2
};

/* what the player does in BoardList_Task; bits */
enum {
    ACT_CONFIRM = 1,
    ACT_CANCEL = 2,
    ACT_UP = 8,
    ACT_DOWN = 0x10,
    ACT_PAGE_UP = 0x20,
    ACT_PAGE_DOWN = 0x40,
    ACT_TOUCHED_ROW = 0x100,
    ACT_SCROLLED = 0x200
};

/* sprites of the list, places of sTerrainListSprites and sBgmListSprites */
enum {
    LIST_TITLE = 0,                     /* animation 2 or 3 by the kind of the boards */
    LIST_BUTTON_BACK = 1,
    LIST_MARK_LEFT = 2,                 /* at the chosen row */
    LIST_MARK_RIGHT = 3,
    LIST_ARROW_UP = 4,
    LIST_ARROW_DOWN = 5,
    LIST_SCROLL_KNOB = 6,
    LIST_ROW_ICONS = 7,                 /* 7 to 12 */
    LIST_SPRITES = 13
};

/* BoardEntry.icon */
enum {
    ICON_NONE = 0,                      /* the usual music, no board */
    ICON_BOARD = 1,
    ICON_IN_USE = 2
};

/* BoardScreenTask.state */
enum {
    SCREEN_START = 0,
    SCREEN_OPEN_STATS = 5,
    SCREEN_CHOOSE = 10,
    SCREEN_CLOSE = 100,
    SCREEN_CLOSING = 110,
    SCREEN_CHOSEN = 120,
    SCREEN_AGAIN = 200,
    SCREEN_NEW_TERRAIN = 300,           /* 300 to 350: fades out, draws the farm anew, fades in */
    SCREEN_FADE_OUT = 310,
    SCREEN_CLOSE_MAP = 320,
    SCREEN_OPEN_MAP = 330,
    SCREEN_FADE_IN = 340,
    SCREEN_FADING_IN = 350,
    SCREEN_REOPEN_LIST = 400
};

enum {
    TASK_PRIORITY = 0x110,

    ROWS = 6,                           /* rows on the screen */
    ROW_HEIGHT = 16,                    /* pixels */
    FIRST_ROW_Y = 40,
    SCROLL_KNOB_Y = 32,
    ROW_ICON_X = 104,

    /* system texts */
    TEXT_NO_BGM_BOARDS = 0x151,
    TEXT_NO_TERRAIN_BOARDS = 0x152,
    TEXT_BGM_IN_USE = 0x153,
    TEXT_TERRAIN_IN_USE = 0x154,
    TEXT_ASK_BGM = 0x155,               /* insert 0 = name of the board */
    TEXT_BGM_SET = 0x156,
    TEXT_ASK_USUAL_BGM = 0x157,
    TEXT_USUAL_BGM_SET = 0x158,
    TEXT_ASK_TERRAIN = 0x159,           /* insert 0 = name of the board */
    TEXT_TERRAIN_SET = 0x15a,

    GRAPHIC_LIST = 0x99,
    IMAGE_TITLE = 0xf1,
    IMAGE_ARROW = 0x161,
    IMAGE_BGM_BOARD = 0xfb,
    IMAGE_TERRAIN_BOARD = 0xfa,

    SOUND_NEW_TERRAIN = 0x8b,
    WAIT_FRAMES = 10                    /* so long after the last key or touch the other screen shows the board */
};

/* ---- types ---- */

/* One entry of the list; there are TERRAIN_COUNT of them, for BGM Boards too */
typedef struct BoardEntry {
    s32 board;                          /* number of the board, -1 = no entry; 0 in the list of the BGM Boards = the usual music */
    u16 *name;
    u16 icon;                           /* ICON_... */
    s16 pad;
} BoardEntry;

/* The task of the list */
typedef struct BoardListTask {
    u8 pad0[0x10];
    void *onEnd;                        /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 state;                          /* 0x1c: LIST_CHOOSE... */
    s32 result;                         /* 0x20: LIST_WAITING... */
    s32 active;                         /* 0x24: always 1, else the list would stand still */
    s32 unused28;                       /* 0x28: only set to 0 */
    void *farm;                         /* 0x2c: SaveFarm */
    u8 textLayer;                       /* 0x30 */
    u8 frameLayer;
    u8 pad32[2];
    s32 boards;                         /* 0x34: BOARDS_... */
    s8 graphic;                         /* 0x38 */
    u8 window;
    u8 pad3a[2];
    s32 sprites;                        /* 0x3c: sprite group */
    s16 cursor;                         /* 0x40: chosen entry */
    s16 top;                            /* 0x42: entry in the first row */
    s16 row;                            /* 0x44: row of the cursor */
    u8 pad46[2];
    BoardEntry *entries;                /* 0x48 */
    s32 count;                          /* 0x4c */
} BoardListTask;

/* The task of the screen around the list */
typedef struct BoardScreenTask {
    u8 pad0[0x10];
    void *onEnd;
    u8 pad14[8];
    SaveFarm *farm;                     /* 0x1c */
    s32 boards;                         /* 0x20: BOARDS_... */
    s32 state;                          /* 0x24: SCREEN_START... */
    s32 shownBoard;                     /* 0x28: the one that FarmStats_ shows, -1 = none */
    s32 wait;                           /* 0x2c: frames */
    s32 chosenBoard;                    /* 0x30 */
} BoardScreenTask;

/* ---- tables and variables ---- */

/* 0x02297DDC the first of the six rows on the touch screen */
const Box8 sBoardRowTouch = { 13, 5, 14, 2 };

/* 0x02297DE0 the first row of text */
const Box8 sBoardRowText = { 4, 5, 12, 2 };

/* 0x02297DE4 the frame of the list in its picture */
const Rect16 sBoardFrameRect = { 11, 24, 21, 24 };

/* 0x02297F18 the window of the BGM Boards */
SpriteEntry sBgmListSprites[LIST_SPRITES] = {
    { IMAGE_TITLE, 128, 96, 3, 0, 0, 1, 3, ANIM_FOREVER, 0 },
    { IMAGE_BACK, 8, 192, 4, 0, 0, 1, 0, 1, 0 },
    { IMAGE_MARK, 104, 40, 4, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { IMAGE_MARK, 216, 40, 4, 0, 0, 1, 2, ANIM_FOREVER, 0 },
    { IMAGE_ARROW, 156, 32, 4, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { IMAGE_ARROW, 156, 136, 4, 0, 0, 1, 1, ANIM_FOREVER, 0 },
    { IMAGE_SCROLL_KNOB, 232, 32, 4, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { IMAGE_BGM_BOARD, 104, 40, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_BGM_BOARD, 104, 56, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_BGM_BOARD, 104, 72, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_BGM_BOARD, 104, 88, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_BGM_BOARD, 104, 104, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_BGM_BOARD, 104, 120, 6, 0, 0, 1, 0, 1, 0 },
};

/* 0x02297FE8 the window of the Terrain Boards */
SpriteEntry sTerrainListSprites[LIST_SPRITES] = {
    { IMAGE_TITLE, 128, 96, 3, 0, 0, 1, 2, ANIM_FOREVER, 0 },
    { IMAGE_BACK, 8, 192, 4, 0, 0, 1, 0, 1, 0 },
    { IMAGE_MARK, 104, 40, 4, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { IMAGE_MARK, 216, 40, 4, 0, 0, 1, 2, ANIM_FOREVER, 0 },
    { IMAGE_ARROW, 156, 32, 4, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { IMAGE_ARROW, 156, 136, 4, 0, 0, 1, 1, ANIM_FOREVER, 0 },
    { IMAGE_SCROLL_KNOB, 232, 32, 4, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { IMAGE_TERRAIN_BOARD, 104, 40, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_TERRAIN_BOARD, 104, 56, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_TERRAIN_BOARD, 104, 72, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_TERRAIN_BOARD, 104, 88, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_TERRAIN_BOARD, 104, 104, 6, 0, 0, 1, 0, 1, 0 },
    { IMAGE_TERRAIN_BOARD, 104, 120, 6, 0, 0, 1, 0, 1, 0 },
};

/* 0x02298A64 one object, because the ROM reaches the farm from the address of the id */
struct {
    s32 task;                           /* id of the screen task, 0 = no screen */
    SaveFarm preview;                   /* 0x02298A68: a farm that only shows what the chosen board would bring */
} sBoardScreen;

/* 0x02298A60 id of the list task, 0 = no list */
s32 sBoardListTaskId;

/* ---- functions of this file (the others stand in the shared headers) ---- */

BoardListTask *BoardList_GetTask(void);
void BoardList_Open(void *farm, s32 boards);
void BoardList_Close(void);
s32 BoardList_IsClosed(void);
s32 BoardList_GetResult(void);
s32 BoardList_GetBoard(void);
void BoardList_Init(BoardListTask *task);
void BoardList_End(void);
void BoardList_Fill(BoardListTask *task);
void BoardList_Free(BoardListTask *task);
void BoardList_Draw(BoardListTask *task);
void *BoardScreen_GetTask(void);
void BoardScreen_Init(BoardScreenTask *task);
void BoardScreen_End(void);

/* ---- functions ---- */

/* 0x02288CD8 the task of the list, 0 if there is none */
BoardListTask *BoardList_GetTask(void)
{
    if (sBoardListTaskId != 0) {
        return Task_GetById(sBoardListTaskId);
    }
    return 0;
}

/* 0x02288CFC opens the list for a farm. boards: BOARDS_... */
void BoardList_Open(void *farm, s32 boards)
{
    BoardListTask *task = Task_Create(BoardList_Task, TASK_PRIORITY);

    task->onEnd = BoardList_End;
    task->farm = farm;
    task->result = LIST_WAITING;
    task->active = 1;
    Window_GetLayersMain(&task->textLayer, &task->frameLayer);
    task->unused28 = 0;
    task->graphic = -1;
    task->window = NO_WINDOW;
    task->entries = 0;
    task->count = 0;
    task->sprites = -1;
    task->boards = boards;
    BoardList_Init(task);
    sBoardListTaskId = Task_GetId(task);
}

/* 0x02288D90 closes the list */
void BoardList_Close(void)
{
    if (sBoardListTaskId != 0) {
        Task_EndById(sBoardListTaskId);
    }
}

/* 0x02288DB0 1 when the list is gone */
s32 BoardList_IsClosed(void)
{
    return sBoardListTaskId == 0;
}

/* 0x02288DCC LIST_WAITING, LIST_CHOSEN (the board is asked for and, if it is a BGM Board, set) or LIST_CANCELLED */
s32 BoardList_GetResult(void)
{
    return BoardList_GetTask()->result;
}

/* 0x02288DDC the number of the board under the cursor, -1 = the list is empty */
s32 BoardList_GetBoard(void)
{
    BoardListTask *task = BoardList_GetTask();

    if (task->entries == 0) {
        return -1;
    }
    if (task->count == 0) {
        return -1;
    }
    return task->entries[task->cursor].board;
}

/* 0x02288E18 opens window and sprites and fills the list; an empty one gets no marks and arrows */
void BoardList_Init(BoardListTask *task)
{
    WindowDesc desc;

    task->state = LIST_CHOOSE;
    task->cursor = 0;
    task->top = 0;
    task->row = 0;
    task->graphic = WindowGraphic_LoadSub(GRAPHIC_LIST, -1, 8);
    desc.flags = WINDOW_SUB | WINDOW_NO_TEXT;
    desc.x = 11;
    desc.y = 0;
    desc.graphic = task->graphic;
    desc.graphicX = 11;
    desc.graphicY = 24;
    desc.width = 21;
    desc.height = SCREEN_TILES_Y;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = NO_TILES;
    desc.frameTiles = 144;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->window = Window_Open(&desc);
    if (task->boards == BOARDS_TERRAIN) {
        task->sprites = SpriteGroup_Create(sTerrainListSprites, LIST_SPRITES, 0, GROUP_SCREEN_SUB);
    } else {
        task->sprites = SpriteGroup_Create(sBgmListSprites, LIST_SPRITES, 0, GROUP_SCREEN_SUB);
    }
    BoardList_Fill(task);
    BoardList_Draw(task);
    if (task->count == 0) {
        SpriteGroup_MoveX(task->sprites, LIST_MARK_LEFT, OFF_SCREEN, MOVE_AT_ONCE);
        SpriteGroup_MoveX(task->sprites, LIST_MARK_RIGHT, OFF_SCREEN, MOVE_AT_ONCE);
        SpriteGroup_MoveX(task->sprites, LIST_ARROW_UP, OFF_SCREEN, MOVE_AT_ONCE);
        SpriteGroup_MoveX(task->sprites, LIST_ARROW_DOWN, OFF_SCREEN, MOVE_AT_ONCE);
    }
}

/* 0x02288F6C runs when the task ends */
void BoardList_End(void)
{
    BoardListTask *task = Task_GetCurrent();

    if (task->sprites >= 0) {
        SpriteGroup_Delete(task->sprites);
    }
    if (task->window != NO_WINDOW) {
        Window_Close(task->window);
        task->window = NO_WINDOW;
    }
    if (task->graphic >= 0) {
        WindowGraphic_Release(task->graphic);
        task->graphic = -1;
    }
    Background_FillSub(task->textLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillSub(task->frameLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    BoardList_Free(task);
    sBoardListTaskId = 0;
}

/* 0x02289014 the list: keys and pen, scrolling, the question whether to use the board. A BGM Board is set here at once, a Terrain Board
 * by BoardScreen_Task. The scroll bar at the right edge can be dragged */
void BoardList_Task(void)
{
    BoardListTask *task = BoardList_GetTask();
    u32 action = 0;

    task->result = LIST_WAITING;
    if (task->active != 1) {
        return;
    }

    if (task->count <= ROWS) {
        SpriteGroup_Hide(task->sprites, LIST_SCROLL_KNOB);
    } else {
        SpriteGroup_Show(task->sprites, LIST_SCROLL_KNOB);
    }

    switch (task->state) {
    case LIST_CHOOSE: {
        s32 oldCursor;
        s32 oldRow;
        s32 oldTop;

        if (task->count == 0) {
            task->state = LIST_EMPTY;
            return;
        }
        oldCursor = task->cursor;
        if (Touch_IsHeld() != 0) {
            u32 x = Touch_GetX();
            u32 y = Touch_GetY();
            s32 touchedRow = Rows_FindAt(sBoardRowTouch, ROWS, x, y);

            if (task->count < ROWS && touchedRow >= task->count) {
                touchedRow = -1;
            }
            if (Touch_IsPressed() != 0) {
                switch (SpriteGroup_FindAt(task->sprites, -1, x, y)) {
                case LIST_BUTTON_BACK:
                    action |= ACT_CANCEL;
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
                float step = 96.0f / (task->count - ROWS);  /* pixels on the scroll bar for one row */
                s16 top = (s32)((s32)(y - 40) / step);
                s32 row;

                if (top < 0) {
                    top = 0;
                }
                if (top > task->count - ROWS) {
                    top = task->count - ROWS;
                }
                action |= ACT_SCROLLED;
                row = task->cursor - task->top;
                task->top = top;
                task->cursor = top + row;
            }
        } else if (Keys_Pressed() & KEY_A) {
            action |= ACT_CONFIRM;
        } else if (Keys_Pressed() & KEY_B) {
            action |= ACT_CANCEL;
        } else if (Keys_RepeatedUntilEnd(KEY_UP, task->cursor == 0) != 0) {
            action |= ACT_UP;
        } else if (Keys_RepeatedUntilEnd(KEY_DOWN, task->cursor == task->count - 1) != 0) {
            action |= ACT_DOWN;
        } else if (Keys_Repeated() & KEY_LEFT) {
            action |= ACT_PAGE_UP;
        } else if (Keys_Repeated() & KEY_RIGHT) {
            action |= ACT_PAGE_DOWN;
        }

        if (action & ACT_CANCEL) {
            Sound_PlayEffect(SOUND_CANCEL);
            task->result = LIST_CANCELLED;
            return;
        }
        if (action & ACT_CONFIRM) {
            SpriteGroup_SetAnim(task->sprites, LIST_MARK_LEFT, 1, 1);
            SpriteGroup_SetAnim(task->sprites, LIST_MARK_RIGHT, 3, 1);
            SpriteGroup_Hide(task->sprites, LIST_BUTTON_BACK);
            task->state = LIST_CONFIRM;
            return;
        }
        if (action != 0) {
            oldRow = task->row;
            oldTop = task->top;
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
                    s32 row = task->cursor - oldTop;

                    if (oldTop == 0) {
                        row = 0;
                    } else {
                        task->top = oldTop - ROWS;
                        if (task->top < 0) {
                            task->top = 0;
                        }
                    }
                    task->cursor = task->top + row;
                }
            } else if (action & ACT_PAGE_DOWN) {
                if (task->count <= ROWS) {
                    if (task->cursor != task->count - 1) {
                        task->cursor = task->count - 1;
                    }
                } else {
                    s32 row = task->cursor - oldTop;

                    if (oldTop == task->count - ROWS) {
                        row = ROWS - 1;
                    } else {
                        task->top = oldTop + ROWS;
                        if (task->top >= task->count - ROWS) {
                            task->top = task->count - ROWS;
                        }
                    }
                    task->cursor = task->top + row;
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
                BoardList_Draw(task);
            }
            if (task->count > ROWS) {
                SpriteGroup_MoveY(task->sprites, LIST_SCROLL_KNOB,
                                  (s32)(96.0f * task->top / (task->count - ROWS)) + SCROLL_KNOB_Y, MOVE_HALFWAY);
            }
            if (oldRow != task->row || oldCursor != task->cursor) {
                Sound_PlayEffect(SOUND_CURSOR);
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
    }

    case LIST_CONFIRM: {
        s32 message;
        s32 board = task->entries[task->cursor].board;
        u16 *name = task->entries[task->cursor].name;
        u16 flags = 0;                  /* also the number of the insert as long as it is 0 */

        if (task->boards == BOARDS_TERRAIN) {
            if (board == Farm_GetTerrain(task->farm)) {
                message = TEXT_TERRAIN_IN_USE;
                Sound_PlayEffect(SOUND_ERROR);
                flags |= DIALOG_NO_QUESTION;
            } else {
                message = TEXT_ASK_TERRAIN;
                TextInsert_SetText(flags, name);
                Sound_PlayEffect(SOUND_CONFIRM);
            }
        } else if (board == 0) {
            message = TEXT_ASK_USUAL_BGM;
            Sound_PlayEffect(SOUND_CONFIRM);
        } else if (board == Farm_GetBgmBoard(task->farm)) {
            message = TEXT_BGM_IN_USE;
            Sound_PlayEffect(SOUND_ERROR);
            flags |= DIALOG_NO_QUESTION;
        } else {
            message = TEXT_ASK_BGM;
            TextInsert_SetText(flags, name);
            Sound_PlayEffect(SOUND_CONFIRM);
        }
        Dialog_OpenSystemText(message, 1, 0, 12, 7, flags);
        if (flags & DIALOG_NO_QUESTION) {
            task->state = LIST_REFUSED;
        } else {
            task->state = LIST_ANSWER;
        }
        break;
    }

    case LIST_ANSWER: {
        s32 answer = Dialog_GetAnswer();

        if (Dialog_IsWindowMoving() == 0 && (Keys_Pressed() & KEY_B)) {
            Sound_PlayEffect(SOUND_CANCEL);
            answer = 1;
        }
        if (answer < 0) {
            return;
        }
        Dialog_Close();
        if (answer != 0) {
            task->state = LIST_BACK;
            return;
        }
        if (task->boards == BOARDS_TERRAIN) {
            Dialog_OpenSystemText(TEXT_TERRAIN_SET, 1, 0, 12, 7, DIALOG_NO_QUESTION);
        } else {
            Farm_SetBgmBoard(task->farm, BoardList_GetBoard());
            Sound_PlayMusic(BgmBoard_GetMusic(Farm_GetBgmBoard(task->farm)));
            if (task->entries[task->cursor].board == 0) {
                Dialog_OpenSystemText(TEXT_USUAL_BGM_SET, 1, 0, 12, 7, DIALOG_NO_QUESTION);
            } else {
                Dialog_OpenSystemText(TEXT_BGM_SET, 1, 0, 12, 7, DIALOG_NO_QUESTION);
            }
        }
        task->state = LIST_DONE;
        break;
    }

    case LIST_REFUSED:
        if (Dialog_GetAnswer() < 0) {
            return;
        }
        Dialog_Close();
        task->state = LIST_BACK;
        break;

    case LIST_BACK:
        SpriteGroup_SetAnim(task->sprites, LIST_MARK_LEFT, 0, ANIM_FOREVER);
        SpriteGroup_SetAnim(task->sprites, LIST_MARK_RIGHT, 2, ANIM_FOREVER);
        SpriteGroup_Show(task->sprites, LIST_BUTTON_BACK);
        task->state = LIST_CHOOSE;
        break;

    case LIST_DONE:
        if (Dialog_GetAnswer() < 0) {
            return;
        }
        Dialog_Close();
        task->result = LIST_CHOSEN;
        task->state = LIST_OVER;
        break;

    case LIST_EMPTY:
        Sound_PlayEffect(SOUND_ERROR);
        if (task->boards == BOARDS_TERRAIN) {
            Dialog_OpenSystemText(TEXT_NO_TERRAIN_BOARDS, 1, 0, 12, 7, DIALOG_NO_QUESTION);
        } else {
            Dialog_OpenSystemText(TEXT_NO_BGM_BOARDS, 1, 0, 12, 7, DIALOG_NO_QUESTION);
        }
        task->state = LIST_EMPTY_TOLD;
        break;

    case LIST_EMPTY_TOLD:
        if (Dialog_GetAnswer() < 0) {
            return;
        }
        Dialog_Close();
        task->result = LIST_CANCELLED;
        task->state = LIST_OVER;
        break;
    }
}

/* 0x0228998C makes the entries: the boards that the farm owns. For BGM Boards the first entry is the usual music, if a board is in use */
void BoardList_Fill(BoardListTask *task)
{
    BoardEntry *entries;
    s32 i;
    s32 count;

    if (task->entries != 0) {
        BoardList_Free(task);
    }
    task->count = 0;
    entries = HeapAlloc(TERRAIN_COUNT * sizeof(BoardEntry), 4);
    task->entries = entries;
    for (i = 0; i < TERRAIN_COUNT; i++) {
        task->entries[i].board = -1;
    }
    if (task->boards == BOARDS_TERRAIN) {
        u32 owned = Farm_GetTerrainBoards(task->farm);  /* one bit for each board */

        count = 0;
        for (i = 0; i < TERRAIN_COUNT; i++) {
            if (i != 0 && (owned & (1 << i))) {
                task->entries[count].board = i;
                task->entries[count].name = Farm_GetBoardName(task->entries[count].board);
                task->entries[count].icon = task->entries[count].board == Farm_GetTerrain(task->farm) ? ICON_IN_USE : ICON_BOARD;
                count++;
            }
        }
    } else {
        u32 owned = Farm_GetBgmBoards(task->farm);

        count = 0;
        if (Farm_GetBgmBoard(task->farm) != 0) {
            task->entries[0].board = count;     /* count is 0 here, and the ROM stores it as the number 0 and as ICON_NONE */
            task->entries[0].name = Farm_GetBoardName(task->entries[0].board + TERRAIN_COUNT);
            task->entries[0].icon = count;
            count++;
        }
        for (i = 1; i < BGM_BOARD_COUNT; i++) {
            if (owned & (1 << i)) {
                task->entries[count].board = i;
                task->entries[count].name = Farm_GetBoardName(task->entries[count].board + TERRAIN_COUNT);
                task->entries[count].icon = task->entries[count].board == Farm_GetBgmBoard(task->farm) ? ICON_IN_USE : ICON_BOARD;
                count++;
            }
        }
    }
    task->count = count;
    task->cursor = 0;
    task->top = 0;
    task->row = 0;
}

/* 0x02289BA8 frees the entries */
void BoardList_Free(BoardListTask *task)
{
    BoardEntry *entries = task->entries;

    if (entries != 0) {
        HeapFree(entries);
        task->entries = 0;
    }
    task->count = 0;
    task->cursor = 0;
    task->top = 0;
    task->row = 0;
}

/* 0x02289BF8 draws the six rows from the top one on */
void BoardList_Draw(BoardListTask *task)
{
    Box8 box;
    s32 i;
    u16 tile;
    s32 top;

    tile = 0;
    box = sBoardRowText;
    Window_DrawFrameGraphic(task->window, task->graphic, sBoardFrameRect, 0, 0);
    if (task->entries == 0) {
        return;
    }
    top = task->top;
    for (i = 0; i < ROWS && top + i < task->count; i++) {
        if (task->entries[i + top].board == -1) {
            break;
        }
        Window_DrawFrameTextColored(task->window, box.x, box.y, box.w, box.h, task->entries[i + top].name, tile, 8, 3, FONT_00,
                                    DRAW_NORMAL);
        tile += box.w * box.h;
        switch (task->entries[i + top].icon) {
        case ICON_NONE:
            SpriteGroup_MoveX(task->sprites, i + LIST_ROW_ICONS, OFF_SCREEN, MOVE_AT_ONCE);
            break;
        case ICON_BOARD:
            SpriteGroup_SetAnim(task->sprites, i + LIST_ROW_ICONS, 0, 1);
            SpriteGroup_MoveX(task->sprites, i + LIST_ROW_ICONS, ROW_ICON_X, MOVE_AT_ONCE);
            break;
        case ICON_IN_USE:
            SpriteGroup_SetAnim(task->sprites, i + LIST_ROW_ICONS, 1, 1);
            SpriteGroup_MoveX(task->sprites, i + LIST_ROW_ICONS, ROW_ICON_X, MOVE_AT_ONCE);
            break;
        }
        box.y += box.h;
    }
    for (; i < ROWS; i++) {
        SpriteGroup_MoveX(task->sprites, i + LIST_ROW_ICONS, OFF_SCREEN, MOVE_AT_ONCE);
    }
}

/* 0x02289E10 the task of the screen, 0 if there is none */
void *BoardScreen_GetTask(void)
{
    if (sBoardScreen.task != 0) {
        return Task_GetById(sBoardScreen.task);
    }
    return 0;
}

/* 0x02289E34 opens list and numbers for a farm. boards: BOARDS_... */
void BoardScreen_Open(void *farm, s32 boards)
{
    BoardScreenTask *task = Task_Create(BoardScreen_Task, TASK_PRIORITY);

    task->onEnd = BoardScreen_End;
    task->farm = farm;
    task->boards = boards;
    task->state = SCREEN_START;
    task->shownBoard = -1;
    task->wait = 0;
    BoardScreen_Init(task);
    sBoardScreen.task = Task_GetId(task);
}

/* 0x02289E98 1 when the screen is gone */
s32 BoardScreen_IsClosed(void)
{
    return sBoardScreen.task == 0;
}

/* 0x02289EB4 makes the farm that only shows what a board would bring: empty, with the terrain and the music of a new one */
void BoardScreen_Init(BoardScreenTask *task)
{
    task->state = SCREEN_START;
    MI_CpuFill8(&sBoardScreen.preview, 0, sizeof(SaveFarm));
    sBoardScreen.preview.id = SaveData_NextId();
    Farm_SetTerrain(&sBoardScreen.preview, 0);
    Farm_SetBgmBoard(&sBoardScreen.preview, 0);
    task->shownBoard = -1;
    task->wait = 0;
}

/* 0x02289F10 runs when the task ends */
void BoardScreen_End(void)
{
    Task_GetCurrent();
    sBoardScreen.task = 0;
}

/* 0x02289F2C opens the list, shows the numbers of the board under the cursor on the main screen when keys and pen rest, and after the
 * choice of a Terrain Board draws the farm anew. Then the list opens again; only cancelling ends it */
void BoardScreen_Task(void)
{
    BoardScreenTask *task = BoardScreen_GetTask();

    switch (task->state) {
    case SCREEN_START:
        BoardList_Open(task->farm, task->boards);
        task->state = SCREEN_OPEN_STATS;
        return;

    case SCREEN_OPEN_STATS:
        if (task->boards == BOARDS_TERRAIN) {
            FarmStats_Open(FARM_STATS_MAIN | FARM_STATS_FOR_TERRAIN, 0, 0);
        } else {
            FarmStats_Open(FARM_STATS_MAIN | FARM_STATS_FOR_BGM, 0, 0);
        }
        task->state = SCREEN_CHOOSE;
        return;

    case SCREEN_CHOOSE: {
        s32 board;
        s32 result;

        if ((Keys_Held() & KEYS_ALL_DIRECTIONS) == 0 && Touch_IsHeld() == 0) {
            if (task->wait > 0) {
                task->wait--;
            }
        } else {
            task->wait = WAIT_FRAMES;
        }
        if (task->wait == 0) {
            board = BoardList_GetBoard();
            if (board != task->shownBoard) {
                if (task->boards == BOARDS_TERRAIN) {
                    Farm_SetTerrain(&sBoardScreen.preview, board);
                    FarmStats_Set(FARM_PAGE_TERRAIN, &sBoardScreen.preview, 0, 0);
                } else {
                    Farm_SetBgmBoard(&sBoardScreen.preview, board);
                    FarmStats_Set(FARM_PAGE_BGM, &sBoardScreen.preview, 0, 0);
                }
                task->shownBoard = board;
            }
        }
        result = BoardList_GetResult();
        if (result == LIST_CANCELLED) {
            task->state = SCREEN_CLOSE;
            return;
        }
        if (result != LIST_CHOSEN) {
            return;
        }
        task->chosenBoard = BoardList_GetBoard();
        BoardList_Close();
        task->state = SCREEN_CHOSEN;
        return;
    }

    case SCREEN_CLOSE:
        FarmStats_Close(1, 0);
        BoardList_Close();
        task->state = SCREEN_CLOSING;
        return;

    case SCREEN_CLOSING:
        if (FarmStats_IsClosed() == 0 || BoardList_IsClosed() == 0) {
            return;
        }
        Task_EndById(sBoardScreen.task);
        return;

    case SCREEN_CHOSEN:
        if (BoardList_IsClosed() == 0) {
            return;
        }
        if (task->boards == BOARDS_TERRAIN) {
            task->state = SCREEN_NEW_TERRAIN;
            return;
        }
        task->state = SCREEN_AGAIN;
        return;

    case SCREEN_AGAIN:
        task->state = SCREEN_REOPEN_LIST;
        return;

    case SCREEN_NEW_TERRAIN:
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = SCREEN_FADE_OUT;
        return;

    case SCREEN_FADE_OUT:
        if (Screen_IsFading(SCREEN_SUB) == 1) {
            return;
        }
        FarmMap_HideGoods();
        FarmMap_HideMembers();
        FarmMap_Close();
        task->state = SCREEN_CLOSE_MAP;
        return;

    case SCREEN_CLOSE_MAP:
        if (FarmMap_IsClosed() == 0) {
            return;
        }
        Farm_SetTerrain(task->farm, task->chosenBoard);
        task->state = SCREEN_OPEN_MAP;
        return;

    case SCREEN_OPEN_MAP:
        FarmMap_Open(Farm_GetTerrain(task->farm), FARM_MAP_SUB, 0);
        FarmMap_ShowGoods(task->farm->goods, gSaveData.farmGoods);
        FarmMap_ShowMembers(task->farm->members, gSaveData.digimon, FARM_MAP_SHUFFLED);
        Sound_PlayEffect(SOUND_NEW_TERRAIN);
        task->state = SCREEN_FADE_IN;
        /* fall through */

    case SCREEN_FADE_IN:
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        FarmMap_StartTour();
        task->state = SCREEN_FADING_IN;
        return;

    case SCREEN_FADING_IN:
        if (Screen_IsFading(SCREEN_SUB) != 1) {
            task->state = SCREEN_REOPEN_LIST;
        }
        return;

    case SCREEN_REOPEN_LIST:
        BoardList_Open(task->farm, task->boards);
        task->state = SCREEN_CHOOSE;
        return;
    }
}

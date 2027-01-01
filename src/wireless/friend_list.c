/* arm9 0x020D49C8-0x020D5760, 14 functions: FriendList_, the scrolling list of the friends, on the sub screen. */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/save_block.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

enum {
    GRAPHIC_LIST = 0x99,        /* of both windows */
    IMAGE_OK_BUTTON = 0x17b,
    IMAGE_VERSION = 0x203,      /* animations: Dawn, Dusk, not known */
    IMAGE_TITLE = 0x213
};

enum {
    VISIBLE_ROWS = 6,
    ROW_HEIGHT = 16,            /* pixels */
    FIRST_ROW_Y = 40,           /* of the cursor */
    VERSION_X = 104,            /* the sign for the game of a friend */
    ARROWS_X = 156,
    SCROLL_BAR_Y = 32,          /* highest place of the knob; it moves over 96 pixels */
    VERSION_UNKNOWN = 2         /* FriendListRow.version */
};

/* gFriendListSprites. All pictures were looked at. */
enum {
    LIST_SPRITE_TITLE = 0,
    LIST_SPRITE_BACK = 1,
    LIST_SPRITE_OK = 2,
    LIST_SPRITE_CURSOR_LEFT = 3,
    LIST_SPRITE_CURSOR_RIGHT = 4,
    LIST_SPRITE_ARROW_UP = 5,
    LIST_SPRITE_ARROW_DOWN = 6,
    LIST_SPRITE_SCROLL_BAR = 7,
    LIST_SPRITE_VERSION = 8,    /* six, one for each visible row: the game of the friend */
    LIST_SPRITE_COUNT = 14
};

/* what the player did in this frame */
enum {
    INPUT_OK = 1,
    INPUT_BACK = 2,
    INPUT_UP = 8,
    INPUT_DOWN = 0x10,
    INPUT_PAGE_UP = 0x20,
    INPUT_PAGE_DOWN = 0x40,
    INPUT_ROW_TOUCHED = 0x100,
    INPUT_SCROLLED = 0x200
};

/* ---- types ---- */

/* one friend, 0x12 bytes */
typedef struct {
    s16 version;                /* the game: VERSION_, < 0 = no friend in this row */
    u16 name[8];
} FriendListRow;

/* the task FriendList_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 state;                  /* 0x1c: nobody reads it */
    s32 answer;                 /* 0x20: FRIEND_LIST_ */
    s32 isActive;               /* 0x24 */
    s8 graphic;                 /* 0x28: of both windows, < 0 = none */
    u8 listWindow;              /* 0x29: NO_WINDOW = none */
    u8 countWindow;             /* 0x2a */
    u8 pad2b;
    s32 sprites;                /* 0x2c: group, -1 = none */
    s16 cursor;                 /* 0x30: row of the whole list */
    s16 top;                    /* 0x32: first visible row */
    s16 cursorRow;              /* 0x34: the cursor's place among the visible rows */
    u8 pad36[2];
    FriendListRow *rows;        /* 0x38: MAX_FRIENDS */
    s32 count;                  /* 0x3c */
} FriendListTask;

/* ---- the functions of this file ---- */

FriendListTask *FriendList_GetTask(void);
void FriendList_Init(FriendListTask *task);
void FriendList_End(void);
void FriendList_Task(void);
void FriendList_Load(FriendListTask *task);
void FriendList_Free(FriendListTask *task);
void FriendList_Draw(FriendListTask *task);

/* ---- tables and variables ---- */

/* .rodata, in tiles */
/* 0x0211C054 First row, for the pen */
const Box8 gFriendListTouchRow = {13, 5, 14, 2};
/* 0x0211C058 First name in the window */
const Box8 gFriendListNameBox = {4, 5, 12, 2};
/* 0x0211C05C Part of the graphic that is drawn behind the names */
const Rect16 gFriendListFrame = {11, 24, 21, 24};

/* .data */
/* 0x0212EB58 "ERR", the name if there is no list */
u16 gFriendListErrorText[4] = {LETTER_A + 4, LETTER_A + 17, LETTER_A + 17, LETTER_END};
/* 0x0212EB60 LIST_SPRITE_ */
SpriteEntry gFriendListSprites[LIST_SPRITE_COUNT] = {
    {IMAGE_TITLE, 200, 28, 0, 0, 0, 0, 4, ANIM_FOREVER, 0},
    {IMAGE_BACK, 8, 192, 2, 0, 0, 0, 0, ANIM_FOREVER, 0},
    {IMAGE_OK_BUTTON, 88, 144, 1, 0, 0, 0, 0, ANIM_FOREVER, 0},
    {IMAGE_MARK, 104, 40, 3, 0, 0, 1, 0, ANIM_FOREVER, 0},
    {IMAGE_MARK, 216, 40, 3, 0, 0, 1, 2, ANIM_FOREVER, 0},
    {IMAGE_ARROW_UP, 156, 32, 3, 0, 0, 1, 0, ANIM_FOREVER, 0},
    {IMAGE_ARROW_UP, 156, 136, 3, 0, 0, 1, 1, ANIM_FOREVER, 0},     /* its other animation points down */
    {IMAGE_SCROLL_KNOB, 232, 32, 3, 0, 0, 1, 0, ANIM_FOREVER, 0},
    {IMAGE_VERSION, 104, 40, 4, 0, 0, 1, 0, 1, 0},
    {IMAGE_VERSION, 104, 56, 4, 0, 0, 1, 0, 1, 0},
    {IMAGE_VERSION, 104, 72, 4, 0, 0, 1, 0, 1, 0},
    {IMAGE_VERSION, 104, 88, 4, 0, 0, 1, 0, 1, 0},
    {IMAGE_VERSION, 104, 104, 4, 0, 0, 1, 0, 1, 0},
    {IMAGE_VERSION, 104, 120, 4, 0, 0, 1, 0, 1, 0},
};

/* .bss */
/* 0x021F8160 Number of the task, 0 = none */
u32 gFriendListTask;

/* ---- functions ---- */

/* 0x020D49C8 The task, 0 = none */
FriendListTask *FriendList_GetTask(void)
{
    if (gFriendListTask != 0) {
        return Task_GetById(gFriendListTask);
    }
    return 0;
}

/* 0x020D49EC Opens the list. Its caller has loaded FONT_00 and FONT_S for the sub screen. */
void FriendList_Start(void)
{
    FriendListTask *task = Task_Create(FriendList_Task, 0x110);

    task->onEnd = FriendList_End;
    task->graphic = -1;
    task->listWindow = NO_WINDOW;
    task->countWindow = NO_WINDOW;
    task->sprites = -1;
    FriendList_Init(task);
    gFriendListTask = Task_GetId(task);
}

/* 0x020D4A44 Closes the list */
void FriendList_Stop(void)
{
    if (gFriendListTask != 0) {
        Task_EndById(gFriendListTask);
    }
}

/* 0x020D4A64 1 = the list is closed */
s32 FriendList_IsClosed(void)
{
    return gFriendListTask == 0;
}

/* 0x020D4A80 The row under the cursor. It is also the place in the friend list, which has no gaps. */
s32 FriendList_GetChoice(void)
{
    return FriendList_GetTask()->cursor;
}

/* 0x020D4A90 The name under the cursor */
u16 *FriendList_GetChosenName(void)
{
    FriendListTask *task = FriendList_GetTask();

    if (task->rows != 0) {
        return task->rows[task->cursor].name;
    }
    return gFriendListErrorText;
}

/* 0x020D4AC0 FRIEND_LIST_: what the player decided in this frame */
s32 FriendList_GetAnswer(void)
{
    return FriendList_GetTask()->answer;
}

/* 0x020D4AD0 FRIEND_LIST_PAUSED: no input, cursor still, no buttons; FRIEND_LIST_ACTIVE: all back */
void FriendList_SetMode(s32 mode)
{
    FriendListTask *task = FriendList_GetTask();

    if (mode == FRIEND_LIST_PAUSED) {
        task->isActive = 0;
        SpriteGroup_SetAnim(task->sprites, LIST_SPRITE_CURSOR_LEFT, 1, 1);
        SpriteGroup_SetAnim(task->sprites, LIST_SPRITE_CURSOR_RIGHT, 3, 1);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_BACK);
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_OK);
    } else if (mode == FRIEND_LIST_ACTIVE) {
        task->isActive = 1;
        SpriteGroup_SetAnim(task->sprites, LIST_SPRITE_CURSOR_LEFT, 0, ANIM_FOREVER);
        SpriteGroup_SetAnim(task->sprites, LIST_SPRITE_CURSOR_RIGHT, 2, ANIM_FOREVER);
        SpriteGroup_Show(task->sprites, LIST_SPRITE_BACK);
        SpriteGroup_Show(task->sprites, LIST_SPRITE_OK);
    }
}

/* 0x020D4B88 Opens the two windows, makes the sprites, loads and draws the names */
void FriendList_Init(FriendListTask *task)
{
    WindowDesc listDesc;
    WindowDesc countDesc;

    task->cursor = 0;
    task->top = 0;
    task->cursorRow = 0;
    task->graphic = WindowGraphic_LoadSub(GRAPHIC_LIST, NEW_TILES, 2);
    listDesc.flags = WINDOW_SUB | WINDOW_NO_TEXT;
    listDesc.x = 11;
    listDesc.y = 0;
    listDesc.graphic = task->graphic;
    listDesc.graphicX = 11;
    listDesc.graphicY = 24;
    listDesc.width = 21;
    listDesc.height = 24;
    listDesc.textFill = 0;
    listDesc.frameFill = 0;
    listDesc.textTiles = NO_TILES;
    listDesc.frameTiles = 288;
    listDesc.objTiles = NO_TILES;
    listDesc.callback = 0;
    task->listWindow = Window_Open(&listDesc);
    countDesc.flags = WINDOW_SUB | WINDOW_NO_TEXT;
    countDesc.x = 25;
    countDesc.y = 18;
    countDesc.graphic = task->graphic;
    countDesc.graphicX = 25;
    countDesc.graphicY = 18;
    countDesc.width = 9;
    countDesc.height = 2;
    countDesc.textFill = 0;
    countDesc.frameFill = 0;
    countDesc.textTiles = NO_TILES;
    countDesc.frameTiles = 18;
    countDesc.objTiles = NO_TILES;
    countDesc.callback = 0;
    task->countWindow = Window_Open(&countDesc);
    task->sprites = SpriteGroup_Create(gFriendListSprites, LIST_SPRITE_COUNT, 0, GROUP_SCREEN_SUB);
    task->answer = FRIEND_LIST_NOTHING;
    FriendList_Load(task);
    FriendList_Draw(task);
    SpriteGroup_MoveX(task->sprites, LIST_SPRITE_ARROW_UP, OFF_SCREEN, MOVE_AT_ONCE);
    SpriteGroup_MoveX(task->sprites, LIST_SPRITE_ARROW_DOWN, OFF_SCREEN, MOVE_AT_ONCE);
    task->state = 0;
}

/* 0x020D4CF4 Runs when the task ends. It does not free the rows. */
void FriendList_End(void)
{
    FriendListTask *task = Task_GetCurrent();

    if (task->listWindow != NO_WINDOW) {
        Window_Close(task->listWindow);
        task->listWindow = NO_WINDOW;
    }
    if (task->countWindow != NO_WINDOW) {
        Window_Close(task->countWindow);
        task->countWindow = NO_WINDOW;
    }
    if (task->graphic >= 0) {
        Graphic_Release(task->graphic);
        task->graphic = -1;
    }
    if (task->sprites >= 0) {
        SpriteGroup_Delete(task->sprites);
        task->sprites = -1;
    }
    gFriendListTask = 0;
}

/* 0x020D4D74 The task: pen and keys, scrolling, sprites */
void FriendList_Task(void)
{
    FriendListTask *task = Task_GetCurrent();
    Box8 touchRow;
    s32 input;                  /* INPUT_; at the end also the number of friends */
    s32 oldCursor;
    s32 touchedRow;
    s32 row;
    s16 newTop;
    float pixelsPerRow;
    s16 oldCursorRow;
    s16 oldTop;
    u32 touchY;
    u32 touchX;                 /* for the scroll bar also the highest first row */

    task->answer = FRIEND_LIST_NOTHING;
    input = 0;
    if (task->isActive == 0) {
        return;
    }
    if (task->count <= VISIBLE_ROWS) {
        SpriteGroup_Hide(task->sprites, LIST_SPRITE_SCROLL_BAR);
    } else {
        SpriteGroup_Show(task->sprites, LIST_SPRITE_SCROLL_BAR);
    }
    oldCursor = task->cursor;

    if (Touch_IsHeld() != 0) {
        touchX = Touch_GetX();
        touchY = Touch_GetY();
        touchRow = gFriendListTouchRow;
        touchedRow = Rows_FindAt(touchRow, VISIBLE_ROWS, touchX, touchY);
        if (task->count < VISIBLE_ROWS && touchedRow >= task->count) {
            touchedRow = -1;
        }
        if (Touch_IsPressed() != 0) {
            switch (SpriteGroup_FindAt(task->sprites, -1, touchX, touchY)) {
            case LIST_SPRITE_TITLE:
            case LIST_SPRITE_CURSOR_LEFT:
            case LIST_SPRITE_CURSOR_RIGHT:
                break;
            case LIST_SPRITE_BACK:
                input |= INPUT_BACK;
                break;
            case LIST_SPRITE_OK:
                input |= INPUT_OK;
                break;
            case LIST_SPRITE_ARROW_UP:
                if (task->top > 0) {
                    task->top--;
                    input |= INPUT_SCROLLED;
                    task->cursor--;
                }
                break;
            case LIST_SPRITE_ARROW_DOWN:
                if (task->top < task->count - VISIBLE_ROWS) {
                    task->top++;
                    input |= INPUT_SCROLLED;
                    task->cursor++;
                }
                break;
            }
        }
        if (input == 0 && touchedRow >= 0) {
            input |= INPUT_ROW_TOUCHED;
            task->cursor = (s16)(task->top + touchedRow);
        }
        /* the scroll bar */
        if (input == 0 && task->count > VISIBLE_ROWS && touchX >= 232 && touchX <= 248 && touchY >= SCROLL_BAR_Y &&
            touchY <= 144) {
            touchX = (u32)(task->count - VISIBLE_ROWS);
            pixelsPerRow = 96.0f / (s32)touchX;
            newTop = (s16)((s32)(touchY - (SCROLL_BAR_Y + 8)) / pixelsPerRow);
            if (newTop < 0) {
                newTop = 0;
            }
            if (newTop > (s32)touchX) {
                newTop = (s16)touchX;
            }
            row = task->cursor - task->top;
            input |= INPUT_SCROLLED;
            task->top = newTop;
            task->cursor = (s16)(newTop + row);
        }
    } else {
        if (Keys_Pressed() & KEY_B) {
            input |= INPUT_BACK;
        } else if (Keys_Pressed() & KEY_X) {
            input |= INPUT_OK;
        } else if (Keys_RepeatedUntilEnd(KEY_UP, task->cursor == 0)) {
            input |= INPUT_UP;
        } else if (Keys_RepeatedUntilEnd(KEY_DOWN, task->cursor == task->count - 1)) {
            input |= INPUT_DOWN;
        } else if (Keys_Repeated() & KEY_LEFT) {
            input |= INPUT_PAGE_UP;
        } else if (Keys_Repeated() & KEY_RIGHT) {
            input |= INPUT_PAGE_DOWN;
        }
    }

    if (input & INPUT_BACK) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->answer = FRIEND_LIST_BACK;
        return;
    }
    if (input & INPUT_OK) {
        Sound_PlayEffect(SOUND_CONFIRM);
        task->answer = FRIEND_LIST_CHOSEN;
        return;
    }

    if (input != 0) {
        oldCursorRow = task->cursorRow;
        oldTop = task->top;
        if (input & INPUT_UP) {
            task->cursor = (s16)((task->cursor + task->count - 1) % task->count);
        } else if (input & INPUT_DOWN) {
            task->cursor = (s16)((task->cursor + task->count + 1) % task->count);
        } else if (input & INPUT_PAGE_UP) {
            if (task->count <= VISIBLE_ROWS) {
                if (task->cursor != 0) {
                    task->cursor = 0;
                }
            } else {
                row = task->cursor - oldTop;
                if (oldTop == 0) {
                    row = 0;
                } else {
                    task->top = (s16)(oldTop - VISIBLE_ROWS);
                    if (task->top < 0) {
                        task->top = 0;
                    }
                }
                task->cursor = (s16)(task->top + row);
            }
        } else if (input & INPUT_PAGE_DOWN) {
            if (task->count <= VISIBLE_ROWS) {
                if (task->cursor != task->count - 1) {
                    task->cursor = (s16)(task->count - 1);
                }
            } else {
                row = task->cursor - oldTop;
                if (oldTop == task->count - VISIBLE_ROWS) {
                    row = VISIBLE_ROWS - 1;
                } else {
                    task->top = (s16)(oldTop + VISIBLE_ROWS);
                    if (task->top >= task->count - VISIBLE_ROWS) {
                        task->top = (s16)(task->count - VISIBLE_ROWS);
                    }
                }
                task->cursor = (s16)(task->top + row);
            }
        }

        /* the visible part follows the cursor */
        if (task->cursor < task->top || task->cursor >= task->top + VISIBLE_ROWS) {
            if (task->cursor < task->top) {
                task->top = task->cursor;
            } else if (task->cursor >= task->top + VISIBLE_ROWS) {
                task->top = (s16)(task->cursor - (VISIBLE_ROWS - 1));
            }
        }

        if (task->cursor < task->top || task->cursor >= task->top + VISIBLE_ROWS) {
            if (task->cursor < task->top) {
                task->cursorRow = 0;
            } else if (task->cursor >= task->top + VISIBLE_ROWS) {
                task->cursorRow = VISIBLE_ROWS - 1;
            }
        } else {
            task->cursorRow = (s16)(task->cursor - task->top);
        }

        if (oldCursorRow != task->cursorRow) {
            SpriteGroup_MoveY(task->sprites, LIST_SPRITE_CURSOR_LEFT, task->cursorRow * ROW_HEIGHT + FIRST_ROW_Y, MOVE_HALFWAY);
            SpriteGroup_MoveY(task->sprites, LIST_SPRITE_CURSOR_RIGHT, task->cursorRow * ROW_HEIGHT + FIRST_ROW_Y, MOVE_HALFWAY);
        }
        if (oldTop != task->top || (input & INPUT_SCROLLED)) {
            FriendList_Draw(task);
        }

        input = task->count;
        if (input > VISIBLE_ROWS) {
            SpriteGroup_MoveY(task->sprites, LIST_SPRITE_SCROLL_BAR,
                              (s32)(96.0f * task->top / (input - VISIBLE_ROWS)) + SCROLL_BAR_Y, MOVE_HALFWAY);
        }

        if (oldCursorRow != task->cursorRow || oldCursor != task->cursor) {
            Sound_PlayEffect(SOUND_CURSOR);
        }
    }

    if (task->top == 0) {
        SpriteGroup_MoveX(task->sprites, LIST_SPRITE_ARROW_UP, OFF_SCREEN, MOVE_AT_ONCE);
    } else {
        SpriteGroup_MoveX(task->sprites, LIST_SPRITE_ARROW_UP, ARROWS_X, MOVE_AT_ONCE);
    }
    if (task->top >= task->count - VISIBLE_ROWS) {
        SpriteGroup_MoveX(task->sprites, LIST_SPRITE_ARROW_DOWN, OFF_SCREEN, MOVE_AT_ONCE);
    } else {
        SpriteGroup_MoveX(task->sprites, LIST_SPRITE_ARROW_DOWN, ARROWS_X, MOVE_AT_ONCE);
    }
}

/* 0x020D532C Copies names and games out of the friend list of the save data, cursor to the first row */
void FriendList_Load(FriendListTask *task)
{
    s32 i;
    s32 count;
    FriendName friendName;
    u16 *end;

    if (task->rows != 0) {
        FriendList_Free(task);
    }
    task->count = 0;
    task->rows = HeapAlloc(MAX_FRIENDS * sizeof(FriendListRow), 4);
    for (i = 0; i < MAX_FRIENDS; i++) {
        task->rows[i].version = -1;
    }
    count = 0;
    for (i = 0; i < MAX_FRIENDS; i++) {
        if (FriendRoster_GetKind(gSaveData.friendRoster, i) >= 1) {
            FriendRoster_GetName(gSaveData.friendRoster, i, &friendName);
            task->rows[count].version = friendName.version & 0xf;
            end = Letters_FromUnicode(friendName.text, task->rows[count].name, friendName.length);
            *end = LETTER_END;
            count++;
        }
    }
    task->count = count;
    task->cursor = 0;
    task->top = 0;
    task->cursorRow = 0;
}

/* 0x020D546C Frees the rows */
void FriendList_Free(FriendListTask *task)
{
    if (task->rows != 0) {
        HeapFree(task->rows);
        task->rows = 0;
    }
    task->count = 0;
    task->cursor = 0;
    task->top = 0;
    task->cursorRow = 0;
}

/* 0x020D54BC Draws the visible names with the sprites of their games, and the count "n/16" */
void FriendList_Draw(FriendListTask *task)
{
    u16 countText[8];
    Box8 box;
    u16 *text;
    u16 *end;
    s32 row;
    s32 top;
    u16 tile;

    box = gFriendListNameBox;
    tile = 0;
    if (task->listWindow != NO_WINDOW) {
        Window_DrawFrameGraphic(task->listWindow, task->graphic, gFriendListFrame, 0, 0);
        if (task->rows == 0) {
            return;
        }
        top = task->top;
        for (row = 0; row < VISIBLE_ROWS && top + row < task->count; row++) {
            if (task->rows[top + row].version < 0) {
                break;
            }
            Window_DrawFrameTextColored(task->listWindow, box.x, box.y, box.w, box.h, task->rows[top + row].name, tile, 2, 3,
                                        FONT_00, DRAW_NORMAL);
            tile = tile + box.w * box.h;
            switch (task->rows[top + row].version) {
            case VERSION_DAWN:
                SpriteGroup_SetAnim(task->sprites, row + LIST_SPRITE_VERSION, 0, 1);
                SpriteGroup_MoveX(task->sprites, row + LIST_SPRITE_VERSION, VERSION_X, MOVE_AT_ONCE);
                break;
            case VERSION_DUSK:
                SpriteGroup_SetAnim(task->sprites, row + LIST_SPRITE_VERSION, 1, 1);
                SpriteGroup_MoveX(task->sprites, row + LIST_SPRITE_VERSION, VERSION_X, MOVE_AT_ONCE);
                break;
            case VERSION_UNKNOWN:
                SpriteGroup_SetAnim(task->sprites, row + LIST_SPRITE_VERSION, 2, 1);
                SpriteGroup_MoveX(task->sprites, row + LIST_SPRITE_VERSION, VERSION_X, MOVE_AT_ONCE);
                break;
            }
            box.y += box.h;
        }
        for (; row < VISIBLE_ROWS; row++) {
            SpriteGroup_MoveX(task->sprites, row + LIST_SPRITE_VERSION, OFF_SCREEN, MOVE_AT_ONCE);
        }
    }
    if (task->countWindow == NO_WINDOW) {
        return;
    }
    text = Text_FromNumber(task->count, 2, countText, 0);
    text[0] = LETTER_SLASH;
    text[1] = LETTER_SPACE;
    end = Text_FromNumber(MAX_FRIENDS, 2, text + 2, 0);
    end[0] = LETTER_END;
    Window_DrawFrameText(task->countWindow, 0, 0, 6, 2, countText, 0, FONT_S, DRAW_FIXED_WIDTH);
}

/* Overlay 15: two things that the scripts of the maps start on the sub screen.
 *   AreaSave_  command save_at_area: saves the game with the area in which the player will stand after loading
 *   Notice_    commands notice_open, notice_text, notice_close: a window with a text, which slides in; the player reads
 *              it, confirms it or chooses one of its lines. The answer stands in SCRIPT_VAR_NOTICE_ANSWER.
 * In all of them the thread of the script sleeps until the thing is done.
 *
 * .text 0x022A4CA0-0x022A5740, .rodata 0x022A5740-0x022A5790, .bss 0x022A57A0-0x022A57C0.
 * A name that is not proven has "guess" in its comment. */
#include "types.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/maps.h"
#include "shared/menu.h"
#include "shared/save.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* AreaSaveTask.state */
enum {
    SAVE_KEEP_MAP = 0,          /* writes down where the player is and takes the map off the sub screen */
    SAVE_SET_UP_SCREEN = 1,
    SAVE_START_DIALOG = 500,
    SAVE_WAIT_DIALOG = 501,
    SAVE_OVER = 10000
};

/* NoticeTask.state */
enum {
    NOTICE_SLIDE_IN = 0,
    NOTICE_SLIDING_IN = 1,
    NOTICE_IDLE = 300,          /* waits for the next command */
    NOTICE_WRITE = 500,
    NOTICE_WAIT_ANSWER = 600,
    NOTICE_ANSWERED = 700,
    NOTICE_SLIDE_OUT = 10000,
    NOTICE_SLIDING_OUT = 10001
};

/* flags of notice_text; without the first two the player chooses a line of the text */
enum {
    NOTICE_CONFIRM = 1,         /* the player only confirms */
    NOTICE_NO_INPUT = 4,        /* nothing ends the text but the next command, and the thread goes on sleeping */
    NOTICE_NO_CANCEL = 8        /* guess: B shall do nothing. The code tests this bit in the kind and not in the flags,
                                   where it never is */
};

enum {
    NO_SPRITE = -1,
    NO_TEXT_FILE = -1,
    NO_ANSWER = -1,
    OWN_PLACE = -1,             /* notice_open: the place that belongs to the kind */

    SUB_SCREEN_MODE = 2,        /* Screen_SetMode */
    FONT_PALETTE = 15,
    NOTICE_PALETTE = 14,
    FADE_STEP = 32,             /* the largest: the colours are there at once */
    SLIDE_WAY = 24,             /* tiles: the window comes from the upper edge */
    SLIDE_STEP = 3,             /* tiles per frame */
    LINE_HEIGHT = 2,            /* tiles */

    IMAGE_CONFIRM_ARROW = 0x15d,
    MARK_WIDTH = 14,            /* the right IMAGE_MARK stands so far from the right edge */

    FIRST_NUMBERED_TEXT = 10000,    /* from here on Text_GetByNumber, below Text_GetMenuText */
    MENU_TEXT_NO_RESET = 5      /* with this menu text the game forbids the reset by keys */
};

/* ---- types ---- */

typedef struct AreaSaveTask {
    u8 pad00[0x10];
    void *onEnd;                /* 0x10 */
    u8 pad14[8];
    s32 state;                  /* 0x1c: SAVE_... */
    s32 wait;                   /* 0x20: frames; always 0 */
    u8 thread;                  /* 0x24: of the script that waits, NO_THREAD = none */
    s16 area;                   /* 0x26: where the player arrives */
} AreaSaveTask;

typedef struct NoticeTask {
    u8 pad00[0x10];
    void *onEnd;                /* 0x10 */
    u8 pad14[8];
    s32 state;                  /* 0x1c: NOTICE_... */
    u8 pad20[4];
    s16 textNumber;             /* 0x24 */
    s16 firstChoice;            /* 0x26: line on which the cursor starts */
    s16 x;                      /* 0x28: tiles */
    s16 y;                      /* 0x2a */
    u16 kind;                   /* 0x2c: row of gNoticeKinds */
    u16 flags;                  /* 0x2e: NOTICE_CONFIRM... */
    u16 unusedCloseValue;       /* 0x30: operand of notice_close, nobody reads it */
    u8 thread;                  /* 0x32: of the script that waits, NO_THREAD = none */
    u8 pad33;
    u8 graphic;                 /* 0x34 */
    u8 window;                  /* 0x35 */
    s8 lineCount;               /* 0x36 */
    s8 pad37;
    s32 cursor;                 /* 0x38 */
    s8 answer;                  /* 0x3c: number of the line, NO_ANSWER = none yet */
    s8 pad3d;
    s16 leftMark;               /* 0x3e: sprite; for a notice to confirm the arrow */
    s16 rightMark;              /* 0x40: sprite, NO_SPRITE = none */
    s16 markX;                  /* 0x42: of the left mark, pixels */
    s16 markY;                  /* 0x44 */
} NoticeTask;

/* A row of gNoticeKinds; all places and sizes in tiles */
typedef struct NoticeKind {
    s8 x;                       /* place of the window */
    s8 y;
    s8 graphicX;                /* 0x02: part of the graphic */
    s8 graphicY;
    s8 width;
    s8 height;
    s8 textX;                   /* 0x06: in the window */
    s8 textY;
    s8 textWidth;
    s8 textHeight;
    u8 backColor;               /* 0x0a: colour behind the letters */
    u8 pad0b;
    s16 graphic;                /* 0x0c: number for WindowGraphic_LoadSub */
    s16 textFile;               /* 0x0e: file of MSG.PAK that the text number belongs to, NO_TEXT_FILE = by the number */
} NoticeKind;

/* Window (windows.c), as far as this file reads it */
typedef struct NoticeWindow {
    u8 pad0[0xe];
    s16 x;                      /* 0x0e: tiles */
    s16 y;
    s16 width;
    s16 height;
} NoticeWindow;

/* ---- the functions of this file ---- */

void Notice_OnChoiceCursor(s32 unused, s32 line, void *cursor);
void Notice_OnConfirmCursor(s32 unusedPen, s32 unusedChoice, void *cursor);
void AreaSave_OnEnd(void);
void AreaSave_Task(void);
void Notice_Task(void);
void Notice_OnEnd(void);

/* ---- tables and variables ---- */

/* 0x022A5740 five kinds of notices, a NoticeKind each, written as bytes (graphic and textFile have two: -84, 0 = 172).
 * Kinds 0, 2 and 3 take their texts from the files 18, 19 and 20 of MSG.PAK (help about tamers and raising, about battles,
 * about wireless play). Kind 1 is the largest, kind 4 is as 0 with a wider text; both show menu texts and texts by
 * number. */
const s8 gNoticeKinds[5 * sizeof(NoticeKind)] = {
    3, 3, 0, 0, 26, 18, 2, 1, 22, 16, 3, 0, -84, 0, 18, 0,
    2, 2, 0, 0, 26, 20, 1, 1, 24, 18, 3, 0, -86, 0, -1, -1,
    3, 3, 0, 0, 26, 18, 2, 1, 22, 16, 3, 0, -84, 0, 19, 0,
    3, 3, 0, 0, 26, 18, 2, 1, 22, 16, 3, 0, -84, 0, 20, 0,
    3, 3, 0, 0, 26, 18, 1, 1, 24, 16, 3, 0, -84, 0, -1, -1,
};
/* 0x022A57A0 id of the task of the notice window, 0 = there is none */
u32 gNoticeTask;

/* ---- saving at an area ---- */

/* 0x022A4CA0 starts the saving and lets the thread of the script sleep until it is done. area: where the player stands after
 * the game is loaded again. It also sets FLAG_FARM_VIEW_PAUSED, which it does not clear. */
void AreaSave_Start(u8 thread, s16 area)
{
    AreaSaveTask *task = Task_Create((void *)AreaSave_Task, 0x126);

    task->onEnd = (void *)AreaSave_OnEnd;
    task->state = SAVE_KEEP_MAP;
    task->wait = 0;
    task->area = area;
    task->thread = thread;
    if (thread != NO_THREAD) {
        Script_Sleep(thread);
    }
    Flag_Set(FLAG_FARM_VIEW_PAUSED);
}

/* 0x022A4D00 end function of the task: the script goes on */
void AreaSave_OnEnd(void)
{
    AreaSaveTask *task = Task_GetCurrent();

    Font_ReleaseSub(FONT_00);
    Script_Wake(task->thread);
}

/* 0x022A4D20 the task: writes the area, the map and the characters into the save data, clears the sub screen and opens the
 * save dialog on it. Only a game that was saved lets the script go on; after a refused or failed one the task waits for
 * ever, but the dialog is started without the question, so the player cannot refuse. */
void AreaSave_Task(void)
{
    AreaSaveTask *task = Task_GetCurrent();

    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case SAVE_KEEP_MAP:
        Script_SetVar(SCRIPT_VAR_ARRIVAL, task->area);
        Map_Save();
        Character_SaveAll();
        Sprite_DeleteAllSub();
        Character_RemoveAllSub();
        Character_StopSub();
        Map_EndTaskSub();
        task->state++;
        break;
    case SAVE_SET_UP_SCREEN:
        Screen_ClearSub();
        Palette_ClearSub();
        Screen_SetMode(SUB_SCREEN_MODE);
        Window_SetLayersSub(0, 1);
        Font_LoadSub(FONT_00, -1, FONT_PALETTE);
        Palette_FadeInSub(COLORS_BG, PALETTE_COLORS, 0, 0, FADE_STEP);
        Palette_FadeInSub(COLORS_OBJ, PALETTE_COLORS, 0, 0, FADE_STEP);
        task->state = SAVE_START_DIALOG;
        break;
    case SAVE_START_DIALOG:
        SaveDialog_Start(SAVE_DIALOG_SUB, 0, 0, -1);
        task->state++;
        break;
    case SAVE_WAIT_DIALOG:
        if (SaveDialog_GetResult() == SAVE_DIALOG_SAVED) {
            task->state = SAVE_OVER;
        }
        break;
    case SAVE_OVER:
        Task_End(task);
        break;
    }
}

/* ---- the notice window ---- */

/* 0x022A4EB4 opens the window, still empty; nothing if there is one already. kind: row of gNoticeKinds; x, y: tiles,
 * OWN_PLACE = that of the kind. The thread sleeps until the window stands. */
void Notice_Open(u8 thread, u16 kind, s32 x, s32 y)
{
    NoticeTask *task;
    NoticeKind *row;

    if (gNoticeTask != 0) {
        return;
    }
    row = (NoticeKind *)gNoticeKinds + kind;
    task = Task_Create((void *)Notice_Task, 0x107);
    task->onEnd = (void *)Notice_OnEnd;
    gNoticeTask = Task_GetId(task);
    if (x == OWN_PLACE) {
        x = row->x;
    }
    if (y == OWN_PLACE) {
        y = row->y;
    }
    task->state = NOTICE_SLIDE_IN;
    task->x = x;
    task->y = y;
    task->kind = kind;
    task->thread = thread;
    if (thread != NO_THREAD) {
        Script_Sleep(thread);
    }
}

/* 0x022A4F5C the task: slides the window in, writes the texts that Notice_SetText orders, waits for the answer and slides
 * the window out again. With NOTICE_NO_INPUT nothing sets an answer, so the script stays asleep. */
void Notice_Task(void)
{
    NoticeTask *task;
    NoticeKind *kind;
    s32 i;
    NoticeWindow *window;
    WindowDesc desc;
    Rect16 part;
    u16 *text;

    task = Task_GetCurrent();
    kind = (NoticeKind *)gNoticeKinds + task->kind;

    switch (task->state) {
    case NOTICE_SLIDE_IN:
        Window_SetLayersSub(1, 0);
        Font_LoadSub(FONT_00, -1, FONT_PALETTE);
        task->graphic = WindowGraphic_LoadSub(kind->graphic, NEW_TILES, NOTICE_PALETTE);
        desc.flags = WINDOW_SUB | WINDOW_NO_TEXT;
        desc.x = task->x;
        desc.y = task->y - SLIDE_WAY;
        desc.graphic = task->graphic;
        desc.graphicX = kind->graphicX;
        desc.graphicY = kind->graphicY;
        desc.width = kind->width;
        desc.height = kind->height;
        desc.textFill = 0;
        desc.frameFill = 0;
        desc.textTiles = NO_TILES;
        desc.frameTiles = kind->width * kind->height;
        desc.objTiles = NO_TILES;
        desc.callback = 0;
        task->window = Window_Open(&desc);
        Window_SlideTo(task->window, task->x, task->y, 0, SLIDE_STEP);
        task->state++;
        return;

    case NOTICE_SLIDING_IN:
        if (Window_IsMoving(task->window) != 0) {
            return;
        }
        Script_Wake(task->thread);
        task->state = NOTICE_IDLE;
        return;

    case NOTICE_WRITE:
        window = Window_Get(task->window);
        part.x = kind->graphicX;
        part.y = kind->graphicY;
        part.w = kind->width;
        part.h = kind->height;
        Window_DrawFrameGraphic(task->window, task->graphic, part, 0, 0);
        if (kind->textFile != NO_TEXT_FILE) {
            TextFile_OpenAndLoad(kind->textFile);
            text = TextFile_GetText(task->textNumber);
            TextFile_Close();
        } else if (task->textNumber < FIRST_NUMBERED_TEXT) {
            text = Text_GetMenuText(task->textNumber);
        } else {
            TextFile_BeginNothing();
            text = Text_GetByNumber((s16)(task->textNumber - FIRST_NUMBERED_TEXT));
            TextFile_EndNothing();
        }
        task->lineCount = Text_CountLines(text);
        Window_DrawFrameTextColored(task->window, kind->textX, kind->textY, kind->textWidth, kind->textHeight, text, 0,
                                    NOTICE_PALETTE, kind->backColor, FONT_00, DRAW_NORMAL);
        if (task->flags & (NOTICE_CONFIRM | NOTICE_NO_INPUT)) {
            if (task->flags & NOTICE_CONFIRM) {
                task->leftMark = Sprite_CreateWithAnimSub(IMAGE_CONFIRM_ARROW, (s16)((window->x + window->width / 2) * 8),
                                                          (s16)((window->y + window->height - 1) * 8), 0, 0, 0, 0, 1);
                task->rightMark = NO_SPRITE;
                task->cursor = Cursor_Create(0, task->firstChoice, Notice_OnConfirmCursor);
                Cursor_AddRect(window->x * 8, window->y * 8, kind->width * 8, kind->height * 8, 0, task->cursor);
            }
        } else {
            task->markX = (window->x + kind->textX) * 8;
            task->markY = (task->firstChoice + (window->y + kind->textY)) * 8;
            task->leftMark = Sprite_CreateWithAnimSub(IMAGE_MARK, task->markX, task->markY, 0, 0, 0, 0, 0);
            task->rightMark = Sprite_CreateWithAnimSub(IMAGE_MARK, task->markX + window->width * 8 - MARK_WIDTH, task->markY,
                                                       0, 0, 0, 0, 2);
            task->cursor = Cursor_Create(0, task->firstChoice, Notice_OnChoiceCursor);
            for (i = 0; i < task->lineCount; i++) {
                Cursor_AddRect(window->x * 8, (window->y + kind->textY + i * LINE_HEIGHT) * 8, kind->width * 8,
                               LINE_HEIGHT * 8, 0, task->cursor);
            }
        }
        task->answer = NO_ANSWER;
        task->state = NOTICE_WAIT_ANSWER;
        return;

    case NOTICE_WAIT_ANSWER:
        if (task->answer == NO_ANSWER) {
            return;
        }
        Script_SetVar(SCRIPT_VAR_NOTICE_ANSWER, task->answer);
        Cursor_End(task->cursor);
        if (task->leftMark != NO_SPRITE) {
            Sprite_DeleteSub(task->leftMark);
        }
        if (task->rightMark != NO_SPRITE) {
            Sprite_DeleteSub(task->rightMark);
        }
        task->state = NOTICE_ANSWERED;
        return;

    case NOTICE_IDLE:
        return;

    case NOTICE_ANSWERED:
        Script_Wake(task->thread);
        task->state = NOTICE_IDLE;
        return;

    case NOTICE_SLIDE_OUT:
        Window_SlideTo(task->window, task->x, task->y - SLIDE_WAY, 0, SLIDE_STEP);
        task->state++;
        return;

    case NOTICE_SLIDING_OUT:
        if (Window_IsMoving(task->window) != 0) {
            return;
        }
        Task_End(task);
        return;
    }
}

/* 0x022A54F8 end function of the task: closes the window; the script that waits for notice_close goes on */
void Notice_OnEnd(void)
{
    NoticeTask *task = Task_GetCurrent();

    Window_Close(task->window);
    Font_ReleaseSub(FONT_00);
    Graphic_Release(task->graphic);
    if (task->thread != NO_THREAD) {
        Script_Wake(task->thread);
    }
    gNoticeTask = 0;
}

/* 0x022A5540 step function of the cursor of a notice whose lines can be chosen. A or a tap takes the line, B the last line
 * of the text. The two marks go half of the way to the line in every frame. */
void Notice_OnChoiceCursor(s32 unused, s32 line, void *cursor)
{
    NoticeTask *task;
    NoticeWindow *window;
    NoticeKind *kind;
    u32 keys;

    task = Task_GetById(gNoticeTask);
    window = Window_Get(task->window);
    kind = (NoticeKind *)gNoticeKinds + task->kind;
    keys = Keys_Pressed();
    if ((keys & KEY_B) != 0 && (task->kind & NOTICE_NO_CANCEL) == 0) {
        task->answer = task->lineCount - 1;
    } else {
        task->answer = Cursor_GetChoice(cursor);
    }
    task->markX += ((window->x + kind->textX) * 8 - task->markX) / 2;
    task->markY += ((window->y + kind->textY + line * LINE_HEIGHT) * 8 - task->markY) / 2;
    Sprite_SetPosSub(task->leftMark, (u16)task->markX, (u16)task->markY);
    if (task->rightMark == NO_SPRITE) {
        return;
    }
    Sprite_SetPosSub(task->rightMark, (u16)(task->markX + window->width * 8 - MARK_WIDTH), (u16)task->markY);
}

/* 0x022A5638 step function of the cursor of a notice that is only confirmed: A, B or a tap into the window end it, the
 * answer is 0 */
void Notice_OnConfirmCursor(s32 unusedPen, s32 unusedChoice, void *cursor)
{
    NoticeTask *task;
    u32 keys;

    task = Task_GetById(gNoticeTask);
    keys = Keys_Pressed();
    if ((keys & KEY_B) != 0 && (task->kind & NOTICE_NO_CANCEL) == 0) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->answer = 0;
        return;
    }
    task->answer = Cursor_GetChoice(cursor);
}

/* 0x022A5690 lets the window slide out and ends the task; the thread sleeps until then. unused: the operand of notice_close
 * is kept, but nobody reads it. */
void Notice_Close(u8 thread, u16 unused)
{
    NoticeTask *task;

    if (gNoticeTask == 0) {
        return;
    }
    task = Task_GetById(gNoticeTask);
    task->state = NOTICE_SLIDE_OUT;
    task->unusedCloseValue = unused;
    task->thread = thread;
    if (thread == NO_THREAD) {
        return;
    }
    Script_Sleep(thread);
}

/* 0x022A56DC writes a text into the window; the thread sleeps until the player has answered. number: in the text file of the
 * kind, or for a kind without one a menu text, from FIRST_NUMBERED_TEXT on Text_GetByNumber. firstChoice: line on which the
 * cursor starts; flags: NOTICE_CONFIRM... */
void Notice_SetText(u8 thread, s32 number, s32 firstChoice, s32 flags)
{
    NoticeTask *task;

    if (gNoticeTask == 0) {
        return;
    }
    task = Task_GetById(gNoticeTask);
    task->state = NOTICE_WRITE;
    task->textNumber = number;
    task->firstChoice = firstChoice;
    task->flags = flags;
    task->thread = thread;
    if (thread != NO_THREAD) {
        Script_Sleep(thread);
    }
    if (number == MENU_TEXT_NO_RESET) {
        Game_ForbidReset();
    }
}

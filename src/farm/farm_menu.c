/* ov06 0x0228E748-0x0228F140, 15 functions. Tables at 0x0229839C-0x022987A0, variable at 0x02298B38.
 * FarmMenu_: the menu of one farm in the farm computer: three columns with two to four rows each, on the sub screen. The head of the
 * chosen column opens, then its rows can be chosen. FarmPc_ (farm_pc.c) opens it and runs what was chosen. */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/loading.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* FarmMenuTask.state */
enum {
    MENU_START = 0,
    MENU_CHOOSE = 10,
    MENU_CONFIRMED = 30,
    MENU_ASK_QUIT = 35,
    MENU_CLOSE = 100
};

/* labels of sFarmMenuScript; 0 to 2 open the head of this column and close the others */
enum {
    LABEL_HIDE = 4,                     /* all sprites go out */
    LABEL_SHOW = 5,
    LABEL_SHOW_MARKS = 10,              /* the two marks appear at the row VAR_ROW of the column VAR_COLUMN */
    LABEL_MOVE_MARKS = 20               /* they glide to this row */
};

/* variables of the script */
enum {
    VAR_COLUMN = 0,
    VAR_ROW = 1
};

enum {
    COLUMNS = 3,
    MAX_ROWS = 4,
    COLUMN_WIDTH = 9,                   /* tiles */
    FIRST_ROW_X = 2,
    FIRST_ROW_Y = 12,
    COLUMN_QUIT = 0,                    /* place of "Quit" */
    ROW_QUIT = 1,

    TASK_PRIORITY = 0x110,

    SPRITE_COLUMN_PANEL = 3,            /* 0 to 2 the columns; 3 is the panel behind them, its animation follows the column */
    MENU_SPRITES = 6,                   /* 4 and 5 are the marks at the row */

    TEXT_SELECT_MENU = 0x53,            /* system texts */
    TEXT_ASK_QUIT = 0xd2,

    GRAPHIC_TITLE = 0x65,
    IMAGE_COLUMN_0 = 0x257,
    IMAGE_COLUMN_1 = 0x258,
    IMAGE_COLUMN_2 = 0x259,
    IMAGE_COLUMN_PANEL = 0x25a,

    SOUND_OTHER_COLUMN = 0xd
};

/* ---- types ---- */

/* The task */
typedef struct {
    void *run;
    u8 pad4[0xc];
    void *onEnd;                        /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 state;                          /* 0x1c: MENU_START... */
    s32 sprites;                        /* 0x20: sprite group */
    s32 column;                         /* 0x24 */
    s32 row;                            /* 0x28 */
    s32 rowCount;                       /* 0x2c: rows of the column */
    s32 drawnColumn;                    /* 0x30: column whose texts are drawn, -1 = none yet */
    s32 confirmed;                      /* 0x34 */
    s8 graphic;                         /* 0x38: of the title */
    u8 window;
    u8 pad3a[2];
    s32 choice;                         /* 0x3c: column << 16 and row; first where the cursor starts, at the end what was chosen */
} FarmMenuTask;

/* ---- functions of this file (the others stand in the shared headers) ---- */

void FarmMenu_ClearTexts(s32 column);
void FarmMenu_DrawTexts(s32 column);
FarmMenuTask *FarmMenu_GetTask(void);
void FarmMenu_Init(FarmMenuTask *task, s32 palette);
void FarmMenu_End(void);
s32 FarmMenu_UpdateColumn(FarmMenuTask *task);
s32 FarmMenu_UpdateRow(FarmMenuTask *task);
s32 FarmMenu_CountRows(s32 column);
s32 FarmMenu_FindTouchedRow(FarmMenuTask *task);
void FarmMenu_OpenTitle(FarmMenuTask *task);
void FarmMenu_CloseTitle(FarmMenuTask *task);

/* ---- tables and variables ---- */

/* 0x0229839C column << 16 and row, -1 while the menu is open */
s32 sFarmMenuChoice = -1;
/* 0x022983A0 system texts, -1 = no row */
s16 sFarmMenuTexts[COLUMNS][MAX_ROWS] = {
    { 211, 212, -1, -1 },
    { 213, 214, -1, -1 },
    { 215, 216, 217, 218 }
};
/* 0x022983B8 */
SpriteEntry sFarmMenuSprites[MENU_SPRITES] = {
    { IMAGE_COLUMN_0, 128, 96, 3, 0, 0, 2, 0, 1, 0 },
    { IMAGE_COLUMN_1, 128, 96, 3, 0, 0, 2, 0, 1, 0 },
    { IMAGE_COLUMN_2, 128, 96, 3, 0, 0, 2, 0, 1, 0 },
    { IMAGE_COLUMN_PANEL, 128, 96, 3, 0, 1, 2, 0, 1, 0 },
    { IMAGE_MARK, OFF_SCREEN, OFF_SCREEN, 5, 0, 0, 1, 0, 1, 0 },
    { IMAGE_MARK, OFF_SCREEN, OFF_SCREEN, 5, 0, 0, 1, 0, 1, 0 }
};
/* 0x02298418 commands SPRITE_CMD_... with the labels LABEL_... */
s16 sFarmMenuScript[452] = {
    1, 0, 3, 4, 0, 3, 5, 0, 14, 0, 0, 14, 1, 2, 14, 2,
    2, 13, 0, 1, 1, 2, -1, 12, 7, 1, 8, 0, 7, 1, 13, 1,
    3, 1, 0, -1, 10, 0, 7, 2, 13, 1, 3, 1, 0, -1, 11, 12,
    7, 2, 8, 0, 7, 1, 13, 2, 3, 1, 0, -1, 10, 0, 7, 2,
    13, 2, 3, 1, 0, -1, 11, 13, 3, 1, 1, -1, -1, 2, 1, 1,
    3, 4, 0, 3, 5, 0, 14, 0, 2, 14, 1, 0, 14, 2, 2, 12,
    7, 0, 8, 0, 7, 1, 13, 0, 3, 1, 0, -1, 10, 0, 7, 2,
    13, 0, 3, 1, 0, -1, 11, 13, 1, 1, 1, 2, -1, 12, 7, 2,
    8, 0, 7, 1, 13, 2, 3, 1, 0, -1, 10, 0, 7, 2, 13, 2,
    3, 1, 0, -1, 11, 13, 3, 2, 1, -1, -1, 2, 1, 2, 3, 4,
    0, 3, 5, 0, 14, 0, 2, 14, 1, 2, 14, 2, 0, 12, 7, 0,
    8, 0, 7, 1, 13, 0, 3, 1, 0, -1, 10, 0, 7, 2, 13, 0,
    3, 1, 0, -1, 11, 12, 7, 1, 8, 0, 7, 1, 13, 1, 3, 1,
    0, -1, 10, 0, 7, 2, 13, 1, 3, 1, 0, -1, 11, 13, 2, 1,
    1, 2, -1, 13, 3, 3, 1, -1, -1, 2, 1, 4, 3, -1, 0, 13,
    0, 0, 1, -1, -1, 13, 1, 0, 1, -1, -1, 13, 2, 0, 1, -1,
    -1, 13, 3, 0, 1, -1, -1, 2, 1, 5, 3, -1, 1, 2, 1, 10,
    13, 5, 2, -1, -1, -1, 13, 4, 0, -1, -1, -1, 8, 0, 0, 0,
    4, 4, 16, 0, 0, 4, 5, 96, 0, 0, 10, 0, 0, 1, 4, 4,
    88, 0, 0, 4, 5, 168, 0, 0, 10, 0, 0, 2, 4, 4, 160, 0,
    0, 4, 5, 240, 0, 0, 11, 8, 0, 1, 0, 5, 4, 96, 0, 0,
    5, 5, 96, 0, 0, 10, 0, 1, 1, 5, 4, 112, 0, 0, 5, 5,
    112, 0, 0, 10, 0, 1, 2, 5, 4, 128, 0, 0, 5, 5, 128, 0,
    0, 10, 0, 1, 3, 5, 4, 144, 0, 0, 5, 5, 144, 0, 0, 11,
    3, 4, 1, 3, 5, 1, 2, 1, 20, 8, 0, 1, 0, 5, 4, 96,
    1, 0, 5, 5, 96, 1, 0, 10, 0, 1, 1, 5, 4, 112, 1, 0,
    5, 5, 112, 1, 0, 10, 0, 1, 2, 5, 4, 128, 1, 0, 5, 5,
    128, 1, 0, 10, 0, 1, 3, 5, 4, 144, 1, 0, 5, 5, 144, 1,
    0, 11, 2, 15
};
/* 0x02298B38 0 = no menu */
s32 sFarmMenuTaskId;

/* ---- functions ---- */

/* 0x0228E748 removes the texts of the rows, for all columns at once */
void FarmMenu_ClearTexts(s32 column)
{
    if (column < 0 || column > 3) {
        return;
    }
    Window_ClearTextLayerSub(0, FIRST_ROW_Y, SCREEN_TILES_X, MAX_ROWS * 2);
}

/* 0x0228E774 writes the rows of a column */
void FarmMenu_DrawTexts(s32 column)
{
    s32 row;

    for (row = 0; row < MAX_ROWS; row++) {
        if (sFarmMenuTexts[column][row] >= 0) {
            u16 *text = Text_Get(gSystemTexts, sFarmMenuTexts[column][row]);

            if (text != 0) {
                Text_DrawLineSub(column * COLUMN_WIDTH + FIRST_ROW_X, FIRST_ROW_Y + row * 2, text, FONT_00, 100 + row * 40);
            }
        }
    }
}

/* 0x0228E80C the task, 0 if there is none */
FarmMenuTask *FarmMenu_GetTask(void)
{
    if (sFarmMenuTaskId != 0) {
        return Task_GetById(sFarmMenuTaskId);
    }
    return 0;
}

/* 0x0228E830 opens the menu. choice: where the cursor starts, column << 16 and row */
void FarmMenu_Open(s32 choice)
{
    FarmMenuTask *task = Task_Create(FarmMenu_Task, TASK_PRIORITY);

    task->onEnd = FarmMenu_End;
    task->run = FarmMenu_Task;
    task->state = MENU_START;
    task->sprites = 0;
    task->column = 0;
    task->row = 0;
    task->rowCount = 0;
    task->drawnColumn = -1;
    task->confirmed = 0;
    task->graphic = -1;
    task->window = NO_WINDOW;
    task->choice = choice;
    sFarmMenuChoice = -1;
    FarmMenu_Init(task, 0);
    sFarmMenuTaskId = Task_GetId(task);
}

/* 0x0228E8BC 1 when the menu is gone */
s32 FarmMenu_IsClosed(void)
{
    return sFarmMenuTaskId == 0;
}

/* 0x0228E8D8 what was chosen: column << 16 and row, -1 while the menu is open */
s32 FarmMenu_GetChoice(void)
{
    return sFarmMenuChoice;
}

/* 0x0228E8E8 makes the sprites and puts the cursor to FarmMenuTask.choice. palette: added to those of the sprites, always 0 */
void FarmMenu_Init(FarmMenuTask *task, s32 palette)
{
    s32 rowCount;

    task->state = MENU_START;
    task->sprites = SpriteGroup_Create(sFarmMenuSprites, MENU_SPRITES, palette, GROUP_SCREEN_SUB);
    SpriteGroup_SetScript(task->sprites, sFarmMenuScript);
    switch (task->choice & 0xffff0000) {
    case 0 << 16:
        task->column = 0;
        break;
    case 1 << 16:
        task->column = 1;
        break;
    case 2 << 16:
        task->column = 2;
        break;
    }
    if (task->column > 3) {
        task->column = 3;
    } else if (task->column < 0) {
        task->column = 0;
    }
    task->row = task->choice & 0xffff;
    rowCount = FarmMenu_CountRows(task->column);
    task->rowCount = rowCount;
    if (task->row > rowCount) {
        task->row = rowCount;
    } else if (task->row < 0) {
        task->row = 0;
    }
    Font_LoadSub(FONT_B00, -1, 14);
    task->choice = -1;
}

/* 0x0228E9D4 runs when the task ends: stores the choice */
void FarmMenu_End(void)
{
    FarmMenuTask *task = Task_GetCurrent();

    if (task->sprites >= 0) {
        SpriteGroup_Delete(task->sprites);
    }
    if (task->graphic >= 0) {
        WindowGraphic_Release(task->graphic);
    }
    Font_ReleaseSub(FONT_B00);
    task->choice = task->row;
    if (task->column == 1) {
        task->choice += 1 << 16;
    }
    if (task->column == 2) {
        task->choice += 2 << 16;
    }
    sFarmMenuChoice = task->choice;
    sFarmMenuTaskId = 0;
}

/* 0x0228EA5C the menu: column, row, and the question before it quits the farm computer */
void FarmMenu_Task(void)
{
    FarmMenuTask *task = FarmMenu_GetTask();
    s32 moved;                          /* 1 = the cursor has moved */
    s32 answer;

    task->confirmed = 0;
    switch (task->state) {
    case MENU_START:
        if (Screen_IsFading(SCREEN_SUB) == 1) {
            return;
        }
        SpriteGroup_SetVar(task->sprites, VAR_COLUMN, task->column);
        SpriteGroup_SetVar(task->sprites, VAR_ROW, task->row);
        SpriteGroup_RunLabel(task->sprites, task->column);
        task->drawnColumn = -1;
        FarmMenu_OpenTitle(task);
        task->state = MENU_CHOOSE;
        return;
    case MENU_CHOOSE:
        moved = FarmMenu_UpdateColumn(task);
        if (moved != 0 || task->drawnColumn < 0) {
            /* the animation of the head is over: now the rows */
            if (SpriteGroup_IsBusy(task->sprites, SPRITE_COLUMN_PANEL, GROUP_BUSY_ANIM) == 1) {
                FarmMenu_DrawTexts(task->column);
                task->drawnColumn = task->column;
                SpriteGroup_SetVar(task->sprites, VAR_COLUMN, task->column);
                SpriteGroup_SetVar(task->sprites, VAR_ROW, task->row);
                SpriteGroup_RunLabel(task->sprites, LABEL_SHOW_MARKS);
            }
        } else {
            moved = FarmMenu_UpdateRow(task);
        }
        if (moved != 0) {
            return;
        }
        if (Keys_Pressed() & KEY_A) {
            task->confirmed = 1;
        }
        if (task->confirmed == 0) {
            return;
        }
        Sound_PlayEffect(SOUND_CONFIRM);
        FarmMenu_ClearTexts(task->column);
        SpriteGroup_RunLabel(task->sprites, LABEL_HIDE);
        task->state = MENU_CONFIRMED;
        return;
    case MENU_CONFIRMED:
        FarmMenu_CloseTitle(task);
        if (task->column == COLUMN_QUIT && task->row == ROW_QUIT) {
            Dialog_Open(Text_Get(gSystemTexts, TEXT_ASK_QUIT), ANSWER_NO, 10, 6, 0);
            task->state = MENU_ASK_QUIT;
            return;
        }
        task->state = MENU_CLOSE;
        return;
    case MENU_ASK_QUIT:
        answer = Dialog_GetAnswer();
        if (Dialog_IsWindowMoving() == 0 && (Keys_Pressed() & KEY_B)) {
            Sound_PlayEffect(SOUND_CANCEL);
            answer = ANSWER_NO;
        }
        if (answer == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        if (answer == ANSWER_YES) {
            task->state = MENU_CLOSE;
            return;
        }
        SpriteGroup_RunLabel(task->sprites, LABEL_SHOW);
        task->state = MENU_START;
        return;
    case MENU_CLOSE:
        if (task->sprites >= 0) {
            SpriteGroup_Delete(task->sprites);
        }
        Task_EndById(sFarmMenuTaskId);
        return;
    }
}

/* 0x0228ECB4 another column by pen, left and right, or with B back to the first one. 1 = it has changed */
s32 FarmMenu_UpdateColumn(FarmMenuTask *task)
{
    s32 changed = 0;

    if (Touch_IsHeld() != 0) {
        s32 x = Touch_GetX();
        s32 touched = SpriteGroup_FindAt(task->sprites, -1, x, Touch_GetY());

        /* one of the three heads; with == and || the compiler makes a single comparison of it, the ROM has three */
        if (!(touched != 0 && touched != 1 && touched != 2) && touched != task->column) {
            FarmMenu_ClearTexts(task->column);
            task->drawnColumn = -1;
            task->column = touched;
            task->row = 0;
            changed = 1;
        }
    } else {
        s32 step = 0;

        if (Keys_RepeatedUntilEnd(KEY_LEFT, task->column == 0) != 0) {
            step = -1;
        }
        if (Keys_RepeatedUntilEnd(KEY_RIGHT, task->column == COLUMNS - 1) != 0) {
            step = 1;
        }
        if (step != 0) {
            FarmMenu_ClearTexts(task->column);
            task->drawnColumn = -1;
            task->column = (task->column + COLUMNS + step) % COLUMNS;
            task->row = 0;
            changed = 1;
        } else if ((Keys_Pressed() & KEY_B) && task->column != 0) {
            FarmMenu_ClearTexts(task->column);
            task->drawnColumn = -1;
            task->column = 0;
            task->row = 0;
            task->rowCount = FarmMenu_CountRows(task->column);
            changed = 1;
        }
    }
    if (changed != 0) {
        Sound_PlayEffect(SOUND_OTHER_COLUMN);
        task->rowCount = FarmMenu_CountRows(task->column);
        SpriteGroup_SetVar(task->sprites, VAR_COLUMN, task->column);
        SpriteGroup_SetVar(task->sprites, VAR_ROW, task->row);
        SpriteGroup_RunLabel(task->sprites, task->column);
    }
    return changed;
}

/* 0x0228EE4C another row by pen, up and down; a tap on the chosen row confirms it. 1 = the row has changed */
s32 FarmMenu_UpdateRow(FarmMenuTask *task)
{
    s32 changed = 0;
    s32 touchedRow;
    s32 step;

    if (Touch_IsHeld()) {
        touchedRow = FarmMenu_FindTouchedRow(task);
        if (Touch_IsPressed()) {
            if (touchedRow == task->row) {
                task->confirmed = 1;
            }
        } else if (touchedRow >= 0 && touchedRow < task->rowCount && touchedRow != task->row) {
            task->row = touchedRow;
            changed = 1;
        }
    } else {
        step = 0;
        if (Keys_RepeatedUntilEnd(KEY_UP, task->row == 0)) {
            step = -1;
        }
        if (Keys_RepeatedUntilEnd(KEY_DOWN, task->row == task->rowCount - 1)) {
            step = 1;
        }
        if (step != 0) {
            task->row = (task->row + task->rowCount + step) % task->rowCount;
            changed = 1;
        }
    }
    if (changed == 1) {
        Sound_PlayEffect(SOUND_CURSOR);
        SpriteGroup_SetVar(task->sprites, VAR_COLUMN, task->column);
        SpriteGroup_SetVar(task->sprites, VAR_ROW, task->row);
        SpriteGroup_RunLabel(task->sprites, LABEL_MOVE_MARKS);
    }
    return changed;
}

/* 0x0228EF6C how many rows a column has */
s32 FarmMenu_CountRows(s32 column)
{
    s32 row;

    if (column < 0 || column > 3) {
        return 0;
    }
    for (row = 0; row < MAX_ROWS; row++) {
        if (sFarmMenuTexts[column][row] == -1) {
            break;
        }
    }
    return row;
}

/* 0x0228EFBC the row under the pen, -1 = none */
s32 FarmMenu_FindTouchedRow(FarmMenuTask *task)
{
    s32 x = Touch_GetX();
    s32 y = Touch_GetY();
    Box8 firstRow;

    firstRow.x = task->column * COLUMN_WIDTH + FIRST_ROW_X;
    firstRow.y = FIRST_ROW_Y;
    firstRow.w = 10;
    firstRow.h = 2;
    return Rows_FindAt(firstRow, task->rowCount, x, y);
}

/* 0x0228F030 opens the window above the menu with TEXT_SELECT_MENU */
void FarmMenu_OpenTitle(FarmMenuTask *task)
{
    WindowDesc desc;
    u16 *text;

    task->graphic = WindowGraphic_LoadSub(GRAPHIC_TITLE, -1, 8);
    desc.flags = WINDOW_SUB;
    desc.x = 0;
    desc.y = 1;
    desc.graphic = task->graphic;
    desc.graphicX = 0;
    desc.graphicY = 8;
    desc.width = SCREEN_TILES_X;
    desc.height = 4;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = 64;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->window = Window_Open(&desc);
    Window_Get(task->window);
    text = Text_Get(gSystemTexts, TEXT_SELECT_MENU);
    Window_DrawText(task->window, 2, 1, 28, 2, text, 0, FONT_B00, DRAW_CENTERED | DRAW_WHITE);
}

/* 0x0228F104 closes this window */
void FarmMenu_CloseTitle(FarmMenuTask *task)
{
    if (task->window != NO_WINDOW) {
        Window_Close(task->window);
        task->window = NO_WINDOW;
    }
    if (task->graphic >= 0) {
        WindowGraphic_Release(task->graphic);
        task->graphic = -1;
    }
}

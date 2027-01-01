/* Lists of texts that scroll: up to four, each drawn by a task of its own. A menu gives the texts, the numbers of the texts to show, the
 * places of the rows and the first row to show; the cursor is the menu's own. At the end two builders of tables by species number.
 *
 * arm9 0x0205FAF0-0x0206018C, 13 functions.
 *   .rodata 0x021191D8-0x021191DC   the empty text
 *   .bss    0x02170F28-0x02170F38   the task ids of the four lists
 * That the original file ended here is a guess. */
#include "types.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/menu.h"
#include "shared/runtime.h"
#include "shared/save_data.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

enum {
    NUM_TEXT_LISTS = 4,
    TEXT_LIST_MAX_ROWS = 8,
    TEXT_LIST_ON_BACKGROUND = 0xff  /* TextListSetup.window: no window */
};

/* ---- types ---- */

/* one row of a list: the Text of windows.c, 0x28 bytes */
typedef struct TextListRow {
    s32 flags;
    u16 bg;
    u8 pad6[4];
    u16 tile;
    u16 font;
    u8 padE[4];
    s16 width;
    s16 height;
    u8 pad16[6];
    void *buffer;
    void *map;
    u8 pad24[4];
} TextListRow;

/* the task of a list */
typedef struct TextListTask {
    u8 pad0[0x10];
    s32 end;            /* the task's function for the end: none */
    u8 pad14[8];
    u16 state;          /* 0 = draws when something has changed; no other value was found */
    u8 bg;
    u8 width;           /* of a row, tiles */
    s16 tile;           /* first tile for the rows, 2 * width for each */
    u16 font;
    u16 **texts;
    s16 *entries;       /* numbers in texts, or TEXT_LIST_EMPTY, TEXT_LIST_DASHES */
    s16 unread2C;
    s16 numRows;        /* rows that are shown */
    s16 numEntries;
    u8 pad32[2];
    s16 *positions;     /* x and y of each row, tiles */
    u16 textFlags;      /* Text.flags */
    u16 isWhite;        /* 1 = the normal colour is white */
    s16 top;            /* entry in the first row */
    s16 drawnTop;
    s16 lastTop;        /* only written */
    u8 pad42[2];
    TextListRow *rows;
    u8 window;          /* number of the window, or TEXT_LIST_ON_BACKGROUND */
    u8 isChanged;
    u8 rowColors[TEXT_LIST_MAX_ROWS];   /* TEXT_LIST_ROW_... */
} TextListTask;

/* ---- the functions of this file ---- */

void TextList_Task(void);
void TextList_FreeRows(TextListTask *list);
void TextList_Draw(TextListTask *list);
TextListTask *TextList_Get(s32 id);

/* ---- tables and variables ---- */

/* 0x021191D8 */
const u16 gTextListEmptyText[2] = { LETTER_SPACE, LETTER_END };
/* 0x02170F28 */
s32 gTextListTaskIds[NUM_TEXT_LISTS];

/* ---- functions ---- */

/* 0x0205FAF0 */
void TextList_InitAll(void)
{
    s32 i;

    for (i = 0; i < NUM_TEXT_LISTS; i++) {
        gTextListTaskIds[i] = NO_TASK;
    }
}

/* 0x0205FB14 makes and draws a list from a TextListSetup; returns its id for the other functions, -1 = there are four already */
s32 TextList_Create(void *descArg)
{
    TextListSetup *desc = descArg;
    s32 i;
    TextListTask *list;
    s32 row;
    s32 *taskId;

    taskId = 0;
    for (i = 0; i < NUM_TEXT_LISTS; i++) {
        if (gTextListTaskIds[i] == NO_TASK) {
            taskId = &gTextListTaskIds[i];
            break;
        }
    }
    if (taskId == 0) {
        return -1;
    }
    list = Task_Create(TextList_Task, 0x11f);
    *taskId = Task_GetId(list);
    list->end = 0;
    list->state = 0;
    list->bg = desc->bg;
    list->width = desc->width;
    list->tile = desc->tile;
    list->font = desc->font;
    list->texts = desc->texts;
    list->entries = desc->order;
    list->unread2C = desc->unusedE;
    list->numRows = desc->visible;
    list->numEntries = desc->total;
    list->positions = (s16 *)desc->places;
    list->top = desc->first;
    list->drawnTop = -1;
    list->lastTop = desc->total - desc->visible;
    list->isChanged = 0;
    list->window = desc->window;
    list->textFlags = desc->flags;
    list->isWhite = desc->isWhite;
    list->rows = desc->lines;
    for (row = 0; row < TEXT_LIST_MAX_ROWS; row++) {
        list->rowColors[row] = desc->rowColors[row];
    }
    TextList_Draw(list);
    return *taskId;
}

/* 0x0205FC44 */
void TextList_Delete(s32 id)
{
    TextListTask *list = TextList_Get(id);
    s32 i;

    if (list == 0) {
        return;
    }
    TextList_FreeRows(list);
    Task_End(list);
    for (i = 0; i < NUM_TEXT_LISTS; i++) {
        if (id == gTextListTaskIds[i]) {
            gTextListTaskIds[i] = NO_TASK;
            return;
        }
    }
}

/* 0x0205FC94 task of a list */
void TextList_Task(void)
{
    TextListTask *list = Task_GetCurrent();

    switch (list->state) {
    case 0:
        if (list->top != list->drawnTop) {
            TextList_FreeRows(list);
        }
        TextList_Draw(list);
        break;
    case 1:
        break;
    }
}

/* 0x0205FCD4 frees the texts of the rows */
void TextList_FreeRows(TextListTask *list)
{
    s32 i;

    for (i = 0; i < list->numRows; i++) {
        TextListRow *row = &list->rows[i];
        if (row->width != 0 && row->height != 0) {
            Text_Free(row);
            memset(&list->rows[i], 0, sizeof(TextListRow));
        }
    }
}

/* 0x0205FD44 draws all rows when the list was scrolled or marked as changed */
void TextList_Draw(TextListTask *list)
{
    s32 i;
    s32 entry;
    TextListRow *row;
    u16 *dashes;
    s32 k;

    if (list->top == list->drawnTop && list->isChanged == 0) {
        return;
    }
    list->isChanged = 0;
    list->drawnTop = list->top;
    for (i = 0; i < list->numRows; i++) {
        entry = list->entries[list->top + i];
        row = &list->rows[i];
        row->bg = list->bg;
        row->tile = list->tile + i * (list->width * 2);
        row->font = list->font;
        row->width = list->width;
        row->height = 2;
        row->buffer = Video_AllocForFrame(list->width * 2 * TILE_BYTES_16);
        row->map = Video_AllocForFrame(list->width * 4);
        row->flags = list->textFlags;
        Text_Init(row);
        if (list->rowColors[i] != TEXT_LIST_ROW_NORMAL) {
            if (list->rowColors[i] == TEXT_LIST_ROW_GREY) {
                Text_StartGrey();
            }
        } else {
            if (entry == TEXT_LIST_GREY) {
                Text_StartGrey();
            } else if (list->isWhite == 1) {
                Text_StartWhite();
            }
        }
        if (entry == TEXT_LIST_EMPTY) {
            Text_Draw(row, gTextListEmptyText, 0, TEXT_NO_LIMIT);
        } else if (entry == TEXT_LIST_DASHES) {
            dashes = Video_AllocForFrame((list->width + 1) * sizeof(u16));
            for (k = 0; k < list->width; k++) {
                dashes[k] = LETTER_MINUS;
            }
            dashes[list->width] = LETTER_END;
            Text_Draw(row, dashes, 0, TEXT_NO_LIMIT);
        } else {
            Text_Draw(row, list->texts[entry], 0, TEXT_NO_LIMIT);
        }
        if (list->window == TEXT_LIST_ON_BACKGROUND) {
            Text_ShowOnBackground(list->positions[i * 2], list->positions[i * 2 + 1], row);
        } else {
            Text_ShowInWindow(row, list->positions[i * 2], list->positions[i * 2 + 1], list->window);
        }
        if (list->rowColors[i] != TEXT_LIST_ROW_NORMAL) {
            if (list->rowColors[i] == TEXT_LIST_ROW_GREY) {
                Text_EndGrey();
            }
        } else {
            if (entry == TEXT_LIST_GREY) {
                Text_EndGrey();
            } else if (list->isWhite == 1) {
                Text_EndWhite();
            }
        }
    }
}

/* 0x0205FFA0 scrolls: top = number of the entry in the first row */
void TextList_SetTop(s32 id, s32 top)
{
    TextListTask *list = TextList_Get(id);
    if (list != 0) {
        list->top = top;
    }
}

/* 0x0205FFB8 for changes of the texts or the colours */
void TextList_Redraw(s32 id)
{
    TextListTask *list = TextList_Get(id);
    if (list != 0) {
        list->isChanged = 1;
    }
}

/* 0x0205FFD0 color: TEXT_LIST_ROW_...; seen only after TextList_Redraw. The colour belongs to the row on the screen, not to the entry. */
void TextList_SetRowColor(s32 id, s16 row, u8 color)
{
    TextListTask *list = TextList_Get(id);

    if (list == 0 || row < 0 || row >= TEXT_LIST_MAX_ROWS) {
        return;
    }
    list->rowColors[row] = color;
}

/* 0x02060004 gives the list other entries and draws it anew; their number stays */
void TextList_SetEntries(s32 id, u16 *entries)
{
    TextListTask *list = TextList_Get(id);

    if (list != NULL) {
        list->entries = (s16 *)entries; /* the callers keep the ids unsigned, this file reads them signed (-1 = none) */
        list->isChanged = 1;
    }
}

/* 0x02060024 the task of a list, or 0 */
TextListTask *TextList_Get(s32 id)
{
    s32 i;

    if (id == NO_TASK) {
        return 0;
    }
    for (i = 0; i < NUM_TEXT_LISTS; i++) {
        if (id == gTextListTaskIds[i]) {
            return Task_GetById(id);
        }
    }
    return 0;
}

/* 0x0206006C makes a table with the names of the species 0 to 500 (texts for a list); the caller frees it */
u16 **Species_MakeNameTable(void)
{
    s32 i;
    u16 **names = HeapAlloc(SPECIES_END * sizeof(u16 *), -16);

    for (i = 0; i < SPECIES_END; i++) {
        names[i] = Species_GetName(i);
    }
    return names;
}

/* 0x020600F4 numbers the species that have a name, from 0 on; the numbers of the others are not set. The caller frees the table. */
u16 *Species_MakeRunningNumbers(void *names)
{
    u16 **nameTable = names;
    u16 *numbers = HeapAlloc(SPECIES_END * sizeof(u16), -16);
    s32 i;
    s32 count;

    for (i = 0, count = 0; i < SPECIES_END; i++) {
        if (*nameTable[i] != 0) {
            numbers[i] = count;
            count++;
        }
    }
    return numbers;
}

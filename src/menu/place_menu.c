/* arm9 0x020DF9C0-0x020E05B8, 9 functions: the menu "Where do you want to go?" with up to four places of the city (script
 * command choose_place), and the notice with the name of a place that comes out of a mosaic (place_notice). */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/menu.h"
#include "shared/save.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

enum {
    MAX_PLACES = 4,
    TEXT_WHERE_TO_GO = 9096,    /* "Where do you want to go? <text 0>" */
    GRAPHIC_PLACE_MENU = 0x73,
    SOUND_PLACE_MENU = 0x88,    /* guess: the menu opens, or is left without a choice */
    SOUND_PLACE_CHOSEN = 0x8a,  /* SOUND_SAVED in other files */
    MOSAIC_ON = 0x40            /* reg_G2S_DB_BG0CNT */
};

/* Sprites of the window with the pictures: slots */
enum {
    SLOT_OK = 0,                /* a tap confirms, like A */
    SLOT_BACK = 1,              /* like B */
    SLOT_FRAME = 2,             /* around the chosen picture */
    SLOT_PLACES = 3             /* 3 to 6: the pictures, in the order of gPlaceChoices */
};
enum {
    IMAGE_PLACES = 0x1c0,       /* one animation for each place */
    IMAGE_PLACE_FRAME = 0x1c2
};

/* Where the pictures stand: side by side, the row in the middle of the screen */
enum {
    PICTURE_WIDTH = 56,
    PICTURE_Y = 72,
    SCREEN_MIDDLE = 128
};

/* PlaceMenuTask.cursorTask: its first two places are the buttons, the pictures follow */
enum {
    CURSOR_BUTTONS = 2
};

/* Blend_SetLevelSub (first parameter: background) and the mosaic of the notice, both in percent */
enum {
    FULL_LEVEL = 100,
    PICTURES_LEVEL = 40,        /* of the pictures that are not chosen */
    MOSAIC_LARGEST = 15         /* the hardware's largest squares: 16 pixels */
};

enum {
    NOTICE_FRAMES = 90,
    NOTICE_KEYS = KEY_X | KEYS_ALL_DIRECTIONS   /* any of them ends the notice earlier */
};

/* States of PlaceMenu_Task */
enum {
    MENU_LOAD = 0,
    MENU_OPEN_WINDOWS = 1,
    MENU_FADE_IN_FRAME = 2,
    MENU_FADE_IN_PICTURES = 3,
    MENU_ADD_BUTTONS = 4,
    MENU_START_CURSOR = 5,
    MENU_CHOOSING = 300,
    MENU_OVER = 10000
};

/* States of PlaceNotice_Task */
enum {
    NOTICE_LOAD = 0,
    NOTICE_OPEN = 1,
    NOTICE_APPEAR = 2,
    NOTICE_SHOW = 300,
    NOTICE_VANISH = 301,
    NOTICE_OVER = 10000
};

/* ---- types ---- */

/* Object of PlaceMenu_Task */
typedef struct PlaceMenuTask {
    u8 pad0[0x1c];
    s32 state;                  /* 0x1c: MENU_ */
    u16 wait;                   /* 0x20: frames */
    u8 graphic;                 /* 0x22: graphic of the windows */
    u8 thread;                  /* 0x23: of the script that waits for the answer, NO_THREAD = none */
    u8 menuWindow;              /* 0x24: the pictures */
    u8 questionWindow;          /* 0x25 */
    u8 pad26[2];
    s32 cursorTask;             /* 0x28 */
    s16 blendLevel;             /* 0x2c: percent */
    s16 chosen;                 /* 0x2e: place under the cursor, -1 = none yet */
    s16 result;                 /* 0x30: place, ANSWER_CANCELLED or ANSWER_WAITING */
    s16 count;                  /* 0x32: number of places */
    s16 slots[MAX_PLACES];      /* 0x34: SLOT_ of each */
} PlaceMenuTask;

/* Object of PlaceNotice_Task */
typedef struct PlaceNoticeTask {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10: PlaceNotice_End */
    u8 pad14[8];
    s32 state;                  /* 0x1c: NOTICE_ */
    u16 wait;                   /* 0x20: frames */
    s8 graphic;                 /* 0x22: nobody sets it */
    u8 thread;                  /* 0x23: of the script that sleeps meanwhile */
    s16 map;                    /* 0x24 */
    u8 window;                  /* 0x26 */
    u8 pad27;
    s16 mosaic;                 /* 0x28: percent */
    s16 framesLeft;             /* 0x2a */
    s16 scrollX;                /* 0x2c */
    s16 scrollY;                /* 0x2e */
} PlaceNoticeTask;

typedef struct PlaceChoice {
    s16 flag;                   /* FLAG_CITY_: the place can be chosen */
    s16 map;                    /* its map, for the name */
    s16 unread4;                /* nobody reads it */
} PlaceChoice;

/* ---- the functions of this file ---- */

void PlaceMenu_Task(void);
void PlaceMenu_OnCursor(s32 touched, s32 cursor);
void PlaceMenu_Draw(PlaceMenuTask *task);
s16 PlaceMenu_FindOpenPlaces(s16 *slots);
void PlaceMenu_Close(void);
void PlaceNotice_Task(void);
void PlaceNotice_End(void);

/* ---- tables and variables ---- */

/* 0x0211C3A0 the places of DarkmoonCITY, maps 22 numbers further on; nothing in the ROM reads this table */
const PlaceChoice gDarkPlaceChoices[MAX_PLACES] = {
    { FLAG_CITY_PLAZA_OPEN, 262, 3 }, /* Dark Plaza */
    { FLAG_CITY_SIDE_AREA_OPEN, 274, 5 }, /* Dark E Area */
    { FLAG_CITY_SOUTH_AREA_OPEN, 277, 5 }, /* Dark S Area */
    { FLAG_CITY_NORTH_AREA_OPEN, 280, 5 }, /* Dark N Area */
};

/* 0x0211C3B8 the places of SunshineCITY */
const PlaceChoice gPlaceChoices[MAX_PLACES] = {
    { FLAG_CITY_PLAZA_OPEN, 240, 3 }, /* Shine Plaza */
    { FLAG_CITY_SIDE_AREA_OPEN, 252, 5 }, /* Shine W Area */
    { FLAG_CITY_SOUTH_AREA_OPEN, 255, 5 }, /* Shine S Area */
    { FLAG_CITY_NORTH_AREA_OPEN, 258, 5 }, /* Shine N Area */
};

/* 0x0212F954 */
WindowDesc gPlaceNoticeWindow = {
    WINDOW_SUB | WINDOW_NO_FRAME, 0, -1, 21, 0, { 0, 0, 0 }, 0, 0, 30, 2, 0, 0, 60, NO_TILES, NO_TILES, 0, 0
};
/* 0x0212F984 */
WindowDesc gPlaceQuestionWindow = {
    WINDOW_SUB, 0, 0, 1, 0, { 0, 0, 0 }, 32, 0, 32, 6, 0, 0, 120, NO_TILES, NO_TILES, 0, 0
};
/* 0x0212F9B4 */
WindowDesc gPlaceMenuWindow = {
    WINDOW_SUB, 0, 0, 8, 0, { 0, 0, 0 }, 0, 53, 32, 8, 0, 0, NO_TILES, NO_TILES, NO_TILES, 0, 0
};

/* 0x021FA88C task ids: [0] of the notice, [1] of the menu */
u32 gPlaceTasks[2];

/* ---- functions ---- */

/* 0x020DF9C0 opens the menu. The answer goes to SCRIPT_VAR_NOTICE_ANSWER: number of the place among those that are open, or
 * ANSWER_CANCELLED. thread: thread of the script to wake then, NO_THREAD = none */
void PlaceMenu_Open(u32 thread)
{
    PlaceMenuTask *task = Task_Create(PlaceMenu_Task, 0x12d);

    task->state = MENU_LOAD;
    task->wait = 0;
    task->thread = thread;
    gPlaceTasks[1] = Task_GetId(task);
}

/* 0x020DFA00 the task of the menu */
void PlaceMenu_Task(void)
{
    PlaceMenuTask *task = Task_GetCurrent();

    Keys_Pressed();
    Keys_Repeated();
    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case MENU_LOAD:
        TextFile_BeginNothing();
        Window_SetLayersSub(0, 1);
        task->graphic = WindowGraphic_LoadSub(GRAPHIC_PLACE_MENU, NEW_TILES, 8);
        Font_LoadSub(FONT_00, -1, 15);
        task->state++;
        break;
    case MENU_OPEN_WINDOWS: {
        WindowDesc desc;

        task->count = PlaceMenu_FindOpenPlaces(task->slots);
        task->chosen = -1;
        task->result = ANSWER_WAITING;
        desc = gPlaceMenuWindow;
        desc.graphic = task->graphic;
        task->menuWindow = Window_Open(&desc);
        desc = gPlaceQuestionWindow;
        desc.graphic = task->graphic;
        task->questionWindow = Window_Open(&desc);
        task->blendLevel = 0;
        Blend_SetLevelSub(2, 0);
        Sound_PlayEffect(SOUND_PLACE_MENU);
        task->state++;
        break;
    }
    case MENU_FADE_IN_FRAME:
        if (task->blendLevel > FULL_LEVEL) {
            Window_AddSprite(IMAGE_PLACES, OFF_SCREEN, OFF_SCREEN, 7, 0, 1, 0, 0, task->menuWindow, SLOT_PLACES);
            Window_AddSprite(IMAGE_PLACES, OFF_SCREEN, OFF_SCREEN, 7, 0, 1, 0, 1, task->menuWindow, SLOT_PLACES + 1);
            Window_AddSprite(IMAGE_PLACES, OFF_SCREEN, OFF_SCREEN, 7, 0, 1, 0, 2, task->menuWindow, SLOT_PLACES + 2);
            Window_AddSprite(IMAGE_PLACES, OFF_SCREEN, OFF_SCREEN, 7, 0, 1, 0, 3, task->menuWindow, SLOT_PLACES + 3);
            PlaceMenu_Draw(task);
            Blend_SetLevelSub(0, 0);
            task->blendLevel = 0;
            task->state++;
        } else {
            task->blendLevel += 8;
            Blend_SetLevelSub(2, task->blendLevel);
        }
        break;
    case MENU_FADE_IN_PICTURES:
        if (task->blendLevel <= PICTURES_LEVEL) {
            task->blendLevel += 2;
        } else {
            task->chosen = 0;
            task->blendLevel = PICTURES_LEVEL;
            task->state++;
        }
        Blend_SetLevelSub(0, task->blendLevel);
        break;
    case MENU_ADD_BUTTONS:
        PlaceMenu_Draw(task);
        Window_AddSprite(IMAGE_CONFIRM, 56, 192, 0, 0, 0, 0, 0, task->menuWindow, SLOT_OK);
        Window_AddSprite(IMAGE_BACK, 16, 192, 0, 0, 0, 0, 0, task->menuWindow, SLOT_BACK);
        Window_AddSprite(IMAGE_PLACE_FRAME,
                         (s16)(SCREEN_MIDDLE - task->count * PICTURE_WIDTH / 2 + task->chosen * PICTURE_WIDTH), PICTURE_Y,
                         0, 0, 0, 0, 0, task->menuWindow, SLOT_FRAME);
        task->state++;
        break;
    case MENU_START_CURSOR: {
        s32 i;

        task->cursorTask = Cursor_Create(0, CURSOR_BUTTONS, PlaceMenu_OnCursor);
        Cursor_AddSprite(Window_GetSprite(task->menuWindow, SLOT_OK), SPOT_PEN_ONLY, task->cursorTask);
        Cursor_AddSprite(Window_GetSprite(task->menuWindow, SLOT_BACK), SPOT_PEN_ONLY, task->cursorTask);
        for (i = 0; i < task->count; i++) {
            Cursor_AddSprite(Window_GetSprite(task->menuWindow, task->slots[i]), 0, task->cursorTask);
        }
        task->state = MENU_CHOOSING;
        break;
    }
    case MENU_CHOOSING:
        if (task->result == ANSWER_WAITING) {
            return;
        }
        Cursor_End(task->cursorTask);
        if (task->result != ANSWER_CANCELLED) {
            Window_SetSpriteAnim(task->menuWindow, SLOT_FRAME, 1);
            Sound_PlayEffect(SOUND_PLACE_CHOSEN);
            task->wait = 30;
        } else {
            Sound_PlayEffect(SOUND_PLACE_MENU);
            task->wait = 15;
        }
        task->state = MENU_OVER;
        break;
    case MENU_OVER:
        Script_SetVar(SCRIPT_VAR_NOTICE_ANSWER, task->result);
        PlaceMenu_Close();
        break;
    }
}

/* 0x020DFF08 step function of the cursor. touched: place under the pen or just reached by key, cursor: the one it stands on */
void PlaceMenu_OnCursor(s32 touched, s32 cursor)
{
    PlaceMenuTask *task;
    u32 keys = Keys_Pressed();

    task = Task_GetById(gPlaceTasks[1]);
    if ((keys & KEY_A) != 0 || Sprite_IsTapped(Window_GetSprite(task->menuWindow, SLOT_OK)) != 0) {
        task->result = cursor - CURSOR_BUTTONS;
        return;
    }
    if (Touch_IsTapped() != 0 && touched > CURSOR_BUTTONS - 1) {
        task->result = touched - CURSOR_BUTTONS;
        return;
    }
    if ((keys & KEY_B) != 0 || Sprite_IsTapped(Window_GetSprite(task->menuWindow, SLOT_BACK)) != 0) {
        task->result = ANSWER_CANCELLED;
        return;
    }
    if (touched > CURSOR_BUTTONS - 1) {
        task->chosen = touched - CURSOR_BUTTONS;
        PlaceMenu_Draw(task);
    }
}

/* 0x020DFFC4 the question with the name of the chosen place, and the pictures: all but the chosen one translucent */
void PlaceMenu_Draw(PlaceMenuTask *task)
{
    s32 i;
    u16 *question;
    const PlaceChoice *choices = gPlaceChoices;

    if (task->chosen == -1) {
        Window_SetSpritePosition(task->menuWindow, SLOT_FRAME, OFF_SCREEN, OFF_SCREEN);
        Window_FillText(task->menuWindow, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    } else {
        question = Text_GetByNumber(TEXT_WHERE_TO_GO);
        TextInsert_SetText(0, Place_GetNameOfMap(choices[task->slots[task->chosen] - SLOT_PLACES].map));
        Window_DrawText(task->questionWindow, 1, 1, 30, 4, question, 0, FONT_00, DRAW_WHITE | DRAW_CENTERED);
    }
    for (i = 0; i < task->count; i++) {
        Window_SetSpritePosition(task->menuWindow, task->slots[i],
                                 (s16)(SCREEN_MIDDLE - task->count * PICTURE_WIDTH / 2 + i * PICTURE_WIDTH), PICTURE_Y);
        if (i == task->chosen) {
            Window_ClearSpriteTranslucent(task->menuWindow, task->slots[i]);
            Window_SetSpritePosition(
                task->menuWindow, SLOT_FRAME,
                (s16)(SCREEN_MIDDLE - task->count * PICTURE_WIDTH / 2 + task->chosen * PICTURE_WIDTH), PICTURE_Y);
        } else {
            Window_SetSpriteTranslucent(task->menuWindow, task->slots[i]);
        }
    }
}

/* 0x020E0174 writes the slot of every place whose flag is set and answers their number */
s16 PlaceMenu_FindOpenPlaces(s16 *slots)
{
    s32 i;
    s32 count = 0;

    for (i = 0; i < MAX_PLACES; i++) {
        if (Flag_Test(gPlaceChoices[i].flag) != 0) {
            slots[count] = i + SLOT_PLACES;
            count++;
        }
    }
    return count;
}

/* 0x020E01C8 takes the menu away and lets the script go on */
void PlaceMenu_Close(void)
{
    PlaceMenuTask *task;

    if (gPlaceTasks[1] == 0) {
        return;
    }
    task = Task_GetById(gPlaceTasks[1]);
    TextFile_EndNothing();
    Window_Close(task->menuWindow);
    Window_Close(task->questionWindow);
    Font_ReleaseSub(FONT_00);
    Graphic_Release((s8)task->graphic);
    if (task->thread != NO_THREAD) {
        Script_Wake(task->thread);
    }
    Task_EndById(gPlaceTasks[1]);
    gPlaceTasks[1] = 0;
}

/* 0x020E0238 shows the name of the place that map belongs to. The script sleeps until the notice is gone */
void PlaceNotice_Open(u32 thread, s16 map)
{
    PlaceNoticeTask *task = Task_Create(PlaceNotice_Task, 0x12d);

    task->onEnd = PlaceNotice_End;
    task->state = NOTICE_LOAD;
    task->wait = 0;
    task->thread = thread;
    task->map = map;
    Script_Sleep((u8)thread);
    gPlaceTasks[0] = Task_GetId(task);
}

/* 0x020E029C the task of the notice: the name comes out of the mosaic, stays for 90 frames or until a key, and goes back into it */
void PlaceNotice_Task(void)
{
    PlaceNoticeTask *task = Task_GetCurrent();
    u32 keys = Keys_Held();

    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
    case NOTICE_LOAD:
        Background_FillSub(0, 0, 0, 64, 64, 0);
        Window_SetLayersSub(0, 1);
        Font_LoadSub(FONT_B02, -1, 15);
        task->state++;
        break;
    case NOTICE_OPEN: {
        WindowDesc desc = gPlaceNoticeWindow;

        task->window = Window_Open(&desc);
        Window_DrawText(task->window, 0, 0, 30, 2, Place_GetNameOfMap(task->map), 0, FONT_B02, DRAW_RIGHT);
        Background_GetScrollSub(0, &task->scrollX, &task->scrollY);
        reg_G2S_DB_BG0CNT |= MOSAIC_ON;
        task->mosaic = FULL_LEVEL;
        task->state++;
        /* goes on with NOTICE_APPEAR in the same frame */
    }
    case NOTICE_APPEAR:
        if (task->mosaic < 1) {
            reg_G2S_DB_BG0CNT &= ~MOSAIC_ON;
            task->state = NOTICE_SHOW;
            task->wait = 10;
            task->framesLeft = NOTICE_FRAMES;
        } else {
            s32 size = task->mosaic * MOSAIC_LARGEST / FULL_LEVEL;
            *(volatile u8 *)REG_DB_MOSAIC_ADDR = size | (size << 4);
            task->mosaic -= 20;
        }
        break;
    case NOTICE_SHOW:
        task->framesLeft--;
        if (task->framesLeft >= 1 && (keys & NOTICE_KEYS) == 0) {
            return;
        }
        task->mosaic = 0;
        reg_G2S_DB_BG0CNT |= MOSAIC_ON;
        task->state++;
        break;
    case NOTICE_VANISH:
        if (task->mosaic > FULL_LEVEL) {
            Window_Close(task->window);
            task->state = NOTICE_OVER;
        } else {
            s32 size = task->mosaic * MOSAIC_LARGEST / FULL_LEVEL;
            *(volatile u8 *)REG_DB_MOSAIC_ADDR = size | (size << 4);
            task->mosaic += 20;
        }
        break;
    case NOTICE_OVER:
        Task_End(task);
        break;
    }
}

/* 0x020E0564 end function of that task: the script goes on */
void PlaceNotice_End(void)
{
    PlaceNoticeTask *task = Task_GetCurrent();

    reg_G2S_DB_BG0CNT &= ~MOSAIC_ON;
    Window_Close(task->window);
    Font_ReleaseSub(FONT_B02);
    Graphic_Release(task->graphic);
    Script_Wake(task->thread);
    gPlaceTasks[0] = 0;
}

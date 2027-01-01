/* ov06 0x0228BBBC-0x0228C790, 15 functions. Tables at 0x02297E3C-0x02297E64 (sPositions, then the titles of FarmInfo_Draw) and
 * 0x02298248-0x0229839C (sButtons, sButtonScript), variable at 0x02298AE4.
 * FarmInfo_: the panel with one farm: name, picture of the terrain, members, used space and seven rows of numbers, "Digimon" to "EXP",
 * with buttons for the farm before and after, for going back and for OK. A row can be chosen; FarmStats_ (farm_stats.c) then shows more
 * about it on the other screen. */
#include "types.h"
#include "shared/background_files.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* places of sButtons, sprites of the group */
enum {
    BUTTON_BACK = 0,
    BUTTON_OK = 1,
    BUTTON_PREVIOUS = 2,
    BUTTON_NEXT = 3,
    MARK_LEFT = 4,                      /* the two marks at the chosen row */
    MARK_RIGHT = 5,
    BUTTON_COUNT = 6
};

/* labels of sButtonScript */
enum {
    LABEL_HIDE_OTHER_FARMS = 0,
    LABEL_HIDE_BACK = 1,
    LABEL_HIDE_OK = 2,
    LABEL_HIDE_MARKS = 3,
    LABEL_ROWS = 10                     /* plus FARM_PAGE_...: moves the marks to this row */
};

/* places of sPositions */
enum {
    AREA_ROW_NAMES = 0,
    AREA_ROW_VALUES = 1,
    AREA_MEMBERS = 2,                   /* members / how many fit */
    AREA_SPACE = 3,                     /* used space / space for goods */
    AREA_NAME = 4,
    AREA_ROWS_TOUCH = 5
};

enum {
    GRAPHIC_PANEL = 0x97,
    IMAGE_ARROW = 0x163,

    TEXT_ROW_DIGIMON = 0xea,            /* system texts */
    TEXT_ROW_GOODS = 0xeb,
    TEXT_ROW_TERRAIN = 0xec,
    TEXT_ROW_BGM = 0xed,
    TEXT_ROW_FOOD = 0xee,
    TEXT_ROW_GROWTH = 0xef,
    TEXT_ROW_EXP = 0xf0,
    TEXT_DIGIMON_COUNT = 0xf1,          /* the same with inserts: the numbers behind the names */
    TEXT_GOODS_COUNT = 0xf2,
    TEXT_FOOD_VALUE = 0xf5,
    TEXT_GROWTH_VALUE = 0xf6,
    TEXT_BOARD_COUNT = 0xf7
};

/* ---- types ---- */

/* The task */
typedef struct FarmInfoTask {
    void (*update)(void);
    u8 pad4[0xc];
    void (*end)(void);
    u8 pad14[8];
    s32 busy;               /* 0x1c: guess: always 0, not 0 would stop the input */
    s32 active;             /* 0x20: FarmInfo_SetActive */
    u32 flags;              /* 0x24: FARM_INFO_... */
    u8 palette;             /* 0x28: first palette of the sprites; the background takes the one 8 behind it */
    s8 textLayer;           /* 0x29 */
    s8 frameLayer;          /* 0x2a */
    u8 pad2b;
    s32 page;               /* 0x2c: which farm of how many; only stored */
    s32 pages;              /* 0x30 */
    BgGraphics background;  /* 0x34 */
    s32 buttons;            /* 0x4c: sprite group */
    s32 input;              /* 0x50: FARM_INFO_NOTHING to FARM_INFO_CONFIRMED, of this frame */
    s32 tab;                /* 0x54: chosen row, FARM_PAGE_... */
    void *farm;             /* 0x58: SaveFarm, 0 = the panel stays empty */
    void *digimon;          /* 0x5c: list of DigimonData */
    void *goods;            /* 0x60: list of SaveItem */
    s32 picture;            /* 0x64: sprite, picture of the terrain */
    u8 pad68[0xa8];
} FarmInfoTask;

/* ---- functions of this file (the others stand in the shared headers) ---- */

FarmInfoTask *FarmInfo_GetTask(void);
void FarmInfo_LoadGraphics(FarmInfoTask *task);
void FarmInfo_FreeGraphics(FarmInfoTask *task);
void FarmInfo_Init(FarmInfoTask *task);
void FarmInfo_End(void);
void FarmInfo_Draw(FarmInfoTask *task);

/* ---- tables and variable ---- */

/* tiles, by AREA_...; the rows are as high as the first one and follow each other */
static const Box8 sPositions[6] = {
    { 15, 5, 8, 2 },
    { 23, 5, 6, 2 },
    { 4, 13, 3, 2 },
    { 3, 17, 5, 2 },
    { 1, 1, 9, 2 },
    { 15, 5, 14, 2 },
};

static SpriteEntry sButtons[BUTTON_COUNT] = {
    { IMAGE_BACK, 16, 192, 4, 0, 0, 0, 0, ANIM_FOREVER, 0 },
    { IMAGE_CONFIRM, 56, 192, 4, 0, 0, 0, 0, ANIM_FOREVER, 0 },
    { IMAGE_ARROW, 2, 56, 2, 0, 0, 0, 0, ANIM_FOREVER, 0 },
    { IMAGE_ARROW, 238, 56, 2, 0, 0, 0, 1, ANIM_FOREVER, 0 },
    { IMAGE_MARK, 120, 40, 3, 0, 0, 0, 0, ANIM_FOREVER, 0 },
    { IMAGE_MARK, 232, 40, 3, 0, 0, 0, 2, ANIM_FOREVER, 0 },
};

/* moves both marks to a row */
#define ROW_LABEL(row, y) \
    SPRITE_CMD_LABEL, LABEL_ROWS + (row), \
    SPRITE_CMD_MOVE_Y, MARK_LEFT, (y), MOVE_HALFWAY, 0, \
    SPRITE_CMD_MOVE_Y, MARK_RIGHT, (y), MOVE_HALFWAY, 0, \
    SPRITE_CMD_STOP

/* script of the buttons: labels 0 to 3 hide what is not wanted, 10 to 16 move the marks to one of the seven rows */
static u16 sButtonScript[122] = {
    SPRITE_CMD_LABEL, LABEL_HIDE_OTHER_FARMS,
    SPRITE_CMD_SHOW, BUTTON_PREVIOUS, 0,  SPRITE_CMD_SHOW, BUTTON_NEXT, 0,  SPRITE_CMD_STOP,
    SPRITE_CMD_LABEL, LABEL_HIDE_BACK,  SPRITE_CMD_SHOW, BUTTON_BACK, 0,  SPRITE_CMD_STOP,
    SPRITE_CMD_LABEL, LABEL_HIDE_OK,  SPRITE_CMD_SHOW, BUTTON_OK, 0,  SPRITE_CMD_STOP,
    SPRITE_CMD_LABEL, LABEL_HIDE_MARKS,
    SPRITE_CMD_SHOW, MARK_LEFT, 0,  SPRITE_CMD_SHOW, MARK_RIGHT, 0,  SPRITE_CMD_STOP,
    ROW_LABEL(FARM_PAGE_DIGIMON, 40),
    ROW_LABEL(FARM_PAGE_GOODS, 56),
    ROW_LABEL(FARM_PAGE_TERRAIN, 72),
    ROW_LABEL(FARM_PAGE_BGM, 88),
    ROW_LABEL(FARM_PAGE_FOOD, 104),
    ROW_LABEL(FARM_PAGE_GROWTH, 120),
    ROW_LABEL(FARM_PAGE_EXP, 136),
    SPRITE_CMD_NOTHING,
};

/* id of the task, 0 = no panel */
static s32 sPanelTask = 0;

/* ---- functions ---- */

/* 0x0228BBBC the task, NULL if the panel is not open */
FarmInfoTask *FarmInfo_GetTask(void)
{
    if (sPanelTask != 0) {
        return Task_GetById(sPanelTask);
    }
    return NULL;
}

/* 0x0228BBE0 opens the panel, empty until FarmInfo_Set. flags: FARM_INFO_..., palette: first one of the sprites */
void FarmInfo_Open(u32 flags, u8 palette)
{
    FarmInfoTask *task = Task_Create(FarmInfo_Task, sizeof(FarmInfoTask));

    task->end = FarmInfo_End;
    task->update = FarmInfo_Task;
    task->flags = flags;
    task->palette = palette;
    if ((task->flags & FARM_INFO_MAIN) != 0) {
        Window_GetLayersMain(&task->textLayer, &task->frameLayer);
    } else {
        Window_GetLayersSub(&task->textLayer, &task->frameLayer);
    }
    task->farm = NULL;
    task->digimon = NULL;
    task->goods = NULL;
    task->picture = -1;
    task->page = 0;
    task->pages = 0;
    FarmInfo_Init(task);
    sPanelTask = Task_GetId(task);
}

/* 0x0228BC7C shows a farm. digimon, goods: the lists that its ids belong to, own ones or the partner's */
void FarmInfo_Set(void *farm, void *digimon, void *goods)
{
    FarmInfoTask *task = FarmInfo_GetTask();

    if (task->farm == farm && task->digimon == digimon && task->goods == goods) {
        return;
    }
    task->farm = farm;
    task->digimon = digimon;
    task->goods = goods;
    FarmInfo_Draw(task);
}

/* 0x0228BCC0 stores two numbers that nobody reads: which farm of how many */
void FarmInfo_SetPage(s32 page, s32 pages)
{
    FarmInfoTask *task = FarmInfo_GetTask();

    task->page = page;
    task->pages = pages;
}

/* 0x0228BCDC the chosen row, FARM_PAGE_... */
s32 FarmInfo_GetTab(void)
{
    return FarmInfo_GetTask()->tab;
}

/* 0x0228BCEC closes the panel */
void FarmInfo_Close(void)
{
    FarmInfoTask *task;

    if (sPanelTask == 0) {
        return;
    }
    task = Task_GetById(sPanelTask);
    if (task->picture >= 0) {
        Sprite_Delete((task->flags & FARM_INFO_MAIN) != 0, task->picture);
        task->picture = -1;
    }
    FarmInfo_FreeGraphics(task);
    Task_EndById(sPanelTask);
}

/* 0x0228BD4C 1 when the panel is gone */
s32 FarmInfo_IsClosed(void)
{
    return sPanelTask == 0;
}

/* 0x0228BD68 what the player has done in this frame, FARM_INFO_NOTHING to FARM_INFO_CONFIRMED */
s32 FarmInfo_GetInput(void)
{
    return FarmInfo_GetTask()->input;
}

/* 0x0228BD78 FARM_INFO_PAUSED: no input; FARM_INFO_ACTIVE: input again */
void FarmInfo_SetActive(s32 mode)
{
    FarmInfoTask *task = FarmInfo_GetTask();

    switch (mode) {
    case FARM_INFO_PAUSED:
        task->active = 0;
        break;
    case FARM_INFO_ACTIVE:
        task->active = 1;
        break;
    }
}

/* 0x0228BDA8 loads background and buttons and hides the buttons that the flags do not ask for */
void FarmInfo_LoadGraphics(FarmInfoTask *task)
{
    s32 screen;

    Background_Load((task->flags & FARM_INFO_MAIN) != 0, &task->background, GRAPHIC_PANEL, task->frameLayer, task->palette + 8);
    task->buttons = -1;
    sButtons[BUTTON_BACK].image = IMAGE_BACK;
    if (task->flags & FARM_INFO_OTHER_BACK_IMAGE) {
        sButtons[BUTTON_BACK].image = IMAGE_END;
    }
    screen = (task->flags & FARM_INFO_MAIN) ? GROUP_SCREEN_MAIN : GROUP_SCREEN_SUB;
    task->buttons = SpriteGroup_Create(sButtons, BUTTON_COUNT, task->palette, screen);
    SpriteGroup_SetScript(task->buttons, sButtonScript);
    if (!(task->flags & FARM_INFO_BACK)) {
        SpriteGroup_RunLabel(task->buttons, LABEL_HIDE_BACK);
    }
    if (!(task->flags & FARM_INFO_OK)) {
        SpriteGroup_RunLabel(task->buttons, LABEL_HIDE_OK);
    }
    if (!(task->flags & FARM_INFO_OTHER_FARMS)) {
        SpriteGroup_RunLabel(task->buttons, LABEL_HIDE_OTHER_FARMS);
    }
    if (!(task->flags & FARM_INFO_TABS)) {
        SpriteGroup_RunLabel(task->buttons, LABEL_HIDE_MARKS);
    }
}

/* 0x0228BEB4 takes buttons, background and texts away */
void FarmInfo_FreeGraphics(FarmInfoTask *task)
{
    if (task->buttons < 0) {
        return;
    }
    SpriteGroup_Delete(task->buttons);
    task->buttons = -1;
    Background_Free(&task->background);
    if ((task->flags & FARM_INFO_MAIN) != 0) {
        Background_FillMain((u8)task->textLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillMain((u8)task->frameLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    } else {
        Background_FillSub((u8)task->textLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillSub((u8)task->frameLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    }
}

/* 0x0228BF60 sets the start values and loads the graphics */
void FarmInfo_Init(FarmInfoTask *task)
{
    if (task->flags & FARM_INFO_MAIN) {
        Window_SetLayersMain(task->textLayer, task->frameLayer);
    } else {
        Window_SetLayersSub(task->textLayer, task->frameLayer);
    }
    task->busy = 0;
    task->active = 1;
    task->tab = 0;
    FarmInfo_LoadGraphics(task);
}

/* 0x0228BFA8 runs when the task ends */
void FarmInfo_End(void)
{
    FarmInfoTask *task = Task_GetCurrent();

    if (task->picture >= 0) {
        Sprite_Delete((task->flags & FARM_INFO_MAIN) != 0, task->picture);
        task->picture = -1;
    }
    FarmInfo_FreeGraphics(task);
    sPanelTask = 0;
}

/* 0x0228BFF8 reads pen and keys: first the buttons, whose input counts only with its flag, then the choice of a row */
void FarmInfo_Task(void)
{
    FarmInfoTask *task = FarmInfo_GetTask();
    s32 tab;
    s32 touched;
    s32 step;

    task->input = FARM_INFO_NOTHING;
    if (task->active == 0 || task->busy != 0) {
        return;
    }
    if (Touch_IsHeld() != 0) {
        if (Screen_IsUpper((task->flags & FARM_INFO_MAIN) == 0) != 0 && Touch_IsPressed() != 0) {
            s32 x = Touch_GetX();

            switch (SpriteGroup_FindAt(task->buttons, -1, x, Touch_GetY())) {
            case BUTTON_BACK:
                task->input = FARM_INFO_CANCELLED;
                break;
            case BUTTON_OK:
                task->input = FARM_INFO_CONFIRMED;
                break;
            case BUTTON_PREVIOUS:
                task->input = FARM_INFO_PREVIOUS_FARM;
                break;
            case BUTTON_NEXT:
                task->input = FARM_INFO_NEXT_FARM;
                break;
            }
        }
    } else {
        if (Keys_Pressed() & KEY_LEFT) {
            task->input = FARM_INFO_PREVIOUS_FARM;
        }
        if (Keys_Pressed() & KEY_RIGHT) {
            task->input = FARM_INFO_NEXT_FARM;
        }
        if (Keys_Pressed() & KEY_A) {
            task->input = FARM_INFO_CONFIRMED;
        }
        if (Keys_Pressed() & KEY_B) {
            task->input = FARM_INFO_CANCELLED;
        }
    }
    if ((task->flags & FARM_INFO_OTHER_FARMS) == 0
        && (task->input == FARM_INFO_PREVIOUS_FARM || task->input == FARM_INFO_NEXT_FARM)) {
        task->input = FARM_INFO_NOTHING;
    }
    if ((task->flags & FARM_INFO_OK) == 0 && task->input == FARM_INFO_CONFIRMED) {
        task->input = FARM_INFO_NOTHING;
    }
    if ((task->flags & FARM_INFO_BACK) == 0 && task->input == FARM_INFO_CANCELLED) {
        task->input = FARM_INFO_NOTHING;
    }
    if ((task->flags & FARM_INFO_TABS) == 0) {
        return;
    }
    tab = task->tab;
    if (Touch_IsHeld() != 0) {
        s32 x = Touch_GetX();
        s32 y = Touch_GetY();

        touched = Rows_FindAt(sPositions[AREA_ROWS_TOUCH], FARM_PAGES, x, y);
        if (touched != -1 && touched != task->tab) {
            tab = 0;        /* in two steps: the ROM adds 0 here instead of copying */
            tab += touched;
        }
    } else {
        step = 0;
        if (Keys_RepeatedUntilEnd(KEY_UP, task->tab == 0) != 0) {
            step = -1;
        }
        if (Keys_RepeatedUntilEnd(KEY_DOWN, task->tab == FARM_PAGES - 1) != 0) {
            step = 1;
        }
        if (step != 0) {
            tab = (task->tab + FARM_PAGES + step) % FARM_PAGES;
        }
    }
    if (tab == task->tab) {
        return;
    }
    task->tab = tab;
    SpriteGroup_RunLabel(task->buttons, tab + LABEL_ROWS);
    Sound_PlayEffect(SOUND_CURSOR);
}

/* 0x0228C278 draws the numbers of the farm and the picture of its terrain; without a farm it only clears the texts */
void FarmInfo_Draw(FarmInfoTask *task)
{
    s32 onMain;
    s32 food;
    s32 growthRate;
    s32 exp;
    s32 mode;                   /* DRAW_... */
    s32 tile;                   /* the next free one */
    s32 i;
    s32 message;
    s32 number;
    s32 count;
    s32 max;
    u16 *rates;
    u16 *end;

    onMain = (task->flags & FARM_INFO_MAIN) != 0;
    if (onMain) {
        mode = DRAW_NORMAL;
        Background_FillMain((u8)task->textLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    } else {
        mode = DRAW_SUB;
        Background_FillSub((u8)task->textLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    }
    mode |= DRAW_FIXED_WIDTH;
    if (task->picture >= 0) {
        Sprite_Delete(onMain, task->picture);
        task->picture = -1;
    }
    if (task->farm != 0) {
        u16 title[7] = {
            TEXT_ROW_DIGIMON, TEXT_ROW_GOODS, TEXT_ROW_TERRAIN, TEXT_ROW_BGM, TEXT_ROW_FOOD, TEXT_ROW_GROWTH, TEXT_ROW_EXP
        };
        u16 text[8];
        u16 members[8];
        u16 space[8];
        Box8 box;

        tile = Text_DrawSystemLines(title, FARM_PAGES, mode & ~DRAW_FIXED_WIDTH, sPositions[AREA_ROW_NAMES], 0);

        box = sPositions[AREA_ROW_VALUES];
        food = Farm_GetFood(task->farm, task->goods);
        rates = Video_AllocForFrame(32);
        growthRate = Farm_GetGrowthRates(task->farm, task->digimon, task->goods, rates);
        exp = Farm_GetExp(task->farm, task->goods, rates);
        TextInsert_SetNumber(0, 1, 1);
        mode |= DRAW_RIGHT;
        for (i = 0; i < FARM_PAGES; i++) {
            number = -1;
            switch (i) {
            case FARM_PAGE_DIGIMON:
                TextInsert_SetNumber(0, Farm_CountMembers(task->farm), 1);
                message = TEXT_DIGIMON_COUNT;
                break;
            case FARM_PAGE_GOODS:
                TextInsert_SetNumber(7, Farm_CountGoods(task->farm), 1);
                message = TEXT_GOODS_COUNT;
                break;
            case FARM_PAGE_TERRAIN:
                TextInsert_SetNumber(0, Farm_CountTerrainBoards(task->farm), 2);
                message = TEXT_BOARD_COUNT;
                break;
            case FARM_PAGE_BGM:
                TextInsert_SetNumber(0, Farm_CountBgmBoards(task->farm), 2);
                message = TEXT_BOARD_COUNT;
                break;
            case FARM_PAGE_FOOD:
                TextInsert_SetNumber(0, food, 5);
                message = TEXT_FOOD_VALUE;
                break;
            case FARM_PAGE_GROWTH:
                TextInsert_SetNumber(0, growthRate, 3);
                message = TEXT_GROWTH_VALUE;
                break;
            case FARM_PAGE_EXP:
                number = exp;
                break;
            }
            if (number >= 0) {
                end = Text_FromNumberShort(number, text, 0);
                *end = LETTER_END;
                tile = Text_DrawInBox(text, mode, box, tile);
            } else {
                tile = Text_DrawInBox(Text_Expand(Text_GetSystemText(message)), mode, box, tile);
            }
            box.y += box.h;
        }
        mode &= ~DRAW_RIGHT;

        tile = Text_DrawInBox(Farm_GetName(task->farm), (mode | DRAW_CENTERED) & ~DRAW_FIXED_WIDTH, sPositions[AREA_NAME],
                              tile);

        count = Farm_CountMembers(task->farm);
        max = Farm_GetMaxMembers(task->farm);
        end = Text_FromNumber(count, 1, members, 0);
        *end++ = LETTER_SLASH;
        end = Text_FromNumber(max, 1, end, 0);
        *end = LETTER_END;
        tile = Text_DrawInBox(members, mode, sPositions[AREA_MEMBERS], tile);

        count = Farm_GetUsedSpace(task->farm, task->goods);
        max = Farm_GetMaxSpace(task->farm);
        end = Text_FromNumber(count, 2, space, 0);
        *end++ = LETTER_SLASH;
        end = Text_FromNumber(max, 2, end, 0);
        *end = LETTER_END;
        Text_DrawInBox(space, mode, sPositions[AREA_SPACE], tile);

        task->picture = Sprite_Create(onMain, Terrain_GetPicture(Farm_GetTerrain(task->farm)), 12, 28, 0, 0);
        Sprite_SetOrder(onMain, task->picture, 1);
        Sprite_SetPriority(onMain, task->picture, 1);
    }
}

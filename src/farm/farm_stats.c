/* ov06 0x0228A2B0-0x0228BBBC, 10 functions. Tables at 0x02297DEC-0x02297E3C and 0x022980B8, variable at 0x02298AE0.
 * FarmStats_: what a farm has and brings, one page at a time: its Digimon, its goods, experience by the Terrain Board, percent by the
 * BGM Board, DigiFood, growth rates, experience in all. At the left a help text, at the right the list. The pages are the rows of
 * FarmInfo_ (farm_info.c). */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/nitro_sdk.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* sprites, places of sFarmStatsSprites; the groups have one for each row */
enum {
    STATS_TITLE = 0,                    /* animation by the page: TITLE_ */
    STATS_FAMILY_ICONS = 1,
    STATS_STAGE_ICONS = 9,              /* stage of a member or what keeps it from acting */
    STATS_LEVEL_SIGNS = 17,             /* "LV" in front of the level */
    STATS_SPRITES = 25
};

/* animations of STATS_TITLE */
enum {
    TITLE_DIGIMON = 0,
    TITLE_GOODS = 1,
    TITLE_EXP = 2,
    TITLE_PERCENT = 3,
    TITLE_FOOD = 4
};

/* system texts */
enum {
    TEXT_CHOOSE_FARM = 0xde,
    TEXT_HELP_DIGIMON = 0xdf,
    TEXT_HELP_GOODS = 0xe0,
    TEXT_HELP_TERRAIN = 0xe1,           /* insert 0 = name of the board */
    TEXT_HELP_NO_TERRAIN = 0xe2,
    TEXT_HELP_BGM = 0xe3,               /* insert 0 = name of the board */
    TEXT_HELP_NO_BGM = 0xe4,
    TEXT_HELP_USUAL_BGM = 0xe5,
    TEXT_HELP_FOOD = 0xe6,
    TEXT_HELP_GROWTH = 0xe7,
    TEXT_HELP_EXP = 0xe8,
    TEXT_PARTNER_FARM = 0xe9,           /* insert 0 = name of its owner */
    TEXT_FAMILIES = 0xf8,               /* 0xf8 to 0xff: plus FAMILY_... */
    TEXT_HARVEST = 0x108,
    TEXT_FOOD_NEEDED = 0x109,
    TEXT_FOOD_BY_STAGE = 0x10a          /* inserts 0 to 4: number of members of each stage */
};

enum {
    TASK_PRIORITY = 0x110,
    ROWS = 8,                           /* rows of a page: members, goods or families */
    FOOD_STAGES = 5,                    /* stages that eat */

    GRAPHIC_STATS = 0x97,
    IMAGE_TITLES = 0xf0,
    OUTSIDE_X = 300,                    /* right of the screen */
    FAMILY_ICON_X = 126,                /* in front of the name of a family */

    DRAW_VALUE = DRAW_RIGHT | DRAW_FIXED_WIDTH
};

/* ---- types ---- */

/* The start of a window (windows.c) */
typedef struct {
    u8 pad0[8];
    u16 textTile;
} StatsWindow;

/* The task */
typedef struct {
    u8 pad0[0x10];
    void *onEnd;                /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 flags;                  /* 0x1c: FARM_STATS_... */
    s32 palette;                /* 0x20: first one of the sprites; the background takes the one 7 behind it */
    u8 textLayer;               /* 0x24 */
    u8 frameLayer;
    u8 pad26[2];
    s32 unused28;               /* 0x28: only set to 0, this one and the next */
    s32 unused2c;
    s32 page;                   /* 0x30: FARM_PAGE_... */
    SaveFarm *farm;             /* 0x34: 0 = the page stays empty */
    void *digimon;              /* 0x38: list of DigimonData */
    void *goods;                /* 0x3c: list of SaveItem */
    u8 pad40[0x18];
    s8 graphic;                 /* 0x58 */
    u8 backWindow;              /* 0x59: background with the line under the sum */
    u8 helpWindow;              /* 0x5a */
    u8 pageWindow;              /* 0x5b */
    s32 sprites;                /* 0x5c: sprite group */
    u16 *ownerName;             /* 0x60: FARM_STATS_PARTNER: name of the other player */
} FarmStatsTask;

/* The same task as FarmStats_End sees it: the three windows as an array */
typedef struct {
    u8 pad0[0x1c];
    u32 flags;                  /* 0x1c */
    u8 pad20[4];
    u8 textLayer;               /* 0x24 */
    u8 frameLayer;
    u8 pad26[0x32];
    s8 graphic;                 /* 0x58 */
    u8 windows[3];              /* 0x59 */
    s32 sprites;                /* 0x5c */
} FarmStatsWindows;

/* Tables that FarmStats_DrawHelp and FarmStats_DrawPage copy to the stack */
typedef struct {
    u16 texts[FARM_PAGES];
} HelpTexts;

typedef struct {
    u16 texts[ROWS];
} FamilyTexts;

typedef struct {
    s32 families[ROWS];
} FamilyOrder;

/* ---- functions of this file (the others stand in the shared headers) ---- */

FarmStatsTask *FarmStats_GetTask(void);
void FarmStats_Init(FarmStatsTask *task);
void FarmStats_End(void);
void FarmStats_DrawHelp(FarmStatsTask *task, s32 page);
void FarmStats_DrawPage(FarmStatsTask *task);

/* ---- tables and variable ---- */

/* 0x02297DEC where the line with the sum lies in the background */
const Rect16 sStatsTextRect = { 14, 21, 18, 2 };
/* 0x02297DF4 where that line lies in the graphic */
const Rect16 sStatsSumRect = { 14, 45, 18, 2 };
/* 0x02297DFC by FARM_PAGE_... */
const HelpTexts sStatsHelpTexts = { {
    TEXT_HELP_DIGIMON, TEXT_HELP_GOODS, TEXT_HELP_TERRAIN, TEXT_HELP_BGM, TEXT_HELP_FOOD, TEXT_HELP_GROWTH, TEXT_HELP_EXP
} };
/* 0x02297E0A by row */
const FamilyTexts sFamilyTexts = { {
    TEXT_FAMILIES + FAMILY_HOLY, TEXT_FAMILIES + FAMILY_DARK, TEXT_FAMILIES + FAMILY_DRAGON, TEXT_FAMILIES + FAMILY_BEAST,
    TEXT_FAMILIES + FAMILY_BIRD, TEXT_FAMILIES + FAMILY_MACHINE, TEXT_FAMILIES + FAMILY_AQUAN, TEXT_FAMILIES + FAMILY_INSECT_PLANT
} };
/* 0x02297E1C the family of each row */
const FamilyOrder sFamilyOrder = { {
    FAMILY_HOLY, FAMILY_DARK, FAMILY_DRAGON, FAMILY_BEAST, FAMILY_BIRD, FAMILY_MACHINE, FAMILY_AQUAN, FAMILY_INSECT_PLANT
} };

/* 0x022980B8 the icons wait outside the screen */
SpriteEntry sFarmStatsSprites[STATS_SPRITES] = {
    { IMAGE_TITLES, 128, 96, 10, 0, 0, 0, 0, 1, 0 },
    { IMAGE_FAMILY_ICON, 300, 40, 9, 0, 1, 0, 0, 1, 0 },
    { IMAGE_FAMILY_ICON, 300, 56, 9, 0, 1, 0, 1, 1, 0 },
    { IMAGE_FAMILY_ICON, 300, 72, 9, 0, 1, 0, 2, 1, 0 },
    { IMAGE_FAMILY_ICON, 300, 88, 9, 0, 1, 0, 3, 1, 0 },
    { IMAGE_FAMILY_ICON, 300, 104, 9, 0, 1, 0, 4, 1, 0 },
    { IMAGE_FAMILY_ICON, 300, 120, 9, 0, 1, 0, 5, 1, 0 },
    { IMAGE_FAMILY_ICON, 300, 136, 9, 0, 1, 0, 6, 1, 0 },
    { IMAGE_FAMILY_ICON, 300, 152, 9, 0, 1, 0, 7, 1, 0 },
    { IMAGE_FAMILY_ICON, 284, 40, 9, 0, 0, 0, 18, 1, 0 },
    { IMAGE_FAMILY_ICON, 284, 56, 9, 0, 0, 0, 18, 1, 0 },
    { IMAGE_FAMILY_ICON, 284, 72, 9, 0, 0, 0, 18, 1, 0 },
    { IMAGE_FAMILY_ICON, 284, 88, 9, 0, 0, 0, 18, 1, 0 },
    { IMAGE_FAMILY_ICON, 284, 104, 9, 0, 0, 0, 18, 1, 0 },
    { IMAGE_FAMILY_ICON, 284, 120, 9, 0, 0, 0, 18, 1, 0 },
    { IMAGE_FAMILY_ICON, 284, 136, 9, 0, 0, 0, 18, 1, 0 },
    { IMAGE_FAMILY_ICON, 284, 152, 9, 0, 0, 0, 18, 1, 0 },
    { IMAGE_LEVEL, 284, 40, 9, 0, 1, 0, 0, 1, 0 },
    { IMAGE_LEVEL, 284, 56, 9, 0, 1, 0, 0, 1, 0 },
    { IMAGE_LEVEL, 284, 72, 9, 0, 1, 0, 0, 1, 0 },
    { IMAGE_LEVEL, 284, 88, 9, 0, 1, 0, 0, 1, 0 },
    { IMAGE_LEVEL, 284, 104, 9, 0, 1, 0, 0, 1, 0 },
    { IMAGE_LEVEL, 284, 120, 9, 0, 1, 0, 0, 1, 0 },
    { IMAGE_LEVEL, 284, 136, 9, 0, 1, 0, 0, 1, 0 },
    { IMAGE_LEVEL, 284, 152, 9, 0, 1, 0, 0, 1, 0 },
};

/* 0x02298AE0 id of the task, 0 = no view */
s32 sFarmStatsTaskId;

/* ---- functions ---- */

/* 0x0228A2B0 the task, 0 if there is none */
FarmStatsTask *FarmStats_GetTask(void)
{
    if (sFarmStatsTaskId != 0) {
        return Task_GetById(sFarmStatsTaskId);
    }
    return 0;
}

/* 0x0228A2D4 opens the view, empty until FarmStats_Set. flags: FARM_STATS_..., palette: first one of the sprites, ownerName: for
 * FARM_STATS_PARTNER */
void FarmStats_Open(s32 flags, s32 palette, u16 *ownerName)
{
    FarmStatsTask *task = Task_Create(FarmStats_Task, TASK_PRIORITY);

    task->onEnd = FarmStats_End;
    task->flags = flags;
    task->palette = palette;
    if ((task->flags & FARM_STATS_MAIN) != 0) {
        Window_GetLayersMain(&task->textLayer, &task->frameLayer);
    } else {
        Window_GetLayersSub(&task->textLayer, &task->frameLayer);
    }
    task->graphic = -1;
    task->backWindow = NO_WINDOW;
    task->helpWindow = NO_WINDOW;
    task->pageWindow = NO_WINDOW;
    task->unused28 = 0;
    task->unused2c = 0;
    task->farm = 0;
    task->digimon = 0;
    task->page = FARM_PAGE_NONE;
    task->sprites = -1;
    task->ownerName = ownerName;
    FarmStats_Init(task);
    sFarmStatsTaskId = Task_GetId(task);
}

/* 0x0228A384 1 when the view is gone */
s32 FarmStats_IsClosed(void)
{
    return sFarmStatsTaskId == 0;
}

/* 0x0228A3A0 atOnce 1: closes the view; anything else does nothing. All callers give 1. The second parameter is not read */
s32 FarmStats_Close(s32 atOnce, s32 unread)
{
    FarmStats_GetTask();
    if (atOnce == 1) {
        Task_EndById(sFarmStatsTaskId);
    }
    return 1;
}

/* 0x0228A3CC shows a page (FARM_PAGE_...) of a farm. digimon, goods: the lists that the ids of the farm belong to */
void FarmStats_Set(s32 page, void *farm, void *digimon, void *goods)
{
    FarmStatsTask *task = FarmStats_GetTask();

    if (task->digimon != 0 || task->goods != 0) {
        if (task->farm == farm && task->page == page && task->digimon == digimon) {
            return;
        }
    }
    task->page = page;
    task->farm = farm;
    task->digimon = digimon;
    task->goods = goods;
    FarmStats_DrawHelp(task, page);
    FarmStats_DrawPage(task);
}

/* 0x0228A43C opens the three windows and makes the sprites. The sprites and the graphic always go to the main screen */
void FarmStats_Init(FarmStatsTask *task)
{
    WindowDesc backDesc;
    WindowDesc helpDesc;
    WindowDesc pageDesc;
    StatsWindow *window;
    u16 tile;
    u16 *text;

    task->graphic = WindowGraphic_LoadMain(GRAPHIC_STATS, -1, (s8)(task->palette + 7));
    backDesc.flags = ((task->flags & FARM_STATS_MAIN) == 0) | WINDOW_NO_TEXT;
    backDesc.x = 0;
    backDesc.y = 0;
    backDesc.graphic = task->graphic;
    backDesc.graphicX = 0;
    backDesc.graphicY = 24;
    backDesc.width = SCREEN_TILES_X;
    backDesc.height = SCREEN_TILES_Y;
    backDesc.textFill = 0;
    backDesc.frameFill = 0;
    backDesc.textTiles = NO_TILES;
    backDesc.frameTiles = NO_TILES;
    backDesc.objTiles = NO_TILES;
    backDesc.callback = 0;
    task->backWindow = Window_Open(&backDesc);
    if ((task->flags & FARM_STATS_FOR_TERRAIN) == 0) {
        Window_FillFrame(task->backWindow, 14, 21, 18, 2, WINDOW_FILL);
    }

    helpDesc.flags = ((task->flags & FARM_STATS_MAIN) == 0) | WINDOW_NO_FRAME;
    helpDesc.x = 2;
    helpDesc.y = 4;
    helpDesc.graphic = 0;
    helpDesc.graphicX = 2;
    helpDesc.graphicY = 4;
    helpDesc.width = 11;
    helpDesc.height = 10;
    helpDesc.textFill = 0;
    helpDesc.frameFill = 0;
    helpDesc.textTiles = 78;
    helpDesc.frameTiles = NO_TILES;
    helpDesc.objTiles = NO_TILES;
    helpDesc.callback = 0;
    task->helpWindow = Window_Open(&helpDesc);
    if ((task->flags & FARM_STATS_CHOOSE_FARM) != 0) {
        window = Window_Get(task->helpWindow);
        tile = window->textTile;
        text = Text_GetSystemText(TEXT_CHOOSE_FARM);
        Window_DrawText(task->helpWindow, 0, 0, 11, 10, text, tile, FONT_00, DRAW_WHITE);
    } else if ((task->flags & FARM_STATS_PARTNER) != 0) {
        window = Window_Get(task->helpWindow);
        tile = window->textTile;
        if (task->ownerName != 0) {
            TextInsert_SetText(0, task->ownerName);
        }
        Window_DrawText(task->helpWindow, 0, 0, 11, 10, Text_GetSystemText(TEXT_PARTNER_FARM), tile, FONT_00, DRAW_WHITE);
    }

    pageDesc.flags = ((task->flags & FARM_STATS_MAIN) == 0) | WINDOW_NO_FRAME;
    pageDesc.x = 16;
    pageDesc.y = 3;
    pageDesc.graphic = 0;
    pageDesc.graphicX = 16;
    pageDesc.graphicY = 3;
    pageDesc.width = 14;
    pageDesc.height = 20;
    pageDesc.textFill = 0;
    pageDesc.frameFill = 0;
    pageDesc.textTiles = 280;
    pageDesc.frameTiles = NO_TILES;
    pageDesc.objTiles = NO_TILES;
    pageDesc.callback = 0;
    task->pageWindow = Window_Open(&pageDesc);

    task->sprites = SpriteGroup_Create(sFarmStatsSprites, STATS_SPRITES, task->palette, GROUP_SCREEN_MAIN);
    if ((task->flags & FARM_STATS_MAIN) != 0) {
        Font_LoadMain(FONT_DG, -1, 13);
        Font_LoadMain(FONT_S, -1, 11);
        Font_LoadMain(FONT_S2, -1, 12);
    } else {
        Font_LoadSub(FONT_DG, -1, 13);
        Font_LoadSub(FONT_S, -1, 11);
        Font_LoadSub(FONT_S2, -1, 12);
    }
    task->unused28 = 0;
    if ((task->flags & FARM_STATS_FOR_BGM) != 0) {
        SpriteGroup_SetAnim(task->sprites, STATS_TITLE, TITLE_PERCENT, ANIM_FOREVER);
    }
    if ((task->flags & FARM_STATS_FOR_TERRAIN) != 0) {
        SpriteGroup_SetAnim(task->sprites, STATS_TITLE, TITLE_EXP, ANIM_FOREVER);
    }
}

/* 0x0228A774 runs when the task ends */
void FarmStats_End(void)
{
    FarmStatsWindows *task = Task_GetCurrent();
    s32 i;

    if (task->sprites >= 0) {
        SpriteGroup_Delete(task->sprites);
    }
    for (i = 0; i < 3; i++) {
        if (task->windows[i] != NO_WINDOW) {
            Window_Close(task->windows[i]);
            task->windows[i] = NO_WINDOW;
        }
    }
    if (task->graphic >= 0) {
        WindowGraphic_Release(task->graphic);
        task->graphic = -1;
    }
    if ((task->flags & FARM_STATS_MAIN) != 0) {
        Background_FillMain(task->textLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillMain(task->frameLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    } else {
        Background_FillSub(task->textLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
        Background_FillSub(task->frameLayer, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    }
    if ((task->flags & FARM_STATS_MAIN) != 0) {
        Font_ReleaseMain(FONT_DG);
        Font_ReleaseMain(FONT_S);
        Font_ReleaseMain(FONT_S2);
    } else {
        Font_ReleaseSub(FONT_DG);
        Font_ReleaseSub(FONT_S);
        Font_ReleaseSub(FONT_S2);
    }
    sFarmStatsTaskId = 0;
}

/* 0x0228A89C does nothing of use: everything is drawn by FarmStats_Set */
void FarmStats_Task(void)
{
    FarmStats_GetTask()->unused2c = 0;
}

/* 0x0228A8B0 writes the help text: the usual one of the page, or the fixed one that the flags ask for */
void FarmStats_DrawHelp(FarmStatsTask *task, s32 page)
{
    HelpTexts help;
    StatsWindow *window;
    u16 tile;
    u16 message;

    help = sStatsHelpTexts;
    window = Window_Get(task->helpWindow);
    tile = window->textTile;
    if ((task->flags & (FARM_STATS_PARTNER | FARM_STATS_CHOOSE_FARM)) != 0) {
        if ((task->flags & FARM_STATS_CHOOSE_FARM) != 0) {
            message = TEXT_CHOOSE_FARM;
        } else {
            message = TEXT_PARTNER_FARM;
            if (task->ownerName != 0) {
                TextInsert_SetText(0, task->ownerName);
            }
        }
    } else {
        if (page == FARM_PAGE_NONE) {
            page = FARM_PAGE_DIGIMON;
        }
        message = help.texts[page];
    }
    if (message == TEXT_HELP_TERRAIN) {
        if (Farm_GetTerrain(task->farm) == 0) {
            message = TEXT_HELP_NO_TERRAIN;
        } else {
            TextInsert_SetText(0, Farm_GetBoardName(Farm_GetTerrain(task->farm)));
        }
    }
    if (message == TEXT_HELP_BGM) {
        if ((task->flags & FARM_STATS_FOR_BGM) != 0) {
            if (Farm_GetBgmBoard(task->farm) == 0) {
                message = TEXT_HELP_USUAL_BGM;
            } else {
                TextInsert_SetText(0, Farm_GetBoardName(Farm_GetBgmBoard(task->farm) + TERRAIN_COUNT));
            }
        } else {
            if (Farm_GetBgmBoard(task->farm) == 0) {
                message = TEXT_HELP_NO_BGM;
            } else {
                TextInsert_SetText(0, Farm_GetBoardName(Farm_GetBgmBoard(task->farm) + TERRAIN_COUNT));
            }
        }
    }
    Window_DrawText(task->helpWindow, 0, 0, 11, 10, Text_GetSystemText(message), tile, FONT_00, DRAW_WHITE);
}

/* 0x0228AA50 draws the page */
void FarmStats_DrawPage(FarmStatsTask *task)
{
    StatsWindow *window;
    s32 stage;
    s32 tile;                   /* the next free one */
    u16 text[16];
    FamilyTexts familyTexts;
    FamilyOrder order;
    Box8 box;
    Box8 numberBox;
    Rect16 sumGraphic;
    Rect16 sumRect;
    s32 stageCounts[FOOD_STAGES];   /* by STAGE_... */
    s32 stageNeeds[FOOD_STAGES];
    s32 growthRates[ROWS];      /* by FAMILY_... */
    s32 familyExp[ROWS];
    s32 i;
    s32 memberCount;
    s32 sum;                    /* on the page of the Digimon: places for members */
    s32 stateAnim;              /* -1 = nothing keeps it from acting */
    s32 value;
    s32 color;
    s32 total;                  /* food or experience */
    s32 foodNeed;
    DigimonData *digimon;
    u16 *end;
    s8 *bonuses;
    void *label;
    s16 sumY;
    s32 goodsCount;

    window = Window_Get(task->pageWindow);
    tile = window->textTile;
    sumGraphic = sStatsSumRect;
    sumRect = sStatsTextRect;
    familyTexts = sFamilyTexts;
    order = sFamilyOrder;
    if (task->pageWindow == NO_WINDOW) {
        return;
    }
    Window_FillText(task->pageWindow, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    for (i = 0; i < ROWS; i++) {
        SpriteGroup_MoveX(task->sprites, i + STATS_FAMILY_ICONS, OUTSIDE_X, MOVE_AT_ONCE);
        SpriteGroup_MoveX(task->sprites, i + STATS_STAGE_ICONS, OUTSIDE_X, MOVE_AT_ONCE);
        SpriteGroup_MoveX(task->sprites, i + STATS_LEVEL_SIGNS, OUTSIDE_X, MOVE_AT_ONCE);
    }
    sumY = sumRect.y;
    /* the first field through a pointer: read as sumRect.x it is kept for later, but the ROM reads it again each time */
    Window_FillFrame(task->backWindow, *(s16 *)&sumRect, sumY, sumRect.w, sumRect.h, WINDOW_FILL);
    if (task->farm == 0) {
        text[0] = LETTER_SPACE;
        text[1] = LETTER_END;
        Window_DrawText(task->pageWindow, 0, 0, 8, 16, text, (u16)tile, FONT_00, DRAW_WHITE | DRAW_VALUE);
        Window_Redraw(task->backWindow);
        return;
    }
    switch (task->page) {
    case FARM_PAGE_DIGIMON:
        SpriteGroup_SetAnim(task->sprites, STATS_TITLE, TITLE_DIGIMON, ANIM_FOREVER);
        memberCount = Farm_CountMembers(task->farm);
        sum = Farm_GetMaxMembers(task->farm);
        box.x = 0;
        box.y = 0;
        box.w = 8;
        box.h = 2;
        numberBox.x = 12;
        numberBox.y = 1;
        numberBox.w = 2;
        numberBox.h = 2;
        for (i = 0; i < memberCount; i++) {
            digimon = Digimon_FindInList(task->digimon, task->farm->members[i]);
            stateAnim = Digimon_GetStateIconAnim(digimon);
            tile = Window_DrawTextInBox(task->pageWindow, Digimon_GetNameOrNone(digimon), DRAW_WHITE, box, FONT_DG, tile);
            box.y += box.h;
            SpriteGroup_SetAnim(task->sprites, i + STATS_STAGE_ICONS, Stage_GetIconAnim(digimon->stage, digimon),
                                ANIM_FOREVER);
            SpriteGroup_MoveX(task->sprites, i + STATS_STAGE_ICONS, 200, MOVE_AT_ONCE);
            if (stateAnim != -1) {
                SpriteGroup_SetAnim(task->sprites, i + STATS_STAGE_ICONS, stateAnim, ANIM_FOREVER);
                SpriteGroup_MoveX(task->sprites, i + STATS_STAGE_ICONS, 196, MOVE_AT_ONCE);
            }
            SpriteGroup_SetAnim(task->sprites, i + STATS_FAMILY_ICONS, Family_GetIconAnim(digimon->family), 1);
            SpriteGroup_MoveX(task->sprites, i + STATS_FAMILY_ICONS, 200, MOVE_AT_ONCE);
            SpriteGroup_MoveX(task->sprites, i + STATS_LEVEL_SIGNS, 200, MOVE_AT_ONCE);
            if (stateAnim == -1) {
                end = Text_FromNumber(digimon->level, 2, text, 0);
                *end = LETTER_END;
                tile = Window_DrawTextInBox(task->pageWindow, text, DRAW_WHITE | DRAW_FIXED_WIDTH, numberBox, FONT_S2,
                                            tile);
            }
            numberBox.y += numberBox.h;
        }
        for (; i < sum; i++) {
            tile = Window_DrawTextInBox(task->pageWindow, Text_GetSystemText(TEXT_FREE_PLACE), DRAW_WHITE | DRAW_FIXED_WIDTH,
                                        box, FONT_DG, tile);
            box.y += box.h;
        }
        break;

    case FARM_PAGE_GOODS:
        box.x = 0;
        box.y = 0;
        box.w = 10;
        box.h = 2;
        numberBox.x = 10;
        numberBox.y = 0;
        numberBox.w = 4;
        numberBox.h = 2;
        SpriteGroup_SetAnim(task->sprites, STATS_TITLE, TITLE_GOODS, ANIM_FOREVER);
        goodsCount = Farm_CountGoods(task->farm);
        if (goodsCount == 0) {
            text[0] = LETTER_SPACE;
            text[1] = LETTER_END;
            Window_DrawText(task->pageWindow, 0, 0, 1, 1, text, (u16)tile, FONT_00, DRAW_WHITE | DRAW_VALUE);
            break;
        }
        for (i = 0; i < goodsCount; i++) {
            tile = Window_DrawTextInBox(task->pageWindow,
                                        Goods_GetName(Goods_GetNameNumberById(task->goods, task->farm->goods[i])),
                                        DRAW_WHITE, box, FONT_00, tile);
            box.y += box.h;
            end = Text_FromNumberShort(Goods_GetSpaceById(task->goods, task->farm->goods[i]), text, 0);
            end[0] = LETTER_A + 'G' - 'A';  /* the unit of the data size */
            end[1] = LETTER_END;
            tile = Window_DrawTextInBox(task->pageWindow, text, DRAW_WHITE | DRAW_VALUE, numberBox, FONT_00, tile);
            numberBox.y += numberBox.h;
        }
        break;

    case FARM_PAGE_TERRAIN:
        Window_DrawFrameGraphic(task->backWindow, task->graphic, sumGraphic, sumRect.x, sumY);
        SpriteGroup_SetAnim(task->sprites, STATS_TITLE, TITLE_EXP, ANIM_FOREVER);
        for (i = 0; i < ROWS; i++) {
            SpriteGroup_SetAnim(task->sprites, i + STATS_FAMILY_ICONS, Family_GetIconAnim(i), ANIM_FOREVER);
            SpriteGroup_MoveX(task->sprites, i + STATS_FAMILY_ICONS, FAMILY_ICON_X, MOVE_AT_ONCE);
        }
        box.x = 2;
        box.y = 0;
        box.w = 7;
        box.h = 2;
        tile = Window_DrawSystemLines(task->pageWindow, familyTexts.texts, ROWS, DRAW_WHITE, box, tile);
        box.x = 9;
        box.y = 0;
        box.w = 5;
        box.h = 2;
        sum = 0;
        for (i = 0; i < ROWS; i++) {
            value = Terrain_GetExp(Farm_GetTerrain(task->farm), order.families[i]);
            sum += value;
            end = Text_FromNumberShort(value, text, SIGN_MINUS | SIGN_PLUS);
            *end = LETTER_END;
            Window_DrawText(task->pageWindow, box.x, box.y, box.w, box.h, text, (u16)tile, FONT_00, DRAW_WHITE | DRAW_VALUE);
            box.y += box.h;
            tile += box.w * box.h;
        }
        MIi_CpuClear16(0, text, 8 * sizeof(u16));
        box.x = 8;
        box.y = 18;
        box.w = 6;
        box.h = 2;
        end = Text_FromNumberShort(sum, text, SIGN_MINUS | SIGN_PLUS);
        *end = LETTER_END;
        Window_DrawText(task->pageWindow, box.x, box.y, box.w, box.h, text, (u16)tile, FONT_00, DRAW_WHITE | DRAW_VALUE);
        break;

    case FARM_PAGE_BGM:
        SpriteGroup_SetAnim(task->sprites, STATS_TITLE, TITLE_PERCENT, ANIM_FOREVER);
        for (i = 0; i < ROWS; i++) {
            SpriteGroup_SetAnim(task->sprites, i + STATS_FAMILY_ICONS, Family_GetIconAnim(i), ANIM_FOREVER);
            SpriteGroup_MoveX(task->sprites, i + STATS_FAMILY_ICONS, FAMILY_ICON_X, MOVE_AT_ONCE);
        }
        box.x = 2;
        box.y = 0;
        box.w = 7;
        box.h = 2;
        tile = Window_DrawSystemLines(task->pageWindow, familyTexts.texts, ROWS, DRAW_WHITE, box, tile);
        box.x = 9;
        box.y = 0;
        box.w = 5;
        box.h = 2;
        for (i = 0; i < ROWS; i++) {
            /* end starts at the buffer before the value is looked up, here and for FARM_PAGE_GROWTH: a guess from the ROM's
             * order. 0x020EA920 starts its end the same way. */
            end = text;
            bonuses = BgmBoard_GetBonuses(Farm_GetBgmBoard(task->farm));
            value = bonuses[order.families[i]];
            if (value > 0) {
                color = DRAW_RED;
            } else if (value < 0) {
                color = DRAW_CYAN;
            } else {
                color = DRAW_WHITE;
            }
            end = Text_FromNumberShort(value, end, SIGN_MINUS | SIGN_PLUS | SIGN_ZERO);
            end[0] = LETTER_PERCENT;
            end[1] = LETTER_END;
            Window_DrawText(task->pageWindow, box.x, box.y, box.w, box.h, text, (u16)tile, FONT_00, color | DRAW_VALUE);
            box.y += box.h;
            tile += box.w * box.h;
        }
        break;

    case FARM_PAGE_FOOD:
        total = Farm_GetFood(task->farm, gSaveData.farmGoods);
        foodNeed = Farm_GetFoodNeed(task->farm, gSaveData.digimon, stageCounts, stageNeeds);
        Window_DrawFrameGraphic(task->backWindow, task->graphic, sumGraphic, sumRect.x, sumY);
        SpriteGroup_SetAnim(task->sprites, STATS_TITLE, TITLE_FOOD, ANIM_FOREVER);
        box.x = 0;
        box.y = 0;
        box.w = 8;
        box.h = 2;
        label = Text_GetSystemText(TEXT_HARVEST);
        Window_DrawText(task->pageWindow, box.x, box.y, box.w, box.h, label, (u16)tile, FONT_00, DRAW_WHITE);
        tile += box.w * box.h;
        box.x = 0;
        box.y = 4;
        box.w = 14;
        box.h = 2;
        label = Text_GetSystemText(TEXT_FOOD_NEEDED);
        Window_DrawText(task->pageWindow, box.x, box.y, box.w, box.h, label, (u16)tile, FONT_00, DRAW_WHITE);
        tile += box.w * box.h;
        box.x = 0;
        box.y = 6;
        box.w = 10;
        box.h = 12;
        label = Text_GetSystemText(TEXT_FOOD_BY_STAGE);
        for (i = 0; i < FOOD_STAGES; i++) {
            TextInsert_SetNumber(i, stageCounts[i], 1);
        }
        Window_DrawText(task->pageWindow, box.x, box.y, box.w, box.h, label, (u16)tile, FONT_00, DRAW_WHITE);
        tile += box.w * box.h;
        MIi_CpuClear16(0, text, 8 * sizeof(u16));
        box.x = 8;
        box.y = 0;
        box.w = 6;
        box.h = 2;
        end = Text_FromNumber(total, 5, text, 0);
        end[0] = LETTER_FOOD;
        end[1] = LETTER_END;
        Window_DrawText(task->pageWindow, box.x, box.y, box.w, box.h, text, (u16)tile, FONT_00, DRAW_WHITE | DRAW_VALUE);
        tile += box.w * box.h;
        box.x = 8;
        box.y = 6;
        box.w = 6;
        box.h = 2;
        for (stage = 0; stage < FOOD_STAGES; stage++) {
            MIi_CpuClear16(0, text, 8 * sizeof(u16));
            end = Text_FromSignedNumber(-stageNeeds[stage], 4, text);
            end[0] = LETTER_FOOD;
            end[1] = LETTER_END;
            Window_DrawText(task->pageWindow, box.x, box.y, box.w, box.h, text, (u16)tile, FONT_00, DRAW_WHITE | DRAW_VALUE);
            tile += box.w * box.h;
            box.y += box.h;
        }
        MIi_CpuClear16(0, text, 8 * sizeof(u16));
        box.x = 8;
        box.y = 18;
        box.w = 6;
        box.h = 2;
        end = Text_FromSignedNumber(total - foodNeed, 5, text);
        end[0] = LETTER_FOOD;
        end[1] = LETTER_END;
        Window_DrawText(task->pageWindow, box.x, box.y, box.w, box.h, text, (u16)tile, FONT_00, DRAW_WHITE | DRAW_VALUE);
        break;

    case FARM_PAGE_GROWTH:
        Farm_GetGrowthRates(task->farm, gSaveData.digimon, gSaveData.farmGoods, growthRates);
        SpriteGroup_SetAnim(task->sprites, STATS_TITLE, TITLE_PERCENT, ANIM_FOREVER);
        for (i = 0; i < ROWS; i++) {
            SpriteGroup_SetAnim(task->sprites, i + STATS_FAMILY_ICONS, Family_GetIconAnim(i), ANIM_FOREVER);
            SpriteGroup_MoveX(task->sprites, i + STATS_FAMILY_ICONS, FAMILY_ICON_X, MOVE_AT_ONCE);
        }
        box.x = 2;
        box.y = 0;
        box.w = 7;
        box.h = 2;
        tile = Window_DrawSystemLines(task->pageWindow, familyTexts.texts, ROWS, DRAW_WHITE, box, tile);
        box.x = 9;
        box.y = 0;
        box.w = 5;
        box.h = 2;
        for (i = 0; i < ROWS; i++) {
            s32 growthColor;

            end = text;
            value = growthRates[order.families[i]];
            if (value > 100) {
                growthColor = DRAW_RED;
            } else if (value < 100) {
                growthColor = DRAW_CYAN;
            } else {
                growthColor = DRAW_WHITE;
            }
            end = Text_FromNumberShort(value, end, 0);
            end[0] = LETTER_PERCENT;
            end[1] = LETTER_END;
            Window_DrawText(task->pageWindow, box.x, box.y, box.w, box.h, text, (u16)tile, FONT_00, growthColor | DRAW_VALUE);
            box.y += box.h;
            tile += box.w * box.h;
        }
        break;

    case FARM_PAGE_EXP:
        total = Farm_GetExp(task->farm, task->goods, familyExp);
        Window_DrawFrameGraphic(task->backWindow, task->graphic, sumGraphic, sumRect.x, sumY);
        SpriteGroup_SetAnim(task->sprites, STATS_TITLE, TITLE_EXP, ANIM_FOREVER);
        for (i = 0; i < ROWS; i++) {
            SpriteGroup_SetAnim(task->sprites, i + STATS_FAMILY_ICONS, Family_GetIconAnim(i), ANIM_FOREVER);
            SpriteGroup_MoveX(task->sprites, i + STATS_FAMILY_ICONS, FAMILY_ICON_X, MOVE_AT_ONCE);
        }
        box.x = 2;
        box.y = 0;
        box.w = 7;
        box.h = 2;
        tile = Window_DrawSystemLines(task->pageWindow, familyTexts.texts, ROWS, DRAW_WHITE, box, tile);
        box.x = 9;
        box.y = 0;
        box.w = 5;
        box.h = 2;
        for (i = 0; i < ROWS; i++) {
            end = Text_FromNumberShort(familyExp[order.families[i]], text, SIGN_MINUS);
            *end = LETTER_END;
            Window_DrawText(task->pageWindow, box.x, box.y, box.w, box.h, text, (u16)tile, FONT_00, DRAW_WHITE | DRAW_VALUE);
            box.y += box.h;
            tile += box.w * box.h;
        }
        MIi_CpuClear16(0, text, 8 * sizeof(u16));
        box.x = 8;
        box.y = 18;
        box.w = 6;
        box.h = 2;
        end = Text_FromNumberShort(total, text, SIGN_MINUS);
        *end = LETTER_END;
        Window_DrawText(task->pageWindow, box.x, box.y, box.w, box.h, text, (u16)tile, FONT_00, DRAW_WHITE | DRAW_VALUE);
        break;
    }
    Window_Redraw(task->backWindow);
}

/* ov16 0x022A4CA0-0x022A5EBC, 17 functions. Tables at 0x022A5EC0-0x022A5F60, variables at 0x022A5F60.
 * MainMenuFarm_: the farm page of the main menu ("See the status of a Farm Island or your Digimon. Choose what you want to see."), for
 * looking only. Upper screen: this text and the names of the player's farms. Touch screen: three buttons, OK and back.
 *   1. the farms          FarmBrowser_ of overlay 6
 *   2. all Digimon        the list DigimonList_ (nothing can be chosen in it) with the values of each one in DigimonInfo_
 *   3. the farm goods     FarmGoodsScreen_ of overlay 6, without a farm
 * After each of them the page comes back; B or back goes to the main menu. */
#include "types.h"
#include "shared/background_files.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/save.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* state of the blend tasks */
enum {
    BLEND_START = 0,
    BLEND_RUN = 500,
    BLEND_OVER = 600
};

/* gMainMenuFarmTasks */
enum {
    TASK_PAGE = 0,
    TASK_BLEND_SUB = 1,
    TASK_BLEND_MAIN = 2,
    TASK_COUNT = 3
};

/* MainMenuFarmTask.state */
enum {
    PAGE_SET_UP = 0,
    PAGE_FADE_IN = 500,
    PAGE_FADING_IN = 501,
    PAGE_CHOOSE = 600,
    PAGE_VANISHING = 601,           /* the windows go behind the background picture */
    PAGE_OPEN_FARMS = 700,
    PAGE_FARMS = 701,
    PAGE_OPEN_DIGIMON = 800,
    PAGE_DIGIMON = 801,
    PAGE_CLOSING_DIGIMON = 802,
    PAGE_OPEN_GOODS = 900,
    PAGE_GOODS = 901,
    PAGE_COME_BACK = 1300,
    PAGE_COMING_BACK = 1301,
    PAGE_FADE_OUT = 10000,
    PAGE_FADING_OUT = 10001
};

/* the three buttons; MainMenuFarmTask.button, chosen */
enum {
    BUTTON_FARMS = 0,
    BUTTON_DIGIMON = 1,
    BUTTON_GOODS = 2,
    CHOSEN_NOTHING = -1,
    CHOSEN_BACK = 9999
};

/* sprites of the button window, and the places of the cursor in the same order */
enum {
    SPRITE_OK = 0,
    SPRITE_BACK = 1,
    SPRITE_FARMS = 2,
    SPRITE_DIGIMON = 3,
    SPRITE_GOODS = 4,
    FIRST_BUTTON_SPOT = 2           /* OK and back are for the pen only */
};

/* animations of the buttons */
enum {
    ANIM_DIGIMON = 2,
    ANIM_DIGIMON_CHOSEN = 3,
    ANIM_FARMS = 4,
    ANIM_FARMS_CHOSEN = 5,
    ANIM_GOODS = 6,
    ANIM_GOODS_CHOSEN = 7
};

enum {
    PAGE_TASK_PRIORITY = 0x129,
    BLEND_TASK_PRIORITY = 0x12a,
    MAX_FARMS = 4,

    SCREEN_MODE = 0x12,             /* Screen_SetMode */
    FONT_PALETTE = 15,
    BACKGROUND_FARM_PAGE = 0x80,    /* number for Background_LoadForFrame */
    GRAPHIC_FARM_PAGE = 0x97,
    IMAGE_FARM_TITLES = 0xf0,       /* the title over the names of the farms */
    IMAGE_BUTTONS = 0x256,
    TEXT_HELP = 9068,

    LAYERS_BACKGROUND = 8,          /* background 3, the picture */
    LAYERS_WINDOWS = 0x17,          /* backgrounds 0 to 2 and the sprites */
    BLEND_SPEED = 8                 /* percent in a frame */
};

/* ---- types ---- */

/* The task of a blend, MainMenuFarm_BlendInTask or MainMenuFarm_BlendOutTask */
typedef struct {
    u8 pad[0x1c];
    s32 state;                      /* 0x1c: BLEND_... */
    u16 unused20;                   /* only set to 0 */
    u16 sub;                        /* 0x22: 1 = sub screen, 0 = main screen */
    u16 layers;                     /* 0x24: bits, for Blend_SetMain */
    u16 behind;                     /* 0x26: bits of the layers behind them */
    s16 speed;                      /* 0x28: percent in a step */
    s16 countdown;                  /* 0x2a: frames until the next step */
    s16 delay;                      /* 0x2c: frames between two steps */
    s16 level;                      /* 0x2e: percent */
} BlendTask;

/* The task of the page */
typedef struct MainMenuFarmTask {
    u8 pad00[0x1c];
    s32 state;                      /* 0x1c: PAGE_... */
    u16 wait;                       /* 0x20: frames; always 0 */
    u8 tilesMain;                   /* 0x22: first tile of the background picture */
    u8 tilesSub;
    u8 colorsMain;                  /* 0x24: PaletteCycle_StartMain */
    u8 colorsSub;
    u8 graphic;                     /* 0x26 */
    u8 helpWindow;                  /* 0x27 */
    u8 nameWindow;                  /* 0x28 */
    u8 buttonWindow;                /* 0x29 */
    s16 chosen;                     /* 0x2a: BUTTON_..., CHOSEN_... */
    s16 button;                     /* 0x2c: button under the cursor */
    u8 pad2e[2];
    s32 cursor;                     /* 0x30 */
} MainMenuFarmTask;

/* ---- functions of this file ---- */

void MainMenuFarm_BlendInMain(u16 speed, u16 delay, u16 layers, u16 behind);
void MainMenuFarm_BlendInSub(u16 speed, u16 delay, u16 layers, u16 behind);
void MainMenuFarm_BlendInTask(void);
void MainMenuFarm_BlendOutMain(u16 speed, u16 delay, u16 layers, u16 behind);
void MainMenuFarm_BlendOutSub(u16 speed, u16 delay, u16 layers, u16 behind);
void MainMenuFarm_BlendOutTask(void);
BOOL MainMenuFarm_IsBlendingMain(void);
BOOL MainMenuFarm_IsBlendingSub(void);
void MainMenuFarm_Task(void);
void MainMenuFarm_OnCursor(s32 touched, s32 spot);
void MainMenuFarm_LoadBackground(MainMenuFarmTask *task);
void MainMenuFarm_FreeBackground(MainMenuFarmTask *task);
void MainMenuFarm_OpenWindows(MainMenuFarmTask *task);
void MainMenuFarm_CloseWindows(MainMenuFarmTask *task);
void MainMenuFarm_End(void);

/* ---- tables and variables ---- */

/* Three windows: flags; x, y; graphic (written later), graphicX, graphicY; width, height; textFill, frameFill; textTiles, frameTiles,
 * objTiles; callback. The compiler turns the first two round: only this order of definition gives the ROM's order. */
/* 0x022A5EF0 names of the farms, upper screen on the right */
WindowDesc gMainMenuFarmNameWindow = {
    0, 0, 15, 6, 0, { 0 }, 32, 48, 15, 11, 0, 0, 104, NO_TILES, NO_TILES, 0, 0
};
/* 0x022A5EC0 help text, upper screen on the left */
WindowDesc gMainMenuFarmHelpWindow = {
    0, 0, 1, 2, 0, { 0 }, 0, 24, 14, 20, 0, 0, 154, NO_TILES, NO_TILES, 0, 0
};
/* 0x022A5F20 an empty window that owns the sprites of the buttons */
WindowDesc gMainMenuFarmButtonWindow = {
    WINDOW_SUB | WINDOW_NO_TEXT | WINDOW_NO_FRAME, 0, 0, 0, 0, { 0 }, 0, 0, 0, 0, 0, 0, NO_TILES, NO_TILES, NO_TILES, 0, 0
};
/* 0x022A5F60 ids of the tasks, TASK_...; 0 = none */
s32 gMainMenuFarmTasks[TASK_COUNT];

/* ---- functions: blending ---- */

/* 0x022A4CA0 lets layers of the main screen come up out of those behind them; nothing if a blend of this screen is running. speed:
 * percent in a step, delay: frames between two steps, layers and behind: bits as in Blend_SetMain */
void MainMenuFarm_BlendInMain(u16 speed, u16 delay, u16 layers, u16 behind)
{
    BlendTask *task;

    if (gMainMenuFarmTasks[TASK_BLEND_MAIN] != 0) {
        return;
    }
    task = Task_Create(MainMenuFarm_BlendInTask, BLEND_TASK_PRIORITY);
    gMainMenuFarmTasks[TASK_BLEND_MAIN] = Task_GetId(task);
    task->state = BLEND_START;
    task->unused20 = 0;
    task->sub = 0;
    task->speed = speed;
    task->delay = delay;
    task->layers = layers;
    task->behind = behind;
    Blend_SetMain(layers, behind, 0, 100);
}

/* 0x022A4D20 the same for the sub screen */
void MainMenuFarm_BlendInSub(u16 speed, u16 delay, u16 layers, u16 behind)
{
    BlendTask *task;

    if (gMainMenuFarmTasks[TASK_BLEND_SUB] != 0) {
        return;
    }
    task = Task_Create(MainMenuFarm_BlendInTask, BLEND_TASK_PRIORITY);
    gMainMenuFarmTasks[TASK_BLEND_SUB] = Task_GetId(task);
    task->state = BLEND_START;
    task->unused20 = 0;
    task->sub = 1;
    task->speed = speed;
    task->delay = delay;
    task->layers = layers;
    task->behind = behind;
    Blend_SetSub(layers, behind, 0, 100);
}

/* 0x022A4DA4 the task for both: from 0 to 100 percent, then it ends the blending */
void MainMenuFarm_BlendInTask(void)
{
    BlendTask *task = Task_GetCurrent();

    switch (task->state) {
    case BLEND_START:
        task->level = 0;
        task->countdown = task->delay;
        task->state = BLEND_RUN;
        return;
    case BLEND_RUN:
        task->countdown--;
        if (task->countdown >= 0) {
            return;
        }
        if (task->level > 100) {
            task->state = BLEND_OVER;
        }
        task->level += task->speed;
        task->countdown = task->delay;
        if (task->sub & 1) {
            Blend_SetSub(task->layers, task->behind, task->level, (s16)(100 - task->level));
        } else {
            Blend_SetMain(task->layers, task->behind, task->level, (s16)(100 - task->level));
        }
        return;
    case BLEND_OVER:
        if (task->sub & 1) {
            Blend_EndSub();
            gMainMenuFarmTasks[TASK_BLEND_SUB] = 0;
        } else {
            Blend_EndMain();
            gMainMenuFarmTasks[TASK_BLEND_MAIN] = 0;
        }
        Task_End(task);
        return;
    }
}

/* 0x022A4EB0 lets layers of the main screen vanish into those behind them; parameters as in MainMenuFarm_BlendInMain */
void MainMenuFarm_BlendOutMain(u16 speed, u16 delay, u16 layers, u16 behind)
{
    BlendTask *task;

    if (gMainMenuFarmTasks[TASK_BLEND_MAIN] != 0) {
        return;
    }
    task = Task_Create(MainMenuFarm_BlendOutTask, BLEND_TASK_PRIORITY);
    gMainMenuFarmTasks[TASK_BLEND_MAIN] = Task_GetId(task);
    task->state = BLEND_START;
    task->unused20 = 0;
    task->sub = 0;
    task->speed = speed;
    task->delay = delay;
    task->layers = layers;
    task->behind = behind;
    Blend_SetMain(layers, behind, 100, 0);
}

/* 0x022A4F30 the same for the sub screen */
void MainMenuFarm_BlendOutSub(u16 speed, u16 delay, u16 layers, u16 behind)
{
    BlendTask *task;

    if (gMainMenuFarmTasks[TASK_BLEND_SUB] != 0) {
        return;
    }
    task = Task_Create(MainMenuFarm_BlendOutTask, BLEND_TASK_PRIORITY);
    gMainMenuFarmTasks[TASK_BLEND_SUB] = Task_GetId(task);
    task->state = BLEND_START;
    task->unused20 = 0;
    task->sub = 1;
    task->speed = speed;
    task->delay = delay;
    task->layers = layers;
    task->behind = behind;
    Blend_SetSub(layers, behind, 100, 0);
}

/* 0x022A4FB4 the task for both: from 100 to 0 percent. It leaves the blending on; MainMenuFarm_Task ends it. */
void MainMenuFarm_BlendOutTask(void)
{
    BlendTask *task = Task_GetCurrent();

    switch (task->state) {
    case BLEND_START:
        task->level = 100;
        task->countdown = task->delay;
        task->state = BLEND_RUN;
        return;
    case BLEND_RUN:
        task->countdown--;
        if (task->countdown >= 0) {
            return;
        }
        if (task->level < 0) {
            task->state = BLEND_OVER;
        }
        task->level -= task->speed;
        task->countdown = task->delay;
        if (task->sub & 1) {
            Blend_SetSub(task->layers, task->behind, task->level, (s16)(100 - task->level));
        } else {
            Blend_SetMain(task->layers, task->behind, task->level, (s16)(100 - task->level));
        }
        return;
    case BLEND_OVER:
        if (task->sub & 1) {
            gMainMenuFarmTasks[TASK_BLEND_SUB] = 0;
        } else {
            gMainMenuFarmTasks[TASK_BLEND_MAIN] = 0;
        }
        Task_End(task);
        return;
    }
}

/* 0x022A50AC does a blend of the main screen run? */
BOOL MainMenuFarm_IsBlendingMain(void)
{
    return gMainMenuFarmTasks[TASK_BLEND_MAIN] != 0;
}

/* 0x022A50C8 does a blend of the sub screen run? */
BOOL MainMenuFarm_IsBlendingSub(void)
{
    return gMainMenuFarmTasks[TASK_BLEND_SUB] != 0;
}

/* ---- functions: the page ---- */

/* 0x022A50E4 opens the page; the main menu calls it for its farm button and waits for MainMenuFarm_IsClosed */
void MainMenuFarm_Open(void)
{
    MainMenuFarmTask *task = Task_Create(MainMenuFarm_Task, PAGE_TASK_PRIORITY);

    gMainMenuFarmTasks[TASK_PAGE] = Task_GetId(task);
    task->state = PAGE_SET_UP;
    task->wait = 0;
}

/* 0x022A5120 the task of the page. After a choice the background picture comes in front of the windows, the windows are closed and the
 * chosen screen opens; when that is closed the same goes backwards. */
void MainMenuFarm_Task(void)
{
    MainMenuFarmTask *task = Task_GetCurrent();
    DigimonListState listState;

    if (task->wait != 0) {
        task->wait--;
        return;
    }

    switch (task->state) {
    case PAGE_SET_UP:
        Screen_ClearMain();
        Screen_ClearSub();
        Screen_SetMode(SCREEN_MODE);
        Palette_LockMain();
        Palette_LockSub();
        TextFile_BeginNothing();
        MainMenuFarm_LoadBackground(task);
        Font_LoadMain(FONT_00, -1, FONT_PALETTE);
        Font_LoadMain(FONT_DG, -1, FONT_PALETTE);
        Font_LoadMain(FONT_S, -1, FONT_PALETTE);
        Font_LoadMain(FONT_S2, -1, FONT_PALETTE);
        Font_LoadSub(FONT_00, -1, FONT_PALETTE);
        Font_LoadSub(FONT_DG, -1, FONT_PALETTE);
        Font_LoadSub(FONT_S, -1, FONT_PALETTE);
        Font_LoadSub(FONT_S2, -1, FONT_PALETTE);
        task->button = BUTTON_FARMS;
        MainMenuFarm_OpenWindows(task);
        task->state = PAGE_FADE_IN;
        return;

    case PAGE_FADE_IN:
        Screen_FadeInMain(0, 0, 4);
        Screen_FadeInSub(0, 0, 4);
        task->state++;
        return;

    case PAGE_FADING_IN:
        if (Palette_IsAnyFading() != 0) {
            return;
        }
        /* the cursor over the three buttons, on the one that was chosen last */
        task->chosen = CHOSEN_NOTHING;
        task->cursor = Cursor_Create(0, task->button + FIRST_BUTTON_SPOT, MainMenuFarm_OnCursor);
        Cursor_AddSprite(Window_GetSprite(task->buttonWindow, SPRITE_OK), SPOT_PEN_ONLY, task->cursor);
        Cursor_AddSprite(Window_GetSprite(task->buttonWindow, SPRITE_BACK), SPOT_PEN_ONLY, task->cursor);
        Cursor_AddSprite(Window_GetSprite(task->buttonWindow, SPRITE_FARMS), 0, task->cursor);
        Cursor_AddSprite(Window_GetSprite(task->buttonWindow, SPRITE_DIGIMON), 0, task->cursor);
        Cursor_AddSprite(Window_GetSprite(task->buttonWindow, SPRITE_GOODS), 0, task->cursor);
        task->state = PAGE_CHOOSE;
        return;

    case PAGE_CHOOSE:
        if (task->chosen == CHOSEN_NOTHING) {
            return;
        }
        Cursor_End(task->cursor);
        Background_SetPrioritiesMain(1, 1, 1, 0);
        MainMenuFarm_BlendInMain(BLEND_SPEED, 0, LAYERS_BACKGROUND, LAYERS_WINDOWS);
        MainMenuFarm_BlendOutSub(BLEND_SPEED, 0, LAYERS_WINDOWS, LAYERS_BACKGROUND);
        task->state++;
        return;

    case PAGE_VANISHING:
        if (MainMenuFarm_IsBlendingMain() != 0 || MainMenuFarm_IsBlendingSub() != 0) {
            return;
        }
        Background_SetPrioritiesMain(0, 1, 2, 3);
        Blend_EndMain();
        Blend_EndSub();
        MainMenuFarm_CloseWindows(task);
        switch (task->chosen) {
        case BUTTON_FARMS:
            task->state = PAGE_OPEN_FARMS;
            break;
        case BUTTON_DIGIMON:
            task->state = PAGE_OPEN_DIGIMON;
            break;
        case BUTTON_GOODS:
            task->state = PAGE_OPEN_GOODS;
            break;
        case CHOSEN_BACK:
            task->state = PAGE_FADE_OUT;
            break;
        }
        return;

    case PAGE_OPEN_FARMS:
        Overlay_Load(OVERLAY_OV06);
        FarmBrowser_Open();
        task->state++;
        return;

    case PAGE_FARMS:
        if (FarmBrowser_IsClosed() != 0) {
            task->state = PAGE_COME_BACK;
        }
        return;

    case PAGE_OPEN_DIGIMON:
        Overlay_Load(OVERLAY_OV06);
        Character_StartMain();
        listState.pages = DIGIMON_LIST_EVERY_PAGE;
        listState.page = DIGIMON_LIST_ALL;
        listState.sort = DIGIMON_LIST_BY_PLACE;
        listState.cursor = 0;
        listState.top = 0;
        listState.row = 0;
        listState.marked = 0;
        DigimonList_Open(listState, 2, 0, DIGIMON_LIST_LOOK_ONLY);
        DigimonInfo_OpenByIdMain(0, 4, 0);
        task->state++;
        return;

    case PAGE_DIGIMON:
        if (DigimonList_GetAnswer() != DIGIMON_LIST_BACK) {
            return;
        }
        DigimonList_Close();
        task->state++;
        return;

    case PAGE_CLOSING_DIGIMON:
        if (DigimonList_IsClosed() == 0) {
            return;
        }
        DigimonInfo_CloseMain();
        Character_StopMain();
        task->state = PAGE_COME_BACK;
        return;

    case PAGE_OPEN_GOODS:
        Overlay_Load(OVERLAY_OV06);
        FarmGoodsScreen_Open(0);
        task->state++;
        return;

    case PAGE_GOODS:
        if (FarmGoodsScreen_IsClosed() != 0) {
            task->state = PAGE_COME_BACK;
        }
        return;

    case PAGE_COME_BACK:
        MainMenuFarm_OpenWindows(task);
        Background_SetPrioritiesMain(1, 1, 1, 0);
        MainMenuFarm_BlendOutMain(BLEND_SPEED, 0, LAYERS_BACKGROUND, LAYERS_WINDOWS);
        MainMenuFarm_BlendInSub(BLEND_SPEED, 0, LAYERS_WINDOWS, LAYERS_BACKGROUND);
        task->state++;
        return;

    case PAGE_COMING_BACK:
        if (MainMenuFarm_IsBlendingMain() != 0 || MainMenuFarm_IsBlendingSub() != 0) {
            return;
        }
        Background_SetPrioritiesMain(0, 1, 2, 3);
        Blend_EndMain();
        Blend_EndSub();
        task->chosen = CHOSEN_NOTHING;
        task->cursor = Cursor_Create(0, task->button + FIRST_BUTTON_SPOT, MainMenuFarm_OnCursor);
        Cursor_AddSprite(Window_GetSprite(task->buttonWindow, SPRITE_OK), SPOT_PEN_ONLY, task->cursor);
        Cursor_AddSprite(Window_GetSprite(task->buttonWindow, SPRITE_BACK), SPOT_PEN_ONLY, task->cursor);
        Cursor_AddSprite(Window_GetSprite(task->buttonWindow, SPRITE_FARMS), 0, task->cursor);
        Cursor_AddSprite(Window_GetSprite(task->buttonWindow, SPRITE_DIGIMON), 0, task->cursor);
        Cursor_AddSprite(Window_GetSprite(task->buttonWindow, SPRITE_GOODS), 0, task->cursor);
        task->state = PAGE_CHOOSE;
        return;

    case PAGE_FADE_OUT:
        Screen_FadeOutMain(0, 0, 4);
        Screen_FadeOutSub(0, 0, 4);
        task->state++;
        return;

    case PAGE_FADING_OUT:
        if (Palette_IsAnyFading() != 0) {
            return;
        }
        MainMenuFarm_End();
        return;
    }
}

/* 0x022A5844 step function of the cursor. A, OK or a tap on a button chooses it, B or back leaves the page; else the
 * button under the cursor gets its bright picture. touched: place under the pen or -1; spot: place of the cursor */
void MainMenuFarm_OnCursor(s32 touched, s32 spot)
{
    MainMenuFarmTask *task;
    s32 keys;
    s16 button;

    task = Task_GetById(gMainMenuFarmTasks[TASK_PAGE]);
    button = task->button;
    Keys_Repeated();
    keys = Keys_Pressed();
    if (Touch_IsTapped() != 0 && touched > SPRITE_BACK) {
        Sound_PlayEffect(SOUND_CONFIRM);
        task->chosen = spot - FIRST_BUTTON_SPOT;
    }
    if ((keys & KEY_A) || Sprite_IsTapped(Window_GetSprite(task->buttonWindow, SPRITE_OK)) != 0) {
        Sound_PlayEffect(SOUND_CONFIRM);
        task->chosen = spot - FIRST_BUTTON_SPOT;
    } else if ((keys & KEY_B) || Sprite_IsTapped(Window_GetSprite(task->buttonWindow, SPRITE_BACK)) != 0) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->chosen = CHOSEN_BACK;
    } else {
        button = spot - FIRST_BUTTON_SPOT;
    }
    if (button == task->button) {
        return;
    }
    if (button == BUTTON_FARMS) {
        Window_SetSpriteAnim(task->buttonWindow, SPRITE_FARMS, ANIM_FARMS_CHOSEN);
    } else {
        Window_SetSpriteAnim(task->buttonWindow, SPRITE_FARMS, ANIM_FARMS);
    }
    if (button == BUTTON_DIGIMON) {
        Window_SetSpriteAnim(task->buttonWindow, SPRITE_DIGIMON, ANIM_DIGIMON_CHOSEN);
    } else {
        Window_SetSpriteAnim(task->buttonWindow, SPRITE_DIGIMON, ANIM_DIGIMON);
    }
    if (button == BUTTON_GOODS) {
        Window_SetSpriteAnim(task->buttonWindow, SPRITE_GOODS, ANIM_GOODS_CHOSEN);
    } else {
        Window_SetSpriteAnim(task->buttonWindow, SPRITE_GOODS, ANIM_GOODS);
    }
    task->button = button;
}

/* 0x022A5990 shows the background picture on both screens and lets 14 of its colours go round */
void MainMenuFarm_LoadBackground(MainMenuFarmTask *task)
{
    BgGraphics graphics;

    Background_LoadForFrame(BACKGROUND_FARM_PAGE, &graphics);
    task->tilesMain = Background_ShowMain(&graphics, 3, NO_TILES, 0, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0, 0);
    task->tilesSub = Background_ShowSub(&graphics, 3, NO_TILES, 0, 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0, 0);
    task->colorsMain = PaletteCycle_StartMain(2, 14, 6, 1, PALETTE_ENDLESS);
    task->colorsSub = PaletteCycle_StartSub(2, 14, 6, 1, PALETTE_ENDLESS);
}

/* 0x022A5A68 gives back what MainMenuFarm_LoadBackground took */
void MainMenuFarm_FreeBackground(MainMenuFarmTask *task)
{
    Video_FreeTilesMain(3, task->tilesMain);
    Video_FreeTilesSub(3, task->tilesSub);
    PaletteEffect_EndMain(task->colorsMain);
    PaletteEffect_EndSub(task->colorsSub);
}

/* 0x022A5A9C opens the three windows: help text, names of the farms that the player has (four at most), buttons */
void MainMenuFarm_OpenWindows(MainMenuFarmTask *task)
{
    WindowDesc desc;
    s32 i;

    Window_SetLayersMain(0, 1);
    Window_SetLayersSub(0, 1);
    task->graphic = WindowGraphic_LoadMain(GRAPHIC_FARM_PAGE, -1, 2);

    desc = gMainMenuFarmHelpWindow;
    desc.graphic = task->graphic;
    task->helpWindow = Window_Open(&desc);
    Window_DrawText(task->helpWindow, 2, 3, 11, 14, Text_GetByNumber(TEXT_HELP), 0, FONT_00, DRAW_WHITE);

    desc = gMainMenuFarmNameWindow;
    desc.graphic = task->graphic;
    task->nameWindow = Window_Open(&desc);

    Window_AddSprite(IMAGE_FARM_TITLES, 128, 96, 0, 0, 0, 1, 5, task->nameWindow, 0);

    for (i = 0; i < MAX_FARMS; i++) {
        SaveFarm *farm = Farm_Get(i);

        if (farm->id != 0) {
            u16 *name = Farm_GetName(farm);

            Window_DrawText(task->nameWindow, 1, 2 + i * 2, 13, 2, name, i * 26, FONT_00, DRAW_WHITE | DRAW_CENTERED);
        }
    }

    desc = gMainMenuFarmButtonWindow;
    task->buttonWindow = Window_Open(&desc);

    Window_AddSprite(IMAGE_BACK, 16, 192, 8, 0, 0, 0, 0, task->buttonWindow, SPRITE_BACK);
    Window_AddSprite(IMAGE_CONFIRM, 56, 192, 8, 0, 0, 0, 0, task->buttonWindow, SPRITE_OK);
    Window_AddSprite(IMAGE_BUTTONS, 128, 40, 6, 0, 0, 0, ANIM_FARMS, task->buttonWindow, SPRITE_FARMS);
    Window_AddSprite(IMAGE_BUTTONS, 128, 72, 6, 0, 0, 0, ANIM_DIGIMON, task->buttonWindow, SPRITE_DIGIMON);
    Window_AddSprite(IMAGE_BUTTONS, 128, 104, 6, 0, 0, 0, ANIM_GOODS, task->buttonWindow, SPRITE_GOODS);

    if (task->button == BUTTON_FARMS) {
        Window_SetSpriteAnim(task->buttonWindow, SPRITE_FARMS, ANIM_FARMS_CHOSEN);
    }
    if (task->button == BUTTON_DIGIMON) {
        Window_SetSpriteAnim(task->buttonWindow, SPRITE_DIGIMON, ANIM_DIGIMON_CHOSEN);
    }
    if (task->button == BUTTON_GOODS) {
        Window_SetSpriteAnim(task->buttonWindow, SPRITE_GOODS, ANIM_GOODS_CHOSEN);
    }
}

/* 0x022A5DE4 closes the three windows */
void MainMenuFarm_CloseWindows(MainMenuFarmTask *task)
{
    Window_Close(task->helpWindow);
    Window_Close(task->nameWindow);
    Window_Close(task->buttonWindow);
    Graphic_Release(task->graphic);
}

/* 0x022A5E10 closes everything and ends the task. The windows are closed already when it comes here. It releases the fonts of the main
 * screen twice and those of the sub screen never; the second four were probably meant for the sub screen. */
void MainMenuFarm_End(void)
{
    void *task;

    if (gMainMenuFarmTasks[TASK_PAGE] == 0) {
        return;
    }
    task = Task_GetById(gMainMenuFarmTasks[TASK_PAGE]);
    MainMenuFarm_CloseWindows(task);
    MainMenuFarm_FreeBackground(task);
    TextFile_EndNothing();
    Font_ReleaseMain(FONT_00);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_S);
    Font_ReleaseMain(FONT_S2);
    Font_ReleaseMain(FONT_00);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_S);
    Font_ReleaseMain(FONT_S2);
    Screen_ClearMain();
    Screen_ClearSub();
    Task_End(task);
    gMainMenuFarmTasks[TASK_PAGE] = 0;
}

/* 0x022A5EA0 1 when the page is gone */
s32 MainMenuFarm_IsClosed(void)
{
    return gMainMenuFarmTasks[TASK_PAGE] == 0;
}

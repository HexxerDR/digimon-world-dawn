/* ov14 0x022A6AF8-0x022A7384, 11 functions. Sprites at 0x022A74CC, variable at 0x022A7550.
 * TrainingFoodPanel_: the touch screen of the third report after farm training (training_food.c): the name of a farm, its "Harvested
 * DigiFood" and "Expended DigiFood", and in large digits what the food does to the growth of the Digimon there. L and R or the two arrows
 * change the farm, if there is more than one. */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* rows of gTrainingFoodPanelSprites */
enum {
    PANEL_TITLE = 0,                /* no function touches it */
    PANEL_BACK = 1,
    PANEL_OK = 2,
    PANEL_PREVIOUS_FARM = 3,
    PANEL_NEXT_FARM = 4,
    PANEL_FOOD_LEVEL = 5,           /* picture beside the percent */
    PANEL_SPRITES = 6
};

/* what the player does, bits */
enum {
    DO_PREVIOUS_FARM = 1,
    DO_NEXT_FARM = 2,
    DO_BACK = 4,
    DO_OK = 8
};

enum {
    TASK_PRIORITY = 0x110,
    FARM_COUNT = 4,
    FOOD_LEVEL_Y = 112,
    GRAPHIC_LIST = 0xa0,
    TEXT_FOOD = 0xf5,               /* numbers of gSystemTexts: a number with the sign of DigiFood */
    TEXT_HARVESTED = 0x193,
    TEXT_EXPENDED = 0x194
};

/* ---- types ---- */

/* The task */
typedef struct TrainingFoodPanelTask {
    u8 pad00[0x10];
    void (*onEnd)(void);            /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 palette;                    /* 0x1c: of the windows */
    s32 spritePalette;              /* 0x20: first one of the sprites */
    s32 unused24;                   /* 0x24: only set to 0 */
    s32 answer;                     /* 0x28: TRAINING_LIST_NOTHING, _OK, _BACK; good for one frame */
    s32 active;                     /* 0x2c: 0 = TRAINING_LIST_PAUSED */
    s8 graphic;                     /* 0x30: -1 = none */
    u8 titleWindow;                 /* 0x31 */
    u8 foodWindow;                  /* 0x32 */
    u8 pad33;
    s32 sprites;                    /* 0x34: sprite group, -1 = none */
    s32 farm;                       /* 0x38: number of the farm */
    s32 farmCount;                  /* 0x3c */
    s32 drawnFarm;                  /* 0x40: the farm that stands in the windows, -1 = none */
    s32 food;                       /* 0x44: Farm_GetFood, harvested */
    s32 foodNeed;                   /* 0x48: Farm_GetFoodNeed, expended */
    s32 percent;                    /* 0x4c: -20 to 30 */
    s32 foodLevel;                  /* 0x50: Farm_GetFoodLevel, -1 = nobody eats */
} TrainingFoodPanelTask;

/* ---- functions of this file (the others stand in the shared headers) ---- */

TrainingFoodPanelTask *TrainingFoodPanel_GetTask(void);
void TrainingFoodPanel_Init(TrainingFoodPanelTask *task);
void TrainingFoodPanel_OnEnd(void);
void TrainingFoodPanel_ShowFarm(TrainingFoodPanelTask *task, s32 farm);

/* ---- table and variable ---- */

/* 0x022A74CC the sprites, PANEL_... */
SpriteEntry gTrainingFoodPanelSprites[PANEL_SPRITES] = {
    { 229, 12, 8, 0, 0, 0, 1, 2, ANIM_FOREVER, 0 },
    { 366, 8, 192, 1, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { 368, 208, 192, 1, 0, 0, 1, 1, ANIM_FOREVER, 0 },
    { 357, 120, 8, 1, 0, 0, 1, 0, ANIM_FOREVER, 0 },
    { 357, 216, 8, 1, 0, 0, 1, 1, ANIM_FOREVER, 0 },
    { 230, 76, 112, 2, 0, 0, 1, 5, ANIM_FOREVER, 0 },
};

/* 0x022A7550 id of the task, 0 = closed */
s32 gTrainingFoodPanelTask;

/* ---- functions ---- */

/* 0x022A6AF8 the task of the panel, 0 = closed */
TrainingFoodPanelTask *TrainingFoodPanel_GetTask(void)
{
    if (gTrainingFoodPanelTask == 0) {
        return 0;
    }
    return Task_GetById(gTrainingFoodPanelTask);
}

/* 0x022A6B1C opens the panel with the first farm. palette: of the windows; spritePalette: first one of the sprites */
void TrainingFoodPanel_Open(s32 palette, s32 spritePalette)
{
    TrainingFoodPanelTask *task = Task_Create(TrainingFoodPanel_Task, TASK_PRIORITY);

    task->onEnd = TrainingFoodPanel_OnEnd;
    task->unused24 = 0;
    task->answer = TRAINING_LIST_NOTHING;
    task->sprites = -1;
    task->palette = palette;
    task->spritePalette = spritePalette;
    task->graphic = -1;
    task->titleWindow = NO_WINDOW;
    task->foodWindow = NO_WINDOW;
    task->active = 1;
    task->farm = 0;
    task->farmCount = 0;
    task->drawnFarm = -1;
    task->food = 0;
    task->foodNeed = 0;
    task->percent = 0;
    task->foodLevel = 0;
    TrainingFoodPanel_Init(task);
    gTrainingFoodPanelTask = Task_GetId(task);
}

/* 0x022A6BB4 closes the panel */
void TrainingFoodPanel_Close(void)
{
    if (gTrainingFoodPanelTask == 0) {
        return;
    }
    Task_EndById(gTrainingFoodPanelTask);
}

/* 0x022A6BD4 is it closed? */
BOOL TrainingFoodPanel_IsClosed(void)
{
    return gTrainingFoodPanelTask == 0;
}

/* 0x022A6BF0 TRAINING_LIST_NOTHING, _OK or _BACK */
s32 TrainingFoodPanel_GetAnswer(void)
{
    TrainingFoodPanelTask *task = TrainingFoodPanel_GetTask();

    if (task == 0) {
        return TRAINING_LIST_NOTHING;
    }
    return task->answer;
}

/* 0x022A6C08 mode: TRAINING_LIST_PAUSED takes no input and hides both buttons, TRAINING_LIST_ACTIVE */
void TrainingFoodPanel_SetMode(s32 mode)
{
    TrainingFoodPanelTask *task = TrainingFoodPanel_GetTask();

    if (task == NULL) {
        return;
    }
    if (mode == TRAINING_LIST_PAUSED) {
        task->active = 0;
        SpriteGroup_Hide(task->sprites, PANEL_BACK);
        SpriteGroup_Hide(task->sprites, PANEL_OK);
        return;
    }
    if (mode != TRAINING_LIST_ACTIVE) {
        return;
    }
    task->active = 1;
    SpriteGroup_Show(task->sprites, PANEL_BACK);
    SpriteGroup_Show(task->sprites, PANEL_OK);
}

/* 0x022A6C70 number of the farm that is shown, -1 = the panel is closed */
s32 TrainingFoodPanel_GetFarm(void)
{
    TrainingFoodPanelTask *task = TrainingFoodPanel_GetTask();

    if (task == 0) {
        return -1;
    }
    return task->farm;
}

/* 0x022A6C88 loads fonts and graphic, opens the windows and shows the first farm; with one farm there are no arrows */
void TrainingFoodPanel_Init(TrainingFoodPanelTask *task)
{
    WindowDesc titleDesc;
    WindowDesc foodDesc;

    Font_LoadSub(FONT_00, -1, 15);
    Font_LoadSub(FONT_B01, -1, 14);
    task->unused24 = 0;
    task->farm = 0;
    task->farmCount = Farm_Count();
    task->graphic = WindowGraphic_LoadSub(GRAPHIC_LIST, -1, (s8)task->palette);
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

    foodDesc.flags = WINDOW_SUB;
    foodDesc.x = 3;
    foodDesc.y = 5;
    *(s8 *)&foodDesc.graphic = task->graphic;   /* signed: stored as the u8 it is, it stands earlier than in the ROM */
    foodDesc.graphicX = 0;
    foodDesc.graphicY = 27;
    foodDesc.width = 26;
    foodDesc.height = 12;
    foodDesc.textFill = 0;
    foodDesc.frameFill = 0;
    foodDesc.textTiles = 140;
    foodDesc.frameTiles = NO_TILES;
    foodDesc.objTiles = NO_TILES;
    foodDesc.callback = 0;
    task->foodWindow = Window_Open(&foodDesc);

    task->sprites = SpriteGroup_Create(gTrainingFoodPanelSprites, PANEL_SPRITES, task->spritePalette, GROUP_SCREEN_SUB);
    if (task->farmCount == 1) {
        SpriteGroup_Hide(task->sprites, PANEL_PREVIOUS_FARM);
        SpriteGroup_Hide(task->sprites, PANEL_NEXT_FARM);
    }
    TrainingFoodPanel_ShowFarm(task, 0);
}

/* 0x022A6E0C end function of the task */
void TrainingFoodPanel_OnEnd(void)
{
    TrainingFoodPanelTask *task = Task_GetCurrent();

    if (task->sprites >= 0) {
        SpriteGroup_Delete(task->sprites);
        task->sprites = -1;
    }
    if (task->foodWindow != NO_WINDOW) {
        Window_Close(task->foodWindow);
        task->foodWindow = NO_WINDOW;
    }
    if (task->titleWindow != NO_WINDOW) {
        Window_Close(task->titleWindow);
        task->titleWindow = NO_WINDOW;
    }
    if (task->graphic >= 0) {
        Graphic_Release(task->graphic);
        task->graphic = -1;
    }
    Font_ReleaseSub(FONT_00);
    Font_ReleaseSub(FONT_B01);
    gTrainingFoodPanelTask = 0;
}

/* 0x022A6E9C the task: A or OK goes on, B or back goes back, L and R or the arrows show the farm before or behind, from the last one on to
 * the first. With one farm nothing changes. */
void TrainingFoodPanel_Task(void)
{
    TrainingFoodPanelTask *task = Task_GetCurrent();
    u32 action = 0;
    s32 farmCount;

    task->answer = TRAINING_LIST_NOTHING;
    if (task->active == 0) {
        return;
    }
    if (Touch_IsHeld() != 0) {
        if (Touch_IsPressed() != 0) {
            s32 x = Touch_GetX();
            s32 y = Touch_GetY();

            switch (SpriteGroup_FindAt(task->sprites, -1, x, y)) {
            case PANEL_BACK:
                action |= DO_BACK;
                break;
            case PANEL_OK:
                action |= DO_OK;
                break;
            case PANEL_PREVIOUS_FARM:
                action |= DO_PREVIOUS_FARM;
                break;
            case PANEL_NEXT_FARM:
                action |= DO_NEXT_FARM;
                break;
            }
        }
    } else if (Keys_Pressed() & KEY_A) {
        action |= DO_OK;
    } else if (Keys_Pressed() & KEY_B) {
        action |= DO_BACK;
    } else if (Keys_Pressed() & KEY_L) {
        action |= DO_PREVIOUS_FARM;
    } else if (Keys_Pressed() & KEY_R) {
        action |= DO_NEXT_FARM;
    }
    farmCount = task->farmCount;
    if (farmCount == 1) {
        action &= ~(DO_PREVIOUS_FARM | DO_NEXT_FARM);
    }
    if (action & DO_OK) {
        Sound_PlayEffect(SOUND_CONFIRM);
        task->answer = TRAINING_LIST_OK;
        return;
    }
    if (action & DO_BACK) {
        Sound_PlayEffect(SOUND_CANCEL);
        task->answer = TRAINING_LIST_BACK;
        return;
    }
    if (action & DO_PREVIOUS_FARM) {
        task->farm = (task->farm + farmCount - 1) % farmCount;
        TrainingFoodPanel_ShowFarm(task, task->farm);
        Sound_PlayEffect(SOUND_TURN_PAGE);
        return;
    }
    if (action & DO_NEXT_FARM) {
        task->farm = (task->farm + farmCount + 1) % farmCount;
        TrainingFoodPanel_ShowFarm(task, task->farm);
        Sound_PlayEffect(SOUND_TURN_PAGE);
    }
}

/* 0x022A7014 writes a farm into the windows. The percent is the part of the food in the growth of its Digimon (Farm_GetGrowthRates):
 *   more than twice the need +30, more than one and a half times +20, more than the need +10, just the need 0, more than half of it -10,
 *   half or less -20. Where nobody eats (only absent Digimon and DigiEggs) neither percent nor picture show. */
void TrainingFoodPanel_ShowFarm(TrainingFoodPanelTask *task, s32 farm)
{
    SaveFarm *saveFarm;
    s32 *counts;
    s32 *needs;
    u16 *text;
    u16 *percentText;
    u16 *end;
    s32 anim;                       /* of the picture beside the percent */

    if (farm < 0 || farm >= FARM_COUNT || task->drawnFarm == farm) {
        return;
    }

    saveFarm = &gSaveData.farms[farm];
    counts = Video_AllocForFrame(5 * sizeof(s32));
    needs = Video_AllocForFrame(5 * sizeof(s32));
    Video_AllocForFrame(32);        /* nobody uses it */
    task->drawnFarm = farm;
    task->food = Farm_GetFood(saveFarm, gSaveData.farmGoods);
    task->foodNeed = Farm_GetFoodNeed(saveFarm, gSaveData.digimon, counts, needs);
    task->foodLevel = Farm_GetFoodLevel(saveFarm, gSaveData.digimon, gSaveData.farmGoods);

    switch (task->foodLevel) {
    case -1:
    default:
        task->percent = 0;
        anim = 0;
        break;
    case 0:
        task->percent = 30;
        anim = 4;
        break;
    case 1:
        task->percent = 20;
        anim = 3;
        break;
    case 2:
        task->percent = 10;
        anim = 2;
        break;
    case 3:
        task->percent = 0;
        anim = 5;
        break;
    case 4:
        task->percent = -10;
        anim = 1;
        break;
    case 5:
        task->percent = -20;
        anim = 0;
        break;
    }

    Window_FillText(task->foodWindow, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, 0xFFFF);
    Window_Redraw(task->foodWindow);
    text = Farm_GetName(saveFarm);
    Window_DrawFrameTextColored(task->titleWindow, 18, 1, 9, 2, text, 0, (u8)task->palette, 3, FONT_00, DRAW_CENTERED);

    text = Text_GetSystemText(TEXT_HARVESTED);
    Window_DrawText(task->foodWindow, 2, 1, 16, 2, text, 0, FONT_00, DRAW_WHITE | DRAW_RIGHT);
    text = Text_GetSystemText(TEXT_EXPENDED);
    Window_DrawText(task->foodWindow, 2, 3, 16, 2, text, 32, FONT_00, DRAW_WHITE | DRAW_RIGHT);
    TextInsert_SetNumber(0, task->food, 4);
    text = Text_GetSystemText(TEXT_FOOD);
    Window_DrawText(task->foodWindow, 19, 1, 5, 2, text, 64, FONT_00, DRAW_WHITE | DRAW_RIGHT | DRAW_FIXED_WIDTH);
    TextInsert_SetNumber(0, task->foodNeed, 4);
    text = Text_GetSystemText(TEXT_FOOD);
    Window_DrawText(task->foodWindow, 19, 3, 5, 2, text, 74, FONT_00, DRAW_WHITE | DRAW_RIGHT | DRAW_FIXED_WIDTH);

    if (task->foodLevel < 0) {
        SpriteGroup_MoveY(task->sprites, PANEL_FOOD_LEVEL, OFF_SCREEN, MOVE_AT_ONCE);
        return;
    }
    SpriteGroup_MoveY(task->sprites, PANEL_FOOD_LEVEL, FOOD_LEVEL_Y, MOVE_AT_ONCE);
    SpriteGroup_SetAnim(task->sprites, PANEL_FOOD_LEVEL, anim, ANIM_FOREVER);

    percentText = Video_AllocForFrame(4 * sizeof(u16));
    end = Text_FromNumberShort(task->percent, percentText, SIGN_MINUS | SIGN_PLUS | SIGN_ZERO);
    end[0] = LETTER_PERCENT;
    end[1] = LETTER_END;
    Window_DrawText(task->foodWindow, 13, 9, 14, 4, percentText, 84, FONT_B01, DRAW_CENTERED | DRAW_FIXED_WIDTH);
}

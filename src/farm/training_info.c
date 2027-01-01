/* ov06 0x022950B4-0x02295660, 10 functions. Table at 0x02297EC4, variable at 0x02298B5C.
 * TrainingInfo_: the panel about a Training Pen on the main screen: its picture and name, what it raises by how much, and the chance of
 * a success. TrainingScreen_ (training_screen.c) opens it and tells it the pen. */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

enum {
    TEXT_CHANCE = 246,                  /* system texts; insert 0 = percent */
    GRAPHIC_PANEL = 0x97,
    TASK_PRIORITY = 0x110
};

/* ---- types ---- */

/* The task */
typedef struct {
    u8 pad0[0x10];
    void *onEnd;                        /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 unused1c;                       /* 0x1c: only set to 0 */
    s8 graphic;                         /* 0x20 */
    u8 window;
    u8 pad22[2];
    s32 trainingPenSprite;              /* 0x24: IMAGE_TRAINING_PEN */
    s32 penSprite;                      /* 0x28 */
} TrainingInfoTask;

/* Numbers of system texts, by EFFECT_GROUP_ */
typedef struct {
    u16 texts[6];
} GroupTexts;

/* The part of a training's chances (Training_GetChances) that is used here, in percent */
typedef struct {
    u8 pad0[4];
    s8 success;
    s8 greatSuccess;
} SuccessChances;

/* ---- functions of this file (the others stand in the shared headers) ---- */

TrainingInfoTask *TrainingInfo_GetTask(void);
void TrainingInfo_Init(TrainingInfoTask *task);
void TrainingInfo_ShowPicture(TrainingInfoTask *task, s32 image);
void TrainingInfo_HidePicture(TrainingInfoTask *task);

/* ---- table and variable ---- */

/* 0x02297EC4 the sentence for each group of effects: insert 0 = the word of the effect, 1 = by how much, 2 = the highest value it can
 * reach */
const GroupTexts sTrainingInfoTexts = { { 290, 287, 288, 289, 290, 0 } };
/* 0x02298B5C 0 = no panel */
s32 sTrainingInfoTaskId;

/* ---- functions ---- */

/* 0x022950B4 the task, 0 if there is none */
TrainingInfoTask *TrainingInfo_GetTask(void)
{
    if (sTrainingInfoTaskId == 0) {
        return 0;
    }
    return Task_GetById(sTrainingInfoTaskId);
}

/* 0x022950D8 opens the panel, still empty */
void TrainingInfo_Open(void)
{
    TrainingInfoTask *task = Task_Create(TrainingInfo_Task, TASK_PRIORITY);

    task->onEnd = TrainingInfo_End;
    task->unused1c = 0;
    task->graphic = -1;
    task->window = NO_WINDOW;
    task->trainingPenSprite = -1;
    task->penSprite = -1;
    TrainingInfo_Init(task);
    sTrainingInfoTaskId = Task_GetId(task);
}

/* 0x02295138 closes the panel */
void TrainingInfo_Close(void)
{
    if (sTrainingInfoTaskId != 0) {
        Task_EndById(sTrainingInfoTaskId);
    }
}

/* 0x02295158 1 when the panel is gone */
s32 TrainingInfo_IsClosed(void)
{
    return sTrainingInfoTaskId == 0;
}

/* 0x02295174 shows a training; a number that is not in the table empties the panel */
void TrainingInfo_Show(s32 training)
{
    TrainingInfoTask *task;
    GroupTexts texts;
    s32 group;
    FarmEffect *effect;
    s32 number;
    SuccessChances *chances;

    task = TrainingInfo_GetTask();
    Window_FillText(task->window, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_ALL, WINDOW_FILL);
    Window_Redraw(task->window);
    if (training < 0 || training >= TRAINING_KINDS) {
        TrainingInfo_ShowPicture(task, -1);
        return;
    }
    TrainingInfo_ShowPicture(task, Training_GetPicture(training));
    Window_DrawText(task->window, 8, 2, 9, 2, Training_GetName(Training_GetNameNumber(training)), 0, FONT_00, DRAW_WHITE);

    texts = sTrainingInfoTexts;
    effect = Training_GetEffect(training);
    group = Effect_GetGroup(effect->kind);
    TextInsert_SetText(0, Text_GetSystemText((effect->kind & 0xff) + TEXT_EFFECT_WORDS));
    number = effect->success;
    if (number > 9999) {
        TextInsert_SetNumber(1, number, 9);
    } else if (number > 999) {
        TextInsert_SetNumber(1, number, 4);
    } else if (number > 99) {
        TextInsert_SetNumber(1, number, 3);
    } else if (number > 9) {
        TextInsert_SetNumber(1, number, 2);
    } else {
        TextInsert_SetNumber(1, number, 1);
    }
    number = effect->max;
    if (number > 9999) {
        TextInsert_SetNumber(2, number, 9);
    } else if (number > 999) {
        TextInsert_SetNumber(2, number, 4);
    } else if (number > 99) {
        TextInsert_SetNumber(2, number, 3);
    } else if (number > 9) {
        TextInsert_SetNumber(2, number, 2);
    } else {
        TextInsert_SetNumber(2, number, 1);
    }
    Window_DrawText(task->window, 8, 6, 22, 6, Text_GetSystemText(texts.texts[group]), 18, FONT_00, DRAW_WHITE);

    chances = Training_GetChances(training);
    TextInsert_SetNumber(0, chances->success + chances->greatSuccess, 3);
    Window_DrawText(task->window, 19, 12, 4, 2, Text_GetSystemText(TEXT_CHANCE), 150, FONT_00,
                    DRAW_WHITE | DRAW_RIGHT | DRAW_FIXED_WIDTH);
}

/* 0x02295430 window and the sign "Training Pen" */
void TrainingInfo_Init(TrainingInfoTask *task)
{
    WindowDesc desc;

    task->unused1c = 0;
    task->graphic = WindowGraphic_LoadMain(GRAPHIC_PANEL, NEW_TILES, 1);
    desc.y = 4;
    desc.flags = 0;
    desc.x = 0;
    desc.graphic = task->graphic;
    desc.graphicX = 0;
    desc.graphicY = 48;
    desc.width = 32;
    desc.height = 16;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = 158;               /* name 18, sentence 132, chance 8 */
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->window = Window_Open(&desc);

    task->trainingPenSprite = Sprite_CreateMain(IMAGE_TRAINING_PEN, 72, 0, 3, 0);
    Sprite_SetPriorityMain(task->trainingPenSprite, 1);
    Sprite_SetOrderMain(task->trainingPenSprite, 1);
}

/* 0x022954FC runs when the task ends. It asks for the layers of the main screen, but clears them on the sub screen */
void TrainingInfo_End(void)
{
    u8 layers[2];                       /* [1] text, [0] frames */
    TrainingInfoTask *task = Task_GetCurrent();

    if (task->trainingPenSprite >= 0) {
        Sprite_DeleteMain(task->trainingPenSprite);
        task->trainingPenSprite = -1;
    }
    if (task->penSprite >= 0) {
        Sprite_DeleteMain(task->penSprite);
        task->penSprite = -1;
    }
    if (task->window != NO_WINDOW) {
        Window_Close(task->window);
        task->window = NO_WINDOW;
    }
    if (task->graphic >= 0) {
        Graphic_Release(task->graphic);
        task->graphic = -1;
    }
    Window_GetLayersMain(&layers[1], &layers[0]);
    Background_FillSub(layers[1], 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    Background_FillSub(layers[0], 0, 0, SCREEN_TILES_X, SCREEN_TILES_Y, 0);
    sTrainingInfoTaskId = 0;
}

/* 0x022955C8 the panel has nothing to do by itself */
void TrainingInfo_Task(void)
{
    TrainingInfo_GetTask();
}

/* 0x022955D4 shows the picture of a pen instead of the old one, -1 = none */
void TrainingInfo_ShowPicture(TrainingInfoTask *task, s32 image)
{
    if (task->penSprite != -1) {
        TrainingInfo_HidePicture(task);
    }
    if (image < 0) {
        return;
    }
    task->penSprite = Sprite_CreateMain(image, 168, 48, 4, 0);
    Sprite_SetPriorityMain(task->penSprite, 1);
    Sprite_SetOrderMain(task->penSprite, 0);
}

/* 0x02295638 takes the picture away */
void TrainingInfo_HidePicture(TrainingInfoTask *task)
{
    if (task->penSprite == -1) {
        return;
    }
    Sprite_DeleteMain(task->penSprite);
    task->penSprite = -1;
}

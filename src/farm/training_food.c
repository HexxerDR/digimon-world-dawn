/* ov14 0x022A67EC-0x022A6AF8, 5 functions. .data 0x022A74C8, .bss 0x022A754C.
 * TrainingFood_: the third report after a round of farm training (training_digimon.c has an overview of the three): the food of one
 * farm at a time. Upper screen: the food page of FarmStats_; touch screen: TrainingFoodPanel_ (training_food_panel.c), where L and R
 * change the farm. OK ends the report, back goes to the second one. */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/save_block.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* TrainingFoodTask.state */
enum {
    REPORT_OPEN = 0,
    REPORT_FADING_IN = 10,
    REPORT_CHOOSE = 20,
    REPORT_FADING_OUT = 30,
    REPORT_CLOSING = 40
};

/* gTrainingFoodAnswer */
enum {
    REPORT_WAITING = -1,
    REPORT_BACK = 0,
    REPORT_GO_ON = 1
};

enum {
    TASK_PRIORITY = 0x110
};

/* ---- types ---- */

/* The task */
typedef struct TrainingFoodTask {
    u8 pad00[0x10];
    void *onEnd;                    /* 0x10 */
    u8 pad14[8];
    s32 state;                      /* 0x1c: REPORT_... */
    s32 shownFarm;                  /* 0x20: number of the farm on the upper screen */
} TrainingFoodTask;

/* ---- functions of this file (the others stand in the shared headers) ---- */

void TrainingFood_Init(TrainingFoodTask *task);
void TrainingFood_OnEnd(void);

/* ---- variables ---- */

/* 0x022A74C8 REPORT_..., valid when the screen is closed */
s32 gTrainingFoodAnswer = REPORT_WAITING;
/* 0x022A754C id of the task, 0 = the screen is closed */
s32 gTrainingFoodTask;

/* ---- functions ---- */

/* 0x022A67EC opens the third report */
void TrainingFood_Open(void)
{
    TrainingFoodTask *task = Task_Create(TrainingFood_Task, TASK_PRIORITY);

    task->onEnd = (void *)TrainingFood_OnEnd;
    task->state = REPORT_OPEN;
    gTrainingFoodAnswer = REPORT_WAITING;
    TrainingFood_Init(task);
    gTrainingFoodTask = Task_GetId(task);
}

/* 0x022A6844 REPORT_WAITING while the screen is open, then REPORT_BACK or REPORT_GO_ON */
s32 TrainingFood_GetAnswer(void)
{
    if (gTrainingFoodTask == 0) {
        return gTrainingFoodAnswer;
    }
    return REPORT_WAITING;
}

/* 0x022A6868 loads the font of the upper screen; the panel loads its own */
void TrainingFood_Init(TrainingFoodTask *task)
{
    task->state = REPORT_OPEN;
    Font_LoadMain(FONT_00, -1, 15);
}

/* 0x022A6888 end function of the task */
void TrainingFood_OnEnd(void)
{
    Task_GetCurrent();
    Font_ReleaseMain(FONT_00);
    gTrainingFoodTask = 0;
}

/* 0x022A68AC the task. The upper screen follows the panel when the player lets go of pen and L and R. */
void TrainingFood_Task(void)
{
    TrainingFoodTask *task = Task_GetCurrent();
    s32 value; /* the farm, then the answer */

    switch (task->state) {
    case REPORT_OPEN:
        Backdrop_Start(8, 0, 0);
        FarmStats_Open(FARM_STATS_MAIN, 0, 0);
        task->shownFarm = 0;
        FarmStats_Set(FARM_PAGE_FOOD, &gSaveData.farms[task->shownFarm], gSaveData.digimon, gSaveData.farmGoods);
        TrainingFoodPanel_Open(7, 7);
        TrainingFoodPanel_SetMode(TRAINING_LIST_PAUSED);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = REPORT_FADING_IN;
        break;
    case REPORT_FADING_IN:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        TrainingFoodPanel_SetMode(TRAINING_LIST_ACTIVE);
        task->state = REPORT_CHOOSE;
        break;
    case REPORT_CHOOSE:
        value = TrainingFoodPanel_GetFarm();
        if (value >= 0 && Input_IsHeld(INPUT_PEN | INPUT_L_R) == 0) {
            if (value != task->shownFarm) {
                FarmStats_Set(FARM_PAGE_FOOD, &gSaveData.farms[value], gSaveData.digimon, gSaveData.farmGoods);
            }
            task->shownFarm = value;
        }
        value = TrainingFoodPanel_GetAnswer();
        if (value != TRAINING_LIST_NOTHING) {
            if (value == TRAINING_LIST_OK) {
                gTrainingFoodAnswer = REPORT_GO_ON;
            } else if (value == TRAINING_LIST_BACK) {
                gTrainingFoodAnswer = REPORT_BACK;
            } else {
                gTrainingFoodAnswer = REPORT_GO_ON;
            }
            TrainingFoodPanel_SetMode(TRAINING_LIST_PAUSED);
            Screen_FadeOut(SCREEN_MAIN, 0, 4);
            Screen_FadeOut(SCREEN_SUB, 0, 4);
            task->state = REPORT_FADING_OUT;
        }
        break;
    case REPORT_FADING_OUT:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        TrainingFoodPanel_Close();
        FarmStats_Close(1, 0);
        Backdrop_Stop();
        task->state = REPORT_CLOSING;
        break;
    case REPORT_CLOSING:
        if (Backdrop_IsOver() != 0 && FarmStats_IsClosed() != 0 && TrainingFoodPanel_IsClosed() != 0) {
            Task_End(Task_GetCurrent());
        }
        break;
    }
}

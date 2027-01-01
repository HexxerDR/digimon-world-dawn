/* arm9 0x020E8B70-0x020E8F24, 6 functions, variable at 0x021FA8E0.
 * FarmTraining_: a round of training on the farms: the Digimon there get their experience, then three screens of overlay 14
 * (training_digimon.c, training_farms.c, training_food.c) show one after the other what the round has brought. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* FarmTrainingTask.state. From the second and third screen the player can go back to the one before */
enum {
    TRAINING_START = 0,
    TRAINING_OPEN_DIGIMON = 1000,       /* the list of all Digimon, beside it what each has gained */
    TRAINING_DIGIMON = 1010,
    TRAINING_OPEN_FARMS = 2000,         /* the farms and what happened there */
    TRAINING_FARMS = 2010,
    TRAINING_OPEN_FOOD = 3000,          /* "Harvested DigiFood", "Expended DigiFood" of each farm */
    TRAINING_FOOD = 3010,
    TRAINING_END = 4000
};

/* Answers of the three screens; below 0 = still open */
enum {
    SCREEN_BACK = 0
};

enum {
    TASK_PRIORITY = 0x110
};

/* ---- types ---- */

/* The task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 unread1C;               /* 0x1c: set to -1 and never read */
    s32 state;                  /* 0x20: TRAINING_ */
    s32 kind;                   /* 0x24: FARM_TRAINING_... */
    DigimonData *before;        /* 0x28: copy of all Digimon from before the training, 0 = none */
} FarmTrainingTask;

/* ---- the functions of this file (the others stand in the shared headers) ---- */

void FarmTraining_Init(FarmTrainingTask *task);
void FarmTraining_OnEnd(void);
void FarmTraining_Task(void);
void FarmTraining_ClearRound(void);

/* ---- variable ---- */

/* 0x021FA8E0 number of the task, 0 = not running */
u32 gFarmTrainingTask;

/* ---- functions ---- */

/* 0x020E8B70 starts a round of training. kind: FARM_TRAINING_SILENT or FARM_TRAINING_WITH_REPORT */
void FarmTraining_Start(s32 kind)
{
    FarmTrainingTask *task = Task_Create(FarmTraining_Task, TASK_PRIORITY);

    task->onEnd = FarmTraining_OnEnd;
    task->unread1C = -1;
    task->state = TRAINING_START;
    task->kind = kind;
    task->before = 0;
    FarmTraining_Init(task);
    gFarmTrainingTask = Task_GetId(task);
}

/* 0x020E8BCC is the round over? */
s32 FarmTraining_IsOver(void)
{
    return gFarmTrainingTask == 0;
}

/* 0x020E8BE8 sets up both screens for the report */
void FarmTraining_Init(FarmTrainingTask *task)
{
    Screen_ClearMain();
    Screen_ClearSub();
    Screen_SetMode(0xb);
    reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;    /* the main screen is the upper one */
    Background_SetPrioritiesMain(0, 1, 2, 3);
    Background_SetPrioritiesSub(0, 1, 2, 3);
    Window_SetLayersMain(0, 1);
    Window_SetLayersSub(0, 1);
    Background_ResetScroll();
    Flag_Set(FLAG_FARM_TRAINING_RUNS);
    task->state = TRAINING_START;
}

/* 0x020E8C70 end function of the task */
void FarmTraining_OnEnd(void)
{
    FarmTrainingTask *task = Task_GetCurrent();

    if (task->before != 0) {
        HeapFree(task->before);
        task->before = 0;
    }
    Screen_ClearMain();
    Screen_ClearSub();
    Flag_Clear(FLAG_FARM_TRAINING_RUNS);
    gFarmTrainingTask = 0;
}

/* 0x020E8CD4 run function of the task */
void FarmTraining_Task(void)
{
    FarmTrainingTask *task = Task_GetCurrent();
    s32 answer;

    switch (task->state) {
    case TRAINING_START:
        if (task->kind == FARM_TRAINING_WITH_REPORT) {
            task->before = HeapAlloc(MAX_DIGIMON * sizeof(DigimonData), 4);
        } else {
            task->before = 0;
        }
        Farm_TrainAll(task->before);
        if (task->kind == FARM_TRAINING_SILENT) {
            task->state = TRAINING_END;
            return;
        }
        Overlay_Load(OVERLAY_OV14);
        Overlay_Load(OVERLAY_OV06);
        task->state = TRAINING_OPEN_DIGIMON;
        return;
    case TRAINING_OPEN_DIGIMON:
        TrainingDigimon_Open(task->before);
        task->state = TRAINING_DIGIMON;
        return;
    case TRAINING_DIGIMON:
        answer = TrainingDigimon_GetAnswer();
        if (answer < 0) {
            return;
        }
        if (answer == SCREEN_BACK) {
            task->state = TRAINING_OPEN_DIGIMON;
            return;
        }
        task->state = TRAINING_OPEN_FARMS;
        return;
    case TRAINING_OPEN_FARMS:
        TrainingFarms_Open();
        task->state = TRAINING_FARMS;
        return;
    case TRAINING_FARMS:
        answer = TrainingFarms_GetAnswer();
        if (answer < 0) {
            return;
        }
        if (answer == SCREEN_BACK) {
            task->state = TRAINING_OPEN_DIGIMON;
            return;
        }
        task->state = TRAINING_OPEN_FOOD;
        return;
    case TRAINING_OPEN_FOOD:
        TrainingFood_Open();
        task->state = TRAINING_FOOD;
        return;
    case TRAINING_FOOD:
        answer = TrainingFood_GetAnswer();
        if (answer < 0) {
            return;
        }
        if (answer == SCREEN_BACK) {
            task->state = TRAINING_OPEN_FARMS;
            return;
        }
        task->state = TRAINING_END;
        return;
    case TRAINING_END:
        FarmTraining_ClearRound();
        TrainingRound_Add(1);
        Task_End(Task_GetCurrent());
        return;
    }
}

/* 0x020E8EBC forgets the events of the round that is over. There are four farms, but the flags of only three are cleared. */
void FarmTraining_ClearRound(void)
{
    s32 farm;

    Flag_Clear(FLAG_FARM_ROUND_DONE);
    Flag_Clear(FLAG_FARM_EVENT_DUE);
    for (farm = 0; farm < 3; farm++) {
        Flag_Clear(farm + FLAG_FOOD_ALARM_GIVEN);
        Flag_Clear(farm + FLAG_FARM_UNUSED_A);
        Flag_Clear(farm + FLAG_FARM_UNUSED_B);
    }
    FarmActions_Clear();
    gSaveData.trainingProgress = 0;
}

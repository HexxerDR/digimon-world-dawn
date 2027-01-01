/* ov06 0x0229357C-0x02293838, 7 functions, variable at 0x02298B54.
 * TrainingScreen_: the screen "Training" of the farm computer: the player trains the Digimon of a farm by hand with the Training Pens
 * that its goods bring. First a pen is chosen (TrainingList_, training_list.c), then the member (PenTraining_, pen_training.c); the main
 * screen tells what the pen does (TrainingInfo_, training_info.c).
 * The round of training on all farms is something else: FarmTraining_ in farm_training.c. */
#include "types.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/save_data.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* TrainingScreenTask.state */
enum {
    SCREEN_START = 0,
    SCREEN_OPEN_LIST = 1,
    SCREEN_CHOOSE_PEN = 2,
    SCREEN_OPEN_TRAINING = 3,
    SCREEN_TRAINING = 4,
    SCREEN_CLOSE = 5,
    SCREEN_CLOSING = 6
};

enum {
    TASK_PRIORITY = 0x110,
    WAIT_FRAMES = 10,                   /* so long after the last key or touch the main screen shows the pen */
    NO_CHOICE = -1                      /* TrainingScreenTask.training, shownTraining, trainings */
};

/* ---- types ---- */

/* The task */
typedef struct {
    u8 pad0[0x10];
    void *onEnd;                        /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 state;                          /* 0x1c: SCREEN_START... */
    s32 wait;                           /* 0x20: frames */
    s32 shownTraining;                  /* 0x24: the one in TrainingInfo_, -1 = none */
    s32 training;                       /* 0x28: row of the table of trainings, -1 = none */
    s32 count;                          /* 0x2c */
    s32 trainings[FARM_GOODS_PLACES];   /* 0x30: those that the goods of the farm bring */
    void *farm;                         /* 0x50: SaveFarm */
} TrainingScreenTask;

/* ---- functions of this file (the others stand in the shared headers) ---- */

TrainingScreenTask *TrainingScreen_GetTask(void);
void TrainingScreen_Init(TrainingScreenTask *task);
void TrainingScreen_End(void);

/* ---- variable ---- */

/* 0x02298B54 0 = no screen */
s32 sTrainingScreenTaskId;

/* ---- functions ---- */

/* 0x0229357C the task, 0 if there is none */
TrainingScreenTask *TrainingScreen_GetTask(void)
{
    if (sTrainingScreenTaskId != 0) {
        return Task_GetById(sTrainingScreenTaskId);
    }
    return 0;
}

/* 0x022935A0 opens the screen for a farm, whose map is open already */
void TrainingScreen_Open(void *farm)
{
    s32 i;
    TrainingScreenTask *task = Task_Create(TrainingScreen_Task, TASK_PRIORITY);

    task->onEnd = TrainingScreen_End;
    task->training = NO_CHOICE;
    task->count = 0;
    for (i = 0; i < FARM_GOODS_PLACES; i++) {
        task->trainings[i] = NO_CHOICE;
    }
    task->farm = farm;
    task->wait = 0;
    task->shownTraining = NO_CHOICE;
    TrainingScreen_Init(task);
    sTrainingScreenTaskId = Task_GetId(task);
}

/* 0x0229361C 1 when the screen is gone */
s32 TrainingScreen_IsClosed(void)
{
    return sTrainingScreenTaskId == 0;
}

/* 0x02293638 font and start values; the numbers in trainings are replaced before anybody uses them */
void TrainingScreen_Init(TrainingScreenTask *task)
{
    s32 i;

    Font_LoadSub(FONT_B00, -1, 14);
    for (i = 0; i < FARM_GOODS_PLACES; i++) {
        task->trainings[i] = i;
    }
    task->count = 0;
    task->state = SCREEN_START;
}

/* 0x02293678 runs when the task ends */
void TrainingScreen_End(void)
{
    Task_GetCurrent();
    Font_ReleaseSub(FONT_B00);
    sTrainingScreenTaskId = 0;
}

/* 0x0229369C list of the pens, training, and the list again until the player cancels */
void TrainingScreen_Task(void)
{
    TrainingScreenTask *task = TrainingScreen_GetTask();

    switch (task->state) {
    case SCREEN_START:
        TrainingInfo_Open();
        task->state = SCREEN_OPEN_LIST;
        return;
    case SCREEN_OPEN_LIST:
        task->count = Farm_CollectTrainings(task->farm, task->trainings);
        TrainingList_Open(task->training, task->trainings, task->count);
        task->state = SCREEN_CHOOSE_PEN;
        return;
    case SCREEN_CHOOSE_PEN:
        task->training = TrainingList_GetChoice();
        if (Input_IsHeld(INPUT_PEN | INPUT_DIRECTIONS | INPUT_L_R) == 1) {
            task->wait = WAIT_FRAMES;
        } else if (task->wait > 0) {
            task->wait--;
        }
        if (task->wait == 0 && task->training != task->shownTraining) {
            TrainingInfo_Show(task->training);
            task->shownTraining = task->training;
        }
        if (TrainingList_IsClosed() == 0) {
            return;
        }
        task->training = TrainingList_GetChoice();
        if (task->training < 0) {
            task->state = SCREEN_CLOSE;
            return;
        }
        task->state = SCREEN_OPEN_TRAINING;
        /* fall through */
    case SCREEN_OPEN_TRAINING:
        PenTraining_Open(task->farm, task->training);
        task->state = SCREEN_TRAINING;
        return;
    case SCREEN_TRAINING:
        if (PenTraining_IsClosed() != 1) {
            return;
        }
        FarmMap_StartTour();
        task->state = SCREEN_OPEN_LIST;
        return;
    case SCREEN_CLOSE:
        TrainingInfo_Close();
        task->state = SCREEN_CLOSING;
        return;
    case SCREEN_CLOSING:
        if (TrainingInfo_IsClosed() == 0) {
            return;
        }
        Task_EndById(sTrainingScreenTaskId);
        return;
    }
}

/* 0x022937F8 after every training by hand: one more stress, up to MAX_STRESS, and the Digimon counts as looked after in this round.
 * Nobody else sets FARM_TALK_TRAINED. digimon: DigimonData */
void TrainingScreen_AddStress(void *digimon)
{
    DigimonData *record = digimon;

    record->stress++;
    if (record->stress >= MAX_STRESS) {
        record->stress = MAX_STRESS;
    }
    Digimon_AddFarmEvents(record->id, FARM_TALK_TRAINED);
    Digimon_ClearFarmEvents(record->id, FARM_TALK_SILENT_ROUNDS);
}

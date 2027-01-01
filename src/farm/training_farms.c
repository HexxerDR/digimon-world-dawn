/* ov14 0x022A527C-0x022A5570, 5 functions. .data 0x022A73C4, .bss 0x022A7544.
 * TrainingFarms_: the second report after a round of farm training (training_digimon.c has an overview of the three): the list of what
 * the Digimon did with the farm goods (TrainingGoodsList_, training_goods_list.c) on the touch screen and the goods under the cursor
 * (GoodsInfo_, goods_info.c) on the upper one. OK goes on to the food, back to the first report. */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* TrainingFarmsTask.state */
enum {
    REPORT_OPEN = 0,
    REPORT_FADING_IN = 10,
    REPORT_CHOOSE = 20,
    REPORT_FADING_OUT = 30,
    REPORT_CLOSING = 40
};

/* gTrainingFarmsAnswer */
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
typedef struct TrainingFarmsTask {
    u8 pad00[0x10];
    void *onEnd;                    /* 0x10 */
    u8 pad14[8];
    s32 state;                      /* 0x1c: REPORT_... */
    s32 shownGoods;                 /* 0x20: kind of the goods on the upper screen, -1 = none */
} TrainingFarmsTask;

/* ---- functions of this file (the others stand in the shared headers) ---- */

void TrainingFarms_Init(TrainingFarmsTask *task);
void TrainingFarms_OnEnd(void);

/* ---- variables ---- */

/* 0x022A73C4 REPORT_..., valid when the screen is closed */
s32 gTrainingFarmsAnswer = REPORT_WAITING;
/* 0x022A7544 id of the task, 0 = the screen is closed */
s32 gTrainingFarmsTask;

/* ---- functions ---- */

/* 0x022A527C opens the second report */
void TrainingFarms_Open(void)
{
    TrainingFarmsTask *task = Task_Create(TrainingFarms_Task, TASK_PRIORITY);

    task->onEnd = (void *)TrainingFarms_OnEnd;
    task->state = REPORT_OPEN;
    gTrainingFarmsAnswer = REPORT_WAITING;
    TrainingFarms_Init(task);
    gTrainingFarmsTask = Task_GetId(task);
}

/* 0x022A52D4 REPORT_WAITING while the screen is open, then REPORT_BACK or REPORT_GO_ON */
s32 TrainingFarms_GetAnswer(void)
{
    if (gTrainingFarmsTask == 0) {
        return gTrainingFarmsAnswer;
    }
    return REPORT_WAITING;
}

/* 0x022A52F8 loads the fonts */
void TrainingFarms_Init(TrainingFarmsTask *task)
{
    Font_LoadMain(FONT_00, -1, 15);
    Font_LoadSub(FONT_00, -1, 15);
    Font_LoadSub(FONT_DG, -1, 14);
    task->state = REPORT_OPEN;
}

/* 0x022A533C end function of the task */
void TrainingFarms_OnEnd(void)
{
    Task_GetCurrent();
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_00);
    Font_ReleaseMain(FONT_00);
    gTrainingFarmsTask = 0;
}

/* 0x022A5370 the task. The upper screen follows the cursor only when the player lets go of pen, direction keys and L and R. */
void TrainingFarms_Task(void)
{
    TrainingFarmsTask *task = Task_GetCurrent();
    s32 goods;
    s32 answer;

    switch (task->state) {
    case REPORT_OPEN:
        Backdrop_Start(8, 0, 0);
        GoodsInfo_Open(0, 7, 0, 0);
        TrainingGoodsList_Open(7, 0);
        TrainingGoodsList_SetMode(TRAINING_LIST_PAUSED);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = REPORT_FADING_IN;
        break;
    case REPORT_FADING_IN:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        TrainingGoodsList_SetMode(TRAINING_LIST_ACTIVE);
        goods = TrainingGoodsList_GetGoods();
        GoodsInfo_Show(goods);
        task->shownGoods = goods;
        task->state = REPORT_CHOOSE;
        break;
    case REPORT_CHOOSE:
        goods = TrainingGoodsList_GetGoods();
        if (Input_IsHeld(INPUT_PEN | INPUT_DIRECTIONS | INPUT_L_R) == 0) {
            if (task->shownGoods != goods) {
                GoodsInfo_Show(goods);
            }
            task->shownGoods = goods;
        }
        answer = TrainingGoodsList_GetAnswer();
        if (answer == TRAINING_LIST_NOTHING) {
            return;
        }
        if (answer == TRAINING_LIST_OK) {
            gTrainingFarmsAnswer = REPORT_GO_ON;
        } else if (answer == TRAINING_LIST_BACK) {
            gTrainingFarmsAnswer = REPORT_BACK;
        }
        TrainingGoodsList_SetMode(TRAINING_LIST_PAUSED);
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = REPORT_FADING_OUT;
        break;
    case REPORT_FADING_OUT:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        GoodsInfo_Close();
        TrainingGoodsList_Close();
        Backdrop_Stop();
        task->state = REPORT_CLOSING;
        break;
    case REPORT_CLOSING:
        if (GoodsInfo_IsClosed() == 0 || TrainingGoodsList_IsClosed() == 0 || Backdrop_IsOver() == 0) {
            return;
        }
        Task_End(Task_GetCurrent());
        break;
    }
}

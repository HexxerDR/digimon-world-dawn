/* ov14 0x022A4CA0-0x022A527C, 6 functions. .data 0x022A73C0, .bss 0x022A7540.
 * Three screens report a round of farm training. FarmTraining_Task (farm_training.c) opens one after the other; on each of them OK goes
 * on, and on the second and third back goes to the one before.
 *   TrainingDigimon_  this file          all Digimon, with their values now and before the round; "Learned a new skill!"
 *   TrainingFarms_    training_farms.c   what the Digimon did with the goods, list TrainingGoodsList_ (training_goods_list.c)
 *   TrainingFood_     training_food.c    the food of every farm, panel TrainingFoodPanel_ (training_food_panel.c) */
#include "types.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* TrainingDigimonTask.state */
enum {
    REPORT_OPEN = 0,
    REPORT_FADING_IN = 10,
    REPORT_CHOOSE = 20,
    REPORT_FADING_OUT = 30,
    REPORT_CLOSING = 40
};

/* gTrainingDigimonAnswer */
enum {
    REPORT_WAITING = -1,
    REPORT_BACK = 0,
    REPORT_GO_ON = 1
};

enum {
    SIGN_Y = 3,                     /* row of the sign while it shows */
    IMAGE_SIGN = 0x1e4,             /* the plate behind the sign */
    TEXT_LEARNED_SKILL = 0x39,      /* file 0 of MSG.PAK: "Learned a new skill!" */
    TASK_PRIORITY = 0x110
};

/* ---- types ---- */

/* The task */
typedef struct TrainingDigimonTask {
    u8 pad00[0x10];
    void *onEnd;                    /* 0x10 */
    u8 pad14[8];
    s32 state;                      /* 0x1c: REPORT_... */
    void *before;                   /* 0x20: DigimonData[MAX_DIGIMON], the Digimon as they were before the round */
    s32 digimonId;                  /* 0x24: the Digimon under the cursor, 0 = none */
    s32 signSprite;                 /* 0x28: -1 = none */
    u8 signWindow;                  /* 0x2c */
} TrainingDigimonTask;

/* ---- functions of this file (the others stand in the shared headers) ---- */

void TrainingDigimon_Init(TrainingDigimonTask *task);
void TrainingDigimon_OnEnd(void);
void TrainingDigimon_ShowNewMoveSign(TrainingDigimonTask *task);

/* ---- variables ---- */

/* 0x022A73C0 REPORT_..., valid when the screen is closed */
s32 gTrainingDigimonAnswer = REPORT_WAITING;
/* 0x022A7540 id of the task, 0 = the screen is closed */
s32 gTrainingDigimonTask;

/* ---- functions ---- */

/* 0x022A4CA0 opens the first report. digimon: copy of the Digimon from before the round, 0 = the save data itself, then nothing has
 * changed */
void TrainingDigimon_Open(void *digimon)
{
    TrainingDigimonTask *task = Task_Create(TrainingDigimon_Task, TASK_PRIORITY);

    task->onEnd = (void *)TrainingDigimon_OnEnd;
    task->state = REPORT_OPEN;
    task->before = digimon;
    if (digimon == 0) {
        task->before = gSaveData.digimon;
    }
    task->signSprite = -1;
    task->digimonId = 0;
    task->signWindow = NO_WINDOW;
    gTrainingDigimonAnswer = REPORT_WAITING;
    TrainingDigimon_Init(task);
    gTrainingDigimonTask = Task_GetId(task);
}

/* 0x022A4D28 REPORT_WAITING while the screen is open, then REPORT_BACK or REPORT_GO_ON */
s32 TrainingDigimon_GetAnswer(void)
{
    if (gTrainingDigimonTask == 0) {
        return gTrainingDigimonAnswer;
    }
    return REPORT_WAITING;
}

/* 0x022A4D4C loads the fonts and makes the sign "Learned a new skill!", which is hidden at first */
void TrainingDigimon_Init(TrainingDigimonTask *task)
{
    WindowDesc desc;
    u16 *text;

    task->state = REPORT_OPEN;
    task->signSprite = -1;
    task->digimonId = 0;
    Font_LoadMain(FONT_00, -1, 15);
    Font_LoadMain(FONT_DG, -1, 14);
    Font_LoadMain(FONT_S, -1, 13);
    Font_LoadMain(FONT_S2, -1, 12);
    Font_LoadSub(FONT_00, -1, 15);
    Font_LoadSub(FONT_DG, -1, 14);
    Font_LoadSub(FONT_S, -1, 13);
    Font_LoadSub(FONT_S2, -1, 12);

    task->signSprite = Sprite_CreateMain(IMAGE_SIGN, 128, -56, 15, 0);
    Sprite_SetOrderMain(task->signSprite, 1);
    Sprite_SetPriorityMain(task->signSprite, 3);
    Blend_SetLevelMain(0, 40);
    desc.flags = WINDOW_NO_FRAME;
    desc.x = 0;
    desc.y = SIGN_Y;
    desc.graphic = 0;
    desc.graphicX = 0;
    desc.graphicY = 0;
    desc.width = 31;
    desc.height = 2;
    desc.textFill = 0;
    desc.frameFill = 0;
    desc.textTiles = 31 * 2;
    desc.frameTiles = NO_TILES;
    desc.objTiles = NO_TILES;
    desc.callback = 0;
    task->signWindow = Window_Open(&desc);

    TextFile_Load(0);
    text = TextFile_GetText(TEXT_LEARNED_SKILL);
    Window_DrawText(task->signWindow, 0, 0, 31, 2, text, 0, FONT_00, DRAW_WHITE | DRAW_RIGHT);
    TextFile_Close();
    task->digimonId = 0;
    TrainingDigimon_ShowNewMoveSign(task);
}

/* 0x022A4EE8 end function of the task */
void TrainingDigimon_OnEnd(void)
{
    TrainingDigimonTask *task = Task_GetCurrent();

    if (task->signWindow != NO_WINDOW) {
        Window_Close(task->signWindow);
        task->signWindow = NO_WINDOW;
    }
    if (task->signSprite >= 0) {
        Sprite_DeleteMain(task->signSprite);
        task->signSprite = -1;
    }
    Font_ReleaseSub(FONT_S2);
    Font_ReleaseSub(FONT_S);
    Font_ReleaseSub(FONT_DG);
    Font_ReleaseSub(FONT_00);
    Font_ReleaseMain(FONT_S2);
    Font_ReleaseMain(FONT_S);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_00);
    gTrainingDigimonTask = 0;
}

/* 0x022A4F78 the task: the list of all Digimon on the touch screen, for the one under the cursor the comparison with its values from
 * before on the upper screen. The list has an OK button and no back button, so the answer is REPORT_GO_ON. */
void TrainingDigimon_Task(void)
{
    TrainingDigimonTask *task = Task_GetCurrent();
    DigimonListState start;
    DigimonData *digimon;
    s32 answer;

    switch (task->state) {
    case REPORT_OPEN:
        Backdrop_Start(8, 0, 0);
        DigimonCompare_Open(0, 7, 0, 0, (s32)task->before);
        start.pages = DIGIMON_LIST_EVERY_PAGE;
        start.page = DIGIMON_LIST_ALL;
        start.sort = DIGIMON_LIST_BY_PLACE;
        start.cursor = 0;
        start.top = 0;
        start.row = 0;
        start.marked = 0;
        DigimonList_Open(start, 7, 0, DIGIMON_LIST_OK_BUTTON);
        DigimonList_SetMode(DIGIMON_LIST_PAUSED);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = REPORT_FADING_IN;
        break;
    case REPORT_FADING_IN:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        DigimonList_SetMode(DIGIMON_LIST_ACTIVE);
        task->state = REPORT_CHOOSE;
        break;
    case REPORT_CHOOSE:
        digimon = DigimonList_GetDigimon();
        if (digimon == 0) {
            DigimonCompare_Show(0);
            task->digimonId = 0;
        } else {
            DigimonCompare_Show(digimon->id);
            task->digimonId = digimon->id;
        }
        TrainingDigimon_ShowNewMoveSign(task);
        answer = DigimonList_GetAnswer();
        if (answer == DIGIMON_LIST_NOTHING) {
            return;
        }
        if (answer == DIGIMON_LIST_CHOSEN) {
            gTrainingDigimonAnswer = REPORT_GO_ON;
        } else if (answer == DIGIMON_LIST_BACK) {
            gTrainingDigimonAnswer = REPORT_BACK;
        }
        DigimonList_SetMode(DIGIMON_LIST_PAUSED);
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = REPORT_FADING_OUT;
        break;
    case REPORT_FADING_OUT:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        DigimonCompare_Close();
        DigimonList_Close();
        Backdrop_Stop();
        task->state = REPORT_CLOSING;
        break;
    case REPORT_CLOSING:
        if (DigimonList_IsClosed() == 0 || Backdrop_IsOver() == 0) {
            return;
        }
        Task_End(Task_GetCurrent());
        break;
    }
}

/* 0x022A51FC shows the sign "Learned a new skill!" if the Digimon under the cursor has a new move, else it goes off the screen */
void TrainingDigimon_ShowNewMoveSign(TrainingDigimonTask *task)
{
    s32 hasNewMove = NewMoves_HasDigimon(task->digimonId);
    s32 sprite = task->signSprite;

    if (hasNewMove == 0) {
        if (sprite >= 0) {
            Sprite_SetFlagsMain(sprite, SPRITE_HIDDEN);
        }
        if (task->signWindow != NO_WINDOW) {
            Window_MoveTo(task->signWindow, 0, OFF_SCREEN);
        }
    } else {
        if (sprite >= 0) {
            Sprite_ClearFlagsMain(sprite, SPRITE_HIDDEN);
            Sprite_SetTranslucentMain(task->signSprite);
        }
        if (task->signWindow != NO_WINDOW) {
            Window_MoveTo(task->signWindow, 0, SIGN_Y);
        }
    }
}

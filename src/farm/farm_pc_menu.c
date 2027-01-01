/* ov06 0x022930E8-0x0229357C, 9 functions, variable at 0x02298B50.
 * FarmPcMenu_: the first screen of the farm computer: pictures on the main screen, Digimon that walk about, and the choice between the
 * farms and the Digimon (two buttons, FarmPcChoice_ in farm_pc_choice.c). Quits after a question; without a farm the farms cannot be
 * chosen. FarmPc_ (farm_pc.c) opens the screen. */
#include "types.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/sound.h"
#include "shared/text.h"
#include "shared/windows.h"

/* ---- constants ---- */

/* FarmPcMenuTask.state */
enum {
    MENU_START = 0,
    MENU_CHOOSE = 10,
    MENU_NO_FARM = 100,
    MENU_NO_FARM_TOLD = 110,
    MENU_ASK_QUIT = 200,
    MENU_ANSWER = 210,
    MENU_FADE_OUT = 900,
    MENU_FADING_OUT = 910,
    MENU_OVER = 999
};

enum {
    TEXT_ASK_QUIT = 0xd2,               /* system texts */
    TEXT_NO_FARMS = 0xdd,

    GRAPHIC_FRONT = 0x6b,               /* goes to LAYER_FRONT, the next one to LAYER_BACK */
    GRAPHIC_BACK = 0x6f,
    LAYER_FRONT = 2,
    LAYER_BACK = 0,

    TASK_PRIORITY = 0x111
};

/* ---- types ---- */

/* The task */
typedef struct {
    u8 pad0[0x10];
    void *onEnd;                        /* 0x10: called when the task ends */
    u8 pad14[8];
    s32 wait;                           /* 0x1c: frames until the screens fade in */
    s32 choice;                         /* 0x20: FARM_PC_FARMS, FARM_PC_DIGIMON */
    s32 state;                          /* 0x24: MENU_START... */
    s32 result;                         /* 0x28: FARM_PC_NOTHING..., for one frame */
    s32 chosen;                         /* 0x2c: 0 = the player quits */
} FarmPcMenuTask;

/* ---- functions of this file (the others stand in the shared headers) ---- */

FarmPcMenuTask *FarmPcMenu_GetTask(void);
void FarmPcMenu_Init(FarmPcMenuTask *task);

/* ---- variable ---- */

/* 0x02298B50 0 = no screen */
s32 sFarmPcMenuTaskId;

/* ---- functions ---- */

/* 0x022930E8 the task, 0 if there is none */
FarmPcMenuTask *FarmPcMenu_GetTask(void)
{
    if (sFarmPcMenuTaskId != 0) {
        return Task_GetById(sFarmPcMenuTaskId);
    }
    return 0;
}

/* 0x0229310C opens the screen. choice: where the cursor starts */
void FarmPcMenu_Open(s32 choice)
{
    FarmPcMenuTask *task = Task_Create(FarmPcMenu_Task, TASK_PRIORITY);

    task->onEnd = FarmPcMenu_End;
    task->choice = choice;
    task->wait = 0;
    FarmPcMenu_Init(task);
    sFarmPcMenuTaskId = Task_GetId(task);
}

/* 0x02293160 FARM_PC_NOTHING until the screens are dark, then for one frame FARM_PC_CHOSEN or FARM_PC_CANCELLED */
s32 FarmPcMenu_GetResult(void)
{
    return FarmPcMenu_GetTask()->result;
}

/* 0x02293170 closes the screen */
void FarmPcMenu_Close(void)
{
    if (sFarmPcMenuTaskId != 0) {
        Task_EndById(sFarmPcMenuTaskId);
    }
}

/* 0x02293190 1 when the screen is gone */
s32 FarmPcMenu_IsClosed(void)
{
    return sFarmPcMenuTaskId == 0;
}

/* 0x022931AC FARM_PC_FARMS or FARM_PC_DIGIMON */
s32 FarmPcMenu_GetChoice(void)
{
    return FarmPcMenu_GetTask()->choice;
}

/* 0x022931BC pictures, walking Digimon, music; both screens are dark */
void FarmPcMenu_Init(FarmPcMenuTask *task)
{
    task->state = MENU_START;
    task->result = FARM_PC_NOTHING;
    ScreenPicture_LoadFull(SCREEN_MAIN, LAYER_FRONT, GRAPHIC_FRONT, 1);
    ScreenPicture_LoadFull(SCREEN_MAIN, LAYER_BACK, GRAPHIC_BACK, 2);
    Character_StartMain();
    Drifters_Init(DRIFTERS_PRIORITY_1);
    task->wait = 6;
    Screen_FadeOut(SCREEN_SUB, 0, 32);
    Screen_FadeOut(SCREEN_MAIN, 0, 32);
    Sound_PlayMusic(MUSIC_MENU);
}

/* 0x02293238 runs when the task ends */
void FarmPcMenu_End(void)
{
    Task_GetCurrent();
    Drifters_RequestStop();
    Drifters_Update();
    Character_StopMain();
    ScreenPicture_Free(SCREEN_MAIN, LAYER_FRONT);
    ScreenPicture_Free(SCREEN_MAIN, LAYER_BACK);
    sFarmPcMenuTaskId = 0;
}

/* 0x02293278 fades in, lets the player choose or quit, fades out */
void FarmPcMenu_Task(void)
{
    FarmPcMenuTask *task = FarmPcMenu_GetTask();
    s32 answer;

    task->result = FARM_PC_NOTHING;
    Drifters_Update();
    switch (task->state) {
    case MENU_START:
        task->wait--;
        if (task->wait > 0) {
            return;
        }
        task->wait = 0;
        FarmPcChoice_Open(task->choice);
        FarmPcChoice_SetActive(FARM_PC_CHOICE_PAUSED);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        task->state = MENU_CHOOSE;
        return;
    case MENU_CHOOSE:
        if (Screen_IsFading(SCREEN_MAIN) == 1 || Screen_IsFading(SCREEN_SUB) == 1) {
            return;
        }
        FarmPcChoice_SetActive(FARM_PC_CHOICE_ACTIVE);
        answer = FarmPcChoice_GetInput();
        if (answer == FARM_PC_CHOSEN) {
            task->choice = FarmPcChoice_GetChoice();
            FarmPcChoice_SetActive(FARM_PC_CHOICE_PAUSED);
            if (task->choice == FARM_PC_FARMS && Farm_Count() == 0) {
                Sound_PlayEffect(SOUND_ERROR);
                task->state = MENU_NO_FARM;
                return;
            }
            task->chosen = 1;
            task->state = MENU_FADE_OUT;
            return;
        }
        if (answer == FARM_PC_CANCELLED) {
            FarmPcChoice_SetActive(FARM_PC_CHOICE_PAUSED);
            task->state = MENU_ASK_QUIT;
        }
        return;
    case MENU_NO_FARM:
        Window_SetLayersSub(0, 1);
        Dialog_Open(Text_Get(gSystemTexts, TEXT_NO_FARMS), ANSWER_NO, 3, 3, DIALOG_NO_QUESTION);
        task->state = MENU_NO_FARM_TOLD;
        return;
    case MENU_NO_FARM_TOLD:
        if (Dialog_GetAnswer() != ANSWER_WAITING) {
            Dialog_Close();
            FarmPcChoice_SetActive(FARM_PC_CHOICE_ACTIVE);
            task->state = MENU_CHOOSE;
        }
        return;
    case MENU_ASK_QUIT:
        Window_SetLayersSub(0, 1);
        Dialog_Open(Text_Get(gSystemTexts, TEXT_ASK_QUIT), ANSWER_NO, 3, 3, 0);
        task->state = MENU_ANSWER;
        return;
    case MENU_ANSWER:
        answer = Dialog_GetAnswer();
        if (Dialog_IsWindowMoving() == 0 && (Keys_Pressed() & KEY_B) != 0) {
            Sound_PlayEffect(SOUND_CANCEL);
            answer = ANSWER_NO;
        }
        if (answer != ANSWER_WAITING) {
            Dialog_Close();
            if (answer == ANSWER_YES) {
                task->chosen = 0;
                task->state = MENU_FADE_OUT;
                return;
            }
            FarmPcChoice_SetActive(FARM_PC_CHOICE_ACTIVE);
            task->state = MENU_CHOOSE;
        }
        return;
    case MENU_FADE_OUT:
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = MENU_FADING_OUT;
        return;
    case MENU_FADING_OUT:
        if (Screen_IsFading(SCREEN_MAIN) == 1 || Screen_IsFading(SCREEN_SUB) == 1) {
            return;
        }
        FarmPcChoice_Close();
        task->result = (task->chosen != 0) ? FARM_PC_CHOSEN : FARM_PC_CANCELLED;
        task->state = MENU_OVER;
        return;
    }
}

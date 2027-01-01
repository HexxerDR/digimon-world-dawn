/* arm9 0x020E1998-0x020E2078, 11 functions: "Bring back from training" (Wireless Training), LINK_JOB_END_TRAINING, in three steps:
 * EndTrainingCheck_ before the connection, EndTraining_ while it stands, EndTrainingResult_ after it. The screens themselves are in
 * overlay 12. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/sound.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* state of EndTraining_Task. Nothing sets STATE_OLD_OPEN: EndTraining_Init begins with STATE_PROFILES. The five OLD states are a
 * waiting screen whose text is empty. */
enum {
    STATE_OLD_OPEN = 0,
    STATE_OLD_FADE_IN = 1,
    STATE_OLD_SHOW_TEXT = 2,
    STATE_OLD_WAIT = 3,
    STATE_OLD_CLOSE = 4,
    STATE_PROFILES = 100,
    STATE_PROFILES_WAIT = 101,
    STATE_TRAINING = 200,
    STATE_TRAINING_WAIT = 300,
    STATE_END = 400
};

/* state of EndTrainingCheck_Task */
enum {
    CHECK_FADE_IN = 0,
    CHECK_SHOW_TEXT = 10,
    CHECK_TEXT = 20,
    CHECK_FADE_OUT = 30,
    CHECK_END = 40
};

/* state of EndTrainingResult_Task */
enum {
    RESULT_OPEN = 0,
    RESULT_WAIT = 10,
    RESULT_END = 20
};

/* places in gEndTrainingTasks */
enum {
    TASK_CHECK = 0,
    TASK_MAIN = 1,
    TASK_RESULT = 2
};

enum {
    OLD_WAIT_TIME = 300,        /* frames */
    DIGIMON_IN_A_TRAINING = 2   /* Digimon_CountInWirelessTraining: the guest and the own one that is away */
};

/* ---- types ---- */

/* the three tasks EndTraining_Task, EndTrainingCheck_Task and EndTrainingResult_Task */
typedef struct EndTrainingTask {
    u8 task[0x10];
    void (*onEnd)(void);        /* 0x10: only of the first one */
    u8 pad14[8];
    s32 state;                  /* 0x1c */
    s32 wait;                   /* 0x20: frames, only for STATE_OLD_WAIT */
} EndTrainingTask;

/* ---- the functions of this file ---- */

void EndTraining_Init(EndTrainingTask *task);
void EndTraining_End(void);
void EndTraining_Task(void);
void EndTrainingCheck_Task(void);
void EndTrainingResult_Task(void);

/* ---- variables ---- */

/* 0x021FA8A0 Numbers of the three tasks, TASK_..., 0 = none */
u32 gEndTrainingTasks[3];

/* ---- functions ---- */

/* 0x020E1998 Main step: starts it with the connected player */
void EndTraining_Start(void)
{
    EndTrainingTask *task = Task_Create(EndTraining_Task, 0x110);

    task->onEnd = EndTraining_End;
    EndTraining_Init(task);
    gEndTrainingTasks[TASK_MAIN] = Task_GetId(task);
}

/* 0x020E19D8 1 = the main step is over */
s32 EndTraining_IsOver(void)
{
    return gEndTrainingTasks[TASK_MAIN] == 0;
}

/* 0x020E19F4 First state */
void EndTraining_Init(EndTrainingTask *task)
{
    task->state = STATE_PROFILES;
    task->wait = OLD_WAIT_TIME;
}

/* 0x020E1A08 End function of the task */
void EndTraining_End(void)
{
    Task_GetCurrent();
    Screen_ClearMain();
    Screen_ClearSub();
    gEndTrainingTasks[TASK_MAIN] = 0;
}

/* 0x020E1A2C Exchange of the profiles, then the screen of overlay 12 that gives the Digimon back */
void EndTraining_Task(void)
{
    EndTrainingTask *task = Task_GetCurrent();
    s32 bg;

    switch (task->state) {
    case STATE_OLD_OPEN:
        Sound_PlayMusic(MUSIC_MENU);
        Screen_ClearMain();
        Screen_ClearSub();
        Screen_SetMode(11);
        reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;
        for (bg = 0; bg < 4; bg++) {
            Background_SetScrollMain(bg, 0, 0);
            Background_SetScrollSub(bg, 0, 0);
        }
        Window_SetLayersMain(0, 1);
        Window_SetLayersSub(0, 1);
        LinkDialog_SetStyle(1, 0, 2);
        LinkDialog_SetTextTable(LINK_TEXTS_WIRELESS);
        Font_LoadSub(FONT_00, -1, 0xf);
        task->state = STATE_OLD_FADE_IN;
        break;
    case STATE_OLD_FADE_IN:
        Backdrop_Start(0, 0, 0);
        LinkIcon_Create(LINK_ICON_SAME, LINK_ICON_BOTTOM_RIGHT, 0);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = STATE_OLD_SHOW_TEXT;
        break;
    case STATE_OLD_SHOW_TEXT:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        LinkDialog_ShowFull(WIRELESS_TEXT_EMPTY, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_OLD_WAIT;
        break;
    case STATE_OLD_WAIT:
        if (Link_GetErrors() != 0) {
            Link_SetFailed();
            task->wait = 0;
        }
        if (task->wait > 0) {
            task->wait--;
            return;
        }
        LinkDialog_Close();
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_OLD_CLOSE;
        break;
    case STATE_OLD_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Backdrop_Stop();
        LinkIcon_Delete();
        Font_ReleaseSub(FONT_00);
        Screen_ClearMain();
        Screen_ClearSub();
        if (Link_GetErrors() == 0) {
            task->state = STATE_PROFILES;
            return;
        }
        Link_SetFailed();
        task->state = STATE_END;
        break;
    case STATE_PROFILES:
        Sound_PlayMusic(MUSIC_MENU);
        ProfileExchange_Start(LINK_JOB_END_TRAINING);
        task->state = STATE_PROFILES_WAIT;
        break;
    case STATE_PROFILES_WAIT:
        if (ProfileExchange_IsOver() == 0) {
            return;
        }
        if (Link_HasFailed() == 1) {
            task->state = STATE_END;
        } else {
            task->state = STATE_TRAINING;
        }
        break;
    case STATE_TRAINING:
        Sound_PlayMusic(MUSIC_MENU);
        TradeScreen_StartTraining(TRAINING_BRING_BACK);
        task->state = STATE_TRAINING_WAIT;
        break;
    case STATE_TRAINING_WAIT:
        if (TradeScreen_IsClosed() != 0) {
            task->state = STATE_END;
        }
        break;
    case STATE_END:
        Task_End(Task_GetCurrent());
        break;
    }
}

/* 0x020E1D0C Step before the connection: only if two Digimon belong to a training (the guest and the own one that is away) can it be ended.
 * Else starts the task that says "There are no Digimon out on training." and breaks the job off. */
void EndTrainingCheck_Start(void)
{
    EndTrainingTask *task;
    s32 bg;

    if (Digimon_CountInWirelessTraining() == DIGIMON_IN_A_TRAINING) {
        return;
    }
    task = Task_Create(EndTrainingCheck_Task, 0x110);
    gEndTrainingTasks[TASK_CHECK] = Task_GetId(task);
    Screen_ClearMain();
    Screen_ClearSub();
    Screen_SetMode(11);
    reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;
    for (bg = 0; bg < 4; bg++) {
        Background_SetScrollMain(bg, 0, 0);
        Background_SetScrollSub(bg, 0, 0);
    }
    Window_SetLayersMain(0, 1);
    Window_SetLayersSub(0, 1);
    LinkDialog_SetStyle(1, 0, 2);
    LinkDialog_SetTextTable(LINK_TEXTS_WIRELESS);
    Font_LoadSub(FONT_00, -1, 0xf);
    task->state = CHECK_FADE_IN;
}

/* 0x020E1DE8 1 = the message is gone, or none was needed */
s32 EndTrainingCheck_IsOver(void)
{
    return gEndTrainingTasks[TASK_CHECK] == 0;
}

/* 0x020E1E04 Shows the message until the player confirms it and marks the job as failed */
void EndTrainingCheck_Task(void)
{
    EndTrainingTask *task = Task_GetCurrent();

    switch (task->state) {
    case CHECK_FADE_IN:
        Backdrop_Start(0, 0, 0);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = CHECK_SHOW_TEXT;
        return;
    case CHECK_SHOW_TEXT:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        LinkDialog_Show(WIRELESS_TEXT_NONE_IN_TRAINING, LINK_DIALOG_NO_QUESTION);
        task->state = CHECK_TEXT;
        return;
    case CHECK_TEXT:
        if (LinkDialog_GetAnswer(0) == ANSWER_WAITING) {
            return;
        }
        LinkDialog_Close();
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = CHECK_FADE_OUT;
        return;
    case CHECK_FADE_OUT:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Backdrop_Stop();
        task->state = CHECK_END;
        return;
    case CHECK_END:
        if (Backdrop_IsOver() == 0) {
            return;
        }
        Font_ReleaseSub(FONT_00);
        Screen_ClearMain();
        Screen_ClearSub();
        Link_SetFailed();
        Task_EndById(gEndTrainingTasks[TASK_CHECK]);
        gEndTrainingTasks[TASK_CHECK] = 0;
        return;
    }
}

/* 0x020E1F80 Step after the connection: if the Digimon have come back starts the task that shows what the training brought */
void EndTrainingResult_Start(void)
{
    EndTrainingTask *task;

    if (LinkTraining_GetResult() == 0 || ((WirelessPair *)LinkTraining_GetResult())->received == 0) {
        return;
    }
    task = Task_Create(EndTrainingResult_Task, 0x110);
    gEndTrainingTasks[TASK_RESULT] = Task_GetId(task);
    Screen_ClearMain();
    Screen_ClearSub();
    task->state = RESULT_OPEN;
}

/* 0x020E1FD8 1 = the result has been shown, or there was none */
s32 EndTrainingResult_IsOver(void)
{
    return gEndTrainingTasks[TASK_RESULT] == 0;
}

/* 0x020E1FF4 Result screen of overlay 12 */
void EndTrainingResult_Task(void)
{
    EndTrainingTask *task = Task_GetCurrent();

    switch (task->state) {
    case RESULT_OPEN:
        Sound_PlayMusic(MUSIC_RESULT);
        TradeScreen_StartTraining(TRAINING_SHOW_RESULT);
        task->state = RESULT_WAIT;
        break;
    case RESULT_WAIT:
        if (TradeScreen_IsClosed() != 0) {
            task->state = RESULT_END;
        }
        break;
    case RESULT_END:
        Screen_ClearMain();
        Screen_ClearSub();
        Task_EndById(gEndTrainingTasks[TASK_RESULT]);
        gEndTrainingTasks[TASK_RESULT] = 0;
        break;
    }
}

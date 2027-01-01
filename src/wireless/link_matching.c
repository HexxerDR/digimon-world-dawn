/* arm9 0x020E3814-0x020E3F18, 11 functions: "DigimonMatching" over the connection, LINK_JOB_MATCHING, in three steps:
 * MatchingCheck_ before the connection, LinkMatching_ while it stands (the players send each other their farms), MatchingAfterLink_ after
 * it: the matching itself (digimon_matching.c), each player alone with the farms of the other.
 * The data shows that the file ends at 0x020E3F18: its .bss (0xc) stands before two words of the next one. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* LinkMatchingTask.state. Nothing sets STATE_OLD_OPEN: LinkMatching_Init begins with STATE_PROFILES. The five OLD states are a waiting
 * screen whose text is empty. */
enum {
    STATE_OLD_OPEN = 0,
    STATE_OLD_FADE_IN = 1,
    STATE_OLD_SHOW_TEXT = 2,
    STATE_OLD_WAIT = 3,
    STATE_OLD_CLOSE = 4,
    STATE_PROFILES = 100,
    STATE_PROFILES_WAIT = 101,
    STATE_FARMS = 200,
    STATE_FARMS_WAIT = 300,
    STATE_END = 400
};

/* state of MatchingCheck_Task */
enum {
    CHECK_FADE_IN = 0,
    CHECK_SHOW_TEXT = 10,
    CHECK_TEXT = 20,
    CHECK_FADE_OUT = 30,
    CHECK_END = 40
};

/* state of MatchingAfterLink_Task */
enum {
    AFTER_LINK_START = 0,
    AFTER_LINK_WAIT = 10,
    AFTER_LINK_END = 20
};

/* places in gLinkMatchingTasks */
enum {
    TASK_CHECK = 0,
    TASK_MAIN = 1,
    TASK_AFTER_LINK = 2
};

enum {
    OLD_WAIT_TIME = 300         /* frames */
};

/* ---- types ---- */

/* the task LinkMatching_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 state;                  /* 0x1c */
    s32 wait;                   /* 0x20: frames, only for STATE_OLD_WAIT */
} LinkMatchingTask;

/* the tasks MatchingCheck_Task and MatchingAfterLink_Task */
typedef struct {
    u8 pad0[0x1c];
    s32 state;                  /* 0x1c */
} MatchingStepTask;

/* ---- the functions of this file (the others stand in the shared headers) ---- */

void LinkMatching_Init(LinkMatchingTask *task);
void LinkMatching_End(void);
void LinkMatching_Task(void);
void MatchingCheck_Task(void);
void MatchingAfterLink_Task(void);

/* ---- variables ---- */

/* 0x021FA8B8 Numbers of the three tasks, TASK_..., 0 = none */
u32 gLinkMatchingTasks[3];

/* ---- functions ---- */

/* 0x020E3814 Main step: starts it with the connected player */
void LinkMatching_Start(void)
{
    LinkMatchingTask *task = Task_Create((void *)LinkMatching_Task, 0x110);

    task->onEnd = LinkMatching_End;
    LinkMatching_Init(task);
    gLinkMatchingTasks[TASK_MAIN] = Task_GetId(task);
}

/* 0x020E3854 1 = the main step is over */
s32 LinkMatching_IsOver(void)
{
    return gLinkMatchingTasks[TASK_MAIN] == 0;
}

/* 0x020E3870 First state */
void LinkMatching_Init(LinkMatchingTask *task)
{
    task->state = STATE_PROFILES;
    task->wait = OLD_WAIT_TIME;
}

/* 0x020E3884 End function of the task */
void LinkMatching_End(void)
{
    Task_GetCurrent();
    Screen_ClearMain();
    Screen_ClearSub();
    gLinkMatchingTasks[TASK_MAIN] = 0;
}

/* 0x020E38A8 Exchange of the profiles, then of the farms; counts the matching in the save. A stranger does not get to see the names that
 * the player has given. */
void LinkMatching_Task(void)
{
    LinkMatchingTask *task = Task_GetCurrent();
    s32 bg;
    u16 *record;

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
        ProfileExchange_Start(LINK_JOB_MATCHING);
        task->state = STATE_PROFILES_WAIT;
        break;
    case STATE_PROFILES_WAIT:
        if (ProfileExchange_IsOver() == 0) {
            return;
        }
        if (Link_HasFailed() == 1) {
            task->state = STATE_END;
        } else {
            task->state = STATE_FARMS;
        }
        break;
    case STATE_FARMS:
        Sound_PlayMusic(MUSIC_MENU);
        FarmsExchange_Start(Flag_Test(FLAG_LINK_WITH_ANYBODY) != 1);
        task->state = STATE_FARMS_WAIT;
        break;
    case STATE_FARMS_WAIT:
        if (FarmsExchange_IsOver() == 0) {
            return;
        }
        record = gSaveData.wirelessRecord;
        record[LINK_RECORD_MATCHINGS]++;
        if (record[LINK_RECORD_MATCHINGS] > LINK_RECORD_MAX) {
            record[LINK_RECORD_MATCHINGS] = LINK_RECORD_MAX;
        }
        task->state = STATE_END;
        break;
    case STATE_END:
        Task_End(Task_GetCurrent());
        break;
    }
}

/* 0x020E3BC8 Step before the connection: without a Digimon on the own farms starts the task that says "You have no farm Digimon to do
 * Digimon matching." and breaks the job off */
void MatchingCheck_Start(void)
{
    MatchingStepTask *task;
    s32 bg;
    BOOL isEmpty = Farm_HasAnyDigimon() == 0;

    if (!isEmpty) {
        return;
    }
    task = Task_Create((void *)MatchingCheck_Task, 0x110);
    gLinkMatchingTasks[TASK_CHECK] = Task_GetId(task);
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

/* 0x020E3CB0 1 = the message is gone, or none was needed */
s32 MatchingCheck_IsOver(void)
{
    return gLinkMatchingTasks[TASK_CHECK] == 0;
}

/* 0x020E3CCC Shows the message until the player confirms it and marks the job as failed */
void MatchingCheck_Task(void)
{
    MatchingStepTask *task = Task_GetCurrent();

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
        LinkDialog_Show(WIRELESS_TEXT_NO_FARM_DIGIMON, LINK_DIALOG_NO_QUESTION);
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
        Task_EndById(gLinkMatchingTasks[TASK_CHECK]);
        gLinkMatchingTasks[TASK_CHECK] = 0;
        return;
    }
}

/* 0x020E3E48 Step after the connection: starts the matching */
void MatchingAfterLink_Start(void)
{
    MatchingStepTask *task = Task_Create((void *)MatchingAfterLink_Task, 0x110);

    gLinkMatchingTasks[TASK_AFTER_LINK] = Task_GetId(task);
    Screen_ClearMain();
    Screen_ClearSub();
    task->state = AFTER_LINK_START;
}

/* 0x020E3E84 1 = the player has ended the matching */
s32 MatchingAfterLink_IsOver(void)
{
    return gLinkMatchingTasks[TASK_AFTER_LINK] == 0;
}

/* 0x020E3EA0 Runs Matching_Task */
void MatchingAfterLink_Task(void)
{
    MatchingStepTask *task = Task_GetCurrent();

    switch (task->state) {
    case AFTER_LINK_START:
        Matching_Start();
        task->state = AFTER_LINK_WAIT;
        break;
    case AFTER_LINK_WAIT:
        if (Matching_IsOver() != 0) {
            task->state = AFTER_LINK_END;
        }
        break;
    case AFTER_LINK_END:
        Screen_ClearMain();
        Screen_ClearSub();
        Task_EndById(gLinkMatchingTasks[TASK_AFTER_LINK]);
        gLinkMatchingTasks[TASK_AFTER_LINK] = 0;
        break;
    }
}

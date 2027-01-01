/* arm9 0x020D5C40-0x020D6114, 5 functions: LinkJob_, which runs one of six things that two consoles do together: connecting, the
 * job, hanging up. The order of .bss shows that this is not one file with connection.c. */
#include "types.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* LinkJobTask.state */
enum {
    STATE_START_BEFORE = 0,
    STATE_BEFORE = 2,
    STATE_START_CONNECTION = 5,
    STATE_CONNECTING = 10,
    STATE_MAIN = 20,
    STATE_HANGING_UP = 100,
    STATE_CLOSE_CONNECTION = 110,
    STATE_AFTER = 120,
    STATE_END = 9999
};

enum {
    SESSION_ID_BASE = 0x10      /* Session_SetVersion: plus VERSION_ */
};

/* ---- types ---- */

/* The task LinkGuard_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
} LinkGuardTask;

/* the task LinkJob_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 state;                  /* 0x1c */
    LinkGuardTask *guard;       /* 0x20 */
    s32 job;                    /* 0x24: LINK_JOB_ */
    s32 partner;                /* 0x28: LINK_WITH_ */
} LinkJobTask;

/* The steps of one job: before the connection, over it, after it. 0 = the job has no such step. What starts them: */
typedef struct {
    void (*before)(void);
    void (*main)(void);
    void (*after)(void);
} LinkJobStart;

/* and what tells that they are over */
typedef struct {
    s32 (*before)(void);
    s32 (*main)(void);
    s32 (*after)(void);
} LinkJobPoll;

/* ---- the functions of this file (the others stand in the shared headers) ---- */

void LinkJob_Init(LinkJobTask *task);
void LinkJob_End(void);
void LinkJob_Task(void);

/* ---- tables and variables ---- */

/* 0x021F817C Number of the task, 0 = none */
s32 gLinkJobTask;

/* 0x0212EC40 one row for each LINK_JOB_ */
LinkJobStart gLinkJobStarts[LINK_JOB_COUNT] = {
    { 0, LinkBattleJob_Start, 0 },                                          /* LINK_JOB_BATTLE */
    { MatchingCheck_Start, LinkMatching_Start, MatchingAfterLink_Start },   /* LINK_JOB_MATCHING */
    { 0, LinkTrade_Start, 0 },                                              /* LINK_JOB_TRADE */
    { SendTrainingCheck_Start, SendTraining_Start, 0 },                     /* LINK_JOB_SEND_TO_TRAINING */
    { EndTrainingCheck_Start, EndTraining_Start, EndTrainingResult_Start }, /* LINK_JOB_END_TRAINING */
    { RosterFull_Start, FriendExchange_Start, 0 },                          /* LINK_JOB_FRIEND_CODES */
};

/* 0x0212EC88 the same rows */
LinkJobPoll gLinkJobPolls[LINK_JOB_COUNT] = {
    { 0, LinkBattleJob_IsOver, 0 },
    { MatchingCheck_IsOver, LinkMatching_IsOver, MatchingAfterLink_IsOver },
    { 0, LinkTrade_IsOver, 0 },
    { SendTrainingCheck_IsOver, SendTraining_IsOver, 0 },
    { EndTrainingCheck_IsOver, EndTraining_IsOver, EndTrainingResult_IsOver },
    { RosterFull_IsOver, FriendExchange_IsOver, 0 },
};

/* ---- functions ---- */

/* 0x020D5C40 Starts a job. job: LINK_JOB_; partner: LINK_WITH_, only battle and matching go over the Wi-Fi Connection. When
 * LinkJob_IsOver, Link_HasFailed tells whether it was broken off. */
void LinkJob_Start(s32 job, s32 partner)
{
    LinkJobTask *task;

    if (partner != LINK_WITH_NEARBY && job != LINK_JOB_BATTLE && job != LINK_JOB_MATCHING) {
        OS_Terminate();
    }
    Session_SetVersion((Game_GetVersion() != VERSION_DAWN ? VERSION_DUSK : VERSION_DAWN) + SESSION_ID_BASE);
    task = Task_Create(LinkJob_Task, 0x11b);
    task->onEnd = LinkJob_End;
    task->guard = 0;
    task->state = STATE_START_BEFORE;
    task->guard = 0;
    task->job = job;
    task->partner = partner;
    Overlay_Load(OVERLAY_OV12);
    LinkJob_Init(task);
    gLinkJobTask = Task_GetId(task);
}

/* 0x020D5CD8 1 = the job is over */
s32 LinkJob_IsOver(void)
{
    return gLinkJobTask == 0;
}

/* 0x020D5CF4 Guard task, kind of the connection, music, buffers for the partner's data, flags for the other files */
void LinkJob_Init(LinkJobTask *task)
{
    LinkGuardTask *guard;

    task->state = STATE_START_BEFORE;
    Link_ClearFailed();
    Game_ForbidReset();
    Game_ForbidSleep();
    guard = Task_Create(LinkGuard_Task, 0x12f);
    task->guard = guard;
    guard->onEnd = LinkGuard_End;
    if (task->partner == LINK_WITH_NEARBY) {
        Connection_Select(CONNECTION_LOCAL);
    } else {
        Connection_Select(CONNECTION_WIFI);
    }
    Sound_PlayMusic(MUSIC_MENU);
    LinkPartner_SetProfile(0);
    if (task->job == LINK_JOB_END_TRAINING) {
        LinkTraining_CreateResult();
    }
    if (task->job == LINK_JOB_MATCHING) {
        LinkPartner_CreateFarms();
    }
    if (task->partner == LINK_WITH_NEARBY) {
        Flag_Clear(FLAG_LINK_WITH_ANYBODY);
        Flag_Clear(FLAG_LINK_OVER_WIFI);
    } else if (task->partner == LINK_WITH_FRIEND) {
        Flag_Clear(FLAG_LINK_WITH_ANYBODY);
        Flag_Set(FLAG_LINK_OVER_WIFI);
    } else if (task->partner == LINK_WITH_ANYBODY) {
        Flag_Set(FLAG_LINK_WITH_ANYBODY);
        Flag_Set(FLAG_LINK_OVER_WIFI);
    }
    if (task->job == LINK_JOB_BATTLE) {
        Script_Stop();
    }
}

/* 0x020D5DF4 Runs when the task ends: takes all of that back */
void LinkJob_End(void)
{
    LinkJobTask *task = Task_GetCurrent();

    LinkTraining_FreeResult();
    LinkPartner_FreeFarms();
    if (task->guard != 0) {
        Task_End(task->guard);
        task->guard = 0;
    }
    Game_AllowReset();
    Game_AllowSleep();
    Sound_StopMusic();
    Flag_Clear(FLAG_LINK_WITH_ANYBODY);
    Flag_Clear(FLAG_LINK_OVER_WIFI);
    Script_Resume();
    gLinkJobTask = 0;
}

/* 0x020D5E5C The task: step before, connecting, main step, hanging up, step after. If one of them fails, the job ends without the step
 * after. */
void LinkJob_Task(void)
{
    LinkJobTask *task = Task_GetCurrent();
    s32 connection = Connection_GetState();

    switch (task->state) {
    case STATE_START_BEFORE:
        if (gLinkJobStarts[task->job].before == 0) {
            task->state = STATE_START_CONNECTION;
            return;
        }
        gLinkJobStarts[task->job].before();
        task->state = STATE_BEFORE;
        return;
    case STATE_BEFORE:
        if (gLinkJobPolls[task->job].before() != 0) {
            if (Link_HasFailed() != 0) {
                task->state = STATE_END;
            } else {
                task->state = STATE_START_CONNECTION;
            }
        }
        return;
    case STATE_START_CONNECTION:
        Connection_Start(task->job, task->partner, 0);
        task->state = STATE_CONNECTING;
        return;
    case STATE_CONNECTING:
        if (connection == CONNECTION_READY) {
            gLinkJobStarts[task->job].main();
            task->state = STATE_MAIN;
            return;
        }
        if (connection == CONNECTION_FAILED) {
            Connection_Resume(CONNECTION_SHOW_ERROR);
            task->state = STATE_HANGING_UP;
            return;
        }
        if (connection == CONNECTION_OVER) {
            Link_SetFailed();
            task->state = STATE_HANGING_UP;
        }
        return;
    case STATE_MAIN:
        if (gLinkJobPolls[task->job].main() == 1) {
            if (Link_HasFailed() != 0) {
                Connection_Resume(CONNECTION_SHOW_ERROR);
            } else {
                Connection_Resume(CONNECTION_HANG_UP);
            }
            task->state = STATE_HANGING_UP;
        }
        return;
    case STATE_HANGING_UP:
        if (connection == CONNECTION_OVER) {
            Connection_Stop();
            task->state = STATE_CLOSE_CONNECTION;
        }
        return;
    case STATE_CLOSE_CONNECTION:
        if (Connection_IsClosed() != 0) {
            if (Link_HasFailed() != 0) {
                task->state = STATE_END;
                return;
            }
            if (gLinkJobStarts[task->job].after == 0) {
                task->state = STATE_END;
                return;
            }
            if (task->guard != 0) {
                Task_End(task->guard);
                task->guard = 0;
            }
            Game_AllowReset();
            Game_AllowSleep();
            gLinkJobStarts[task->job].after();
            task->state = STATE_AFTER;
        }
        return;
    case STATE_AFTER:
        if (gLinkJobPolls[task->job].after() != 0) {
            task->state = STATE_END;
        }
        return;
    case STATE_END:
        Task_EndById(gLinkJobTask);
        return;
    }
}

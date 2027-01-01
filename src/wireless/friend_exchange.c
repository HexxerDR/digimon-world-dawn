/* arm9 0x020D90A0-0x020D9A2C, 11 functions: the job LINK_JOB_FRIEND_CODES of link_job.c, in which two players add each other to their
 * friend lists: RosterFull_ is its step before the connection, FriendExchange_ its main step. And the errors of the link, which other
 * jobs ask for too. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/common.h"
#include "shared/dwc.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* FriendExchangeTask.state. ..._WAIT = the message stays until the player confirms it. */
enum {
    STATE_OPEN = 0,
    STATE_SEND = 100,
    STATE_SENDING = 101,
    STATE_RECEIVE = 102,
    STATE_ASK_ADD = 200,
    STATE_ANSWER_ADD = 201,
    STATE_CANCELED = 202,
    STATE_CANCELED_WAIT = 203,
    STATE_ADD = 300,
    STATE_ALREADY_KNOWN = 301,
    STATE_ADD_FAILED = 302,
    STATE_RESULT_WAIT = 303,
    STATE_FADE_OUT = 500,
    STATE_CLOSE = 501,
    STATE_END = 502
};

/* RosterFullTask.state */
enum {
    FULL_STATE_OPEN = 0,
    FULL_STATE_SHOW = 10,
    FULL_STATE_WAIT = 20,
    FULL_STATE_CLOSE = 30,
    FULL_STATE_END = 40
};

/* gFriendExchangeTasks */
enum {
    TASK_EXCHANGE = 0,
    TASK_ROSTER_FULL = 1
};

enum {
    TAG_FRIEND_CARD = 1,        /* third parameter of Link_Send */
    PLAYER_KIND_BASE = 0x10,    /* FriendName.version of a player: plus VERSION_ */
    NAME_BUFFER_SIZE = 20       /* bytes, for a name with LETTER_END */
};

/* ---- types ---- */

/* What one side sends to the other */
typedef struct FriendCard {
    FriendName name;
    FriendData data;            /* 0x10 */
} FriendCard; /* 0x1c */

/* the task FriendExchange_Task */
typedef struct FriendExchangeTask {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 state;                  /* 0x1c */
    FriendCard ownCard;         /* 0x20 */
    s32 hasReceived;            /* 0x3c */
    FriendCard partnerCard;     /* 0x40 */
} FriendExchangeTask;

/* the task RosterFull_Task */
typedef struct RosterFullTask {
    u8 pad0[0x1c];
    s32 state;                  /* 0x1c */
} RosterFullTask;

/* ---- the functions of this file ---- */

FriendExchangeTask *FriendExchange_GetTask(void);
void FriendExchange_OnReceive(void);
void FriendExchange_Init(FriendExchangeTask *task);
void FriendExchange_End(void);
void FriendExchange_Task(void);
void RosterFull_Task(void);

/* ---- variables ---- */

/* 0x021F8190 Numbers of the two tasks, 0 = none: TASK_EXCHANGE, TASK_ROSTER_FULL */
u32 gFriendExchangeTasks[2];

/* ---- functions ---- */

/* 0x020D90A0 The task, 0 = none */
FriendExchangeTask *FriendExchange_GetTask(void)
{
    if (gFriendExchangeTasks[TASK_EXCHANGE] != 0) {
        return Task_GetById(gFriendExchangeTasks[TASK_EXCHANGE]);
    }
    return 0;
}

/* 0x020D90C4 Runs when the partner's card has arrived */
void FriendExchange_OnReceive(void)
{
    FriendExchangeTask *task = FriendExchange_GetTask();
    FriendCard *card;

    if (task == NULL) {
        return;
    }
    card = Session_GetReceived();
    if (card != NULL) {
        MI_CpuCopy8(card, &task->partnerCard, sizeof(FriendCard));
        task->hasReceived = 1;
    }
}

/* 0x020D90F8 Starts the exchange; the consoles are connected already */
void FriendExchange_Start(void)
{
    FriendExchangeTask *task = Task_Create(FriendExchange_Task, 0x110);

    task->onEnd = FriendExchange_End;
    task->state = STATE_OPEN;
    FriendExchange_Init(task);
    gFriendExchangeTasks[TASK_EXCHANGE] = Task_GetId(task);
}

/* 0x020D9140 1 = the exchange is over */
s32 FriendExchange_IsOver(void)
{
    return gFriendExchangeTasks[TASK_EXCHANGE] == 0;
}

/* 0x020D915C Clears the screens, fills the own card, is ready to receive the other one */
void FriendExchange_Init(FriendExchangeTask *task)
{
    s32 bg;
    u16 length;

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
    length = 0;
    MI_CpuFill8(&task->ownCard, 0, sizeof(FriendCard));
    while (gSaveData.name[length] != (s16)LETTER_END) {
        length++;
    }
    Letters_ToUnicode((u16 *)gSaveData.name, task->ownCard.name.text, length);
    task->ownCard.name.length = length;
    task->ownCard.name.version = (Game_GetVersion() != VERSION_DAWN) + PLAYER_KIND_BASE;
    FriendRoster_GetOwnData(gSaveData.friendRoster, &task->ownCard.data);
    Link_SetReceiver(FriendExchange_OnReceive);
    task->hasReceived = 0;
    LinkIcon_Create(LINK_ICON_SAME, LINK_ICON_BOTTOM_RIGHT, 0);
    task->state = STATE_OPEN;
}

/* 0x020D92C0 Runs when the task ends */
void FriendExchange_End(void)
{
    Task_GetCurrent();
    Link_SetReceiver(0);
    LinkIcon_Delete();
    Font_ReleaseSub(FONT_00);
    Screen_ClearMain();
    Screen_ClearSub();
    gFriendExchangeTasks[TASK_EXCHANGE] = 0;
}

/* 0x020D92F8 The task: sends the own card, waits for the other one, asks whether to add the player, adds them */
void FriendExchange_Task(void)
{
    FriendExchangeTask *task = Task_GetCurrent();
    s32 result;                 /* answer of the player, or of FriendRoster_Add */
    u16 *name;
    u16 *end;

    switch (task->state) {
    case STATE_OPEN:
        Backdrop_Start(0, 0, 0);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = STATE_SEND;
        return;
    case STATE_SEND:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        if (Link_GetErrors() != 0) {
            Link_SetFailed();
            task->state = STATE_FADE_OUT;
            return;
        }
        if (Link_IsPartnerReady() == 0) {
            return;
        }
        Link_Send(&task->ownCard, sizeof(FriendCard), TAG_FRIEND_CARD);
        task->state = STATE_SENDING;
        return;
    case STATE_SENDING:
        if (Link_IsSending() != 0) {
            task->state = STATE_RECEIVE;
        }
        return;
    case STATE_RECEIVE:
        if (Link_GetErrors() != 0) {
            Link_SetFailed();
            task->state = STATE_FADE_OUT;
            return;
        }
        if (task->hasReceived != 0) {
            task->state = STATE_ASK_ADD;
        }
        return;
    case STATE_ASK_ADD:
        name = Video_AllocForFrame(NAME_BUFFER_SIZE);
        end = Letters_FromUnicode(task->partnerCard.name.text, name, task->partnerCard.name.length);
        *end = LETTER_END;
        TextInsert_SetText(0, name);
        LinkDialog_Show(WIRELESS_TEXT_ASK_ADD_FRIEND, ANSWER_YES);
        task->state = STATE_ANSWER_ADD;
        return;
    case STATE_ANSWER_ADD:
        if ((Link_GetErrors() & LINK_ERROR_BROKEN) != 0) {
            LinkDialog_Close();
            Link_SetFailed();
            task->state = STATE_FADE_OUT;
            return;
        }
        result = LinkDialog_GetAnswer(1);
        if (result == ANSWER_WAITING) {
            return;
        }
        LinkDialog_Close();
        if (result == ANSWER_YES) {
            task->state = STATE_ADD;
            return;
        }
        task->state = STATE_CANCELED;
        return;
    case STATE_CANCELED:
        LinkDialog_Show(WIRELESS_TEXT_ADD_CANCELED, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_CANCELED_WAIT;
        return;
    case STATE_CANCELED_WAIT:
        if ((Link_GetErrors() & LINK_ERROR_BROKEN) != 0) {
            LinkDialog_Close();
            Link_SetFailed();
            task->state = STATE_FADE_OUT;
            return;
        }
        if (LinkDialog_GetAnswer(0) == ANSWER_WAITING) {
            return;
        }
        LinkDialog_Close();
        task->state = STATE_FADE_OUT;
        return;
    case STATE_ADD:
        result = FriendRoster_Add(gSaveData.friendRoster, task->partnerCard.data, &task->partnerCard.name);
        if (result < 0) {
            if (result != FRIEND_KNOWN) {
                task->state = STATE_ADD_FAILED;
                return;
            }
            name = Video_AllocForFrame(NAME_BUFFER_SIZE);
            end = Letters_FromUnicode(task->partnerCard.name.text, name, task->partnerCard.name.length);
            *end = LETTER_END;
            TextInsert_SetText(0, name);
            task->state = STATE_ALREADY_KNOWN;
            return;
        }
        LinkDialog_Show(WIRELESS_TEXT_PLAYER_ADDED, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_RESULT_WAIT;
        return;
    case STATE_ALREADY_KNOWN:
        LinkDialog_Show(WIRELESS_TEXT_PLAYER_KNOWN, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_RESULT_WAIT;
        return;
    case STATE_ADD_FAILED:
        LinkDialog_Show(WIRELESS_TEXT_ADD_FAILED, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_RESULT_WAIT;
        return;
    case STATE_RESULT_WAIT:
        if ((Link_GetErrors() & LINK_ERROR_BROKEN) != 0) {
            LinkDialog_Close();
            Link_SetFailed();
            task->state = STATE_FADE_OUT;
            return;
        }
        if (LinkDialog_GetAnswer(1) == ANSWER_WAITING) {
            return;
        }
        LinkDialog_Close();
        task->state = STATE_FADE_OUT;
        return;
    case STATE_FADE_OUT:
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_CLOSE;
        return;
    case STATE_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Backdrop_Stop();
        task->state = STATE_END;
        return;
    case STATE_END:
        if (Backdrop_IsOver() != 0) {
            Task_EndById(gFriendExchangeTasks[TASK_EXCHANGE]);
        }
        return;
    }
}

/* 0x020D9758 Before the connection: if the friend list is full, starts the task that says so, else does nothing */
void RosterFull_Start(void)
{
    u32 isFull = 1;
    RosterFullTask *task;
    s32 bg;

    if (FriendRoster_Count(gSaveData.friendRoster) < MAX_FRIENDS) {
        isFull = 0;
    }
    if ((Keys_Held() & KEY_DEBUG) != 0) {
        isFull = 1;
    }
    if (isFull == 0) {
        return;
    }
    task = Task_Create(RosterFull_Task, 0x110);
    gFriendExchangeTasks[TASK_ROSTER_FULL] = Task_GetId(task);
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
    task->state = FULL_STATE_OPEN;
}

/* 0x020D9854 1 = the message is over, or there was none */
s32 RosterFull_IsOver(void)
{
    return gFriendExchangeTasks[TASK_ROSTER_FULL] == 0;
}

/* 0x020D9870 The task: shows the message and marks the job as failed, so that it does not go on */
void RosterFull_Task(void)
{
    RosterFullTask *task = Task_GetCurrent();

    switch (task->state) {
    case FULL_STATE_OPEN:
        Backdrop_Start(0, 0, 0);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = FULL_STATE_SHOW;
        return;
    case FULL_STATE_SHOW:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        LinkDialog_ShowWide(WIRELESS_TEXT_ROSTER_FULL, LINK_DIALOG_NO_QUESTION);
        task->state = FULL_STATE_WAIT;
        return;
    case FULL_STATE_WAIT:
        if (LinkDialog_GetAnswer(0) == ANSWER_WAITING) {
            return;
        }
        LinkDialog_Close();
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = FULL_STATE_CLOSE;
        return;
    case FULL_STATE_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Backdrop_Stop();
        task->state = FULL_STATE_END;
        return;
    case FULL_STATE_END:
        if (Backdrop_IsOver() == 0) {
            return;
        }
        Font_ReleaseSub(FONT_00);
        Screen_ClearMain();
        Screen_ClearSub();
        Link_SetFailed();
        Task_EndById(gFriendExchangeTasks[TASK_ROSTER_FULL]);
        gFriendExchangeTasks[TASK_ROSTER_FULL] = 0;
        return;
    }
}

/* 0x020D99EC What is wrong with the connection, 0 = nothing. Bits: LINK_ERROR_BROKEN, LINK_ERROR_PARTNER_LEFT */
u32 Link_GetErrors(void)
{
    u32 errors = 0;

    if (Session_Test(WIRELESS_HAS_ERROR) == 1) {
        errors |= LINK_ERROR_BROKEN;
    }
    if (Session_Test(WIRELESS_HAS_PARTNER_LEFT) == 1) {
        errors |= LINK_ERROR_PARTNER_LEFT;
    }
    if (Session_Test(WIRELESS_IS_PARTNER_SILENT) == 1) {
        errors |= LINK_ERROR_BROKEN;
    }
    return errors;
}

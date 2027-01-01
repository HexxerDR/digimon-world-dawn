/* arm9 0x020E0DD8-0x020E1630, 8 functions: ProfileExchange_, with which each job over the connection begins: the two consoles send each
 * other the player's profile and show it ("Player Information"). */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* ProfileExchangeTask.state */
enum {
    STATE_OPEN = 0,
    STATE_WAIT_FOR_PARTNER = 100,
    STATE_SENDING = 101,
    STATE_RECEIVING = 102,
    STATE_SHOW_PROFILE = 200,
    STATE_PROFILE = 201,
    STATE_FADE_OUT = 500,
    STATE_CLOSE = 501,
    STATE_END = 502
};

/* Numbers of the inserts in WIRELESS_TEXT_PLAYER_INFO */
enum {
    INSERT_NAME = 0,
    INSERT_VERSION = 1,
    INSERT_PLAY_TIME = 2,
    INSERT_POINTS = 3,
    INSERT_WINS = 4,
    INSERT_LOSSES = 5,
    INSERT_MATCHINGS = 6
};

enum {
    PROFILE_TAG = 1,            /* last parameter of Link_Send; every block of these files has it */
    SHOW_TIME = 300,            /* frames */
    TEXT_BUFFER_SIZE = 0x20,    /* bytes, for the longest number and the time */
    VERSION_BASE = 0x10,        /* WirelessProfile.version: plus VERSION_ */
    VERSION_BITS = 0xf
};

/* ---- types ---- */

/* the task ProfileExchange_Task */
typedef struct ProfileExchangeTask {
    u8 task[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 state;                  /* 0x1c */
    s32 wait;                   /* 0x20: frames that the profile still stays */
    WirelessProfile mine;       /* 0x24 */
    s32 received;               /* 0x54: 1 = theirs has arrived */
    WirelessProfile theirs;     /* 0x58 */
    s32 job;                    /* 0x88: LINK_JOB_ */
} ProfileExchangeTask;

/* ---- the functions of this file ---- */

ProfileExchangeTask *ProfileExchange_GetTask(void);
void ProfileExchange_OnReceive(void);
void ProfileExchange_Init(ProfileExchangeTask *task);
void ProfileExchange_End(void);
void ProfileExchange_Task(void);
void ProfileExchange_SetFlags(ProfileExchangeTask *task);

/* ---- variables ---- */

/* 0x021FA898 Number of the task, 0 = none */
u32 gProfileExchangeTask;

/* ---- functions ---- */

/* 0x020E0DD8 The task, or 0 */
ProfileExchangeTask *ProfileExchange_GetTask(void)
{
    if (gProfileExchangeTask != 0) {
        return Task_GetById(gProfileExchangeTask);
    }
    return 0;
}

/* 0x020E0DFC The session calls it when a block has arrived: keeps the partner's profile */
void ProfileExchange_OnReceive(void)
{
    ProfileExchangeTask *task = ProfileExchange_GetTask();
    void *block;

    if (task == NULL) {
        return;
    }
    block = Session_GetReceived();
    if (block != NULL) {
        MI_CpuCopy8(block, &task->theirs, sizeof(WirelessProfile));
        task->received = 1;
    }
}

/* 0x020E0E30 Starts the exchange. job: LINK_JOB_, for the flags that are set at the end */
void ProfileExchange_Start(s32 job)
{
    ProfileExchangeTask *task = Task_Create(ProfileExchange_Task, 0x110);

    task->onEnd = ProfileExchange_End;
    task->state = STATE_OPEN;
    task->job = job;
    ProfileExchange_Init(task);
    gProfileExchangeTask = Task_GetId(task);
}

/* 0x020E0E80 1 = the exchange is over; Link_HasFailed then tells whether it was broken off */
s32 ProfileExchange_IsOver(void)
{
    return gProfileExchangeTask == 0;
}

/* 0x020E0E9C Clears the screens, fills the own profile from the save data and sets the receive function */
void ProfileExchange_Init(ProfileExchangeTask *task)
{
    s32 bg;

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
    MI_CpuFill8(&task->mine, 0, sizeof(WirelessProfile));
    MI_CpuCopy8(gSaveData.name, task->mine.name, sizeof(task->mine.name));
    task->mine.version = (Game_GetVersion() == VERSION_DUSK) + VERSION_BASE;
    task->mine.playerId = gSaveData.playerId;
    task->mine.playTime = gSaveData.playTime;
    MI_CpuCopy8(gSaveData.wirelessRecord, task->mine.wirelessRecord, sizeof(task->mine.wirelessRecord));
    task->mine.tamerPoints = gSaveData.tamerPoints;
    Link_SetReceiver(ProfileExchange_OnReceive);
    task->received = 0;
    LinkIcon_Create(LINK_ICON_SAME, LINK_ICON_BOTTOM_RIGHT, 0);
    task->state = STATE_OPEN;
}

/* 0x020E0FE4 End function of the task: receive function, icon, font, screens */
void ProfileExchange_End(void)
{
    Task_GetCurrent();
    Link_SetReceiver(0);
    LinkIcon_Delete();
    Font_ReleaseSub(FONT_00);
    Screen_ClearMain();
    Screen_ClearSub();
    gProfileExchangeTask = 0;
}

/* 0x020E101C Sends the own profile as soon as the partner is ready, waits for the other one and shows it for five seconds. An error of
 * the connection marks the job as failed (Link_SetFailed) and closes the screen at once. */
void ProfileExchange_Task(void)
{
    ProfileExchangeTask *task = Task_GetCurrent();
    u16 *text;
    s32 version;
    u32 hours;
    u32 minutes;
    u32 seconds;
    u16 *end;

    switch (task->state) {
    case STATE_OPEN:
        Backdrop_Start(0, 0, 0);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = STATE_WAIT_FOR_PARTNER;
        return;

    case STATE_WAIT_FOR_PARTNER:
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
        Link_Send(&task->mine, sizeof(WirelessProfile), PROFILE_TAG);
        task->state = STATE_SENDING;
        return;

    case STATE_SENDING:
        if (Link_IsSending() != 0) {
            task->state = STATE_RECEIVING;
        }
        return;

    case STATE_RECEIVING:
        if (Link_GetErrors() != 0) {
            Link_SetFailed();
            task->state = STATE_FADE_OUT;
            return;
        }
        if (task->received == 0) {
            return;
        }
        LinkPartner_SetProfile(&task->theirs);
        task->state = STATE_SHOW_PROFILE;
        return;

    case STATE_SHOW_PROFILE:
        text = Video_AllocForFrame(TEXT_BUFFER_SIZE);
        TextInsert_SetText(INSERT_NAME, (u16 *)task->theirs.name);
        version = task->theirs.version & VERSION_BITS;
        if (version == VERSION_DAWN) {
            TextInsert_SetText(INSERT_VERSION, Wireless_GetText(WIRELESS_TEXT_DAWN));
        } else if (version == VERSION_DUSK) {
            TextInsert_SetText(INSERT_VERSION, Wireless_GetText(WIRELESS_TEXT_DUSK));
        } else {
            TextInsert_SetText(INSERT_VERSION, Wireless_GetText(WIRELESS_TEXT_NO_VERSION));
        }
        PlayTime_Split(task->theirs.playTime, &hours, &minutes, &seconds);
        end = Text_FromNumberShort(hours, text, 0);
        *end = LETTER_COLON;
        end = Text_FromNumber(minutes, 2, end + 1, NUMBER_ZEROS);
        *end = LETTER_COLON;
        end = Text_FromNumber(seconds, 2, end + 1, NUMBER_ZEROS);
        *end = LETTER_END;
        TextInsert_SetText(INSERT_PLAY_TIME, text);
        end = Text_FromNumberShort(task->theirs.tamerPoints, text, 0);
        *end = LETTER_END;
        TextInsert_SetText(INSERT_POINTS, text);
        end = Text_FromNumberShort(task->theirs.wirelessRecord[LINK_RECORD_WINS], text, 0);
        *end = LETTER_END;
        TextInsert_SetText(INSERT_WINS, text);
        end = Text_FromNumberShort(task->theirs.wirelessRecord[LINK_RECORD_LOSSES], text, 0);
        *end = LETTER_END;
        TextInsert_SetText(INSERT_LOSSES, text);
        end = Text_FromNumberShort(task->theirs.wirelessRecord[LINK_RECORD_MATCHINGS], text, 0);
        *end = LETTER_END;
        TextInsert_SetText(INSERT_MATCHINGS, text);
        LinkDialog_ShowFull(WIRELESS_TEXT_PLAYER_INFO, LINK_DIALOG_NO_QUESTION);
        task->wait = SHOW_TIME;
        task->state = STATE_PROFILE;
        return;

    case STATE_PROFILE:
        if (Link_GetErrors() != 0) {
            Link_SetFailed();
            LinkDialog_Close();
            task->state = STATE_FADE_OUT;
            return;
        }
        if (task->wait > 0) {
            task->wait--;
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
        if (Backdrop_IsOver() == 0) {
            return;
        }
        if (Link_HasFailed() == 0) {
            ProfileExchange_SetFlags(task);
        }
        Task_EndById(gProfileExchangeTask);
        return;
    }
}

/* 0x020E1470 Remembers in the save what the player has now done with another player. If something is new, the connection screen saves the
 * game at its end (Link_RequestSave). */
void ProfileExchange_SetFlags(ProfileExchangeTask *task)
{
    s32 isNew = 0;

    if (Game_GetVersion() != VERSION_DAWN) {
        if ((task->theirs.version & VERSION_BITS) == VERSION_DAWN && Flag_Test(FLAG_LINKED_OTHER_VERSION) == 0) {
            Flag_Set(FLAG_LINKED_OTHER_VERSION);
            isNew = 1;
        }
    } else {
        if ((task->theirs.version & VERSION_BITS) == VERSION_DUSK && Flag_Test(FLAG_LINKED_OTHER_VERSION) == 0) {
            Flag_Set(FLAG_LINKED_OTHER_VERSION);
            isNew = 1;
        }
    }
    if (Flag_Test(FLAG_LINK_OVER_WIFI) != 0) {
        if (Flag_Test(FLAG_LINKED_WIFI) == 0) {
            Flag_Set(FLAG_LINKED_WIFI);
            isNew = 1;
        }
        if (task->job == LINK_JOB_BATTLE) {
            if (Flag_Test(FLAG_LINKED_WIFI_BATTLE) == 0) {
                Flag_Set(FLAG_LINKED_WIFI_BATTLE);
                isNew = 1;
            }
        } else if (task->job == LINK_JOB_MATCHING) {
            if (Flag_Test(FLAG_LINKED_WIFI_MATCHING) == 0) {
                Flag_Set(FLAG_LINKED_WIFI_MATCHING);
                isNew = 1;
            }
        }
    } else {
        if (Flag_Test(FLAG_LINKED_NEARBY) == 0) {
            Flag_Set(FLAG_LINKED_NEARBY);
            isNew = 1;
        }
        if (task->job == LINK_JOB_BATTLE) {
            if (Flag_Test(FLAG_LINKED_BATTLE) == 0) {
                Flag_Set(FLAG_LINKED_BATTLE);
                isNew = 1;
            }
        } else if (task->job == LINK_JOB_MATCHING) {
            if (Flag_Test(FLAG_LINKED_MATCHING) == 0) {
                Flag_Set(FLAG_LINKED_MATCHING);
                isNew = 1;
            }
        } else if (task->job == LINK_JOB_TRADE) {
            if (Flag_Test(FLAG_LINKED_TRADE) == 0) {
                Flag_Set(FLAG_LINKED_TRADE);
                isNew = 1;
            }
        } else if (task->job == LINK_JOB_SEND_TO_TRAINING || task->job == LINK_JOB_END_TRAINING) {
            if (Flag_Test(FLAG_LINKED_TRAINING) == 0) {
                Flag_Set(FLAG_LINKED_TRAINING);
                isNew = 1;
            }
        }
    }
    if (isNew != 0) {
        Link_RequestSave();
    }
}

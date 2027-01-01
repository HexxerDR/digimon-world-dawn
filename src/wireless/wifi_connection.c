/* arm9 0x020D6114-0x020D760C, 13 functions (.rodata 0x0211C064-0x0211C074, .bss 0x021F8180): WifiConnection_, the screen that
 * connects with another player over the Nintendo Wi-Fi Connection, for a job of LinkJob_, and hangs up after it. Its sister for
 * local wireless is local_connection.c. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/sound.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* WifiConnectionTask.state. ..._WAIT = the message stays until the player confirms it. */
enum {
    STATE_OPEN = 0,
    STATE_FADE_IN = 100,
    STATE_SAVING = 101,
    STATE_OPEN_SESSION = 200,

    /* which user information the console and the save have */
    STATE_USER_INFO_ERASED = 210,
    STATE_USER_INFO_ERASED_WAIT = 211,
    STATE_GIVE_UP = 212,
    STATE_ASK_BIND_CONSOLE = 220,
    STATE_ANSWER_BIND_CONSOLE = 221,
    STATE_OTHER_CONSOLE = 230,
    STATE_OTHER_CONSOLE_WAIT = 231,
    STATE_ASK_UPDATE = 232,
    STATE_ANSWER_UPDATE = 233,
    STATE_ROSTER_WILL_CLEAR = 234,
    STATE_ROSTER_WILL_CLEAR_WAIT = 235,
    STATE_ASK_STILL_UPDATE = 236,
    STATE_ANSWER_STILL_UPDATE = 237,
    STATE_CLEAR_ROSTER = 238,
    STATE_ASK_CONNECT = 250,
    STATE_ANSWER_CONNECT = 251,

    STATE_CONNECT = 300,
    STATE_LOG_IN = 301,
    STATE_LOGGING_IN = 302,
    STATE_SAVE_USER_INFO = 310,
    STATE_SAVING_USER_INFO = 311,
    STATE_CONSOLE_BOUND = 320,
    STATE_CONSOLE_BOUND_WAIT = 321,
    STATE_CHECK_NAME = 400,
    STATE_NAME_REFUSED = 410,
    STATE_NAME_REFUSED_WAIT = 411,
    STATE_UPDATE_FRIENDS = 450,
    STATE_UPDATING_FRIENDS = 451,

    STATE_SEARCH = 500,
    STATE_SEARCHING = 501,
    STATE_CANCELLING_SEARCH = 502,
    STATE_PLAYER_FOUND = 505,
    STATE_PLAYER_FOUND_WAIT = 506,      /* for PLAYER_FOUND_TIME frames */
    STATE_CLOSE_FOR_JOB = 510,
    STATE_START_JOB = 511,
    STATE_ASK_DISCONNECT = 520,
    STATE_ANSWER_DISCONNECT = 521,
    STATE_JOB = 600,
    STATE_FADE_IN_AFTER_JOB = 601,

    STATE_DISCONNECT = 700,
    STATE_CLOSE_SESSION = 701,
    STATE_CLOSING_SESSION = 702,
    STATE_DISCONNECTED = 703,
    STATE_DISCONNECTED_WAIT = 704,

    STATE_ERROR = 800,                  /* until the job has ended too */
    STATE_OPEN_FOR_ERROR = 801,
    STATE_FADE_IN_FOR_ERROR = 802,
    STATE_SHOW_ERROR = 810,
    STATE_SHOW_ERROR_WAIT = 811,

    STATE_SAVE_ROSTER = 900,
    STATE_SAVING_ROSTER = 901,
    STATE_FADE_OUT = 910,
    STATE_CLOSE = 911,
    STATE_CLOSING = 912,
    STATE_OVER = 913
};

enum {
    BUFFER_SIZE = 0x800,                /* for what the partner sends */
    BUFFER_SIZE_MATCHING = 0x3d80,      /* room for a WirelessParty */
    PLAYER_FOUND_TIME = 120,            /* frames */
    ERROR_PLAYER_LEFT = -1              /* own number beside those of the library */
};

/* ---- types ---- */

/* the task WifiConnection_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 state;                  /* 0x1c */
    s32 errorCode;              /* 0x20: of the library, or ERROR_PLAYER_LEFT */
    s32 hasFailed;              /* 0x24 */
    s32 canShowError;           /* 0x28: the job knows about the error and has left the screens */
    s32 isJobStarted;           /* 0x2c: from then on the screens belong to the job */
    s32 isJobDone;              /* 0x30 */
    s32 saveResult;             /* 0x34: SAVE_DIALOG_ */
    s32 connectionState;        /* 0x38: CONNECTION_, for WifiConnection_GetState */
    s32 job;                    /* 0x3c: LINK_JOB_ */
    s32 partner;                /* 0x40: LINK_WITH_ */
    s32 sessionKey;             /* 0x44: the job again; both players must have the same one */
    s32 grade;                  /* 0x48: the match key "grade": players with the nearest number are preferred; always 0 */
    s32 framesLeft;             /* 0x4c */
} WifiConnectionTask;

/* ---- the functions of this file ---- */

WifiConnectionTask *WifiConnection_GetTask(void);
void WifiConnection_ShowJob(WifiConnectionTask *task);
void WifiConnection_OpenScreen(void);
void WifiConnection_CloseScreen(void);
void WifiConnection_Init(WifiConnectionTask *task);
void WifiConnection_End(void);
void WifiConnection_Task(void);
u16 WifiError_GetText(s32 errorCode);

/* ---- tables and variables ---- */

/* 0x0211C064 */
const OwnName gWifiEmptyName = {
    { LETTER_END, LETTER_END, LETTER_END, LETTER_END, LETTER_END, LETTER_END, LETTER_END, LETTER_END }
};

/* 0x021F8180 Number of the task, 0 = none */
s32 gWifiConnectionTask;

/* ---- functions ---- */

/* 0x020D6114 The task, 0 = none */
WifiConnectionTask *WifiConnection_GetTask(void)
{
    if (gWifiConnectionTask != 0) {
        return Task_GetById(gWifiConnectionTask);
    }
    return 0;
}

/* 0x020D6138 Shows what is being connected for: job and partner. A battle against anybody shows nothing. */
void WifiConnection_ShowJob(WifiConnectionTask *task)
{
    switch (task->job) {
    case LINK_JOB_BATTLE:
        if (task->partner == LINK_WITH_FRIEND) {
            LinkTitle_ShowBoth(LINK_TITLE_WIFI, LINK_TITLE_WIFI_BATTLE);
        }
        break;
    case LINK_JOB_MATCHING:
        if (task->partner == LINK_WITH_FRIEND) {
            LinkTitle_ShowBoth(LINK_TITLE_WIFI, LINK_TITLE_MATCHING_FRIEND);
        } else if (task->partner == LINK_WITH_ANYBODY) {
            LinkTitle_ShowBoth(LINK_TITLE_WIFI, LINK_TITLE_MATCHING_ANYBODY);
        }
        break;
    }
}

/* 0x020D61A4 Opens the screen; Connection_Start calls it */
void WifiConnection_Start(s32 job, s32 partner, s32 grade)
{
    WifiConnectionTask *task = Task_Create(WifiConnection_Task, 0x110);

    task->onEnd = WifiConnection_End;
    task->state = STATE_OPEN;
    task->errorCode = 0;
    task->hasFailed = 0;
    task->canShowError = 0;
    task->isJobStarted = 0;
    task->isJobDone = 0;
    task->sessionKey = job;
    task->grade = grade;
    task->job = job;
    task->partner = partner;
    WifiConnection_Init(task);
    gWifiConnectionTask = Task_GetId(task);
}

/* 0x020D621C CONNECTION_: what the job has to know */
s32 WifiConnection_GetState(void)
{
    WifiConnectionTask *task = WifiConnection_GetTask();

    if (task == NULL) {
        return CONNECTION_BUSY;
    }
    return task->connectionState;
}

/* 0x020D6234 The job gives the screens back. CONNECTION_SHOW_ERROR: shows why the connection broke; CONNECTION_HANG_UP: the job is
 * done */
void WifiConnection_Resume(s32 reason)
{
    WifiConnectionTask *task = WifiConnection_GetTask();

    if (task == NULL) {
        return;
    }
    if (reason == CONNECTION_SHOW_ERROR) {
        if (task->hasFailed == 1) {
            task->canShowError = 1;
        }
        if (Link_HasFailed() != 0) {
            task->hasFailed = 1;
            task->canShowError = 1;
            task->state = STATE_ERROR;
        }
    }
    if (reason == CONNECTION_HANG_UP && task->isJobStarted == 1) {
        task->isJobDone = 1;
    }
}

/* 0x020D6298 Closes the screen */
void WifiConnection_Stop(void)
{
    if (gWifiConnectionTask != 0) {
        Task_EndById(gWifiConnectionTask);
    }
}

/* 0x020D62B8 1 = the screen is closed */
s32 WifiConnection_IsClosed(void)
{
    return gWifiConnectionTask == 0;
}

/* 0x020D62D4 Clears the screens, loads the font, sets the dialogs, makes the icon but hides it */
void WifiConnection_OpenScreen(void)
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
    Font_LoadSub(FONT_00, -1, 15);
    LinkDialog_SetStyle(1, 5, 6);
    LinkDialog_SetTextTable(LINK_TEXTS_WIRELESS);
    LinkIcon_Create(LINK_ICON_WIFI, LINK_ICON_BOTTOM_RIGHT, 0);
    LinkIcon_MakeInvisible();
}

/* 0x020D638C Takes that back */
void WifiConnection_CloseScreen(void)
{
    LinkIcon_Delete();
    Font_ReleaseSub(FONT_00);
    Screen_ClearMain();
    Screen_ClearSub();
}

/* 0x020D63A8 Start of the task */
void WifiConnection_Init(WifiConnectionTask *task)
{
    WifiConnection_OpenScreen();
    task->connectionState = CONNECTION_BUSY;
    task->state = STATE_OPEN;
}

/* 0x020D63C4 Runs when the task ends */
void WifiConnection_End(void)
{
    Task_GetCurrent();
    WifiConnection_CloseScreen();
    gWifiConnectionTask = 0;
}

/* 0x020D63E4 The task: saves, asks about the user information, logs in, looks for a player, lets the job run, hangs up, saves the
 * friend list if it has changed. After the states it looks for errors of the session. */
void WifiConnection_Task(void)
{
    WifiConnectionTask *task = Task_GetCurrent();
    s32 value;                  /* size of the buffer, or an answer */
    u16 textId;
    u16 length;
    OwnName name;

    task->connectionState = CONNECTION_BUSY;
    switch (task->state) {
    case STATE_OPEN:
        Backdrop_Start(0, 0, 0);
        LinkTitle_Start(2, 0);
        WifiConnection_ShowJob(task);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = STATE_FADE_IN;
        break;
    case STATE_FADE_IN:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            break;
        }
        SaveDialog_Start(SAVE_DIALOG_SUB | SAVE_DIALOG_ASK | SAVE_DIALOG_FOR_LINK, 5, 6, 0);
        task->state = STATE_SAVING;
        break;
    case STATE_SAVING:
        task->saveResult = SaveDialog_GetResult();
        if (task->saveResult == SAVE_DIALOG_RUNNING) {
            break;
        }
        if (task->saveResult == SAVE_DIALOG_SAVED) {
            task->state = STATE_OPEN_SESSION;
        } else {
            task->state = STATE_SAVE_ROSTER;
        }
        break;
    case STATE_OPEN_SESSION:
        value = BUFFER_SIZE;
        if (task->sessionKey == LINK_JOB_MATCHING) {
            value = BUFFER_SIZE_MATCHING;
        }
        Session_SetMode(WIRELESS_MODE_WIFI, value);
        Session_Command(WIRELESS_CMD_OPEN, task->sessionKey);
        Session_SetRoster(gSaveData.friendRoster);
        name = gWifiEmptyName;
        for (length = 0; gSaveData.name[length] != (s16)LETTER_END; length++) {
        }
        Letters_ToUnicode((u16 *)gSaveData.name, name.letters, length);
        Session_SetName(name.letters, length);
        if (Session_Test(WIRELESS_IS_USER_DATA_LOST) == 1) {
            task->state = STATE_USER_INFO_ERASED;
            break;
        }
        if (FriendRoster_HasNoProfile(gSaveData.friendRoster) == 1) {
            task->state = STATE_ASK_BIND_CONSOLE;
            break;
        }
        if (FriendRoster_IsOwnConsole(gSaveData.friendRoster) == 0) {
            task->state = STATE_OTHER_CONSOLE;
        } else {
            task->state = STATE_ASK_CONNECT;
        }
        break;
    case STATE_USER_INFO_ERASED:
        LinkDialog_ShowFull(WIRELESS_TEXT_USER_INFO_ERASED, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_USER_INFO_ERASED_WAIT;
        break;
    case STATE_USER_INFO_ERASED_WAIT:
        if (LinkDialog_GetAnswer(0) == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        Session_Command(WIRELESS_CMD_CLOSE, 0);
        task->state = STATE_GIVE_UP;
        break;
    case STATE_GIVE_UP:
        if (Session_Test(WIRELESS_IS_CLOSED) != 0) {
            task->state = STATE_SAVE_ROSTER;
        }
        break;
    case STATE_ASK_BIND_CONSOLE:
        LinkDialog_ShowFull(WIRELESS_TEXT_ASK_BIND_CONSOLE, ANSWER_NO);
        task->state = STATE_ANSWER_BIND_CONSOLE;
        break;
    case STATE_ANSWER_BIND_CONSOLE:
        value = LinkDialog_GetAnswer(1);
        if (value == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        if (value == ANSWER_YES) {
            task->state = STATE_CONNECT;
            break;
        }
        Session_Command(WIRELESS_CMD_CLOSE, 0);
        task->state = STATE_GIVE_UP;
        break;
    case STATE_OTHER_CONSOLE:
        LinkDialog_ShowFull(WIRELESS_TEXT_OTHER_CONSOLE, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_OTHER_CONSOLE_WAIT;
        break;
    case STATE_OTHER_CONSOLE_WAIT:
        if (LinkDialog_GetAnswer(0) == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        task->state = STATE_ASK_UPDATE;
        break;
    case STATE_ASK_UPDATE:
        LinkDialog_ShowFull(WIRELESS_TEXT_ASK_UPDATE_USER_INFO, ANSWER_NO);
        task->state = STATE_ANSWER_UPDATE;
        break;
    case STATE_ANSWER_UPDATE:
        value = LinkDialog_GetAnswer(1);
        if (value == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        if (value == ANSWER_YES) {
            task->state = STATE_ROSTER_WILL_CLEAR;
            break;
        }
        Session_Command(WIRELESS_CMD_CLOSE, 0);
        task->state = STATE_GIVE_UP;
        break;
    case STATE_ROSTER_WILL_CLEAR:
        LinkDialog_ShowFull(WIRELESS_TEXT_ROSTER_WILL_CLEAR, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_ROSTER_WILL_CLEAR_WAIT;
        break;
    case STATE_ROSTER_WILL_CLEAR_WAIT:
        if (LinkDialog_GetAnswer(0) == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        task->state = STATE_ASK_STILL_UPDATE;
        break;
    case STATE_ASK_STILL_UPDATE:
        LinkDialog_Show(WIRELESS_TEXT_ASK_STILL_UPDATE, ANSWER_NO);
        task->state = STATE_ANSWER_STILL_UPDATE;
        break;
    case STATE_ANSWER_STILL_UPDATE:
        value = LinkDialog_GetAnswer(1);
        if (value == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        if (value == ANSWER_YES) {
            task->state = STATE_CLEAR_ROSTER;
        } else {
            task->state = STATE_OTHER_CONSOLE;
        }
        break;
    case STATE_CLEAR_ROSTER:
        FriendRoster_Init(gSaveData.friendRoster, 1);
        task->state = STATE_CONNECT;
        break;
    case STATE_ASK_CONNECT:
        LinkDialog_Show(WIRELESS_TEXT_ASK_CONNECT_WIFI, ANSWER_NO);
        task->state = STATE_ANSWER_CONNECT;
        break;
    case STATE_ANSWER_CONNECT:
        value = LinkDialog_GetAnswer(1);
        if (value == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        if (value == ANSWER_YES) {
            task->state = STATE_CONNECT;
            break;
        }
        Session_Command(WIRELESS_CMD_CLOSE, 0);
        task->state = STATE_GIVE_UP;
        break;
    case STATE_CONNECT:
        LinkIcon_MakeVisible();
        LinkDialog_ShowFull(WIRELESS_TEXT_CONNECTING_WIFI, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_LOG_IN;
        break;
    case STATE_LOG_IN:
        if (LinkDialog_IsMoving() == 1) {
            break;
        }
        Session_Command(WIRELESS_CMD_LOG_IN, 0);
        task->state = STATE_LOGGING_IN;
        break;
    case STATE_LOGGING_IN:
        if (Session_Test(WIRELESS_IS_LOGGED_IN) == 0) {
            break;
        }
        if (FriendRoster_IsChanged(gSaveData.friendRoster) != 0) {
            task->state = STATE_SAVE_USER_INFO;
            break;
        }
        LinkDialog_Close();
        task->state = STATE_CHECK_NAME;
        break;
    case STATE_SAVE_USER_INFO:
        FriendRoster_ClearChanged(gSaveData.friendRoster);
        SaveDialog_Start(SAVE_DIALOG_SUB | SAVE_DIALOG_SILENT, 5, 6, 0);
        task->state = STATE_SAVING_USER_INFO;
        break;
    case STATE_SAVING_USER_INFO:
        task->saveResult = SaveDialog_GetResult();
        if (task->saveResult == SAVE_DIALOG_RUNNING) {
            break;
        }
        if (task->saveResult != SAVE_DIALOG_SAVED) {
            task->state = STATE_SAVE_ROSTER;
            break;
        }
        LinkDialog_Close();
        task->state = STATE_CONSOLE_BOUND;
        break;
    case STATE_CONSOLE_BOUND:
        LinkDialog_ShowFull(WIRELESS_TEXT_CONSOLE_BOUND, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_CONSOLE_BOUND_WAIT;
        break;
    case STATE_CONSOLE_BOUND_WAIT:
        if (LinkDialog_GetAnswer(0) == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        task->state = STATE_CHECK_NAME;
        break;
    case STATE_CHECK_NAME:
        if (Session_Test(WIRELESS_IS_NAME_REFUSED) == 1) {
            task->state = STATE_NAME_REFUSED;
        } else {
            task->state = STATE_UPDATE_FRIENDS;
        }
        break;
    case STATE_NAME_REFUSED:
        LinkDialog_ShowFull(WIRELESS_TEXT_NAME_REFUSED, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_NAME_REFUSED_WAIT;
        break;
    case STATE_NAME_REFUSED_WAIT:
        if (LinkDialog_GetAnswer(0) == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        task->state = STATE_DISCONNECT;
        break;
    case STATE_UPDATE_FRIENDS:
        Session_Command(WIRELESS_CMD_UPDATE_FRIENDS, 0);
        task->state = STATE_UPDATING_FRIENDS;
        break;
    case STATE_UPDATING_FRIENDS:
        if (Session_Test(WIRELESS_IS_FRIENDS_UPDATED) != 0) {
            task->state = STATE_SEARCH;
        }
        break;
    case STATE_SEARCH:
        if (task->partner == LINK_WITH_FRIEND) {
            Session_Command(WIRELESS_CMD_MATCH_FRIEND, task->grade);
            textId = WIRELESS_TEXT_SEARCHING_FRIEND;
        } else if (task->partner == LINK_WITH_ANYBODY) {
            Session_Command(WIRELESS_CMD_MATCH_ANYBODY, task->grade);
            textId = WIRELESS_TEXT_SEARCHING_ANYBODY;
        }
        LinkDialog_Show(textId, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_SEARCHING;
        break;
    case STATE_SEARCHING:
        if (Session_Test(WIRELESS_IS_CONNECTED) == 1) {
            LinkDialog_Close();
            task->state = STATE_PLAYER_FOUND;
            break;
        }
        if (Keys_Pressed() & KEY_B) {
            LinkDialog_Close();
            Session_Command(WIRELESS_CMD_CANCEL_MATCH, 0);
            task->state = STATE_CANCELLING_SEARCH;
        }
        break;
    case STATE_CANCELLING_SEARCH:
        if (Session_Test(WIRELESS_IS_FRIENDS_UPDATED) != 0) {
            task->state = STATE_ASK_DISCONNECT;
        }
        break;
    case STATE_PLAYER_FOUND:
        Sound_PlayEffect(SOUND_PLAYER_FOUND);
        LinkDialog_ShowWide(WIRELESS_TEXT_PLAYER_FOUND, LINK_DIALOG_NO_QUESTION);
        task->framesLeft = PLAYER_FOUND_TIME;
        task->state = STATE_PLAYER_FOUND_WAIT;
        break;
    case STATE_PLAYER_FOUND_WAIT:
        if (task->framesLeft > 0) {
            task->framesLeft--;
            break;
        }
        LinkDialog_Close();
        task->state = STATE_CLOSE_FOR_JOB;
        break;
    case STATE_CLOSE_FOR_JOB:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            break;
        }
        Backdrop_Stop();
        LinkTitle_Stop();
        task->state = STATE_START_JOB;
        break;
    case STATE_START_JOB:
        if (Backdrop_IsOver() == 0 || LinkTitle_IsOver() == 0) {
            break;
        }
        WifiConnection_CloseScreen();
        task->isJobStarted = 1;
        task->connectionState = CONNECTION_READY;
        task->state = STATE_JOB;
        break;
    case STATE_ASK_DISCONNECT:
        LinkDialog_Show(WIRELESS_TEXT_ASK_DISCONNECT, ANSWER_NO);
        task->state = STATE_ANSWER_DISCONNECT;
        break;
    case STATE_ANSWER_DISCONNECT:
        value = LinkDialog_GetAnswer(1);
        if (value == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        if (value == ANSWER_YES) {
            task->state = STATE_DISCONNECT;
        } else {
            task->state = STATE_SEARCH;
        }
        break;
    case STATE_JOB:
        if (task->isJobDone == 0) {
            break;
        }
        WifiConnection_OpenScreen();
        LinkIcon_MakeVisible();
        Backdrop_Start(0, 0, 0);
        LinkTitle_Start(2, 0);
        WifiConnection_ShowJob(task);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = STATE_FADE_IN_AFTER_JOB;
        break;
    case STATE_FADE_IN_AFTER_JOB:
        if (Screen_IsFading(SCREEN_SUB) != 1 && Screen_IsFading(SCREEN_MAIN) != 1) {
            task->state = STATE_DISCONNECT;
        }
        break;
    case STATE_DISCONNECT:
        LinkDialog_ShowFull(WIRELESS_TEXT_DISCONNECTING, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_CLOSE_SESSION;
        break;
    case STATE_CLOSE_SESSION:
        if (LinkDialog_IsMoving() == 1) {
            break;
        }
        Session_Command(WIRELESS_CMD_CLOSE, 0);
        task->state = STATE_CLOSING_SESSION;
        break;
    case STATE_CLOSING_SESSION:
        if (Session_Test(WIRELESS_IS_CLOSED) == 0) {
            break;
        }
        LinkDialog_Close();
        task->state = STATE_DISCONNECTED;
        break;
    case STATE_DISCONNECTED:
        LinkDialog_Show(WIRELESS_TEXT_DISCONNECTED, LINK_DIALOG_NO_QUESTION);
        task->state = STATE_DISCONNECTED_WAIT;
        break;
    case STATE_DISCONNECTED_WAIT:
        if (LinkDialog_GetAnswer(0) == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        Link_RequestSave();
        task->state = STATE_SAVE_ROSTER;
        break;
    case STATE_ERROR:
        if (task->canShowError == 0) {
            break;
        }
        LinkDialog_Close();
        if (task->isJobStarted == 1) {
            task->state = STATE_OPEN_FOR_ERROR;
        } else {
            task->state = STATE_SHOW_ERROR;
        }
        break;
    case STATE_OPEN_FOR_ERROR:
        WifiConnection_OpenScreen();
        LinkIcon_MakeVisible();
        Backdrop_Start(0, 0, 0);
        LinkTitle_Start(2, 0);
        WifiConnection_ShowJob(task);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        task->state = STATE_FADE_IN_FOR_ERROR;
        break;
    case STATE_FADE_IN_FOR_ERROR:
        if (Screen_IsFading(SCREEN_SUB) != 1 && Screen_IsFading(SCREEN_MAIN) != 1) {
            task->state = STATE_SHOW_ERROR;
        }
        break;
    case STATE_SHOW_ERROR:
        TextInsert_SetNumber(0, task->errorCode, 5);
        LinkDialog_ShowFull(WifiError_GetText(task->errorCode), LINK_DIALOG_NO_QUESTION);
        task->state = STATE_SHOW_ERROR_WAIT;
        break;
    case STATE_SHOW_ERROR_WAIT:
        if (LinkDialog_GetAnswer(0) == ANSWER_WAITING) {
            break;
        }
        LinkDialog_Close();
        task->state = STATE_DISCONNECT;
        break;
    case STATE_SAVE_ROSTER:
        LinkIcon_MakeInvisible();
        FriendRoster_CloseGaps(gSaveData.friendRoster);
        if (FriendRoster_IsChanged(gSaveData.friendRoster) == 0) {
            task->state = STATE_FADE_OUT;
            break;
        }
        FriendRoster_ClearChanged(gSaveData.friendRoster);
        SaveDialog_Start(SAVE_DIALOG_SUB, 5, 6, 0);
        task->state = STATE_SAVING_ROSTER;
        break;
    case STATE_SAVING_ROSTER:
        task->saveResult = SaveDialog_GetResult();
        if (task->saveResult == SAVE_DIALOG_RUNNING) {
            break;
        }
        if (task->saveResult == SAVE_DIALOG_SAVED) {
            task->state = STATE_FADE_OUT;
        }
        break;
    case STATE_FADE_OUT:
        Session_SetMode(WIRELESS_MODE_NONE, 0);
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_CLOSE;
        break;
    case STATE_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            break;
        }
        Backdrop_Stop();
        LinkTitle_Stop();
        task->state = STATE_CLOSING;
        break;
    case STATE_CLOSING:
        if (Backdrop_IsOver() != 0 && LinkTitle_IsOver() != 0) {
            task->state = STATE_OVER;
        }
        break;
    case STATE_OVER:
        task->connectionState = CONNECTION_OVER;
        break;
    }

    if (Session_Test(WIRELESS_IS_CLOSED) != 0 || task->hasFailed != 0) {
        return;
    }
    if (Session_Test(WIRELESS_HAS_ERROR) == 1) {
        task->errorCode = Session_GetLastError();
        task->state = STATE_ERROR;
        task->hasFailed = 1;
        task->canShowError = 0;
        task->connectionState = CONNECTION_FAILED;
    }
    if (Session_Test(WIRELESS_IS_PARTNER_SILENT) != 1) {
        return;
    }
    task->errorCode = Session_GetLastError();
    if (task->errorCode == 0) {
        task->errorCode = ERROR_PLAYER_LEFT;
    }
    task->state = STATE_ERROR;
    task->hasFailed = 1;
    task->canShowError = 0;
    task->connectionState = CONNECTION_FAILED;
}

/* 0x020D7334 Which text explains an error. errorCode: the number that the text shows to the player, ERROR_PLAYER_LEFT, or 0 = an
 * error without a number */
u16 WifiError_GetText(s32 errorCode)
{
    if (errorCode < 0) {
        return WIRELESS_TEXT_PLAYER_LEFT;
    }
    if (errorCode == 0) {
        return WIRELESS_TEXT_LINK_ERROR;
    }
    if ((errorCode >= 20000 && errorCode <= 20100) || (errorCode >= 20102 && errorCode <= 20107) || errorCode == 20109 ||
        (errorCode >= 20111 && errorCode <= 20999) || (errorCode >= 52004 && errorCode <= 52099) ||
        (errorCode >= 52104 && errorCode <= 52199) || (errorCode >= 52204 && errorCode <= 52299) ||
        (errorCode >= 52300 && errorCode <= 52399) || (errorCode >= 53000 && errorCode <= 53099) ||
        (errorCode >= 53100 && errorCode <= 53199) || (errorCode >= 53200 && errorCode <= 53299)) {
        return WIRELESS_TEXT_WIFI_UNABLE;
    }
    if (errorCode == 20101 || (errorCode >= 23000 && errorCode <= 23999)) {
        return WIRELESS_TEXT_WIFI_BUSY;
    }
    if (errorCode == 20108) {
        return WIRELESS_TEXT_WIFI_ID_REMOVED;
    }
    if (errorCode == 20110) {
        return WIRELESS_TEXT_WIFI_DISCONTINUED;
    }
    if (errorCode >= 51200 && errorCode <= 51299) {
        return WIRELESS_TEXT_ACCESS_POINT_BUSY;
    }
    if (errorCode >= 50000 && errorCode <= 50099) {
        return WIRELESS_TEXT_NO_ACCESS_POINT;
    }
    if ((errorCode >= 51000 && errorCode <= 51099) || (errorCode >= 51100 && errorCode <= 51102) ||
        (errorCode >= 51104 && errorCode <= 51199) || (errorCode >= 51200 && errorCode <= 51399)) {
        return WIRELESS_TEXT_NOT_COMPATIBLE;
    }
    if (errorCode == 51103) {
        return WIRELESS_TEXT_CHECK_SETTINGS;
    }
    if ((errorCode >= 52000 && errorCode <= 52003) || (errorCode >= 52100 && errorCode <= 52103) ||
        (errorCode >= 52200 && errorCode <= 52203)) {
        return WIRELESS_TEXT_CHECK_ACCESS_POINT;
    }
    if (errorCode == 80430) {
        return WIRELESS_TEXT_NO_RESPONSE;
    }
    return WIRELESS_TEXT_WIFI_ERROR;
}

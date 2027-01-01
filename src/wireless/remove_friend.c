/* arm9 0x020D43F4-0x020D49C8, 5 functions: RemoveFriend_, the screen that removes entries of the friend list. */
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

/* RemoveFriendTask.state. ..._WAIT = the message stays until the player confirms it. */
enum {
    STATE_OPEN = 0,
    STATE_CHECK_ROSTER = 1,
    STATE_OPEN_LIST = 100,
    STATE_LIST_FADE_IN = 101,
    STATE_LIST = 102,
    STATE_LIST_FADE_OUT = 103,
    STATE_CLOSE_LIST = 104,
    STATE_NO_FRIENDS = 200,
    STATE_NO_FRIENDS_WAIT = 201,
    STATE_ASK_REMOVE = 300,
    STATE_ANSWER_REMOVE = 301,
    STATE_REMOVE = 302,
    STATE_REMOVED_WAIT = 303,
    STATE_SAVE = 304,
    STATE_SAVING = 305,
    STATE_CLOSE = 400,
    STATE_END = 401
};

enum {
    NO_MUSIC = -1               /* Sound_GetMusic */
};

/* ---- types ---- */

/* the task RemoveFriend_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 state;                  /* 0x1c */
    s32 friendIndex;            /* 0x20: row of the list; used as place in the friend list too */
    s32 saveResult;             /* 0x24: SAVE_DIALOG_ */
} RemoveFriendTask;

/* ---- the functions of this file (the others stand in the shared headers) ---- */

void RemoveFriend_Init(RemoveFriendTask *task);
void RemoveFriend_End(void);
void RemoveFriend_Task(void);

/* ---- variables ---- */

/* 0x021F815C Number of the task, 0 = none */
u32 gRemoveFriendTask;

/* ---- functions ---- */

/* 0x020D43F4 Opens the screen */
void RemoveFriend_Start(void)
{
    RemoveFriendTask *task = Task_Create(RemoveFriend_Task, 0x110);

    task->onEnd = RemoveFriend_End;
    task->state = STATE_OPEN;
    RemoveFriend_Init(task);
    gRemoveFriendTask = Task_GetId(task);
}

/* 0x020D443C 1 = the screen is closed */
s32 RemoveFriend_IsClosed(void)
{
    return gRemoveFriendTask == 0;
}

/* 0x020D4458 Clears the screens and loads the fonts */
void RemoveFriend_Init(RemoveFriendTask *task)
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
    Font_LoadSub(FONT_00, -1, 0xf);
    Font_LoadSub(FONT_S, -1, 0xf);
    task->state = STATE_OPEN;
}

/* 0x020D4500 Runs when the task ends */
void RemoveFriend_End(void)
{
    Task_GetCurrent();
    Font_ReleaseSub(FONT_00);
    Font_ReleaseSub(FONT_S);
    Screen_ClearMain();
    Screen_ClearSub();
    gRemoveFriendTask = 0;
}

/* 0x020D4534 The task: list, question, removing, saving, and again from the list on until the player goes back or nobody is left */
void RemoveFriend_Task(void)
{
    RemoveFriendTask *task = Task_GetCurrent();
    s32 listAnswer;
    s32 answer;

    switch (task->state) {
    case STATE_OPEN:
        Backdrop_Start(0, 0, 0);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        Sound_PlayMusic(MUSIC_MENU);
        task->state = STATE_CHECK_ROSTER;
        /* goes on with the next state in the same frame */
    case STATE_CHECK_ROSTER:
        if (FriendRoster_Count(gSaveData.friendRoster) == 0) {
            task->state = STATE_NO_FRIENDS;
            return;
        }
        task->state = STATE_OPEN_LIST;
        return;

    case STATE_OPEN_LIST:
        FriendList_Start();
        FriendList_SetMode(FRIEND_LIST_PAUSED);
        task->state = STATE_LIST_FADE_IN;
        return;

    case STATE_LIST_FADE_IN:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        FriendList_SetMode(FRIEND_LIST_ACTIVE);
        task->state = STATE_LIST;
        return;

    case STATE_LIST:
        listAnswer = FriendList_GetAnswer();
        if (listAnswer == FRIEND_LIST_NOTHING) {
            return;
        }
        if (listAnswer == FRIEND_LIST_BACK) {
            FriendList_SetMode(FRIEND_LIST_PAUSED);
            Screen_FadeOut(SCREEN_MAIN, 0, 4);
            Screen_FadeOut(SCREEN_SUB, 0, 4);
            task->state = STATE_LIST_FADE_OUT;
            return;
        }
        task->friendIndex = FriendList_GetChoice();
        if (task->friendIndex < 0) {
            return;
        }
        FriendList_SetMode(FRIEND_LIST_PAUSED);
        task->state = STATE_ASK_REMOVE;
        return;

    case STATE_LIST_FADE_OUT:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        FriendList_Stop();
        task->state = STATE_CLOSE_LIST;
        return;

    case STATE_CLOSE_LIST:
        if (FriendList_IsClosed() != 0) {
            task->state = STATE_CLOSE;
        }
        return;

    case STATE_ASK_REMOVE:
        TextInsert_SetText(0, FriendList_GetChosenName());
        Dialog_Open(Wireless_GetText(WIRELESS_TEXT_ASK_REMOVE), ANSWER_NO, 6, 5, DIALOG_WIDE_TEXT);
        task->state = STATE_ANSWER_REMOVE;
        return;

    case STATE_ANSWER_REMOVE:
        answer = Dialog_GetAnswer();
        if (Dialog_IsWindowMoving() == 0 && (Keys_Pressed() & KEY_B) != 0) {
            answer = ANSWER_NO;
        }
        if (answer == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        if (answer == ANSWER_NO) {
            task->state = STATE_LIST_FADE_IN;
            return;
        }
        FriendList_Stop();
        task->state = STATE_REMOVE;
        return;

    case STATE_REMOVE:
        if (FriendList_IsClosed() == 0) {
            return;
        }
        FriendRoster_Remove(gSaveData.friendRoster, task->friendIndex);
        Dialog_Open(Wireless_GetText(WIRELESS_TEXT_REMOVED), 1, 6, 5, DIALOG_NO_QUESTION);
        task->state = STATE_REMOVED_WAIT;
        return;

    case STATE_REMOVED_WAIT:
        if (Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_SAVE;
        return;

    case STATE_SAVE:
        FriendRoster_ClearChanged(gSaveData.friendRoster);
        SaveDialog_Start(SAVE_DIALOG_SUB, 5, 6, 0);
        task->state = STATE_SAVING;
        return;

    case STATE_SAVING:
        task->saveResult = SaveDialog_GetResult();
        if (task->saveResult != SAVE_DIALOG_RUNNING) {
            task->state = STATE_CHECK_ROSTER;
        }
        return;

    case STATE_NO_FRIENDS:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Dialog_Open(Wireless_GetText(WIRELESS_TEXT_NO_FRIENDS), 0, 6, 5, DIALOG_NO_QUESTION);
        task->state = STATE_NO_FRIENDS_WAIT;
        return;

    case STATE_NO_FRIENDS_WAIT:
        if (Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_CLOSE;
        return;

    case STATE_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Sound_StopMusic();
        Backdrop_Stop();
        task->state = STATE_END;
        return;

    case STATE_END:
        if (Backdrop_IsOver() != 0 && Sound_GetMusic() == NO_MUSIC) {
            Task_EndById(gRemoveFriendTask);
        }
        return;
    }
}

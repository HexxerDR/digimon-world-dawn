/* arm9 0x020D3BD0-0x020D43F4, 5 functions: AddFriend_, the screen on which the player enters a friend code and a name. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/sound.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* AddFriendTask.state. ..._WAIT = the message stays until the player confirms it. */
enum {
    STATE_OPEN = 0,
    STATE_ROSTER_FULL = 100,
    STATE_ROSTER_FULL_WAIT = 101,
    STATE_OPEN_CODE_ENTRY = 200,
    STATE_CODE_ENTRY = 201,
    STATE_CODE_REFUSED = 300,
    STATE_CODE_REFUSED_WAIT = 301,
    STATE_ASK_FOR_NAME = 400,
    STATE_ASK_FOR_NAME_WAIT = 401,
    STATE_NAME_ENTRY = 402,
    STATE_ADDED_WAIT = 403,
    STATE_ASK_QUIT = 500,
    STATE_ANSWER_QUIT = 501,
    STATE_SAVE = 600,
    STATE_SAVING = 601,
    STATE_FADE_OUT = 602,
    STATE_CLOSE = 603,
    STATE_END = 604
};

enum {
    CODE_LENGTH = 12,
    NAME_LENGTH = 5,
    CODE_CAN_BE_ADDED = 0,      /* FriendRoster_CheckCode, else FRIEND_KNOWN and its sisters */
    TYPED_FRIEND_KIND = 0x12,   /* FriendName.version of an entry whose game is not known: FriendList_Draw shows animation 2 for it */
    NO_MUSIC = -1               /* Sound_GetMusic */
};

/* ---- types ---- */

/* the task AddFriend_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 state;                  /* 0x1c */
    u8 pad20[4];
    u16 codeLetters[CODE_LENGTH + 1];   /* 0x24: what the player typed, LETTER_END = nothing */
    u16 name[7];                /* 0x3e: NAME_LENGTH letters and LETTER_END; the last place is not used */
    unsigned long long code;    /* 0x4c */
    u16 messageId;              /* 0x54: WIRELESS_TEXT_, why the code is refused */
    u8 pad56[2];
    s32 saveResult;             /* 0x58: SAVE_DIALOG_ */
} AddFriendTask;

/* ---- the functions of this file (the others stand in the shared headers) ---- */

void AddFriend_Init(AddFriendTask *task);
void AddFriend_End(void);
void AddFriend_Task(void);

/* ---- variables ---- */

/* 0x021F8158 Number of the task, 0 = none */
u32 gAddFriendTask;

/* ---- functions ---- */

/* 0x020D3BD0 Opens the screen */
void AddFriend_Start(void)
{
    AddFriendTask *task = Task_Create(AddFriend_Task, 0x110);

    task->onEnd = AddFriend_End;
    task->state = STATE_OPEN;
    AddFriend_Init(task);
    gAddFriendTask = Task_GetId(task);
}

/* 0x020D3C18 1 = the screen is closed */
s32 AddFriend_IsClosed(void)
{
    return gAddFriendTask == 0;
}

/* 0x020D3C34 Clears the screens, loads the font, empties code and name */
void AddFriend_Init(AddFriendTask *task)
{
    s32 bg;
    s32 i;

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
    for (i = 0; i < CODE_LENGTH + 1; i++) {
        task->codeLetters[i] = LETTER_END;
    }
    for (i = 0; i < NAME_LENGTH + 1; i++) {
        task->name[i] = LETTER_END;
    }
    task->state = STATE_OPEN;
}

/* 0x020D3D08 Runs when the task ends */
void AddFriend_End(void)
{
    Task_GetCurrent();
    Font_ReleaseSub(FONT_00);
    Screen_ClearMain();
    Screen_ClearSub();
    gAddFriendTask = 0;
}

/* 0x020D3D34 The task: code, name, new entry of the friend list, saving. An empty code leads to the question whether to quit. */
void AddFriend_Task(void)
{
    AddFriendTask *task = Task_GetCurrent();
    FriendName friendName;
    s32 answer;
    s32 i;

    switch (task->state) {
    case STATE_OPEN:
        Backdrop_Start(0, 0, 0);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        Sound_PlayMusic(MUSIC_MENU);
        if (FriendRoster_Count(gSaveData.friendRoster) == MAX_FRIENDS) {
            task->state = STATE_ROSTER_FULL;
        } else {
            task->state = STATE_OPEN_CODE_ENTRY;
        }
        if ((Keys_Held() & KEY_DEBUG) != 0) {
            task->state = STATE_ROSTER_FULL;
        }
        return;
    case STATE_ROSTER_FULL:
        Dialog_Open(Wireless_GetText(WIRELESS_TEXT_ROSTER_FULL), 1, 6, 5, DIALOG_WIDE_TEXT | DIALOG_NO_QUESTION);
        task->state = STATE_ROSTER_FULL_WAIT;
        return;
    case STATE_ROSTER_FULL_WAIT:
        if (Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_SAVE;
        return;
    case STATE_OPEN_CODE_ENTRY:
        NameEntry_SetUp(NAME_ENTRY_FRIEND_CODE, NAME_ENTRY_FROM_MENU, CODE_LENGTH, task->codeLetters);
        NameEntry_UseSubScreen();
        NameEntry_SetPalettes(2, 0);
        NameEntry_Start();
        task->state = STATE_CODE_ENTRY;
        return;
    case STATE_CODE_ENTRY:
        if (NameEntry_IsDone() == 0) {
            return;
        }
        if (task->codeLetters[0] == LETTER_END) {
            task->state = STATE_ASK_QUIT;
            return;
        }
        task->code = FriendCode_FromLetters(task->codeLetters);
        switch (FriendRoster_CheckCode(gSaveData.friendRoster, task->code)) {
        case CODE_CAN_BE_ADDED:
            task->state = STATE_ASK_FOR_NAME;
            return;
        case FRIEND_LIST_FULL:
            task->messageId = WIRELESS_TEXT_CODE_WRONG;
            task->state = STATE_CODE_REFUSED;
            return;
        case FRIEND_KNOWN:
            task->messageId = WIRELESS_TEXT_CODE_KNOWN;
            task->state = STATE_CODE_REFUSED;
            return;
        case FRIEND_CODE_WRONG:
        case FRIEND_DATA_INVALID:
            task->messageId = WIRELESS_TEXT_CODE_WRONG;
            task->state = STATE_CODE_REFUSED;
            return;
        case FRIEND_CODE_OWN:
            task->messageId = WIRELESS_TEXT_CODE_IS_YOURS;
            task->state = STATE_CODE_REFUSED;
            return;
        }
        break;
    case STATE_CODE_REFUSED:
        Dialog_Open(Wireless_GetText(task->messageId), 1, 6, 5, DIALOG_NO_QUESTION);
        Sound_PlayEffect(SOUND_ERROR);
        task->state = STATE_CODE_REFUSED_WAIT;
        return;
    case STATE_CODE_REFUSED_WAIT:
        if (Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_ASK_QUIT;
        return;
    case STATE_ASK_FOR_NAME:
        Dialog_Open(Wireless_GetText(WIRELESS_TEXT_ENTER_NAME), 1, 6, 5, DIALOG_NO_QUESTION);
        task->state = STATE_ASK_FOR_NAME_WAIT;
        return;
    case STATE_ASK_FOR_NAME_WAIT:
        if (Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        NameEntry_SetUp(NAME_ENTRY_FRIEND, NAME_ENTRY_FROM_MENU, NAME_LENGTH, task->name);
        NameEntry_UseSubScreen();
        NameEntry_SetPalettes(2, 0);
        NameEntry_Start();
        task->state = STATE_NAME_ENTRY;
        return;
    case STATE_NAME_ENTRY:
        if (NameEntry_IsDone() == 0) {
            return;
        }
        friendName.version = TYPED_FRIEND_KIND;
        friendName.length = 0;
        for (i = 0; i < FRIEND_NAME_LENGTH; i++) {
            if (task->name[i] == LETTER_END) {
                break;
            }
            friendName.length++;
        }
        Letters_ToUnicode(task->name, friendName.text, friendName.length);
        FriendRoster_AddByCode(gSaveData.friendRoster, task->code, &friendName);
        Dialog_Open(Wireless_GetText(WIRELESS_TEXT_FRIEND_ADDED), 1, 6, 5, DIALOG_NO_QUESTION);
        task->state = STATE_ADDED_WAIT;
        return;
    case STATE_ADDED_WAIT:
        if (Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        task->state = STATE_SAVE;
        return;
    case STATE_ASK_QUIT:
        Dialog_Open(Wireless_GetText(WIRELESS_TEXT_ASK_QUIT_CODE), ANSWER_NO, 6, 5, 0);
        task->state = STATE_ANSWER_QUIT;
        return;
    case STATE_ANSWER_QUIT:
        answer = Dialog_GetAnswer();
        if (Dialog_IsWindowMoving() == 0 && (Keys_Pressed() & KEY_B) != 0) {
            answer = ANSWER_NO;
        }
        if (answer == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        if (answer == ANSWER_YES) {
            task->state = STATE_SAVE;
            return;
        }
        task->state = STATE_OPEN_CODE_ENTRY;
        return;
    case STATE_SAVE:
        if (FriendRoster_IsChanged(gSaveData.friendRoster) == 0) {
            task->state = STATE_FADE_OUT;
            return;
        }
        FriendRoster_ClearChanged(gSaveData.friendRoster);
        SaveDialog_Start(SAVE_DIALOG_SUB, 5, 6, 0);
        task->state = STATE_SAVING;
        return;
    case STATE_SAVING:
        task->saveResult = SaveDialog_GetResult();
        if (task->saveResult != SAVE_DIALOG_RUNNING) {
            task->state = STATE_FADE_OUT;
        }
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
        Sound_StopMusic();
        Backdrop_Stop();
        task->state = STATE_END;
        return;
    case STATE_END:
        if (Backdrop_IsOver() != 0 && Sound_GetMusic() == NO_MUSIC) {
            Task_EndById(gAddFriendTask);
        }
        return;
    }
}

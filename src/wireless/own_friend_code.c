/* arm9 0x020D5760-0x020D5AA4, 5 functions: OwnFriendCode_, the screen that shows the player's own friend code. */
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

/* OwnFriendCodeTask.state */
enum {
    STATE_OPEN = 0,
    STATE_SHOW = 10,
    STATE_SHOW_WAIT = 20,       /* until the player confirms it */
    STATE_CLOSE = 30,
    STATE_END = 40
};

enum {
    CODE_LENGTH = 12,           /* digits of a friend code */
    NO_MUSIC = -1               /* Sound_GetMusic */
};

/* ---- types ---- */

/* the task OwnFriendCode_Task */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 state;                  /* 0x1c */
    unsigned long long code;    /* 0x20: 0 = none yet, the console was never connected to the Wi-Fi Connection */
} OwnFriendCodeTask;

/* ---- the functions of this file (the others stand in the shared headers) ---- */

void OwnFriendCode_Init(OwnFriendCodeTask *task);
void OwnFriendCode_End(void);
void OwnFriendCode_Task(void);

/* ---- variables ---- */

/* 0x021F8164 Number of the task, 0 = none */
u32 gOwnFriendCodeTask;

/* ---- functions ---- */

/* 0x020D5760 Opens the screen */
void OwnFriendCode_Start(void)
{
    OwnFriendCodeTask *task = Task_Create(OwnFriendCode_Task, 0x110);

    task->onEnd = OwnFriendCode_End;
    task->code = 0;
    OwnFriendCode_Init(task);
    gOwnFriendCodeTask = Task_GetId(task);
}

/* 0x020D57AC 1 = the screen is closed */
s32 OwnFriendCode_IsClosed(void)
{
    return gOwnFriendCodeTask == 0;
}

/* 0x020D57C8 Clears the screens, loads the font, gets the code */
void OwnFriendCode_Init(OwnFriendCodeTask *task)
{
    s32 bg;

    Screen_ClearMain();
    Screen_ClearSub();
    Screen_SetMode(11);
    reg_GX_POWCNT &= ~POWCNT_MAIN_ON_TOP;
    for (bg = 0; bg < 4; bg++) {
        Background_SetScrollMain(bg, 0, 0);
        Background_SetScrollSub(bg, 0, 0);
    }
    Window_SetLayersMain(0, 1);
    Window_SetLayersSub(0, 1);
    Font_LoadMain(FONT_00, -1, 0xf);
    task->code = FriendRoster_GetOwnCode(gSaveData.friendRoster);
    task->state = STATE_OPEN;
}

/* 0x020D5874 Runs when the task ends */
void OwnFriendCode_End(void)
{
    Task_GetCurrent();
    Font_ReleaseMain(FONT_00);
    Screen_ClearMain();
    Screen_ClearSub();
    gOwnFriendCodeTask = 0;
}

/* 0x020D58A0 The task: shows the code, or that there is none yet, until the player confirms it */
void OwnFriendCode_Task(void)
{
    OwnFriendCodeTask *task = Task_GetCurrent();
    u16 *codeText;
    u16 *end;

    switch (task->state) {
    case STATE_OPEN:
        Backdrop_Start(0, 0, 0);
        Screen_FadeIn(SCREEN_MAIN, 0, 4);
        Screen_FadeIn(SCREEN_SUB, 0, 4);
        Sound_PlayMusic(MUSIC_MENU);
        task->state = STATE_SHOW;
        break;
    case STATE_SHOW:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        if (task->code == 0) {
            Dialog_Open(Wireless_GetText(WIRELESS_TEXT_NO_CODE_YET), 0, 2, 0,
                        DIALOG_FULL_WIDTH | DIALOG_MAIN | DIALOG_NO_QUESTION);
        } else {
            codeText = Video_AllocForFrame((CODE_LENGTH + 1) * sizeof(u16));
            end = Text_FromNumber64(task->code, CODE_LENGTH, codeText, NUMBER_ZEROS);
            *end = LETTER_END;
            TextInsert_SetText(0, codeText);
            Dialog_Open(Wireless_GetText(WIRELESS_TEXT_YOUR_CODE), 0, 2, 0, DIALOG_MAIN | DIALOG_NO_QUESTION);
        }
        task->state = STATE_SHOW_WAIT;
        break;
    case STATE_SHOW_WAIT:
        if (Dialog_GetAnswer() == ANSWER_WAITING) {
            return;
        }
        Dialog_Close();
        Screen_FadeOut(SCREEN_MAIN, 0, 4);
        Screen_FadeOut(SCREEN_SUB, 0, 4);
        task->state = STATE_CLOSE;
        break;
    case STATE_CLOSE:
        if (Screen_IsFading(SCREEN_SUB) == 1 || Screen_IsFading(SCREEN_MAIN) == 1) {
            return;
        }
        Sound_StopMusic();
        Backdrop_Stop();
        task->state = STATE_END;
        break;
    case STATE_END:
        if (Backdrop_IsOver() != 0 && Sound_GetMusic() == NO_MUSIC) {
            Task_EndById(gOwnFriendCodeTask);
        }
        break;
    }
}

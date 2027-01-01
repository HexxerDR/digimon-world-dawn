/* arm9 0x020E1630-0x020E1998, 5 functions: LinkTrade_, "Trade Digimon" over the connection: first the two profiles, then the trade screen
 * of overlay 12. Main step of LINK_JOB_TRADE in gLinkJobStarts. */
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

/* LinkTradeTask.state. Nothing sets STATE_OLD_OPEN: LinkTrade_Init begins with STATE_PROFILES. The five OLD states are a waiting screen
 * whose text is empty. */
enum {
    STATE_OLD_OPEN = 0,
    STATE_OLD_FADE_IN = 1,
    STATE_OLD_SHOW_TEXT = 2,
    STATE_OLD_WAIT = 3,
    STATE_OLD_CLOSE = 4,
    STATE_PROFILES = 100,
    STATE_PROFILES_WAIT = 101,
    STATE_TRADE = 200,
    STATE_TRADE_WAIT = 300,
    STATE_END = 400
};

enum {
    OLD_WAIT_TIME = 300         /* frames */
};

/* ---- types ---- */

/* the task LinkTrade_Task */
typedef struct LinkTradeTask {
    u8 task[0x10];
    void (*onEnd)(void);        /* 0x10 */
    u8 pad14[8];
    s32 state;                  /* 0x1c */
    s32 wait;                   /* 0x20: frames, only for STATE_OLD_WAIT */
} LinkTradeTask;

/* ---- the functions of this file ---- */

void LinkTrade_Init(LinkTradeTask *task);
void LinkTrade_End(void);
void LinkTrade_Task(void);

/* ---- variables ---- */

/* 0x021FA89C Number of the task, 0 = none */
u32 gLinkTradeTask;

/* ---- functions ---- */

/* 0x020E1630 Starts the trade with the connected player */
void LinkTrade_Start(void)
{
    LinkTradeTask *task = Task_Create(LinkTrade_Task, 0x110);

    task->onEnd = LinkTrade_End;
    LinkTrade_Init(task);
    gLinkTradeTask = Task_GetId(task);
}

/* 0x020E1670 1 = the trade is over */
s32 LinkTrade_IsOver(void)
{
    return gLinkTradeTask == 0;
}

/* 0x020E168C First state */
void LinkTrade_Init(LinkTradeTask *task)
{
    task->state = STATE_PROFILES;
    task->wait = OLD_WAIT_TIME;
}

/* 0x020E16A0 End function of the task */
void LinkTrade_End(void)
{
    Task_GetCurrent();
    Screen_ClearMain();
    Screen_ClearSub();
    gLinkTradeTask = 0;
}

/* 0x020E16C4 Exchange of the profiles, then the trade screen of overlay 12 */
void LinkTrade_Task(void)
{
    LinkTradeTask *task = Task_GetCurrent();
    s32 bg;

    switch (task->state) {
    case STATE_OLD_OPEN:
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
        ProfileExchange_Start(LINK_JOB_TRADE);
        task->state = STATE_PROFILES_WAIT;
        break;
    case STATE_PROFILES_WAIT:
        if (ProfileExchange_IsOver() == 0) {
            return;
        }
        if (Link_HasFailed() == 1) {
            task->state = STATE_END;
        } else {
            task->state = STATE_TRADE;
        }
        break;
    case STATE_TRADE:
        Sound_PlayMusic(MUSIC_MENU);
        TradeScreen_Start();
        task->state = STATE_TRADE_WAIT;
        break;
    case STATE_TRADE_WAIT:
        if (TradeScreen_IsClosed() != 0) {
            task->state = STATE_END;
        }
        break;
    case STATE_END:
        Task_End(Task_GetCurrent());
        break;
    }
}

/* sceneOptMovWait.c (ov03, 0x02237CB8): waits for the other console that gets the settings, on the Wi-Fi setup screen (sceneoptmovwait.c of Nintendo's
 * DWC utility). Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/sceneoptmovwait.c for 0x02237D14, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

/* how the wait ended */
enum { WAIT_CANCELLED, WAIT_ENTERED, WAIT_FAILED };

/* 0x02253AB8 */
u8 sceneoptmovwait_Choose;

void sceneoptmovwait_cbMov(s32 event);
void sceneoptmovwait_endScene2(void);
void sceneoptmovwait_endScene1(void);
void sceneoptmovwait_endScene(void);
void sceneoptmovwait_button(void);
void sceneoptmovwait_draw(void);
void sceneoptmovwait_input(void);
void sceneoptmovwait_procScene(void);
void sceneoptmovwait_procInit2(void);
void sceneoptmovwait_procInit1(void);
void sceneoptmovwait_procInit(void);
void sceneoptmovwait_initGraphics(void);

/* 0x0223813C DWCi_IsFold: the console is closed */
BOOL sceneoptmovwait_DWCi_IsFold(void)
{
    if (Ov03DetectFold()) {
        return TRUE;
    }
    return FALSE;
}

/* 0x022380E8 DWCi_SceneOptMovWait */
void DWCi_SceneOptMovWait(void)
{
    DWCi_MOVlInit(sceneoptmovwait_cbMov);
    sceneoptmovwait_Choose = WAIT_CANCELLED;
    sceneoptmovwait_initGraphics();
    DWCi_CMNlMsgDraw(0x1c);
    DWCi_ANIMElInitEx(0);
    DWCi_SNDlPlay(0xb);
    DWCi_ChangeScene(sceneoptmovwait_procInit);
}

/* 0x0223804C initGraphics */
void sceneoptmovwait_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02238010 procInit */
void sceneoptmovwait_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(sceneoptmovwait_procInit1);
}

/* 0x02237FD8 procInit1 */
void sceneoptmovwait_procInit1(void)
{
    if (DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(1);
        DWCi_ChangeScene(sceneoptmovwait_procInit2);
    }
}

/* 0x02237FA8 procInit2: waits for the button at the bottom */
void sceneoptmovwait_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_ChangeScene(sceneoptmovwait_procScene);
    }
}

/* 0x02237F8C procScene */
void sceneoptmovwait_procScene(void)
{
    sceneoptmovwait_input();
    sceneoptmovwait_draw();
    sceneoptmovwait_button();
}

/* 0x02237F44 input: closing the console counts as the button */
void sceneoptmovwait_input(void)
{
    if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
    } else if (sceneoptmovwait_DWCi_IsFold()) {
        DWCi_BTNlSet(0);
    }
}

/* 0x02237F40 draw */
void sceneoptmovwait_draw(void)
{
}

/* 0x02237F08 button */
void sceneoptmovwait_button(void)
{
    if (DWCi_BTNlGet() == 0) {
        DWCi_SNDlStop();
        DWCi_SNDlPlay(7);
        DWCi_ChangeScene(sceneoptmovwait_endScene);
    }
}

/* 0x02237EC8 endScene */
void sceneoptmovwait_endScene(void)
{
    if (sceneoptmovwait_Choose == WAIT_CANCELLED) {
        DWCi_MOVlEnd();
    }
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(sceneoptmovwait_endScene1);
}

/* 0x02237E38 endScene1 */
void sceneoptmovwait_endScene1(void)
{
    if (DWCi_EFFlCheck(1) != 0) {
        return;
    }
    if (sceneoptmovwait_Choose == WAIT_CANCELLED && !DWCi_MOVlIsEnd()) {
        return;
    }
    DWCi_BTNlEnd();
    if (sceneoptmovwait_Choose == WAIT_CANCELLED) {
        DWCi_EFFlFade(3, 1, 1, 8);
    }
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(sceneoptmovwait_endScene2);
}

/* 0x02237D14 endScene2 (public code) */
void sceneoptmovwait_endScene2(void)
{
    if (DWCi_EFFlCheck(0) != 0) {
        return;
    }
    if (sceneoptmovwait_Choose == WAIT_CANCELLED && DWCi_EFFlCheck(1) != 0) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    if (sceneoptmovwait_Choose == WAIT_CANCELLED && !DWCi_MOVlIsEnd()) {
        return;
    }
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(0);
    if (sceneoptmovwait_Choose == WAIT_CANCELLED) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(1, 1);
    }
    DWCi_GXlInvisible(0, 0x15);
    if (sceneoptmovwait_Choose == WAIT_CANCELLED) {
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptMenu);
    } else if (sceneoptmovwait_Choose == WAIT_FAILED) {
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptMovFailure);
    } else {
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptMovUser);
    }
}

/* 0x02237CB8 cbMov: what move.c tells */
void sceneoptmovwait_cbMov(s32 event)
{
    DWCi_SNDlStop();
    if (event == OV03_MOVE_ENTERED) {
        sceneoptmovwait_Choose = WAIT_ENTERED;
        DWCi_SNDlPlay(0x10);
    } else {
        sceneoptmovwait_Choose = WAIT_FAILED;
        DWCi_SNDlPlay(0x12);
    }
    DWCi_MOVlChangeCallback(0);
    DWCi_ChangeScene(sceneoptmovwait_endScene);
}

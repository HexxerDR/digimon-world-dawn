/* sceneSetRakuReady.c (ov03, 0x0223F96C): the one-touch setup (Rakuraku) of the Wi-Fi setup screen, first step: starts it and waits for the access point
 * (scenesetrakuready.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

/* 0x02253B04 */
u8 scenesetrakuready_Choose; /* the step is done; FALSE = ended or failed */

void scenesetrakuready_procError1(void);
void scenesetrakuready_procError(void);
void scenesetrakuready_checkRaku(void);
void scenesetrakuready_endScene2(void);
void scenesetrakuready_endScene1(void);
void scenesetrakuready_endScene(void);
void scenesetrakuready_button(void);
void scenesetrakuready_draw(void);
void scenesetrakuready_input(void);
void scenesetrakuready_procScene(void);
void scenesetrakuready_procInit2(void);
void scenesetrakuready_procInit1(void);
void scenesetrakuready_procInit(void);
void scenesetrakuready_initGraphics(void);

/* 0x0223FEA0 DWCi_IsFold: the console is closed */
BOOL scenesetrakuready_DWCi_IsFold(void)
{
    if (Ov03DetectFold()) {
        return TRUE;
    }
    return FALSE;
}

/* 0x0223FE3C DWCi_SceneSetRakuReady */
void DWCi_SceneSetRakuReady(void)
{
    scenesetrakuready_Choose = FALSE;
    scenesetrakuready_initGraphics();
    DWCi_HLlLoadSet();
    DWCi_COMMENTlDispEx(0x37, -1, 0);
    DWCi_CMNlStep(2);
    DWCi_CMNlMsgDraw(0x24);
    DWCi_ANIMElInitEx(0);
    DWCi_SNDlPlay(0xb);
    DWCi_ChangeScene(scenesetrakuready_procInit);
}

/* 0x0223FD78 initGraphics */
void scenesetrakuready_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    DWCi_CMNlLoadResource("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    DWCi_CMNlLoadResource("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223FD1C procInit */
void scenesetrakuready_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(scenesetrakuready_procInit1);
}

/* 0x0223FCCC procInit1: starts the setup */
void scenesetrakuready_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_RAKUlInit();
        DWCi_CMNlButton(1);
        DWCi_ChangeScene(scenesetrakuready_procInit2);
    }
}

/* 0x0223FC98 procInit2: waits for the button at the bottom */
void scenesetrakuready_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(scenesetrakuready_procScene);
    }
}

/* 0x0223FC70 procScene: leaves time to the setup's thread */
void scenesetrakuready_procScene(void)
{
    OS_Sleep(10);
    scenesetrakuready_checkRaku();
    scenesetrakuready_input();
    scenesetrakuready_draw();
    scenesetrakuready_button();
}

/* 0x0223FC28 input: closing the console counts as the button */
void scenesetrakuready_input(void)
{
    if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
    } else if (scenesetrakuready_DWCi_IsFold()) {
        DWCi_BTNlSet(0);
    }
}

/* 0x0223FC24 draw */
void scenesetrakuready_draw(void)
{
}

/* 0x0223FBEC button: ends the setup */
void scenesetrakuready_button(void)
{
    if (DWCi_BTNlGet() == 0) {
        DWCi_SNDlStop();
        DWCi_SNDlPlay(7);
        DWCi_ChangeScene(scenesetrakuready_endScene);
    }
}

/* 0x0223FBC4 endScene */
void scenesetrakuready_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(scenesetrakuready_endScene1);
}

/* 0x0223FB44 endScene1 */
void scenesetrakuready_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        if (!scenesetrakuready_Choose) {
            DWCi_BTNlEnd();
        }
        if (!scenesetrakuready_Choose) {
            DWCi_EFFlFade(3, 1, 1, 8);
        }
        DWCi_EFFlFade(3, 0, 0x14, 8);
        DWCi_ChangeScene(scenesetrakuready_endScene2);
    }
}

/* 0x0223FA64 endScene2 */
void scenesetrakuready_endScene2(void)
{
    if (DWCi_EFFlCheck(0) != 0) {
        return;
    }
    if (!scenesetrakuready_Choose && DWCi_EFFlCheck(1) != 0) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(0);
    if (!scenesetrakuready_Choose) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(1, 1);
    }
    DWCi_GXlInvisible(0, 0x15);
    if (!scenesetrakuready_Choose) {
        DWCi_RAKUlEnd();
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectWay);
    } else {
        DWCi_SetParam_(0, 0);
        DWCi_ChangeScene(DWCi_SceneSetRakuButton);
    }
}

/* 0x0223F9D0 checkRaku: what the setup reports */
void scenesetrakuready_checkRaku(void)
{
    switch (DWCi_RAKUlGetState()) {
    case 1:
        scenesetrakuready_Choose = TRUE;
        DWCi_ChangeScene(scenesetrakuready_endScene);
        break;
    case 4:
        scenesetrakuready_Choose = FALSE;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(9);
        DWCi_WINlInitEx(0xd, 1, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(scenesetrakuready_procError);
        break;
    }
}

/* 0x0223F998 procError */
void scenesetrakuready_procError(void)
{
    if (DWCi_WINlGet() == 0) {
        DWCi_SNDlPlay(6);
        DWCi_WINlEnd();
        DWCi_ChangeScene(scenesetrakuready_procError1);
    }
}

/* 0x0223F96C procError1 */
void scenesetrakuready_procError1(void)
{
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(scenesetrakuready_endScene);
    }
}

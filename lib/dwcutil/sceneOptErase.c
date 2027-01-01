/* sceneOptErase.c (ov03, 0x0223517C): "erase the settings?" of the Wi-Fi setup screen (sceneopterase.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"

/* 0x02253A88 */
u8 sceneopterase_Choose; /* the player has said yes */

void procConfirm1(void);
void procConfirm(void);
void sceneopterase_endScene2(void);
void sceneopterase_endScene1(void);
void sceneopterase_endScene(void);
void sceneopterase_button(void);
void sceneopterase_draw(void);
void sceneopterase_input(void);
void sceneopterase_procScene(void);
void sceneopterase_procInit2(void);
void sceneopterase_procInit1(void);
void sceneopterase_procInit(void);
void sceneopterase_initGraphics(void);

/* 0x022355C8 DWCi_SceneOptErase */
void DWCi_SceneOptErase(void)
{
    sceneopterase_Choose = FALSE;
    sceneopterase_initGraphics();
    DWCi_HLlLoad(0x12);
    DWCi_COMMENTlDispEx(0x3b, -1, 0);
    DWCi_CMNlMsgDraw(0x17);
    DWCi_ChangeScene(sceneopterase_procInit);
}

/* 0x0223552C initGraphics */
void sceneopterase_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022354D0 procInit */
void sceneopterase_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(sceneopterase_procInit1);
}

/* 0x02235484 procInit1 */
void sceneopterase_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(3);
        DWCi_ChangeScene(sceneopterase_procInit2);
    }
}

/* 0x02235450 procInit2 */
void sceneopterase_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(sceneopterase_procScene);
    }
}

/* 0x02235434 procScene */
void sceneopterase_procScene(void)
{
    sceneopterase_input();
    sceneopterase_draw();
    sceneopterase_button();
}

/* 0x022353F0 input */
void sceneopterase_input(void)
{
    if (DWCi_IPTlCheckTrigger(1)) {
        DWCi_BTNlSet(1);
    }
    if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
    }
}

/* 0x022353EC draw */
void sceneopterase_draw(void)
{
}

/* 0x02235374 button */
void sceneopterase_button(void)
{
    switch (DWCi_BTNlGet()) {
    case 0:
        DWCi_SNDlPlay(7);
        DWCi_ChangeScene(sceneopterase_endScene);
        break;
    case 1:
        DWCi_SNDlPlay(6);
        DWCi_WINlInitEx(0x18, 0, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(procConfirm);
        break;
    }
}

/* 0x0223534C endScene */
void sceneopterase_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(sceneopterase_endScene1);
}

/* 0x022352DC endScene1 */
void sceneopterase_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_BTNlEnd();
        if (!sceneopterase_Choose) {
            DWCi_EFFlFade(3, 1, 1, 8);
        }
        DWCi_EFFlFade(3, 0, 0x15, 8);
        DWCi_ChangeScene(sceneopterase_endScene2);
    }
}

/* 0x02235204 endScene2: the sub screen stays as it is when the settings are erased */
void sceneopterase_endScene2(void)
{
    if (DWCi_EFFlCheck(0) == 0 && (sceneopterase_Choose || DWCi_EFFlCheck(1) == 0) && DWCi_BTNlIsEnd()) {
        DWCi_FNTlDeleteBgLcd(0);
        if (!sceneopterase_Choose) {
            DWCi_COMMENTlDelete();
            DWCi_GXlInvisible(1, 1);
        }
        DWCi_GXlInvisible(0, 0x15);
        if (!sceneopterase_Choose) {
            DWCi_SetParam_(0, 1);
            DWCi_ChangeScene(DWCi_SceneOptMenu);
        } else {
            DWCi_SetParam_(0, 1);
            DWCi_ChangeScene(DWCi_SceneOptErase1);
        }
    }
}

/* 0x022351A8 procConfirm: the answer */
void procConfirm(void)
{
    switch (DWCi_WINlGet()) {
    case 1:
        DWCi_SNDlPlay(14);
        sceneopterase_Choose = TRUE;
        break;
    case 0:
        DWCi_SNDlPlay(7);
        break;
    default:
        return;
    }
    DWCi_WINlEnd();
    DWCi_ChangeScene(procConfirm1);
}

/* 0x0223517C procConfirm1 */
void procConfirm1(void)
{
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(sceneopterase_endScene);
    }
}

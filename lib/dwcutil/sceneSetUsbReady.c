/* sceneSetUsbReady.c (ov03, 0x02242790): "set up the Nintendo Wi-Fi USB Connector?" of the Wi-Fi setup screen (scenesetusbready.c of Nintendo's DWC utility).
 * Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

/* 0x02253B34 */
u8 scenesetusbready_Choose; /* the player has said yes */

void scenesetusbready_endScene2(void);
void scenesetusbready_endScene1(void);
void scenesetusbready_endScene(void);
void scenesetusbready_button(void);
void scenesetusbready_draw(void);
void scenesetusbready_input(void);
void scenesetusbready_procScene(void);
void scenesetusbready_procInit2(void);
void scenesetusbready_procInit1(void);
void scenesetusbready_procInit(void);
void scenesetusbready_initGraphics(void);

/* 0x02242B60 DWCi_SceneSetUsbReady */
void DWCi_SceneSetUsbReady(void)
{
    scenesetusbready_Choose = FALSE;
    scenesetusbready_initGraphics();
    DWCi_HLlLoad(8);
    DWCi_COMMENTlDispEx(0x38, -1, 0);
    DWCi_CMNlStep(1);
    DWCi_CMNlMsgDraw(0x27);
    DWCi_ChangeScene(scenesetusbready_procInit);
}

/* 0x02242A9C initGraphics */
void scenesetusbready_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/jbBgStep2.ncg.l", GX_LoadBG2Char);
    DWCi_CMNlLoadResource("char/ybBgStep2.ncl.l", GX_LoadBGPltt);
    DWCi_CMNlLoadResource("char/xb3Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02242A40 procInit */
void scenesetusbready_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(scenesetusbready_procInit1);
}

/* 0x022429F4 procInit1 */
void scenesetusbready_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(6);
        DWCi_ChangeScene(scenesetusbready_procInit2);
    }
}

/* 0x022429C0 procInit2: waits for the buttons at the bottom */
void scenesetusbready_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(scenesetusbready_procScene);
    }
}

/* 0x022429A4 procScene */
void scenesetusbready_procScene(void)
{
    scenesetusbready_input();
    scenesetusbready_draw();
    scenesetusbready_button();
}

/* 0x02242960 input */
void scenesetusbready_input(void)
{
    if (DWCi_IPTlCheckTrigger(1)) {
        DWCi_BTNlSet(1);
    }
    if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
    }
}

/* 0x0224295C draw */
void scenesetusbready_draw(void)
{
}

/* 0x02242900 button */
void scenesetusbready_button(void)
{
    switch (DWCi_BTNlGet()) {
    case 0:
        DWCi_SNDlPlay(7);
        break;
    case 1:
        DWCi_SNDlPlay(6);
        scenesetusbready_Choose = TRUE;
        break;
    default:
        return;
    }
    DWCi_ChangeScene(scenesetusbready_endScene);
}

/* 0x022428D8 endScene */
void scenesetusbready_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(scenesetusbready_endScene1);
}

/* 0x02242868 endScene1 */
void scenesetusbready_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_BTNlEnd();
        if (!scenesetusbready_Choose) {
            DWCi_EFFlFade(3, 1, 1, 8);
        }
        DWCi_EFFlFade(3, 0, 0x15, 8);
        DWCi_ChangeScene(scenesetusbready_endScene2);
    }
}

/* 0x02242790 endScene2 */
void scenesetusbready_endScene2(void)
{
    if (DWCi_EFFlCheck(0) != 0) {
        return;
    }
    if (!scenesetusbready_Choose && DWCi_EFFlCheck(1) != 0) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_FNTlDeleteBgLcd(0);
    if (!scenesetusbready_Choose) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(1, 1);
    }
    DWCi_GXlInvisible(0, 0x15);
    if (!scenesetusbready_Choose) {
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectAp);
    } else {
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetUsbReady1);
    }
}

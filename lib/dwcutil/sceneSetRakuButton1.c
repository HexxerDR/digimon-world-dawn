/* sceneSetRakuButton1.c (ov03, 0x0223F1F0): the one-touch setup (Rakuraku) of the Wi-Fi setup screen, last step: waits for the settings of the access point
 * (scenesetrakubutton1.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

/* 0x02253AFC */
u8 scenesetrakubutton1_Choose; /* the settings came; FALSE = ended or failed */

void scenesetrakubutton1_procError1(void);
void scenesetrakubutton1_procError(void);
void scenesetrakubutton1_checkRaku(void);
void scenesetrakubutton1_endScene2(void);
void scenesetrakubutton1_endScene1(void);
void scenesetrakubutton1_endScene(void);
void scenesetrakubutton1_button(void);
void scenesetrakubutton1_draw(void);
void scenesetrakubutton1_input(void);
void scenesetrakubutton1_procScene(void);
void scenesetrakubutton1_procInit2(void);
void scenesetrakubutton1_procInit1(void);
void scenesetrakubutton1_procInit(void);
void scenesetrakubutton1_initGraphics(void);

/* 0x0223F6E0 DWCi_IsFold: the console is closed */
BOOL scenesetrakubutton1_DWCi_IsFold(void)
{
    if (Ov03DetectFold()) {
        return TRUE;
    }
    return FALSE;
}

/* 0x0223F69C DWCi_SceneSetRakuButton1 */
void DWCi_SceneSetRakuButton1(void)
{
    scenesetrakubutton1_Choose = FALSE;
    scenesetrakubutton1_initGraphics();
    DWCi_HLlLoadSet();
    DWCi_CMNlMsgDraw(0x2a);
    DWCi_ANIMElInitEx(2);
    DWCi_ChangeScene(scenesetrakubutton1_procInit);
}

/* 0x0223F600 initGraphics */
void scenesetrakubutton1_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223F5C4 procInit */
void scenesetrakubutton1_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(scenesetrakubutton1_procInit1);
}

/* 0x0223F58C procInit1 */
void scenesetrakubutton1_procInit1(void)
{
    if (DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(1);
        DWCi_ChangeScene(scenesetrakubutton1_procInit2);
    }
}

/* 0x0223F558 procInit2: waits for the button at the bottom */
void scenesetrakubutton1_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(scenesetrakubutton1_procScene);
    }
}

/* 0x0223F530 procScene: leaves time to the setup's thread */
void scenesetrakubutton1_procScene(void)
{
    OS_Sleep(10);
    scenesetrakubutton1_checkRaku();
    scenesetrakubutton1_input();
    scenesetrakubutton1_draw();
    scenesetrakubutton1_button();
}

/* 0x0223F4E8 input: closing the console counts as the button */
void scenesetrakubutton1_input(void)
{
    if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
    } else if (scenesetrakubutton1_DWCi_IsFold()) {
        DWCi_BTNlSet(0);
    }
}

/* 0x0223F4E4 draw */
void scenesetrakubutton1_draw(void)
{
}

/* 0x0223F4AC button: ends the setup */
void scenesetrakubutton1_button(void)
{
    if (DWCi_BTNlGet() == 0) {
        DWCi_SNDlStop();
        DWCi_SNDlPlay(7);
        DWCi_ChangeScene(scenesetrakubutton1_endScene);
    }
}

/* 0x0223F484 endScene */
void scenesetrakubutton1_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(scenesetrakubutton1_endScene1);
}

/* 0x0223F414 endScene1 */
void scenesetrakubutton1_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_BTNlEnd();
        if (!scenesetrakubutton1_Choose) {
            DWCi_EFFlFade(3, 1, 1, 8);
        }
        DWCi_EFFlFade(3, 0, 0x15, 8);
        DWCi_ChangeScene(scenesetrakubutton1_endScene2);
    }
}

/* 0x0223F340 endScene2 */
void scenesetrakubutton1_endScene2(void)
{
    if (DWCi_EFFlCheck(0) != 0) {
        return;
    }
    if (!scenesetrakubutton1_Choose && DWCi_EFFlCheck(1) != 0) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(0);
    if (!scenesetrakubutton1_Choose) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(1, 1);
    }
    DWCi_RAKUlEnd();
    if (!scenesetrakubutton1_Choose) {
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectWay);
    } else {
        DWCi_SetParam_(0, 0);
        DWCi_ChangeScene(DWCi_SceneSetRakuComplete);
    }
}

/* 0x0223F254 checkRaku: what the setup reports; settings with a WEP key or none are taken into the connection being edited */
void scenesetrakubutton1_checkRaku(void)
{
    switch (DWCi_RAKUlGetState()) {
    case 3:
        scenesetrakubutton1_Choose = TRUE;
        DWCi_SNDlStop();
        DWCi_RAKUlSetResult();
        DWCi_ChangeScene(scenesetrakubutton1_endScene);
        break;
    case 4:
        scenesetrakubutton1_Choose = FALSE;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(9);
        DWCi_WINlInitEx(0xd, 1, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(scenesetrakubutton1_procError);
        break;
    case 5:
        scenesetrakubutton1_Choose = FALSE;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(0x12);
        DWCi_WINlInitEx(0xe, 1, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(scenesetrakubutton1_procError);
        break;
    }
}

/* 0x0223F21C procError */
void scenesetrakubutton1_procError(void)
{
    if (DWCi_WINlGet() == 0) {
        DWCi_SNDlPlay(6);
        DWCi_WINlEnd();
        DWCi_ChangeScene(scenesetrakubutton1_procError1);
    }
}

/* 0x0223F1F0 procError1 */
void scenesetrakubutton1_procError1(void)
{
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(scenesetrakubutton1_endScene);
    }
}

/* sceneSetRakuButton.c (ov03, 0x0223ED1C): the one-touch setup (Rakuraku) of the Wi-Fi setup screen, second step: waits until the access point has answered
 * (scenesetrakubutton.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

/* 0x02253AF8 */
u8 scenesetrakubutton_Choose; /* the step is done; FALSE = ended or failed */

void scenesetrakubutton_procError1(void);
void scenesetrakubutton_procError(void);
void scenesetrakubutton_checkRaku(void);
void scenesetrakubutton_endScene2(void);
void scenesetrakubutton_endScene1(void);
void scenesetrakubutton_endScene(void);
void scenesetrakubutton_button(void);
void scenesetrakubutton_draw(void);
void scenesetrakubutton_input(void);
void scenesetrakubutton_procScene(void);
void scenesetrakubutton_procInit2(void);
void scenesetrakubutton_procInit1(void);
void scenesetrakubutton_procInit(void);
void scenesetrakubutton_initGraphics(void);

/* 0x0223F1D0 DWCi_IsFold: the console is closed */
BOOL scenesetrakubutton_DWCi_IsFold(void)
{
    if (Ov03DetectFold()) {
        return TRUE;
    }
    return FALSE;
}

/* 0x0223F18C DWCi_SceneSetRakuButton */
void DWCi_SceneSetRakuButton(void)
{
    scenesetrakubutton_Choose = FALSE;
    scenesetrakubutton_initGraphics();
    DWCi_HLlLoadSet();
    DWCi_CMNlMsgDraw(0x25);
    DWCi_ANIMElInitEx(1);
    DWCi_ChangeScene(scenesetrakubutton_procInit);
}

/* 0x0223F0F0 initGraphics */
void scenesetrakubutton_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223F0B4 procInit */
void scenesetrakubutton_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(scenesetrakubutton_procInit1);
}

/* 0x0223F07C procInit1 */
void scenesetrakubutton_procInit1(void)
{
    if (DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(1);
        DWCi_ChangeScene(scenesetrakubutton_procInit2);
    }
}

/* 0x0223F048 procInit2: waits for the button at the bottom */
void scenesetrakubutton_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(scenesetrakubutton_procScene);
    }
}

/* 0x0223F020 procScene: leaves time to the setup's thread */
void scenesetrakubutton_procScene(void)
{
    OS_Sleep(10);
    scenesetrakubutton_checkRaku();
    scenesetrakubutton_input();
    scenesetrakubutton_draw();
    scenesetrakubutton_button();
}

/* 0x0223EFD8 input: closing the console counts as the button */
void scenesetrakubutton_input(void)
{
    if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
    } else if (scenesetrakubutton_DWCi_IsFold()) {
        DWCi_BTNlSet(0);
    }
}

/* 0x0223EFD4 draw */
void scenesetrakubutton_draw(void)
{
}

/* 0x0223EF9C button: ends the setup */
void scenesetrakubutton_button(void)
{
    if (DWCi_BTNlGet() == 0) {
        DWCi_SNDlStop();
        DWCi_SNDlPlay(7);
        DWCi_ChangeScene(scenesetrakubutton_endScene);
    }
}

/* 0x0223EF74 endScene */
void scenesetrakubutton_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(scenesetrakubutton_endScene1);
}

/* 0x0223EEF4 endScene1 */
void scenesetrakubutton_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        if (!scenesetrakubutton_Choose) {
            DWCi_BTNlEnd();
        }
        if (!scenesetrakubutton_Choose) {
            DWCi_EFFlFade(3, 1, 1, 8);
        }
        DWCi_EFFlFade(3, 0, 0x15, 8);
        DWCi_ChangeScene(scenesetrakubutton_endScene2);
    }
}

/* 0x0223EE14 endScene2 */
void scenesetrakubutton_endScene2(void)
{
    if (DWCi_EFFlCheck(0) != 0) {
        return;
    }
    if (!scenesetrakubutton_Choose && DWCi_EFFlCheck(1) != 0) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(0);
    if (!scenesetrakubutton_Choose) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(1, 1);
    }
    DWCi_GXlInvisible(0, 0x15);
    if (!scenesetrakubutton_Choose) {
        DWCi_RAKUlEnd();
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectWay);
    } else {
        DWCi_SetParam_(0, 0);
        DWCi_ChangeScene(DWCi_SceneSetRakuButton1);
    }
}

/* 0x0223ED80 checkRaku: what the setup reports */
void scenesetrakubutton_checkRaku(void)
{
    switch (DWCi_RAKUlGetState()) {
    case 2:
        scenesetrakubutton_Choose = TRUE;
        DWCi_ChangeScene(scenesetrakubutton_endScene);
        break;
    case 4:
        scenesetrakubutton_Choose = FALSE;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(9);
        DWCi_WINlInitEx(0xd, 1, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(scenesetrakubutton_procError);
        break;
    }
}

/* 0x0223ED48 procError */
void scenesetrakubutton_procError(void)
{
    if (DWCi_WINlGet() == 0) {
        DWCi_SNDlPlay(6);
        DWCi_WINlEnd();
        DWCi_ChangeScene(scenesetrakubutton_procError1);
    }
}

/* 0x0223ED1C procError1 */
void scenesetrakubutton_procError1(void)
{
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(scenesetrakubutton_endScene);
    }
}

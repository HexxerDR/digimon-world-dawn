/* sceneSetAossButton.c (ov03, 0x0223815C): the AOSS setup of the Wi-Fi setup screen: waits for the access point's button (scenesetaossbutton.c of Nintendo's
 * DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

/* 0x02253AC4 */
Ov03Task *scenesetaossbutton_Task; /* the VBlank task that reads the buttons while the setup runs */
/* 0x02253AC0 */
u16 scenesetaossbutton_Count; /* the frames since the setup succeeded */
/* 0x02253ABC */
u8 scenesetaossbutton_Choose; /* the setup succeeded */

void procCancel(void);
void scenesetaossbutton_procWait(void);
void scenesetaossbutton_procError1(void);
void scenesetaossbutton_procError(void);
void scenesetaossbutton_taskVBlank(Ov03Task *task, void *arg);
void scenesetaossbutton_endScene2(void);
void scenesetaossbutton_endScene1(void);
void scenesetaossbutton_endScene(void);
void scenesetaossbutton_button(void);
void scenesetaossbutton_draw(void);
void scenesetaossbutton_input(void);
void scenesetaossbutton_procScene(void);
void scenesetaossbutton_procInit2(void);
void scenesetaossbutton_procInit1(void);
void scenesetaossbutton_procInit(void);
void scenesetaossbutton_initGraphics(void);

/* 0x022387E4 DWCi_IsFold: the console is closed */
BOOL scenesetaossbutton_DWCi_IsFold(void)
{
    if (Ov03DetectFold()) {
        return TRUE;
    }
    return FALSE;
}

/* 0x0223877C DWCi_SceneSetAossButton */
void DWCi_SceneSetAossButton(void)
{
    scenesetaossbutton_Count = 0;
    scenesetaossbutton_initGraphics();
    DWCi_HLlLoadSet();
    DWCi_COMMENTlDispEx(0x36, -1, 0);
    DWCi_CMNlStep(2);
    DWCi_CMNlMsgDraw(0x22);
    DWCi_ANIMElInitEx(0);
    DWCi_AOSSlInit();
    DWCi_SNDlPlay(0xb);
    DWCi_ChangeScene(scenesetaossbutton_procInit);
}

/* 0x022386B8 initGraphics */
void scenesetaossbutton_initGraphics(void)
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

/* 0x0223865C procInit */
void scenesetaossbutton_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(scenesetaossbutton_procInit1);
}

/* 0x02238610 procInit1 */
void scenesetaossbutton_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(1);
        DWCi_ChangeScene(scenesetaossbutton_procInit2);
    }
}

/* 0x022385BC procInit2: waits for the button at the bottom */
void scenesetaossbutton_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        scenesetaossbutton_Task = DWCi_TSKlForm(1, scenesetaossbutton_taskVBlank, 0, 0x78);
        DWCi_ChangeScene(scenesetaossbutton_procScene);
    }
}

/* 0x022384C4 procScene: runs the setup */
void scenesetaossbutton_procScene(void)
{
    scenesetaossbutton_input();
    scenesetaossbutton_draw();
    scenesetaossbutton_button();
    switch (DWCi_AOSSlStart()) {
    case 0:
        break;
    case 1:
        if (scenesetaossbutton_Task != 0) {
            scenesetaossbutton_Choose = TRUE;
            DWCi_TSKlDeleteEx(1, scenesetaossbutton_Task);
            scenesetaossbutton_Task = 0;
            DWCi_ChangeScene(scenesetaossbutton_procWait);
        }
        break;
    case 2:
        if (scenesetaossbutton_Task != 0) {
            DWCi_SNDlStop();
            DWCi_WINlInitEx(0xc, 1, 1, -1, 0);
            DWCi_SNDlPlay(9);
            DWCi_BTNlDisable();
            DWCi_TSKlDeleteEx(1, scenesetaossbutton_Task);
            scenesetaossbutton_Task = 0;
            DWCi_ChangeScene(scenesetaossbutton_procError);
        }
        break;
    }
}

/* 0x0223847C input: closing the console counts as the button */
void scenesetaossbutton_input(void)
{
    if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
    } else if (scenesetaossbutton_DWCi_IsFold()) {
        DWCi_BTNlSet(0);
    }
}

/* 0x02238478 draw */
void scenesetaossbutton_draw(void)
{
}

/* 0x0223841C button: cancels the setup */
void scenesetaossbutton_button(void)
{
    if (DWCi_BTNlGet() == 0 && scenesetaossbutton_Task != 0) {
        DWCi_TSKlDelete(1, scenesetaossbutton_Task);
        scenesetaossbutton_Task = 0;
        DWCi_BTNlDisable();
        DWCi_ChangeScene(procCancel);
    }
}

/* 0x022383D8 endScene */
void scenesetaossbutton_endScene(void)
{
    DWCi_BTNlDisable();
    if (scenesetaossbutton_Task != 0) {
        DWCi_TSKlDeleteEx(1, scenesetaossbutton_Task);
    }
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(scenesetaossbutton_endScene1);
}

/* 0x02238368 endScene1 */
void scenesetaossbutton_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_BTNlEnd();
        if (!scenesetaossbutton_Choose) {
            DWCi_EFFlFade(3, 1, 1, 8);
        }
        DWCi_EFFlFade(3, 0, 0x15, 8);
        DWCi_ChangeScene(scenesetaossbutton_endScene2);
    }
}

/* 0x02238274 endScene2 */
void scenesetaossbutton_endScene2(void)
{
    if (DWCi_EFFlCheck(0) != 0) {
        return;
    }
    if (!scenesetaossbutton_Choose && DWCi_EFFlCheck(1) != 0) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_AOSSlEnd(scenesetaossbutton_Choose != FALSE);
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(0);
    if (!scenesetaossbutton_Choose) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(1, 1);
    }
    DWCi_GXlInvisible(0, 0x15);
    if (!scenesetaossbutton_Choose) {
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectWay);
    } else {
        DWCi_SetParam_(0, 0);
        DWCi_ChangeScene(DWCi_SceneSetAossComplete);
    }
}

/* 0x02238250 taskVBlank: reads the buttons, as the setup does not return for a while */
void scenesetaossbutton_taskVBlank(Ov03Task *task, void *arg)
{
    DWCi_IPTlRead();
    DWCi_TSKlAct(0);
    scenesetaossbutton_input();
    scenesetaossbutton_button();
}

/* 0x02238218 procError */
void scenesetaossbutton_procError(void)
{
    if (DWCi_WINlGet() == 0) {
        DWCi_SNDlPlay(6);
        DWCi_WINlEnd();
        DWCi_ChangeScene(scenesetaossbutton_procError1);
    }
}

/* 0x022381EC procError1 */
void scenesetaossbutton_procError1(void)
{
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(scenesetaossbutton_endScene);
    }
}

/* 0x02238194 procWait: the message of the success stays for 1080 frames */
void scenesetaossbutton_procWait(void)
{
    scenesetaossbutton_input();
    scenesetaossbutton_draw();
    scenesetaossbutton_button();
    scenesetaossbutton_Count++;
    if (scenesetaossbutton_Count >= 1080) {
        DWCi_SNDlStop();
        DWCi_ChangeScene(scenesetaossbutton_endScene);
    }
}

/* 0x0223815C procCancel */
void procCancel(void)
{
    DWCi_SNDlStop();
    DWCi_SNDlPlay(7);
    scenesetaossbutton_Choose = FALSE;
    DWCi_ChangeScene(scenesetaossbutton_endScene);
}

/* sceneOptErase1.c (ov03, 0x02235618): "the settings are erased" of the Wi-Fi setup screen (sceneopterase1.c of Nintendo's DWC utility): erases them and
 * turns the console off after the button. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"

/* Library functions in arm9 */
void OS_SpinWait(u32 cycles); /* OS_SpinWait */
u32 PM_ForceToPowerOff(void); /* PM_ForceToPowerOff */

void sceneopterase1_endScene2(void);
void sceneopterase1_endScene1(void);
void sceneopterase1_endScene(void);
void sceneopterase1_button(void);
void sceneopterase1_draw(void);
void sceneopterase1_input(void);
void sceneopterase1_procScene(void);
void sceneopterase1_procInit2(void);
void sceneopterase1_procInit1(void);
void sceneopterase1_procInit(void);
void sceneopterase1_initGraphics(void);

/* 0x022358A0 DWCi_SceneOptErase1: the scene */
void DWCi_SceneOptErase1(void)
{
    sceneopterase1_initGraphics();
    DWCi_CMNlMsgDraw(0x19);
    DWCi_SETTINGlEraseAll();
    DWCi_ChangeScene(sceneopterase1_procInit);
}

/* 0x02235804 initGraphics: loads the background */
void sceneopterase1_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022357C8 procInit: fades in the main screen */
void sceneopterase1_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(sceneopterase1_procInit1);
}

/* 0x02235790 procInit1: waits for the fade */
void sceneopterase1_procInit1(void)
{
    if (DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(5);
        DWCi_ChangeScene(sceneopterase1_procInit2);
    }
}

/* 0x0223575C procInit2: waits for the button at the bottom */
void sceneopterase1_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(sceneopterase1_procScene);
    }
}

/* 0x02235740 procScene: the scene's frame */
void sceneopterase1_procScene(void)
{
    sceneopterase1_input();
    sceneopterase1_draw();
    sceneopterase1_button();
}

/* 0x02235714 input */
void sceneopterase1_input(void)
{
    if (DWCi_IPTlCheckTrigger(1)) {
        DWCi_BTNlSet(0);
    }
}

/* 0x02235710 draw */
void sceneopterase1_draw(void)
{
}

/* 0x022356DC button */
void sceneopterase1_button(void)
{
    if (DWCi_BTNlGet() == 0) {
        DWCi_SNDlPlay(6);
        DWCi_ChangeScene(sceneopterase1_endScene);
    }
}

/* 0x022356B4 endScene */
void sceneopterase1_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(sceneopterase1_endScene1);
}

/* 0x0223565C endScene1: fades out both screens */
void sceneopterase1_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_EFFlFade(3, 1, 0x3f, 64);
        DWCi_EFFlFade(3, 0, 0x3f, 64);
        DWCi_ChangeScene(sceneopterase1_endScene2);
    }
}

/* 0x02235618 endScene2: turns the console off */
void sceneopterase1_endScene2(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        OS_SpinWait(0x1000000);
        PM_ForceToPowerOff();
    }
}

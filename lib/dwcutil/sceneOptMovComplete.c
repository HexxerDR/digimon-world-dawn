/* sceneOptMovComplete.c (ov03, 0x022368C0): the settings were sent to the other console, on the Wi-Fi setup screen (sceneoptmovcomplete.c of Nintendo's DWC
 * utility): turns the console off after the button. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

/* Library functions in arm9 */
void OS_SpinWait(u32 cycles); /* OS_SpinWait */
u32 PM_ForceToPowerOff(void); /* PM_ForceToPowerOff */

void sceneoptmovcomplete_endScene2(void);
void sceneoptmovcomplete_endScene1(void);
void sceneoptmovcomplete_endScene(void);
void sceneoptmovcomplete_button(void);
void sceneoptmovcomplete_draw(void);
void sceneoptmovcomplete_input(void);
void sceneoptmovcomplete_procScene(void);
void sceneoptmovcomplete_procInit2(void);
void sceneoptmovcomplete_procInit1(void);
void sceneoptmovcomplete_procInit(void);
void sceneoptmovcomplete_initGraphics(void);

/* 0x02236B28 DWCi_SceneOptMovComplete */
void DWCi_SceneOptMovComplete(void)
{
    sceneoptmovcomplete_initGraphics();
    DWCi_CMNlMsgDraw(0x1f);
    DWCi_ChangeScene(sceneoptmovcomplete_procInit);
}

/* 0x02236AAC initGraphics */
void sceneoptmovcomplete_initGraphics(void)
{
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02236A70 procInit */
void sceneoptmovcomplete_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(sceneoptmovcomplete_procInit1);
}

/* 0x02236A38 procInit1 */
void sceneoptmovcomplete_procInit1(void)
{
    if (DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(5);
        DWCi_ChangeScene(sceneoptmovcomplete_procInit2);
    }
}

/* 0x02236A04 procInit2: waits for the button at the bottom */
void sceneoptmovcomplete_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(sceneoptmovcomplete_procScene);
    }
}

/* 0x022369E8 procScene */
void sceneoptmovcomplete_procScene(void)
{
    sceneoptmovcomplete_input();
    sceneoptmovcomplete_draw();
    sceneoptmovcomplete_button();
}

/* 0x022369BC input */
void sceneoptmovcomplete_input(void)
{
    if (DWCi_IPTlCheckTrigger(1)) {
        DWCi_BTNlSet(0);
    }
}

/* 0x022369B8 draw */
void sceneoptmovcomplete_draw(void)
{
}

/* 0x02236984 button */
void sceneoptmovcomplete_button(void)
{
    if (DWCi_BTNlGet() == 0) {
        DWCi_SNDlPlay(6);
        DWCi_ChangeScene(sceneoptmovcomplete_endScene);
    }
}

/* 0x0223695C endScene */
void sceneoptmovcomplete_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(sceneoptmovcomplete_endScene1);
}

/* 0x02236904 endScene1 */
void sceneoptmovcomplete_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_EFFlFade(3, 1, 0x3f, 0x40);
        DWCi_EFFlFade(3, 0, 0x3f, 0x40);
        DWCi_ChangeScene(sceneoptmovcomplete_endScene2);
    }
}

/* 0x022368C0 endScene2: turns the console off */
void sceneoptmovcomplete_endScene2(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        OS_SpinWait(0x1000000);
        PM_ForceToPowerOff();
    }
}

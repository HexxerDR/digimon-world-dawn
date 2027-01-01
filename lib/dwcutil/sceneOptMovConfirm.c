/* sceneOptMovConfirm.c (ov03, 0x02236B50): what the player has to do before the settings can be moved, on the Wi-Fi setup screen (sceneoptmovconfirm.c of
 * Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

void sceneoptmovconfirm_endScene2(void);
void sceneoptmovconfirm_endScene1(void);
void sceneoptmovconfirm_endScene(void);
void sceneoptmovconfirm_button(void);
void sceneoptmovconfirm_draw(void);
void sceneoptmovconfirm_input(void);
void sceneoptmovconfirm_procScene(void);
void sceneoptmovconfirm_procInit2(void);
void sceneoptmovconfirm_procInit1(void);
void sceneoptmovconfirm_procInit(void);
void sceneoptmovconfirm_initGraphics(void);

/* 0x02236DD8 DWCi_SceneOptMovConfirm */
void DWCi_SceneOptMovConfirm(void)
{
    sceneoptmovconfirm_initGraphics();
    DWCi_CMNlMsgDraw(0x1a);
    DWCi_ChangeScene(sceneoptmovconfirm_procInit);
}

/* 0x02236D5C initGraphics */
void sceneoptmovconfirm_initGraphics(void)
{
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02236D20 procInit */
void sceneoptmovconfirm_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(sceneoptmovconfirm_procInit1);
}

/* 0x02236CD4 procInit1 */
void sceneoptmovconfirm_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(4);
        DWCi_ChangeScene(sceneoptmovconfirm_procInit2);
    }
}

/* 0x02236CA0 procInit2: waits for the button at the bottom */
void sceneoptmovconfirm_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(sceneoptmovconfirm_procScene);
    }
}

/* 0x02236C84 procScene */
void sceneoptmovconfirm_procScene(void)
{
    sceneoptmovconfirm_input();
    sceneoptmovconfirm_draw();
    sceneoptmovconfirm_button();
}

/* 0x02236C58 input */
void sceneoptmovconfirm_input(void)
{
    if (DWCi_IPTlCheckTrigger(1)) {
        DWCi_BTNlSet(0);
    }
}

/* 0x02236C54 draw */
void sceneoptmovconfirm_draw(void)
{
}

/* 0x02236C20 button */
void sceneoptmovconfirm_button(void)
{
    if (DWCi_BTNlGet() == 0) {
        DWCi_SNDlPlay(6);
        DWCi_ChangeScene(sceneoptmovconfirm_endScene);
    }
}

/* 0x02236BF8 endScene */
void sceneoptmovconfirm_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(sceneoptmovconfirm_endScene1);
}

/* 0x02236BB0 endScene1 */
void sceneoptmovconfirm_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_BTNlEnd();
        DWCi_EFFlFade(3, 0, 0x15, 8);
        DWCi_ChangeScene(sceneoptmovconfirm_endScene2);
    }
}

/* 0x02236B50 endScene2 */
void sceneoptmovconfirm_endScene2(void)
{
    if (DWCi_EFFlCheck(0) == 0 && DWCi_BTNlIsEnd()) {
        DWCi_FNTlDeleteBgLcd(0);
        DWCi_GXlInvisible(0, 0x15);
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptMovWait);
    }
}

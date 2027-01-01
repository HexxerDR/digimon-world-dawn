/* sceneOptMovConfirm1.c (ov03, 0x02236E00): "move the settings to another console?" of the Wi-Fi setup screen (sceneoptmovconfirm1.c of Nintendo's DWC
 * utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

/* 0x02253AA0 */
u8 sceneoptmovconfirm1_Choose; /* the player has said yes */

void sceneoptmovconfirm1_endScene2(void);
void sceneoptmovconfirm1_endScene1(void);
void sceneoptmovconfirm1_endScene(void);
void sceneoptmovconfirm1_button(void);
void sceneoptmovconfirm1_draw(void);
void sceneoptmovconfirm1_input(void);
void sceneoptmovconfirm1_procScene(void);
void sceneoptmovconfirm1_procInit2(void);
void sceneoptmovconfirm1_procInit1(void);
void sceneoptmovconfirm1_procInit(void);
void sceneoptmovconfirm1_initGraphics(void);

/* 0x02237194 DWCi_SceneOptMovConfirm1 */
void DWCi_SceneOptMovConfirm1(void)
{
    sceneoptmovconfirm1_Choose = FALSE;
    sceneoptmovconfirm1_initGraphics();
    DWCi_HLlLoad(0x13);
    DWCi_COMMENTlDispEx(0x3c, -1, 0);
    DWCi_CMNlMsgDraw(0x1b);
    DWCi_ChangeScene(sceneoptmovconfirm1_procInit);
}

/* 0x022370F8 initGraphics */
void sceneoptmovconfirm1_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223709C procInit */
void sceneoptmovconfirm1_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(sceneoptmovconfirm1_procInit1);
}

/* 0x02237064 procInit1 */
void sceneoptmovconfirm1_procInit1(void)
{
    if (DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(3);
        DWCi_ChangeScene(sceneoptmovconfirm1_procInit2);
    }
}

/* 0x02237030 procInit2: waits for the buttons at the bottom */
void sceneoptmovconfirm1_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(sceneoptmovconfirm1_procScene);
    }
}

/* 0x02237014 procScene */
void sceneoptmovconfirm1_procScene(void)
{
    sceneoptmovconfirm1_input();
    sceneoptmovconfirm1_draw();
    sceneoptmovconfirm1_button();
}

/* 0x02236FD0 input */
void sceneoptmovconfirm1_input(void)
{
    if (DWCi_IPTlCheckTrigger(1)) {
        DWCi_BTNlSet(1);
    }
    if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
    }
}

/* 0x02236FCC draw */
void sceneoptmovconfirm1_draw(void)
{
}

/* 0x02236F70 button: 0 = no, 1 = yes */
void sceneoptmovconfirm1_button(void)
{
    switch (DWCi_BTNlGet()) {
    case 0:
        DWCi_SNDlPlay(7);
        break;
    case 1:
        DWCi_SNDlPlay(6);
        sceneoptmovconfirm1_Choose = TRUE;
        break;
    default:
        return;
    }
    DWCi_ChangeScene(sceneoptmovconfirm1_endScene);
}

/* 0x02236F48 endScene */
void sceneoptmovconfirm1_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(sceneoptmovconfirm1_endScene1);
}

/* 0x02236ED8 endScene1 */
void sceneoptmovconfirm1_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_BTNlEnd();
        if (!sceneoptmovconfirm1_Choose) {
            DWCi_EFFlFade(3, 1, 1, 8);
        }
        DWCi_EFFlFade(3, 0, 0x15, 8);
        DWCi_ChangeScene(sceneoptmovconfirm1_endScene2);
    }
}

/* 0x02236E00 endScene2 */
void sceneoptmovconfirm1_endScene2(void)
{
    if (DWCi_EFFlCheck(0) == 0 && (sceneoptmovconfirm1_Choose || DWCi_EFFlCheck(1) == 0) && DWCi_BTNlIsEnd()) {
        DWCi_FNTlDeleteBgLcd(0);
        if (!sceneoptmovconfirm1_Choose) {
            DWCi_COMMENTlDelete();
            DWCi_GXlInvisible(1, 1);
        }
        DWCi_GXlInvisible(0, 0x15);
        if (!sceneoptmovconfirm1_Choose) {
            DWCi_SetParam_(0, 1);
            DWCi_ChangeScene(DWCi_SceneOptMenu);
        } else {
            DWCi_SetParam_(0, 1);
            DWCi_ChangeScene(DWCi_SceneOptMovConfirm);
        }
    }
}

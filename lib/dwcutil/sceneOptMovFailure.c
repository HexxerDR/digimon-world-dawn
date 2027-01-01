/* sceneOptMovFailure.c (ov03, 0x02237430): "the move of the settings has failed, try again?" of the Wi-Fi setup screen (sceneoptmovfailure.c of Nintendo's
 * DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

/* 0x02253AAC */
u8 sceneoptmovfailure_Choose; /* the player has said yes */
/* 0x02253AA8 */
u8 sceneoptmovfailure_Comment; /* there is a message on the sub screen */

void sceneoptmovfailure_endScene2(void);
void sceneoptmovfailure_endScene1(void);
void sceneoptmovfailure_endScene(void);
void sceneoptmovfailure_button(void);
void sceneoptmovfailure_draw(void);
void sceneoptmovfailure_input(void);
void sceneoptmovfailure_procScene(void);
void sceneoptmovfailure_procInit2(void);
void sceneoptmovfailure_procInit1(void);
void sceneoptmovfailure_procInit(void);
void sceneoptmovfailure_initGraphics(void);

/* 0x022377F4 DWCi_SceneOptMovFailure */
void DWCi_SceneOptMovFailure(void)
{
    sceneoptmovfailure_initGraphics();
    DWCi_CMNlMsgDraw(0x20);
    sceneoptmovfailure_Comment = DWCi_COMMENTlDispEx(0x3c, -1, 0);
    DWCi_ChangeScene(sceneoptmovfailure_procInit);
}

/* 0x02237758 initGraphics */
void sceneoptmovfailure_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022376E8 procInit */
void sceneoptmovfailure_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    if (sceneoptmovfailure_Comment) {
        DWCi_EFFlFade(2, 1, 1, 8);
        DWCi_GXlVisible(1, 1);
    }
    DWCi_ChangeScene(sceneoptmovfailure_procInit1);
}

/* 0x0223769C procInit1 */
void sceneoptmovfailure_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(3);
        DWCi_ChangeScene(sceneoptmovfailure_procInit2);
    }
}

/* 0x02237658 procInit2: waits for the buttons at the bottom and the end of the move */
void sceneoptmovfailure_procInit2(void)
{
    if (DWCi_BTNlGet() != -2 && DWCi_MOVlIsEnd()) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(sceneoptmovfailure_procScene);
    }
}

/* 0x0223763C procScene */
void sceneoptmovfailure_procScene(void)
{
    sceneoptmovfailure_input();
    sceneoptmovfailure_draw();
    sceneoptmovfailure_button();
}

/* 0x022375F8 input */
void sceneoptmovfailure_input(void)
{
    if (DWCi_IPTlCheckTrigger(1)) {
        DWCi_BTNlSet(1);
    }
    if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
    }
}

/* 0x022375F4 draw */
void sceneoptmovfailure_draw(void)
{
}

/* 0x02237590 button: 0 = no, 1 = yes */
void sceneoptmovfailure_button(void)
{
    switch (DWCi_BTNlGet()) {
    case 1:
        sceneoptmovfailure_Choose = TRUE;
        DWCi_SNDlPlay(6);
        break;
    case 0:
        sceneoptmovfailure_Choose = FALSE;
        DWCi_SNDlPlay(7);
        break;
    default:
        return;
    }
    DWCi_ChangeScene(sceneoptmovfailure_endScene);
}

/* 0x02237568 endScene */
void sceneoptmovfailure_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(sceneoptmovfailure_endScene1);
}

/* 0x022374F8 endScene1 */
void sceneoptmovfailure_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_BTNlEnd();
        if (!sceneoptmovfailure_Choose) {
            DWCi_EFFlFade(3, 1, 1, 8);
        }
        DWCi_EFFlFade(3, 0, 0x15, 8);
        DWCi_ChangeScene(sceneoptmovfailure_endScene2);
    }
}

/* 0x02237430 endScene2 */
void sceneoptmovfailure_endScene2(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0 && DWCi_BTNlIsEnd()) {
        DWCi_FNTlDeleteBgLcd(0);
        if (!sceneoptmovfailure_Choose) {
            DWCi_COMMENTlDelete();
            DWCi_GXlInvisible(1, 1);
        }
        DWCi_GXlInvisible(0, 0x15);
        if (!sceneoptmovfailure_Choose) {
            DWCi_SetParam_(0, 1);
            DWCi_ChangeScene(DWCi_SceneOptMenu);
        } else {
            DWCi_SetParam_(0, 1);
            DWCi_ChangeScene(DWCi_SceneOptMovWait);
        }
    }
}

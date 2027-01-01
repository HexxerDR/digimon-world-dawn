/* sceneOptMovDisconnect.c (ov03, 0x022371E4): the other console has ended the move of the settings, on the Wi-Fi setup screen (sceneoptmovdisconnect.c of
 * Nintendo's DWC utility); the message stays for 120 frames. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

/* 0x02253AA4 */
u8 sceneoptmovdisconnect_Count; /* the frames so far */

void sceneoptmovdisconnect_wait(void);
void sceneoptmovdisconnect_endScene1(void);
void sceneoptmovdisconnect_endScene(void);
void sceneoptmovdisconnect_draw(void);
void sceneoptmovdisconnect_procScene(void);
void sceneoptmovdisconnect_procInit1(void);
void sceneoptmovdisconnect_procInit(void);
void sceneoptmovdisconnect_initGraphics(void);

/* 0x022373F8 DWCi_SceneOptMovDisconnect */
void DWCi_SceneOptMovDisconnect(void)
{
    sceneoptmovdisconnect_Count = 0;
    sceneoptmovdisconnect_initGraphics();
    DWCi_CMNlMsgDraw(0x21);
    DWCi_ChangeScene(sceneoptmovdisconnect_procInit);
}

/* 0x02237374 initGraphics */
void sceneoptmovdisconnect_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02237338 procInit */
void sceneoptmovdisconnect_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(sceneoptmovdisconnect_procInit1);
}

/* 0x022372F8 procInit1 */
void sceneoptmovdisconnect_procInit1(void)
{
    if (DWCi_EFFlCheck(0) == 0 && DWCi_MOVlIsEnd()) {
        DWCi_ChangeScene(sceneoptmovdisconnect_procScene);
    }
}

/* 0x022372E0 procScene */
void sceneoptmovdisconnect_procScene(void)
{
    sceneoptmovdisconnect_wait();
    sceneoptmovdisconnect_draw();
}

/* 0x022372DC draw */
void sceneoptmovdisconnect_draw(void)
{
}

/* 0x02237298 endScene */
void sceneoptmovdisconnect_endScene(void)
{
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(sceneoptmovdisconnect_endScene1);
}

/* 0x02237224 endScene1 */
void sceneoptmovdisconnect_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_FNTlDeleteBgLcd(0);
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(1, 1);
        DWCi_GXlInvisible(0, 0x15);
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptMenu);
    }
}

/* 0x022371E4 wait */
void sceneoptmovdisconnect_wait(void)
{
    sceneoptmovdisconnect_Count++;
    if (sceneoptmovdisconnect_Count >= 120) {
        DWCi_ChangeScene(sceneoptmovdisconnect_endScene);
    }
}

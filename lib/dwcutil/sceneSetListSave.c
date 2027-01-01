/* sceneSetListSave.c (ov03, 0x0223EAA0): saves the settings of a connection on the Wi-Fi setup screen and tells it (scenesetlistsave.c of Nintendo's DWC
 * utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

void scenesetlistsave_endScene1(void);
void scenesetlistsave_endScene(void);
void scenesetlistsave_draw(void);
void scenesetlistsave_input(void);
void scenesetlistsave_procScene(void);
void scenesetlistsave_procInit1(void);
void scenesetlistsave_procInit(void);
void scenesetlistsave_initGraphics(void);

/* 0x0223ECF4 DWCi_SceneSetListSave */
void DWCi_SceneSetListSave(void)
{
    scenesetlistsave_initGraphics();
    DWCi_HLlLoadSet();
    DWCi_SETTINGlSet();
    DWCi_ChangeScene(scenesetlistsave_procInit);
}

/* 0x0223EC48 initGraphics */
void scenesetlistsave_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    DWCi_CMNlLoadResource("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    DWCi_CMNlLoadResource("char/xb4None.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223EBEC procInit */
void scenesetlistsave_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x14, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x14);
    DWCi_ChangeScene(scenesetlistsave_procInit1);
}

/* 0x0223EB8C procInit1: the message, for a while */
void scenesetlistsave_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_WINlInitEx(0x44, 5, 1, -1, 0);
        DWCi_ChangeScene(scenesetlistsave_procScene);
    }
}

/* 0x0223EB58 procScene: waits until the message is gone */
void scenesetlistsave_procScene(void)
{
    scenesetlistsave_input();
    scenesetlistsave_draw();
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(scenesetlistsave_endScene);
    }
}

/* 0x0223EB54 input */
void scenesetlistsave_input(void)
{
}

/* 0x0223EB50 draw */
void scenesetlistsave_draw(void)
{
}

/* 0x0223EB0C endScene */
void scenesetlistsave_endScene(void)
{
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 0x14, 8);
    DWCi_ChangeScene(scenesetlistsave_endScene1);
}

/* 0x0223EAA0 endScene1: back to the choice of the connection */
void scenesetlistsave_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(1, 1);
        DWCi_GXlInvisible(0, 0x14);
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSelectAp);
    }
}

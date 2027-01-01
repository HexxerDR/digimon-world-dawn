/* sceneSetUsbComplete.c (ov03, 0x02242520): "the USB connector is set up" of the Wi-Fi setup screen (scenesetusbcomplete.c of Nintendo's DWC utility); the
 * message stays for 120 frames. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

/* 0x02253B30 */
u8 scenesetusbcomplete_Count; /* the frames so far */

void scenesetusbcomplete_wait(void);
void scenesetusbcomplete_endScene1(void);
void scenesetusbcomplete_endScene(void);
void scenesetusbcomplete_draw(void);
void scenesetusbcomplete_procScene(void);
void scenesetusbcomplete_procInit1(void);
void scenesetusbcomplete_procInit(void);
void scenesetusbcomplete_initGraphics(void);

/* 0x02242748 DWCi_SceneSetUsbComplete */
void DWCi_SceneSetUsbComplete(void)
{
    scenesetusbcomplete_Count = 0;
    scenesetusbcomplete_initGraphics();
    DWCi_HLlLoad(8);
    DWCi_CMNlMsgDraw(0x29);
    DWCi_SNDlPlay(0x10);
    DWCi_ChangeScene(scenesetusbcomplete_procInit);
}

/* 0x022426AC initGraphics */
void scenesetusbcomplete_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02242670 procInit */
void scenesetusbcomplete_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(scenesetusbcomplete_procInit1);
}

/* 0x02242640 procInit1 */
void scenesetusbcomplete_procInit1(void)
{
    if (DWCi_EFFlCheck(0) == 0) {
        DWCi_ChangeScene(scenesetusbcomplete_procScene);
    }
}

/* 0x02242628 procScene */
void scenesetusbcomplete_procScene(void)
{
    scenesetusbcomplete_wait();
    scenesetusbcomplete_draw();
}

/* 0x02242624 draw */
void scenesetusbcomplete_draw(void)
{
}

/* 0x022425E0 endScene */
void scenesetusbcomplete_endScene(void)
{
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(scenesetusbcomplete_endScene1);
}

/* 0x02242560 endScene1: the connection test comes next */
void scenesetusbcomplete_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_FNTlDeleteBgLcd(0);
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(1, 1);
        DWCi_GXlInvisible(0, 0x15);
        DWCi_SetParam_(0, 0);
        DWCi_SetParam2_(0, 2);
        DWCi_ChangeScene(DWCi_SceneSetTestConfirm);
    }
}

/* 0x02242520 wait */
void scenesetusbcomplete_wait(void)
{
    scenesetusbcomplete_Count++;
    if (scenesetusbcomplete_Count >= 120) {
        DWCi_ChangeScene(scenesetusbcomplete_endScene);
    }
}

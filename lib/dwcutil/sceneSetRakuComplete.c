/* sceneSetRakuComplete.c (ov03, 0x0223F700): "the one-touch setup is done" of the Wi-Fi setup screen (scenesetrakucomplete.c of Nintendo's DWC utility); the
 * message stays for 120 frames. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

/* 0x02253B00 */
u8 scenesetrakucomplete_Count; /* the frames so far */

void scenesetrakucomplete_wait(void);
void scenesetrakucomplete_endScene1(void);
void scenesetrakucomplete_endScene(void);
void scenesetrakucomplete_draw(void);
void scenesetrakucomplete_procScene(void);
void scenesetrakucomplete_procInit1(void);
void scenesetrakucomplete_procInit(void);
void scenesetrakucomplete_initGraphics(void);

/* 0x0223F928 DWCi_SceneSetRakuComplete */
void DWCi_SceneSetRakuComplete(void)
{
    scenesetrakucomplete_Count = 0;
    scenesetrakucomplete_initGraphics();
    DWCi_HLlLoadSet();
    DWCi_CMNlMsgDraw(0x26);
    DWCi_SNDlPlay(0x10);
    DWCi_ChangeScene(scenesetrakucomplete_procInit);
}

/* 0x0223F88C initGraphics */
void scenesetrakucomplete_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223F850 procInit */
void scenesetrakucomplete_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(scenesetrakucomplete_procInit1);
}

/* 0x0223F820 procInit1 */
void scenesetrakucomplete_procInit1(void)
{
    if (DWCi_EFFlCheck(0) == 0) {
        DWCi_ChangeScene(scenesetrakucomplete_procScene);
    }
}

/* 0x0223F808 procScene */
void scenesetrakucomplete_procScene(void)
{
    scenesetrakucomplete_wait();
    scenesetrakucomplete_draw();
}

/* 0x0223F804 draw */
void scenesetrakucomplete_draw(void)
{
}

/* 0x0223F7C0 endScene */
void scenesetrakucomplete_endScene(void)
{
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(scenesetrakucomplete_endScene1);
}

/* 0x0223F740 endScene1 */
void scenesetrakucomplete_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_FNTlDeleteBgLcd(0);
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(1, 1);
        DWCi_GXlInvisible(0, 0x15);
        DWCi_SetParam_(0, 0);
        DWCi_SetParam2_(0, 1);
        DWCi_ChangeScene(DWCi_SceneSetTestConfirm);
    }
}

/* 0x0223F700 wait */
void scenesetrakucomplete_wait(void)
{
    scenesetrakucomplete_Count++;
    if (scenesetrakucomplete_Count >= 120) {
        DWCi_ChangeScene(scenesetrakucomplete_endScene);
    }
}

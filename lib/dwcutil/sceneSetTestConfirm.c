/* sceneSetTestConfirm.c (ov03, 0x02242280): "the connection will be tested now" of the Wi-Fi setup screen (scenesettestconfirm.c of Nintendo's DWC utility).
 * Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

void scenesettestconfirm_endScene1(void);
void scenesettestconfirm_endScene(void);
void scenesettestconfirm_draw(void);
void scenesettestconfirm_input(void);
void scenesettestconfirm_procScene(void);
void scenesettestconfirm_procInit1(void);
void scenesettestconfirm_procInit(void);
void scenesettestconfirm_initGraphics(void);

/* 0x022424C0 DWCi_SceneSetTestConfirm: from 1 = after AOSS or the one-touch setup, 2 = after the USB connector */
void DWCi_SceneSetTestConfirm(void)
{
    s32 from;

    DWCi_SEARCHlEnd();
    DWCi_GetParam2_(0, &from);
    scenesettestconfirm_initGraphics();
    DWCi_COMMENTlDispEx(0x31, -1, 0);
    if (from != 2) {
        DWCi_HLlLoadSet();
    }
    if (from == 1) {
        DWCi_SETTINGlSet();
    }
    DWCi_ChangeScene(scenesettestconfirm_procInit);
}

/* 0x0224243C initGraphics */
void scenesettestconfirm_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/xb4None.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022423E0 procInit */
void scenesettestconfirm_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x14, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x14);
    DWCi_ChangeScene(scenesettestconfirm_procInit1);
}

/* 0x02242358 procInit1: the message depends on where the player comes from */
void scenesettestconfirm_procInit1(void)
{
    s32 messages[3] = { 0x2b, 0x2b, 0x49 };
    s32 from;

    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_GetParam2_(0, &from);
        DWCi_WINlInitEx(messages[from], 1, 1, -1, 0);
        DWCi_ChangeScene(scenesettestconfirm_procScene);
    }
}

/* 0x02242310 procScene */
void scenesettestconfirm_procScene(void)
{
    scenesettestconfirm_input();
    scenesettestconfirm_draw();
    if (DWCi_WINlGet() == 0) {
        DWCi_SNDlPlay(6);
        DWCi_WINlEnd();
        DWCi_SNDlPlay(6);
        DWCi_ChangeScene(scenesettestconfirm_endScene);
    }
}

/* 0x0224230C input */
void scenesettestconfirm_input(void)
{
}

/* 0x02242308 draw */
void scenesettestconfirm_draw(void)
{
}

/* 0x022422C8 endScene */
void scenesettestconfirm_endScene(void)
{
    if (!DWCi_WINlIsInit()) {
        DWCi_EFFlFade(3, 0, 0x14, 8);
        DWCi_ChangeScene(scenesettestconfirm_endScene1);
    }
}

/* 0x02242280 endScene1 */
void scenesettestconfirm_endScene1(void)
{
    if (DWCi_EFFlCheck(0) == 0) {
        DWCi_GXlInvisible(0, 0x14);
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneSetTest);
    }
}

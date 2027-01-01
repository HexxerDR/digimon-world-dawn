/* sceneSetAossComplete.c (ov03, 0x02238804): "the AOSS setup is done" of the Wi-Fi setup screen (scenesetaosscomplete.c of Nintendo's DWC utility); the message
 * stays for 120 frames. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

/* 0x02253AC8 */
u8 scenesetaosscomplete_Count; /* the frames so far */

void scenesetaosscomplete_wait(void);
void scenesetaosscomplete_endScene1(void);
void scenesetaosscomplete_endScene(void);
void scenesetaosscomplete_draw(void);
void scenesetaosscomplete_procScene(void);
void scenesetaosscomplete_procInit1(void);
void scenesetaosscomplete_procInit(void);
void scenesetaosscomplete_initGraphics(void);

/* 0x02238A14 DWCi_SceneSetAossComplete */
void DWCi_SceneSetAossComplete(void)
{
    scenesetaosscomplete_Count = 0;
    scenesetaosscomplete_initGraphics();
    DWCi_HLlLoadSet();
    DWCi_CMNlMsgDraw(0x23);
    DWCi_SNDlPlay(0x10);
    DWCi_ChangeScene(scenesetaosscomplete_procInit);
}

/* 0x02238990 initGraphics */
void scenesetaosscomplete_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02238954 procInit */
void scenesetaosscomplete_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(scenesetaosscomplete_procInit1);
}

/* 0x02238924 procInit1 */
void scenesetaosscomplete_procInit1(void)
{
    if (DWCi_EFFlCheck(0) == 0) {
        DWCi_ChangeScene(scenesetaosscomplete_procScene);
    }
}

/* 0x0223890C procScene */
void scenesetaosscomplete_procScene(void)
{
    scenesetaosscomplete_wait();
    scenesetaosscomplete_draw();
}

/* 0x02238908 draw */
void scenesetaosscomplete_draw(void)
{
}

/* 0x022388C4 endScene */
void scenesetaosscomplete_endScene(void)
{
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(scenesetaosscomplete_endScene1);
}

/* 0x02238844 endScene1 */
void scenesetaosscomplete_endScene1(void)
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

/* 0x02238804 wait */
void scenesetaosscomplete_wait(void)
{
    scenesetaosscomplete_Count++;
    if (scenesetaosscomplete_Count >= 120) {
        DWCi_ChangeScene(scenesetaosscomplete_endScene);
    }
}

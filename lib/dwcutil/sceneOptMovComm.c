/* sceneOptMovComm.c (ov03, 0x022365E0): the settings are being sent to the other console, on the Wi-Fi setup screen (sceneoptmovcomm.c of Nintendo's
 * DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

/* how it went */
enum { MOVE_FAILED, MOVE_SENT, MOVE_ENDED };

/* 0x02253A9C */
u8 sceneoptmovcomm_Choose;

void sceneoptmovcomm_cbMov(s32 event);
void sceneoptmovcomm_endScene1(void);
void sceneoptmovcomm_endScene(void);
void sceneoptmovcomm_draw(void);
void sceneoptmovcomm_input(void);
void sceneoptmovcomm_procScene(void);
void sceneoptmovcomm_procInit1(void);
void sceneoptmovcomm_procInit(void);
void sceneoptmovcomm_initGraphics(void);

/* 0x02236880 DWCi_SceneOptMovComm */
void DWCi_SceneOptMovComm(void)
{
    sceneoptmovcomm_initGraphics();
    DWCi_CMNlMsgDraw(0x1e);
    DWCi_ANIMElInitEx(0);
    DWCi_ICONlInit(1);
    DWCi_SNDlPlay(0xb);
    DWCi_ChangeScene(sceneoptmovcomm_procInit);
}

/* 0x022367E4 initGraphics */
void sceneoptmovcomm_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022367A8 procInit */
void sceneoptmovcomm_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(sceneoptmovcomm_procInit1);
}

/* 0x0223676C procInit1 */
void sceneoptmovcomm_procInit1(void)
{
    if (DWCi_EFFlCheck(0) == 0) {
        DWCi_MOVlChangeCallback(sceneoptmovcomm_cbMov);
        DWCi_ChangeScene(sceneoptmovcomm_procScene);
    }
}

/* 0x02236754 procScene */
void sceneoptmovcomm_procScene(void)
{
    sceneoptmovcomm_input();
    sceneoptmovcomm_draw();
}

/* 0x02236750 input */
void sceneoptmovcomm_input(void)
{
}

/* 0x0223674C draw */
void sceneoptmovcomm_draw(void)
{
}

/* 0x0223671C endScene */
void sceneoptmovcomm_endScene(void)
{
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(sceneoptmovcomm_endScene1);
}

/* 0x02236670 endScene1 */
void sceneoptmovcomm_endScene1(void)
{
    if (DWCi_EFFlCheck(0) == 0 && DWCi_MOVlIsEnd()) {
        DWCi_ICONlEnd();
        DWCi_ANIMElEnd();
        DWCi_FNTlDeleteBgLcd(0);
        DWCi_GXlInvisible(0, 0x15);
        DWCi_SetParam_(0, 1);
        if (sceneoptmovcomm_Choose == MOVE_FAILED) {
            DWCi_ChangeScene(DWCi_SceneOptMovFailure);
        } else if (sceneoptmovcomm_Choose == MOVE_ENDED) {
            DWCi_ChangeScene(DWCi_SceneOptMovDisconnect);
        } else {
            DWCi_ChangeScene(DWCi_SceneOptMovComplete);
        }
    }
}

/* 0x022365E0 cbMov: what move.c tells; once the settings are sent they are erased here */
void sceneoptmovcomm_cbMov(s32 event)
{
    if (event == OV03_MOVE_DONE) {
        DWCi_SETTINGlEraseAll();
        sceneoptmovcomm_Choose = MOVE_SENT;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(0x10);
    } else if (event == OV03_MOVE_ENDED) {
        sceneoptmovcomm_Choose = MOVE_ENDED;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(0x12);
    } else {
        sceneoptmovcomm_Choose = MOVE_FAILED;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(0x12);
    }
    DWCi_MOVlChangeCallback(0);
    DWCi_MOVlEnd();
    DWCi_ChangeScene(sceneoptmovcomm_endScene);
}

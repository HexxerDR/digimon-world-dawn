/* sceneOptMovUser.c (ov03, 0x02237838): "send the settings to this player?" of the Wi-Fi setup screen (sceneoptmovuser.c of Nintendo's DWC utility).
 * Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

/* nitro/mb.h, MBUserInfo: the player at the other console */
typedef struct {
    u8 color : 4;
    u8 playerNo : 4;
    u8 nameLength;
    u16 name[10];
} Ov03MoveUser;

/* 0x0224FCD4 */
const Ov03Rect R_USER = { 8, 53, 248, 81 }; /* the player's name */
/* 0x02253AB4 */
u8 sceneoptmovuser_Choose; /* the player has said yes */
/* 0x02253AB0 */
u8 sceneoptmovuser_Error; /* the move ended or failed during the question */

void sceneoptmovuser_cbMov(s32 event);
void sceneoptmovuser_endScene2(void);
void sceneoptmovuser_endScene1(void);
void sceneoptmovuser_endScene(void);
void sceneoptmovuser_draw(void);
void sceneoptmovuser_input(void);
void sceneoptmovuser_procScene(void);
void sceneoptmovuser_procInit2(void);
void sceneoptmovuser_procInit1(void);
void sceneoptmovuser_procInit(void);
void sceneoptmovuser_initGraphics(void);

/* 0x02237BE8 DWCi_SceneOptMovUser */
void DWCi_SceneOptMovUser(void)
{
    const Ov03MoveUser *user;
    Ov03Text *text;
    u16 name[11];

    user = DWCi_MOVlGetChild();
    text = DWCi_FNTlFormBgEx(0, 0);
    sceneoptmovuser_Choose = FALSE;
    sceneoptmovuser_Error = FALSE;
    sceneoptmovuser_initGraphics();
    MIi_CpuClear16(0, name, sizeof(name));
    MIi_CpuCopy16(user->name, name, user->nameLength * 2);
    DWCi_FNTlDrawRect(text, R_USER.left, R_USER.top, R_USER.right - R_USER.left,
                       R_USER.bottom - R_USER.top, 2, 0x480, name);
    DWCi_FNTlRenewBg(text);
    DWCi_MOVlChangeCallback(sceneoptmovuser_cbMov);
    DWCi_ChangeScene(sceneoptmovuser_procInit);
}

/* 0x02237B4C initGraphics */
void sceneoptmovuser_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/jb5Move.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02237B10 procInit */
void sceneoptmovuser_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(sceneoptmovuser_procInit1);
}

/* 0x02237AC8 procInit1: asks */
void sceneoptmovuser_procInit1(void)
{
    if (DWCi_EFFlCheck(0) == 0) {
        DWCi_WINlInitEx(0x1d, 4, 0, -1, 0);
        DWCi_ChangeScene(sceneoptmovuser_procInit2);
    }
}

/* 0x02237A98 procInit2 */
void sceneoptmovuser_procInit2(void)
{
    if (DWCi_WINlGet() != -2) {
        DWCi_ChangeScene(sceneoptmovuser_procScene);
    }
}

/* 0x02237A1C procScene */
void sceneoptmovuser_procScene(void)
{
    sceneoptmovuser_input();
    sceneoptmovuser_draw();
    switch (DWCi_WINlGet()) {
    case 0:
        sceneoptmovuser_Choose = FALSE;
        DWCi_SNDlPlay(7);
        break;
    case 1:
        sceneoptmovuser_Choose = TRUE;
        DWCi_SNDlPlay(0xe);
        break;
    default:
        return;
    }
    DWCi_MOVlChangeCallback(0);
    DWCi_WINlEnd();
    DWCi_ChangeScene(sceneoptmovuser_endScene);
}

/* 0x02237A18 input */
void sceneoptmovuser_input(void)
{
}

/* 0x02237A14 draw */
void sceneoptmovuser_draw(void)
{
}

/* 0x022379AC endScene */
void sceneoptmovuser_endScene(void)
{
    if (!DWCi_WINlIsInit()) {
        if (!sceneoptmovuser_Choose) {
            DWCi_EFFlFade(3, 1, 1, 8);
        }
        DWCi_EFFlFade(3, 0, 0x15, 8);
        DWCi_ChangeScene(sceneoptmovuser_endScene1);
    }
}

/* 0x02237934 endScene1: sends the settings, or ends the move */
void sceneoptmovuser_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        if (!sceneoptmovuser_Error && sceneoptmovuser_Choose == TRUE) {
            DWCi_MOVlAdmitChild();
        } else {
            DWCi_MOVlEnd();
        }
        DWCi_ChangeScene(sceneoptmovuser_endScene2);
    }
}

/* 0x0223784C endScene2: waits for the end of the move, unless it goes on */
void sceneoptmovuser_endScene2(void)
{
    if ((sceneoptmovuser_Error || !sceneoptmovuser_Choose) && !DWCi_MOVlIsEnd()) {
        return;
    }
    DWCi_FNTlDeleteBgLcd(0);
    DWCi_GXlInvisible(0, 0x15);
    if (!sceneoptmovuser_Choose) {
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(1, 1);
    }
    DWCi_SetParam_(0, 1);
    if (sceneoptmovuser_Error) {
        DWCi_ChangeScene(DWCi_SceneOptMovFailure);
    } else if (!sceneoptmovuser_Choose) {
        DWCi_GXlInvisible(1, 1);
        DWCi_ChangeScene(DWCi_SceneOptMenu);
    } else {
        DWCi_ChangeScene(DWCi_SceneOptMovComm);
    }
}

/* 0x02237838 cbMov: what move.c tells */
void sceneoptmovuser_cbMov(s32 event)
{
    sceneoptmovuser_Error = TRUE;
}

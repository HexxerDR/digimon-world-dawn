/* sceneSetSearch.c (ov03, 0x0223FEC0): the scan for access points on the Wi-Fi setup screen (scenesetsearch.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

/* how the scan ended */
enum { SEARCH_CANCELLED, SEARCH_FOUND, SEARCH_NONE, SEARCH_ONLY_WPA /* none that the utility can set */ };

/* 0x02253B0C */
u16 scenesetsearch_Count; /* the frames so far */
/* 0x02253B08 */
u8 scenesetsearch_Choose; /* how the scan ended */

void scenesetsearch_procError1(void);
void scenesetsearch_procError(void);
void scenesetsearch_endScene2(void);
void scenesetsearch_endScene1(void);
void scenesetsearch_endScene(void);
void scenesetsearch_button(void);
void scenesetsearch_draw(void);
void scenesetsearch_input(void);
void isEnd(void);
void scenesetsearch_procScene(void);
void scenesetsearch_procInit2(void);
void scenesetsearch_procInit1(void);
void scenesetsearch_procInit(void);
void scenesetsearch_initGraphics(void);

/* 0x022403E4 DWCi_SceneSetSearch */
void DWCi_SceneSetSearch(void)
{
    scenesetsearch_Count = 0;
    scenesetsearch_Choose = SEARCH_CANCELLED;
    scenesetsearch_initGraphics();
    DWCi_COMMENTlDispEx(0x33, -1, 0);
    DWCi_HLlLoadSet();
    DWCi_CMNlStep(2);
    DWCi_CMNlMsgDraw(0x33);
    DWCi_ANIMElInitEx(0);
    DWCi_SEARCHlInit();
    DWCi_SEARCHlBegin();
    DWCi_SNDlPlay(0xa);
    DWCi_ChangeScene(scenesetsearch_procInit);
}

/* 0x02240320 initGraphics */
void scenesetsearch_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    DWCi_CMNlLoadResource("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    DWCi_CMNlLoadResource("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022402C4 procInit */
void scenesetsearch_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(scenesetsearch_procInit1);
}

/* 0x02240278 procInit1 */
void scenesetsearch_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(1);
        DWCi_ChangeScene(scenesetsearch_procInit2);
    }
}

/* 0x02240244 procInit2: waits for the button at the bottom */
void scenesetsearch_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(scenesetsearch_procScene);
    }
}

/* 0x02240224 procScene */
void scenesetsearch_procScene(void)
{
    scenesetsearch_input();
    scenesetsearch_draw();
    scenesetsearch_button();
    isEnd();
}

/* 0x022400F8 isEnd: after 300 frames, looks at what the scan found */
void isEnd(void)
{
    Ov03ApEntry *entries;
    s32 count;
    s32 i;

    scenesetsearch_Count++;
    if (scenesetsearch_Count < 300) {
        return;
    }
    DWCi_SNDlStop();
    count = DWCi_SEARCHlGetApInfo(&entries);
    if (count == 0) {
        scenesetsearch_Choose = SEARCH_NONE;
        DWCi_WINlInitEx(0xf, 1, 1, -1, 0);
        DWCi_SNDlPlay(0x12);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(scenesetsearch_procError);
        return;
    }
    for (i = 0; i < count; i++) {
        if (entries[i].security != OV03_AP_WPA) {
            break;
        }
    }
    if (i == count) {
        scenesetsearch_Choose = SEARCH_ONLY_WPA;
        DWCi_WINlInitEx(0xe, 1, 1, -1, 0);
        DWCi_SNDlPlay(0x12);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(scenesetsearch_procError);
        return;
    }
    scenesetsearch_Choose = SEARCH_FOUND;
    DWCi_SNDlPlay(0xf);
    DWCi_ChangeScene(scenesetsearch_endScene);
}

/* 0x022400C8 input */
void scenesetsearch_input(void)
{
    if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_SNDlStop();
        DWCi_BTNlSet(0);
    }
}

/* 0x022400C4 draw */
void scenesetsearch_draw(void)
{
}

/* 0x0224008C button: ends the scan */
void scenesetsearch_button(void)
{
    if (DWCi_BTNlGet() == 0) {
        DWCi_SNDlStop();
        DWCi_SNDlPlay(7);
        DWCi_ChangeScene(scenesetsearch_endScene);
    }
}

/* 0x02240064 endScene */
void scenesetsearch_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(scenesetsearch_endScene1);
}

/* 0x02240008 endScene1 */
void scenesetsearch_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_BTNlEnd();
        DWCi_EFFlFade(3, 1, 1, 8);
        DWCi_EFFlFade(3, 0, 0x15, 8);
        DWCi_ChangeScene(scenesetsearch_endScene2);
    }
}

/* 0x0223FF24 endScene2 */
void scenesetsearch_endScene2(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0 && DWCi_BTNlIsEnd()) {
        while (!DWCi_SEARCHlStop()) {
        }
        DWCi_ANIMElEnd();
        DWCi_FNTlDeleteBgLcd(0);
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(1, 1);
        DWCi_GXlInvisible(0, 0x15);
        if (scenesetsearch_Choose != SEARCH_FOUND) {
            DWCi_SEARCHlEnd();
            DWCi_SETTINGlSetSetting(DWCi_SETTIGNlGet()->index);
            DWCi_SetParam_(2, 1);
            DWCi_ChangeScene(DWCi_SceneSetSelectWay);
        } else {
            DWCi_SetParam_(0, 1);
            DWCi_SetParam2_(0, 0);
            DWCi_ChangeScene(DWCi_SceneSetApList);
        }
    }
}

/* 0x0223FEEC procError */
void scenesetsearch_procError(void)
{
    if (DWCi_WINlGet() == 0) {
        DWCi_SNDlPlay(6);
        DWCi_WINlEnd();
        DWCi_ChangeScene(scenesetsearch_procError1);
    }
}

/* 0x0223FEC0 procError1 */
void scenesetsearch_procError1(void)
{
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(scenesetsearch_endScene);
    }
}

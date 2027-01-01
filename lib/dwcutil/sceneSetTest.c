/* sceneSetTest.c: the connection test of the Wi-Fi setup screen (scenesettest.c of Nintendo's DWC utility), with the library's
 * automatic connection. Our own C, but for two functions:
 * Public code: pokebw2, lib/dwcutilui/src/scenesettest.c for 0x02241B38 and 0x02241B48, with our names; 0x02241B48 calls
 * DWCi_HEAPlAlloc 0224BB48, the newer version DWCi_HEAPlAllocEx.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

void acFree(u32 name, void *p, s32 size); /* acFree */
void *acAlloc(u32 name, s32 size); /* acAlloc */

/* the utility's heap, DMA channel 3, wireless switched on and off by the library; the mode is set at run time */
/* 0x02250094 */
const Ov03AcConfig AC_CONFIG = { acAlloc, acFree, 3, 1, 0, 0 };

/* 0x02253B28 */
u8 scenesettest_Choose; /* the test succeeded */

void taskAc(Ov03Task *task, void *arg);
void scenesettest_endScene2(void);
void scenesettest_endScene1(void);
void scenesettest_endScene(void);
void scenesettest_button(void);
void scenesettest_draw(void);
void scenesettest_input(void);
void scenesettest_procScene(void);
void scenesettest_procInit1(void);
void scenesettest_procInit(void);
void initAc(void);
void scenesettest_initGraphics(void);

/* 0x02241F0C DWCi_SceneSetTest */
void DWCi_SceneSetTest(void)
{
    s32 from;

    scenesettest_Choose = FALSE;
    scenesettest_initGraphics();
    DWCi_GetParam2_(0, &from);
    if (from == 0) {
        DWCi_COMMENTlDispEx(0x31, -1, 0);
    }
    DWCi_CMNlStep(2);
    if (from == 0) {
        DWCi_HLlLoadSet();
    }
    DWCi_CMNlMsgDraw(0x2c);
    DWCi_ANIMElInitEx(0);
    initAc();
    DWCi_ICONlInit(0);
    DWCi_SNDlPlay(0xc);
    DWCi_ChangeScene(scenesettest_procInit);
}

/* 0x02241E48 initGraphics */
void scenesettest_initGraphics(void)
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

/* 0x02241DB0 initAc: tests the connection being edited, or the USB connector (from 2) */
void initAc(void)
{
    Ov03SettingsEdit *edit = DWCi_SETTIGNlGet();
    Ov03AcConfig config;
    s32 from;

    MIi_CpuCopy32(&AC_CONFIG, &config, sizeof(config));
    DWCi_GetParam2_(0, &from);
    if (from == 2) {
        config.mode = 4;
    } else {
        config.mode = edit->index + 1;
    }
    if (!DWC_AC_Create(&config)) {
        OS_Terminate();
    }
    if (from == 0) {
        DWCi_AC_InsertApInfo(edit->index, edit);
    }
    DWCi_TSKlForm(0, taskAc, 0, 0x78);
}

/* 0x02241D3C procInit */
void scenesettest_procInit(void)
{
    s32 from;

    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_GetParam2_(0, &from);
    if (from == 0) {
        DWCi_EFFlFade(2, 1, 1, 8);
        DWCi_GXlVisible(1, 1);
    }
    DWCi_ChangeScene(scenesettest_procInit1);
}

/* 0x02241CF8 procInit1 */
void scenesettest_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_ChangeScene(scenesettest_procScene);
    }
}

/* 0x02241CDC procScene */
void scenesettest_procScene(void)
{
    scenesettest_input();
    scenesettest_draw();
    scenesettest_button();
}

/* 0x02241CD8 input */
void scenesettest_input(void)
{
}

/* 0x02241CD4 draw */
void scenesettest_draw(void)
{
}

/* 0x02241CD0 button */
void scenesettest_button(void)
{
}

/* 0x02241CA0 endScene */
void scenesettest_endScene(void)
{
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(scenesettest_endScene1);
}

/* 0x02241C70 endScene1 */
void scenesettest_endScene1(void)
{
    if (DWCi_EFFlCheck(0) == 0) {
        DWCi_ChangeScene(scenesettest_endScene2);
    }
}

/* 0x02241BD4 endScene2: puts the Wi-Fi ID back into the first two pages, then the message of the success or the error */
void scenesettest_endScene2(void)
{
    Ov03SettingsPage *pages = DWCi_SETTINGlGetMemMap();

    if (!DWC_AC_Destroy()) {
        return;
    }
    MI_CpuCopy8(DWCi_BACKUPlGetWifi(), pages[0].wifi, sizeof(pages[0].wifi));
    MI_CpuCopy8(DWCi_BACKUPlGetWifi(), pages[1].wifi, sizeof(pages[1].wifi));
    DWCi_ANIMElEnd();
    DWCi_FNTlDeleteBgLcd(0);
    DWCi_GXlInvisible(0, 0x15);
    if (!scenesettest_Choose) {
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneSetError);
    } else {
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneSetTestCompletet);
    }
}

/* 0x02241B5C taskAc: runs the connection until it stands or fails */
void taskAc(Ov03Task *task, void *arg)
{
    s32 result = DWC_AC_Process();

    if (result == 0) {
        return;
    }
    DWCi_ICONlEnd();
    DWCi_SNDlStop();
    if (result > 0) {
        scenesettest_Choose = TRUE;
        DWCi_SNDlPlay(0x11);
    } else {
        DWCi_SetErrorCode(DWC_AC_GetStatus());
        DWCi_SNDlPlay(0x12);
    }
    DWCi_ChangeScene(scenesettest_endScene);
    DWCi_TSKlDelete(0, task);
}

/* 0x02241B48 acAlloc (public code) */
void *acAlloc(u32 name, s32 size)
{
    return DWCi_HEAPlAlloc(size, 0x20);
}

/* 0x02241B38 acFree (public code) */
void acFree(u32 name, void *p, s32 size)
{
    DWCi_HEAPlFree2(p);
}

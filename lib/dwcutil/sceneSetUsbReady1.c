/* sceneSetUsbReady1.c (ov03, 0x02242BB8): the search for the Nintendo Wi-Fi USB Connector on the Wi-Fi setup screen (scenesetusbready1.c of Nintendo's DWC
 * utility). Our own C, but for two functions:
 * Public code: pokebw2, lib/dwcutilui/src/scenesetusbready1.c for 0x02242CFC and 0x02242E00, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

/* how the search ended */
enum {
    USB_RUNNING,
    USB_DONE, /* the connector took the console */
    USB_CANCELLED,
    USB_RETRY /* back to the question before the search */
};

/* nitro/os.h, OSOwnerInfo */
typedef struct {
    u8 language;
    u8 favoriteColor;
    u8 birthMonth;
    u8 birthDay;
    u16 nickName[10]; /* 0x04 */
    u16 nickNameLength; /* 0x18 */
    u16 comment[26];
    u16 commentLength; /* 0x4e */
} Ov03OwnerInfo;

/* 0x02253B38 */
u8 scenesetusbready1_Choose; /* how the search ended */

void procBoth1(void);
void procBoth(void);
void procNotFound1(void);
void procNotFound(void);
void cbUsb(s32 result);
void scenesetusbready1_endScene2(void);
void scenesetusbready1_endScene1(void);
void scenesetusbready1_endScene(void);
void scenesetusbready1_button(void);
void scenesetusbready1_draw(void);
void scenesetusbready1_input(void);
void scenesetusbready1_procScene(void);
void scenesetusbready1_procInit2(void);
void scenesetusbready1_procInit1(void);
void scenesetusbready1_procInit(void);
void scenesetusbready1_initGraphics(void);

/* 0x02243274 DWCi_IsFold: the console is closed */
BOOL scenesetusbready1_DWCi_IsFold(void)
{
    if (Ov03DetectFold()) {
        return TRUE;
    }
    return FALSE;
}

/* 0x022431E0 DWCi_SceneSetUsbReady1 */
void DWCi_SceneSetUsbReady1(void)
{
    u16 name[11];
    Ov03OwnerInfo owner;

    scenesetusbready1_Choose = USB_RUNNING;
    scenesetusbready1_initGraphics();
    DWCi_HLlLoad(8);
    DWCi_CMNlStep(2);
    OS_GetOwnerInfo(&owner);
    MIi_CpuClear16(0, name, sizeof(name));
    MIi_CpuCopy16(owner.nickName, name, owner.nickNameLength * 2);
    DWCi_CMNlMsgNameDraw(name, 0x28);
    DWCi_ANIMElInitEx(0);
    DWCi_USBAPlBegin(cbUsb);
    DWCi_SNDlPlay(0xb);
    DWCi_ChangeScene(scenesetusbready1_procInit);
}

/* 0x0224311C initGraphics */
void scenesetusbready1_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    DWCi_CMNlLoadResource("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    DWCi_CMNlLoadResource("char/jb4Usb.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022430E0 procInit */
void scenesetusbready1_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(scenesetusbready1_procInit1);
}

/* 0x022430A8 procInit1 */
void scenesetusbready1_procInit1(void)
{
    if (DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(2);
        DWCi_ChangeScene(scenesetusbready1_procInit2);
    }
}

/* 0x02243074 procInit2: waits for the button at the bottom */
void scenesetusbready1_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(scenesetusbready1_procScene);
    }
}

/* 0x02243058 procScene */
void scenesetusbready1_procScene(void)
{
    scenesetusbready1_input();
    scenesetusbready1_draw();
    scenesetusbready1_button();
}

/* 0x02243010 input: closing the console counts as the button */
void scenesetusbready1_input(void)
{
    if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
    } else if (scenesetusbready1_DWCi_IsFold()) {
        DWCi_BTNlSet(0);
    }
}

/* 0x0224300C draw */
void scenesetusbready1_draw(void)
{
}

/* 0x02242FB0 button: ends the search */
void scenesetusbready1_button(void)
{
    if (scenesetusbready1_Choose == USB_RUNNING && DWCi_BTNlGet() == 0) {
        scenesetusbready1_Choose = USB_CANCELLED;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(7);
        DWCi_ChangeScene(scenesetusbready1_endScene);
    }
}

/* 0x02242F88 endScene */
void scenesetusbready1_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(scenesetusbready1_endScene1);
}

/* 0x02242F10 endScene1 */
void scenesetusbready1_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_BTNlEnd();
        if (scenesetusbready1_Choose == USB_CANCELLED || scenesetusbready1_Choose == USB_RETRY) {
            DWCi_EFFlFade(3, 1, 1, 8);
        }
        DWCi_EFFlFade(3, 0, 0x15, 8);
        DWCi_ChangeScene(scenesetusbready1_endScene2);
    }
}

/* 0x02242E00 endScene2 (public code) */
void scenesetusbready1_endScene2(void)
{
    if (DWCi_EFFlCheck(0) == 0 && (scenesetusbready1_Choose != USB_CANCELLED || DWCi_EFFlCheck(1) == 0) && DWCi_BTNlIsEnd()) {
        DWCi_USBAPlEnd();
        DWCi_ANIMElEnd();
        DWCi_FNTlDeleteBgLcd(0);
        if (scenesetusbready1_Choose == USB_CANCELLED || scenesetusbready1_Choose == USB_RETRY) {
            DWCi_COMMENTlDelete();
            DWCi_GXlInvisible(1, 1);
        }
        DWCi_GXlInvisible(0, 0x15);
        if (scenesetusbready1_Choose == USB_CANCELLED) {
            DWCi_SetParam_(2, 1);
            DWCi_ChangeScene(DWCi_SceneSetSelectAp);
        } else if (scenesetusbready1_Choose == USB_RETRY) {
            DWCi_SetParam_(2, 1);
            DWCi_ChangeScene(DWCi_SceneSetUsbReady);
        } else {
            DWCi_SetParam_(0, 0);
            DWCi_ChangeScene(DWCi_SceneSetUsbComplete);
        }
    }
}

/* 0x02242CFC cbUsb: what usbap.c tells (public code) */
void cbUsb(s32 result)
{
    if (scenesetusbready1_Choose != USB_RUNNING) {
        return;
    }
    switch (result) {
    case OV03_USB_NONE:
        scenesetusbready1_Choose = USB_RETRY;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(0x12);
        DWCi_WINlInitEx(0x10, 1, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(procNotFound);
        break;
    case OV03_USB_FOUND:
        scenesetusbready1_Choose = USB_DONE;
        DWCi_SNDlStop();
        DWCi_ChangeScene(scenesetusbready1_endScene);
        break;
    case OV03_USB_SEVERAL:
        DWCi_SNDlStop();
        DWCi_USBAPlSetCallback(0);
        DWCi_WINlInitEx(0x11, 0, 1, -1, 0);
        DWCi_BTNlDisable();
        DWCi_ChangeScene(procBoth);
        break;
    case OV03_USB_FAILED:
        scenesetusbready1_Choose = USB_CANCELLED;
        DWCi_SNDlStop();
        DWCi_SNDlPlay(9);
        DWCi_ChangeScene(scenesetusbready1_endScene);
        break;
    }
}

/* 0x02242CC4 procNotFound */
void procNotFound(void)
{
    if (DWCi_WINlGet() == 0) {
        DWCi_SNDlPlay(6);
        DWCi_WINlEnd();
        DWCi_ChangeScene(procNotFound1);
    }
}

/* 0x02242C98 procNotFound1 */
void procNotFound1(void)
{
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(scenesetusbready1_endScene);
    }
}

/* 0x02242C30 procBoth: several connectors; the first button ends the setup, the second searches again */
void procBoth(void)
{
    switch (DWCi_WINlGet()) {
    case 1:
        scenesetusbready1_Choose = USB_RETRY;
        DWCi_SNDlPlay(6);
        break;
    case 0:
        scenesetusbready1_Choose = USB_DONE;
        DWCi_SNDlPlay(7);
        break;
    default:
        return;
    }
    DWCi_WINlEnd();
    DWCi_ChangeScene(procBoth1);
}

/* 0x02242BB8 procBoth1 */
void procBoth1(void)
{
    if (!DWCi_WINlIsInit()) {
        if (scenesetusbready1_Choose == USB_DONE) {
            DWCi_ChangeScene(scenesetusbready1_endScene);
        } else {
            DWCi_SNDlPlay(0xb);
            DWCi_BTNlEnable();
            scenesetusbready1_Choose = USB_RUNNING;
            DWCi_USBAPlSetCallback(cbUsb);
            DWCi_ChangeScene(scenesetusbready1_procScene);
        }
    }
}

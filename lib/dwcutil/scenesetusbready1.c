/* ov03_02242bb8: the search for the Nintendo Wi-Fi USB Connector on the Wi-Fi setup screen (scenesetusbready1.c of Nintendo's DWC
 * utility). Our own C, but for two functions:
 * Public code: pokebw2, lib/dwcutilui/src/scenesetusbready1.c for 0x02242CFC and 0x02242E00, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_h.h"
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

u8 data_02253B38; /* how the search ended */

void func_ov03_02242BB8(void);
void func_ov03_02242C30(void);
void func_ov03_02242C98(void);
void func_ov03_02242CC4(void);
void func_ov03_02242CFC(s32 result);
void func_ov03_02242E00(void);
void func_ov03_02242F10(void);
void func_ov03_02242F88(void);
void func_ov03_02242FB0(void);
void func_ov03_0224300C(void);
void func_ov03_02243010(void);
void func_ov03_02243058(void);
void func_ov03_02243074(void);
void func_ov03_022430A8(void);
void func_ov03_022430E0(void);
void func_ov03_0224311C(void);

/* 0x02243274 DWCi_IsFold: the console is closed */
BOOL func_ov03_02243274(void)
{
    if (Ov03DetectFold()) {
        return TRUE;
    }
    return FALSE;
}

/* 0x022431E0 DWCi_SceneSetUsbReady1 */
void func_ov03_022431E0(void)
{
    u16 name[11];
    Ov03OwnerInfo owner;

    data_02253B38 = USB_RUNNING;
    func_ov03_0224311C();
    func_ov03_02230010(8);
    func_ov03_0222FC68(2);
    sub_02006d84(&owner);
    sub_02007444(0, name, sizeof(name));
    sub_0200745c(owner.nickName, name, owner.nickNameLength * 2);
    func_ov03_0222FAEC(name, 0x28);
    func_ov03_0222F1D8(0);
    func_ov03_02246038(func_ov03_02242CFC);
    func_ov03_02244D90(0xb);
    func_ov03_02233B00(func_ov03_022430E0);
}

/* 0x0224311C initGraphics */
void func_ov03_0224311C(void)
{
    func_ov03_0222FCB8("char/jbBgStep3.ncg.l", sub_02002f54);
    func_ov03_0222FCB8("char/ybBgStep3.ncl.l", sub_02003758);
    func_ov03_0222FCB8("char/jb4Usb.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022430E0 procInit */
void func_ov03_022430E0(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_022430A8);
}

/* 0x022430A8 procInit1 */
void func_ov03_022430A8(void)
{
    if (func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(2);
        func_ov03_02233B00(func_ov03_02243074);
    }
}

/* 0x02243074 procInit2: waits for the button at the bottom */
void func_ov03_02243074(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_02243058);
    }
}

/* 0x02243058 procScene */
void func_ov03_02243058(void)
{
    func_ov03_02243010();
    func_ov03_0224300C();
    func_ov03_02242FB0();
}

/* 0x02243010 input: closing the console counts as the button */
void func_ov03_02243010(void)
{
    if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
    } else if (func_ov03_02243274()) {
        func_ov03_0222F838(0);
    }
}

/* 0x0224300C draw */
void func_ov03_0224300C(void)
{
}

/* 0x02242FB0 button: ends the search */
void func_ov03_02242FB0(void)
{
    if (data_02253B38 == USB_RUNNING && func_ov03_0222F858() == 0) {
        data_02253B38 = USB_CANCELLED;
        func_ov03_02244D2C();
        func_ov03_02244D90(7);
        func_ov03_02233B00(func_ov03_02242F88);
    }
}

/* 0x02242F88 endScene */
void func_ov03_02242F88(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_02242F10);
}

/* 0x02242F10 endScene1 */
void func_ov03_02242F10(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0222F86C();
        if (data_02253B38 == USB_CANCELLED || data_02253B38 == USB_RETRY) {
            func_ov03_0224ADEC(3, 1, 1, 8);
        }
        func_ov03_0224ADEC(3, 0, 0x15, 8);
        func_ov03_02233B00(func_ov03_02242E00);
    }
}

/* 0x02242E00 endScene2 (public code) */
void func_ov03_02242E00(void)
{
    if (func_ov03_0224AECC(0) == 0 && (data_02253B38 != USB_CANCELLED || func_ov03_0224AECC(1) == 0) && func_ov03_0222F7F8()) {
        func_ov03_02245F00();
        func_ov03_0222F198();
        func_ov03_0224B1A0(0);
        if (data_02253B38 == USB_CANCELLED || data_02253B38 == USB_RETRY) {
            func_ov03_0222F998();
            func_ov03_0224B9DC(1, 1);
        }
        func_ov03_0224B9DC(0, 0x15);
        if (data_02253B38 == USB_CANCELLED) {
            func_ov03_02233AEC(2, 1);
            func_ov03_02233B00(func_ov03_02241258);
        } else if (data_02253B38 == USB_RETRY) {
            func_ov03_02233AEC(2, 1);
            func_ov03_02233B00(func_ov03_02242B60);
        } else {
            func_ov03_02233AEC(0, 0);
            func_ov03_02233B00(func_ov03_02242748);
        }
    }
}

/* 0x02242CFC cbUsb: what usbap.c tells (public code) */
void func_ov03_02242CFC(s32 result)
{
    if (data_02253B38 != USB_RUNNING) {
        return;
    }
    switch (result) {
    case OV03_USB_NONE:
        data_02253B38 = USB_RETRY;
        func_ov03_02244D2C();
        func_ov03_02244D90(0x12);
        func_ov03_02246A40(0x10, 1, 1, -1, 0);
        func_ov03_0222F7C8();
        func_ov03_02233B00(func_ov03_02242CC4);
        break;
    case OV03_USB_FOUND:
        data_02253B38 = USB_DONE;
        func_ov03_02244D2C();
        func_ov03_02233B00(func_ov03_02242F88);
        break;
    case OV03_USB_SEVERAL:
        func_ov03_02244D2C();
        func_ov03_02245EE8(0);
        func_ov03_02246A40(0x11, 0, 1, -1, 0);
        func_ov03_0222F7C8();
        func_ov03_02233B00(func_ov03_02242C30);
        break;
    case OV03_USB_FAILED:
        data_02253B38 = USB_CANCELLED;
        func_ov03_02244D2C();
        func_ov03_02244D90(9);
        func_ov03_02233B00(func_ov03_02242F88);
        break;
    }
}

/* 0x02242CC4 procNotFound */
void func_ov03_02242CC4(void)
{
    if (func_ov03_022469E0() == 0) {
        func_ov03_02244D90(6);
        func_ov03_022469F4();
        func_ov03_02233B00(func_ov03_02242C98);
    }
}

/* 0x02242C98 procNotFound1 */
void func_ov03_02242C98(void)
{
    if (!func_ov03_022469C4()) {
        func_ov03_02233B00(func_ov03_02242F88);
    }
}

/* 0x02242C30 procBoth: several connectors; the first button ends the setup, the second searches again */
void func_ov03_02242C30(void)
{
    switch (func_ov03_022469E0()) {
    case 1:
        data_02253B38 = USB_RETRY;
        func_ov03_02244D90(6);
        break;
    case 0:
        data_02253B38 = USB_DONE;
        func_ov03_02244D90(7);
        break;
    default:
        return;
    }
    func_ov03_022469F4();
    func_ov03_02233B00(func_ov03_02242BB8);
}

/* 0x02242BB8 procBoth1 */
void func_ov03_02242BB8(void)
{
    if (!func_ov03_022469C4()) {
        if (data_02253B38 == USB_DONE) {
            func_ov03_02233B00(func_ov03_02242F88);
        } else {
            func_ov03_02244D90(0xb);
            func_ov03_0222F7E0();
            data_02253B38 = USB_RUNNING;
            func_ov03_02245EE8(func_ov03_02242CFC);
            func_ov03_02233B00(func_ov03_02243058);
        }
    }
}

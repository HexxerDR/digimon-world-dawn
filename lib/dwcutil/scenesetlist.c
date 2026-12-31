/* ov03_0223c338: the settings of one connection on the Wi-Fi setup screen, as a list that scrolls (scenesetlist.c of Nintendo's DWC
 * utility): SSID, WEP key, the addresses or DHCP, and the buttons for test, save and back. Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/scenesetlist.c for 0x0223D734, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

/* the rows of the list; the screen shows four of them, and a fifth one in part while it scrolls */
enum {
    ROW_SSID,
    ROW_WEP_KEY,
    ROW_AUTO_ADDRESS,
    ROW_IP,
    ROW_NETMASK,
    ROW_GATEWAY,
    ROW_AUTO_DNS,
    ROW_DNS1,
    ROW_DNS2
};
#define ROWS_SHOWN 4
#define ROW_HEIGHT 29
#define SCROLL_MAX 145
#define BAR_LENGTH 55 /* the way of the scroll bar's handle */

/* what the cursor or the pen is on */
enum {
    ITEM_SSID,
    ITEM_WEP_KEY,
    ITEM_AUTO_ADDRESS_YES,
    ITEM_AUTO_ADDRESS_NO,
    ITEM_IP,
    ITEM_NETMASK,
    ITEM_GATEWAY,
    ITEM_AUTO_DNS_YES,
    ITEM_AUTO_DNS_NO,
    ITEM_DNS1,
    ITEM_DNS2,
    ITEM_TEST,
    ITEM_SAVE,
    ITEM_BACK,
    ITEM_NONE
};

typedef struct {
    Ov03Task *pushTask;
    u8 lit[4]; /* 0x04: how many frames the "yes" and "no" of both DHCP rows stay lit */
    u16 *backScreen; /* 0x08: behind the rows */
    void *palettes[2]; /* 0x0c: the second one lights up the buttons */
    Ov03Text *text; /* 0x14 */
    Ov03Oam *marks[7]; /* 0x18: of the rows, and of the second answers of the DHCP rows */
    Ov03Oam *setupIcon; /* 0x34: AOSS or Rakuraku, or 0 */
    Ov03Task *scrollTask; /* 0x38: scrolls by a row, 0 = the list rests */
    Ov03Task *vblankTask; /* 0x3c */
    u8 chosen; /* 0x40 */
    u8 dragDelay; /* 0x41 */
    u8 lastButton; /* 0x42: where the cursor was before it went up to the list */
    u8 savedAutoDns; /* 0x43: comes back when the address is automatic again */
    u8 moved; /* 0x44: the backgrounds have to follow */
    u8 dragging; /* 0x45 */
    u8 barAtEnd; /* 0x46: the end of the list was heard, for the scroll bar's arrows */
    u8 atEnd; /* 0x47: for the buttons */
} Ov03ListScene;

/* In the order in which the file uses them first. It gives the ROM's layout, but is not proven to be the original one: the public version
 * has them in one struct in another order. */
Ov03ListScene *data_02253AF4;
u8 data_02253AE8; /* where the screen was opened from, see 0223C338 */
u16 data_02253AF0; /* the scroll of the list, in pixels */
u8 data_02253AE4; /* the cursor */
u8 data_02253AEC; /* the row of the cursor on the screen */

const u8 data_0224FE0C[3] = { 6, 8, 7 }; /* the rows of the palette that light up each button */
/* where a row is touched: its field, "no" and "yes" */
const Ov03TextBox data_0224FE1C = { 204, 52, 28, 24 };
const Ov03TextBox data_0224FE24 = { 143, 52, 44, 24 };
const Ov03TextBox data_0224FE2C = { 192, 52, 44, 24 };
const u8 data_0224FE34[9] = { /* the item of each row */
    ITEM_SSID, ITEM_WEP_KEY, ITEM_NONE, ITEM_IP, ITEM_NETMASK, ITEM_GATEWAY, ITEM_NONE, ITEM_DNS1, ITEM_DNS2,
};
const u8 data_0224FE40[9] = { 0, 5, 2, 7, 4, 1, 6, 3, 0 }; /* how far down the background of the names is, by the first row shown */
const s8 data_0224FE14[6] = { -1, 35, 39, -1, 35, 47 }; /* where the connection's number stands in the message, by language */
const u8 data_0224FE4C[11] = { /* the row of each item */
    ROW_SSID, ROW_WEP_KEY, ROW_AUTO_ADDRESS, ROW_AUTO_ADDRESS, ROW_IP, ROW_NETMASK, ROW_GATEWAY,
    ROW_AUTO_DNS, ROW_AUTO_DNS, ROW_DNS1, ROW_DNS2,
};
const u8 data_0224FE68[5][3] = { /* the cells of the marks */
    { 0, 0x29, 0x2c }, { 0x52, 0x53, 0x30 }, { 0, 0x2a, 0x30 }, { 0x54, 0x55, 0 }, { 0, 0x2b, 0 },
};
const u16 data_0224FE78[9] = { 0, 96, 224, 320, 448, 576, 672, 800, 928 }; /* in the back screen, by the first row shown */
const Ov03Rect data_0224FED4[3] = { { 132, 27, 252, 44 }, { 132, 172, 252, 189 }, { 4, 172, 124, 189 } }; /* the buttons */
const Ov03Rect data_0224FEEC[6] = { /* where the cursor goes: the field, "yes", "no", the buttons */
    { 200, 49, 224, 77 }, { 188, 49, 224, 77 }, { 139, 49, 175, 77 },
    { 130, 24, 238, 44 }, { 130, 169, 238, 189 }, { 2, 169, 110, 189 },
};

void func_ov03_0223C348(void);
void func_ov03_0223C374(void);
BOOL func_ov03_0223C3C0(void);
void func_ov03_0223C460(void);
void func_ov03_0223C520(Ov03Task *task, void *arg);
void func_ov03_0223C57C(void);
void func_ov03_0223C5B8(s32 direction);
void func_ov03_0223C8FC(s32 item);
void func_ov03_0223C938(void);
void func_ov03_0223CA04(void);
void func_ov03_0223CAEC(Ov03Task *task, void *arg);
void func_ov03_0223CB80(Ov03Task *task, void *arg);
void func_ov03_0223CC2C(Ov03Task *task, void *arg);
s32 func_ov03_0223CD14(s32 row);
s32 func_ov03_0223CD38(s32 index);
s32 func_ov03_0223CD7C(void);
void func_ov03_0223D00C(void);
void func_ov03_0223D244(const u8 *address, s32 row);
void func_ov03_0223D2CC(u8 *str, s32 row);
void func_ov03_0223D428(s32 mark, s32 frame, s32 row);
BOOL func_ov03_0223D54C(s32 item);
void func_ov03_0223D5E0(s32 index, s32 row);
void func_ov03_0223D734(s32 index, s32 row);
void func_ov03_0223D8D0(void);
void func_ov03_0223D994(void);
void func_ov03_0223DCA8(void);
void func_ov03_0223DD00(void);
void func_ov03_0223DD28(void);
void func_ov03_0223DFDC(BOOL autoDns);
void func_ov03_0223E014(BOOL autoAddress);
void func_ov03_0223E08C(s32 item);
BOOL func_ov03_0223E20C(void);
void func_ov03_0223E290(void);
void func_ov03_0223E568(void);
void func_ov03_0223E580(void);
void func_ov03_0223E5C4(void);
void func_ov03_0223E620(void);
void func_ov03_0223E678(void);

/* 0x0223E890 DWCUtilAddressSettings_Init */
void func_ov03_0223E890(void)
{
    Ov03SettingsEdit *edit = func_ov03_02244CA8();
    s32 i;

    data_02253AF4 = func_ov03_0224BB24(sizeof(Ov03ListScene), 4);
    data_02253AF4->savedAutoDns = edit->autoDns;
    data_02253AF4->lastButton = ITEM_SAVE;
    func_ov03_0223E620();
    func_ov03_0223E678();
    if (data_02253AE8 == 0) {
        func_ov03_0222F9DC(0x30, data_0224FE14[func_ov03_02233A78()], edit->index + 1);
    } else {
        func_ov03_0222F9DC(0x45, -1, 0);
    }
    func_ov03_0222FC68(1);
    func_ov03_0222FFD0();
    func_ov03_02243AFC(2, 85, 241, 65, data_02253AF0 * BAR_LENGTH / SCROLL_MAX);
    data_02253AF4->text = func_ov03_0224B334(0, 1);
    for (i = 0; i < 7; i++) {
        data_02253AF4->marks[i] = func_ov03_0224A998(0, data_0224FE68[0][1]);
    }
    switch (OV03_CONNECTION(edit)->setType) {
    case OV03_SETUP_AOSS:
        data_02253AF4->setupIcon = func_ov03_0224A998(0, 0x50);
        Ov03SetObjPriority(data_02253AF4->setupIcon, 3);
        break;
    case OV03_SETUP_RAKU:
        data_02253AF4->setupIcon = func_ov03_0224A998(0, 0x51);
        Ov03SetObjPriority(data_02253AF4->setupIcon, 3);
        break;
    }
    data_02253AF4->vblankTask = func_ov03_0224CD08(1, func_ov03_0223CAEC, 0, 0x6e);
    data_02253AF4->pushTask = func_ov03_0224CD08(0, func_ov03_0223C520, 0, 0x78);
    func_ov03_0223D8D0();
    func_ov03_0223CA04();
    func_ov03_02233B00(func_ov03_0223E5C4);
}

/* 0x0223E678 DWCUtilAddressSettings_LoadGraphics; matches only with the loader 0222FCB8 returning s32 */
void func_ov03_0223E678(void)
{
    char backPath[] = "char/jb3ListBack.nsc.l";
    char palettePath[] = "char/ybBgStep2.ncl.l";
    char buttonPath[] = "char/ybBgStep21.ncl.l";

    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0xe18;
    func_ov03_0222FCB8("char/ybObjKb.ncl.l", sub_02003688);
    func_ov03_0222FCB8("char/jbBgStep2.ncg.l", sub_02002e84);
    func_ov03_0222FCB8("char/jbBgStep21.ncg.l", sub_02002f54);
    func_ov03_0222FCB8(palettePath, sub_02003758);
    func_ov03_0222FCB8("char/jb3List.nsc.l", sub_020031c4);
    data_02253AF4->backScreen = func_ov03_02249F1C(func_ov03_0222FD00(backPath), 0, 4);
    func_ov03_0224345C(data_02253AF4->backScreen);
    func_ov03_02243414();
    data_02253AF4->palettes[0] = func_ov03_02249F1C(func_ov03_0222FD00(palettePath), 0, 4);
    data_02253AF4->palettes[1] = func_ov03_02249F1C(func_ov03_0222FD00(buttonPath), 0, 4);
    Ov03SetSubBg0Priority(3);
    Ov03SetSubBg1Priority(3);
    Ov03SetBg0Priority(3);
    Ov03SetBg1Priority(2);
    Ov03SetBg2Priority(3);
    Ov03SetBg3Priority(2);
}

/* 0x0223E620 DWCUtilAddressSettings_InitCursor: at the top, but not when the player comes back from a row's own screen */
void func_ov03_0223E620(void)
{
    s32 again;

    func_ov03_02244CA8();
    func_ov03_02233A88(0, &again);
    if (again == 0) {
        data_02253AF0 = 0;
        data_02253AE4 = ITEM_SSID;
        data_02253AEC = 0;
    }
}

/* 0x0223E5C4 DWCUtilAddressSettings_FadeIn */
void func_ov03_0223E5C4(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x1d, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x1d);
    func_ov03_02233B00(func_ov03_0223E580);
}

/* 0x0223E580 DWCUtilAddressSettings_WaitFadeIn */
void func_ov03_0223E580(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_02233B00(func_ov03_0223E568);
    }
}

/* 0x0223E568 DWCUtilAddressSettings_Main */
void func_ov03_0223E568(void)
{
    func_ov03_0223E290();
    func_ov03_0223DD28();
}

/* 0x0223E290 DWCUtilAddressSettings_HandleInput: R and L scroll by a row */
void func_ov03_0223E290(void)
{
    if (data_02253AF4->scrollTask != 0 || data_02253AF4->dragging || func_ov03_0223E20C()) {
        return;
    }
    if (func_ov03_0224BF18(1)) {
        func_ov03_0223E08C(data_02253AE4);
        return;
    }
    if (func_ov03_0224BF18(2)) {
        func_ov03_02244D90(7);
        data_02253AF4->chosen = ITEM_BACK;
        func_ov03_02233B00(func_ov03_0223DD00);
        return;
    }
    if (func_ov03_0224BEF4(0x200)) {
        if (data_02253AF0 == SCROLL_MAX) {
            if (!data_02253AF4->atEnd) {
                func_ov03_02244D90(9);
                data_02253AF4->atEnd = TRUE;
            }
            return;
        }
        func_ov03_02244D90(0x13);
        data_02253AF4->scrollTask = func_ov03_0224CD08(0, func_ov03_0223CB80, 0, 0x78);
        return;
    }
    if (func_ov03_0224BED0(0x200)) {
        data_02253AF4->atEnd = FALSE;
        return;
    }
    if (func_ov03_0224BEF4(0x100)) {
        if (data_02253AF0 == 0) {
            if (!data_02253AF4->atEnd) {
                func_ov03_02244D90(9);
                data_02253AF4->atEnd = TRUE;
            }
            return;
        }
        func_ov03_02244D90(0x13);
        data_02253AF4->scrollTask = func_ov03_0224CD08(0, func_ov03_0223CC2C, 0, 0x78);
        return;
    }
    if (func_ov03_0224BED0(0x100)) {
        data_02253AF4->atEnd = FALSE;
        return;
    }
    if (func_ov03_0224BEF4(0x40)) {
        func_ov03_0223C5B8(1);
        return;
    }
    if (func_ov03_0224BED0(0x40)) {
        data_02253AF4->atEnd = FALSE;
        return;
    }
    if (func_ov03_0224BEF4(0x80)) {
        func_ov03_0223C5B8(3);
        return;
    }
    if (func_ov03_0224BED0(0x80)) {
        data_02253AF4->atEnd = FALSE;
        return;
    }
    if (func_ov03_0224BEF4(0x20)) {
        func_ov03_0223C5B8(0);
        return;
    }
    if (func_ov03_0224BEF4(0x10)) {
        func_ov03_0223C5B8(2);
    }
}

/* 0x0223E20C DWCUtilAddressSettings_HandleTouch: the pen went down on something */
BOOL func_ov03_0223E20C(void)
{
    s32 item;

    func_ov03_02244CA8();
    item = func_ov03_0223CD7C();
    if (item == ITEM_NONE) {
        return FALSE;
    }
    if (!func_ov03_0223D54C(item)) {
        func_ov03_02244D90(9);
        return TRUE;
    }
    func_ov03_0223C8FC(item);
    switch (item) {
    case ITEM_AUTO_ADDRESS_YES:
    case ITEM_AUTO_ADDRESS_NO:
    case ITEM_AUTO_DNS_YES:
    case ITEM_AUTO_DNS_NO:
        func_ov03_0223C460();
    }
    func_ov03_0223E08C(item);
    return TRUE;
}

/* 0x0223E08C DWCUtilAddressSettings_ChooseItem */
void func_ov03_0223E08C(s32 item)
{
    if (!func_ov03_0223D54C(item)) {
        func_ov03_02244D90(9);
        return;
    }
    switch (item) {
    case ITEM_AUTO_ADDRESS_YES:
    case ITEM_AUTO_ADDRESS_NO:
        func_ov03_02244D90(6);
        func_ov03_0223E014(((item - ITEM_AUTO_ADDRESS_YES) ^ 1) != 0);
        return;
    case ITEM_AUTO_DNS_YES:
    case ITEM_AUTO_DNS_NO:
        func_ov03_02244D90(6);
        func_ov03_0223DFDC(((item - ITEM_AUTO_DNS_YES) ^ 1) != 0);
        return;
    }
    data_02253AF4->chosen = item;
    if (item == ITEM_TEST || item == ITEM_SAVE) {
        func_ov03_0223C57C();
        if (!func_ov03_0223C3C0()) {
            func_ov03_02244D90(9);
            func_ov03_02246A40(6, 1, 1, -1, 0);
            func_ov03_02233B00(func_ov03_0223C374);
            return;
        }
        if (item == ITEM_TEST) {
            func_ov03_02244D90(6);
        } else {
            func_ov03_02244D90(0xe);
        }
    } else if (item == ITEM_BACK) {
        func_ov03_0223C57C();
        func_ov03_02244D90(7);
    } else {
        func_ov03_02244D90(6);
        func_ov03_0223D428(0, 1, func_ov03_0223CD38(data_0224FE4C[item]));
        func_ov03_0223D00C();
    }
    func_ov03_02243A58();
    func_ov03_02233B00(func_ov03_0223DD00);
}

/* 0x0223E014 DWCUtilAddressSettings_SetAutoAddress: without it there is no automatic DNS either */
void func_ov03_0223E014(BOOL autoAddress)
{
    Ov03SettingsEdit *edit = func_ov03_02244CA8();
    BOOL autoDns;

    if (edit->autoAddress == autoAddress) {
        return;
    }
    if (autoAddress) {
        autoDns = data_02253AF4->savedAutoDns != 0;
    } else {
        data_02253AF4->savedAutoDns = edit->autoDns;
        autoDns = FALSE;
    }
    func_ov03_02244C94(autoAddress);
    func_ov03_02244C80(autoDns);
    func_ov03_0223D8D0();
}

/* 0x0223DFDC DWCUtilAddressSettings_SetAutoDns */
void func_ov03_0223DFDC(BOOL autoDns)
{
    Ov03SettingsEdit *edit = func_ov03_02244CA8();

    if (edit->autoDns != autoDns) {
        data_02253AF4->savedAutoDns = autoDns;
        func_ov03_02244C80(autoDns);
        func_ov03_0223D8D0();
    }
}

/* 0x0223DD28 DWCUtilAddressSettings_HandleScrollbar */
void func_ov03_0223DD28(void)
{
    s32 offset;

    if (data_02253AF4->scrollTask != 0) {
        return;
    }
    if (data_02253AF4->dragDelay != 0) {
        data_02253AF4->dragDelay--;
    }
    switch (func_ov03_02243A94()) {
    case OV03_SCROLL_GRAB:
        data_02253AF4->dragging = TRUE;
        break;
    case OV03_SCROLL_DRAG:
        if (data_02253AF4->dragDelay == 0) {
            func_ov03_0222FD60();
            data_02253AF0 = func_ov03_02243AA8() * SCROLL_MAX / BAR_LENGTH;
            func_ov03_0223D8D0();
            data_02253AF4->dragDelay = 4;
        }
        break;
    case OV03_SCROLL_RELEASE:
        data_02253AF4->dragging = FALSE;
        data_02253AF0 = func_ov03_02243AA8() * SCROLL_MAX / BAR_LENGTH;
        func_ov03_02244D90(0x13);
        func_ov03_0223D8D0();
        offset = sub_02000d40(data_02253AF0, ROW_HEIGHT);
        if (offset == 0) {
            func_ov03_0223C938();
        } else if (offset < 16) {
            data_02253AF4->scrollTask = func_ov03_0224CD08(0, func_ov03_0223CC2C, 0, 0x78);
        } else {
            data_02253AF4->scrollTask = func_ov03_0224CD08(0, func_ov03_0223CB80, 0, 0x78);
        }
        break;
    case OV03_SCROLL_UP:
        if (data_02253AF0 == 0) {
            if (!data_02253AF4->barAtEnd) {
                func_ov03_02244D90(9);
                data_02253AF4->barAtEnd = TRUE;
            }
        } else {
            func_ov03_02244D90(0x13);
            data_02253AF4->scrollTask = func_ov03_0224CD08(0, func_ov03_0223CC2C, 0, 0x78);
        }
        break;
    case OV03_SCROLL_DOWN:
        if (data_02253AF0 == SCROLL_MAX) {
            if (!data_02253AF4->barAtEnd) {
                func_ov03_02244D90(9);
                data_02253AF4->barAtEnd = TRUE;
            }
        } else {
            func_ov03_02244D90(0x13);
            data_02253AF4->scrollTask = func_ov03_0224CD08(0, func_ov03_0223CB80, 0, 0x78);
        }
        break;
    case OV03_SCROLL_UP_END:
    case OV03_SCROLL_DOWN_END:
        data_02253AF4->barAtEnd = FALSE;
        break;
    }
}

/* 0x0223DD00 DWCUtilAddressSettings_StartExit */
void func_ov03_0223DD00(void)
{
    func_ov03_02243A58();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_0223DCA8);
}

/* 0x0223DCA8 DWCUtilAddressSettings_FadeOut */
void func_ov03_0223DCA8(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0224ADEC(3, 1, 1, 8);
        func_ov03_0224ADEC(3, 0, 0x1d, 8);
        func_ov03_02233B00(func_ov03_0223D994);
    }
}

/* 0x0223D994 DWCUtilAddressSettings_WaitFadeOut: on to what was chosen */
void func_ov03_0223D994(void)
{
    s32 i;
    Ov03SettingsEdit *edit;

    if (func_ov03_0224AECC(1) != 0 || func_ov03_0224AECC(0) != 0) {
        return;
    }
    func_ov03_0224CC48(0, data_02253AF4->pushTask);
    func_ov03_0224CC48(1, data_02253AF4->vblankTask);
    for (i = 0; i < 7; i++) {
        func_ov03_0224C4B8(data_02253AF4->marks[i]);
    }
    if (data_02253AF4->setupIcon != 0) {
        func_ov03_0224C4B8(data_02253AF4->setupIcon);
    }
    func_ov03_02243ABC();
    func_ov03_0224B1A0(0);
    func_ov03_0222FD60();
    if (data_02253AF4->chosen != ITEM_SAVE) {
        func_ov03_0222F998();
    }
    func_ov03_0224342C();
    func_ov03_02249EE0(data_02253AF4->backScreen);
    for (i = 0; i < 2; i++) {
        func_ov03_02249EE0(data_02253AF4->palettes[i]);
    }
    func_ov03_0222FCB8("char/ybObjMain.ncl.l", sub_02003688);
    func_ov03_0224B9DC(1, 1);
    func_ov03_0224B9DC(0, 0x1d);
    reg_G2_BG0OFS = 0;
    reg_G2_BG2OFS = 0;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0xe10;
    switch (data_02253AF4->chosen) {
    case ITEM_SSID:
    case ITEM_WEP_KEY:
        func_ov03_02233AB0(data_02253AF4->chosen, 0);
        func_ov03_02233AEC(2, 0);
        func_ov03_02233B00(func_ov03_0223ACD4);
        break;
    case ITEM_IP:
    case ITEM_NETMASK:
    case ITEM_GATEWAY:
    case ITEM_DNS1:
    case ITEM_DNS2:
        i = data_02253AF4->chosen - ITEM_IP;
        if (data_02253AF4->chosen >= ITEM_DNS1) {
            i -= 2;
        }
        func_ov03_02233AEC(2, 0);
        func_ov03_02233AB0(i, 0);
        func_ov03_02233B00(func_ov03_0223BA8C);
        break;
    case ITEM_TEST:
        edit = func_ov03_02244CA8();
        OV03_CONNECTION(edit)->netmask = sub_020a9688(edit->netmask);
        if (edit->autoAddress) {
            sub_02007528(OV03_CONNECTION(edit)->ip, 0, 4);
            sub_02007528(OV03_CONNECTION(edit)->gateway, 0, 4);
            sub_02007528(edit->netmask, 0, 4);
            OV03_CONNECTION(edit)->netmask = 0;
        }
        if (edit->autoDns) {
            sub_02007528(OV03_CONNECTION(edit)->dns, 0, 8);
        }
        func_ov03_02233AEC(2, 0);
        func_ov03_02233AB0(0, 0);
        func_ov03_02233B00(func_ov03_02241F0C);
        break;
    case ITEM_SAVE:
        func_ov03_02233AEC(0, 0);
        func_ov03_02233B00(func_ov03_0223ECF4);
        break;
    case ITEM_BACK:
        if (data_02253AE8 == 0) {
            func_ov03_02233AEC(2, 1);
            func_ov03_02233B00(func_ov03_02241258);
        } else {
            func_ov03_02244768(func_ov03_02244CA8()->index);
            func_ov03_02233AEC(0, 1);
            func_ov03_02233B00(func_ov03_02241A08);
        }
        break;
    }
    func_ov03_0224BAD4(&data_02253AF4);
}

/* 0x0223D8D0 DWCUtilAddressSettings_DrawRows */
void func_ov03_0223D8D0(void)
{
    s32 top = sub_02000d98(data_02253AF0, ROW_HEIGHT);
    s32 index;
    s32 i;

    func_ov03_0224B01C(data_02253AF4->text, 0);
    index = top;
    for (i = 0; i < ROWS_SHOWN + 1; i++, index++) {
        func_ov03_0223D734(index, i);
    }
    func_ov03_022433BC(data_02253AF4->backScreen + data_0224FE78[top], 0, 30, 19);
    for (i = 0; i < ROWS_SHOWN + 1; i++, top++) {
        func_ov03_0223D5E0(top, i);
    }
    func_ov03_02243414();
    func_ov03_0224AF54(data_02253AF4->text);
    func_ov03_0223D00C();
}

/* 0x0223D734 DWCUtilAddressSettings_DrawRowText (public code): the WEP key as stars */
void func_ov03_0223D734(s32 index, s32 row)
{
    Ov03SettingsEdit *edit = func_ov03_02244CA8();
    u8 stars[33];
    s32 length;

    switch (index) {
    case ROW_SSID:
        func_ov03_0223D2CC(OV03_CONNECTION(edit)->ssid, row);
        return;
    case ROW_WEP_KEY:
        switch (OV03_CONNECTION(edit)->wepMode) {
        case OV03_WEP_NONE:
            return;
        case OV03_WEP_40:
            length = 10;
            break;
        case OV03_WEP_104:
            length = 26;
            break;
        case OV03_WEP_128:
            length = 32;
        }
        if (OV03_CONNECTION(edit)->wepNotation == 1) {
            length /= 2;
        }
        sub_02007528(stars, 0, sizeof(stars));
        sub_0201a154(stars, '*', length);
        func_ov03_0223D2CC(stars, row);
        return;
    case ROW_IP:
        if (!edit->autoAddress) {
            func_ov03_0223D244(OV03_CONNECTION(edit)->ip, row);
        }
        break;
    case ROW_NETMASK:
        if (!edit->autoAddress) {
            func_ov03_0223D244(edit->netmask, row);
        }
        break;
    case ROW_GATEWAY:
        if (!edit->autoAddress) {
            func_ov03_0223D244(OV03_CONNECTION(edit)->gateway, row);
        }
        break;
    case ROW_DNS1:
        if (!edit->autoDns) {
            func_ov03_0223D244(OV03_CONNECTION(edit)->dns[0], row);
        }
        break;
    case ROW_DNS2:
        if (!edit->autoDns) {
            func_ov03_0223D244(OV03_CONNECTION(edit)->dns[1], row);
        }
    }
}

/* 0x0223D5E0 DWCUtilAddressSettings_DrawRowMarks: the arrow of a row, or its "yes" and "no" */
void func_ov03_0223D5E0(s32 index, s32 row)
{
    Ov03SettingsEdit *edit = func_ov03_02244CA8();
    s32 mark;
    s32 frame;
    s32 other;
    BOOL lit;

    switch (index) {
    case ROW_SSID:
    case ROW_WEP_KEY:
        mark = 0;
        frame = 0;
        if (func_ov03_0223D54C(ITEM_SSID)) {
            break;
        }
        frame = 2;
        break;
    case ROW_AUTO_ADDRESS:
        lit = FALSE;
        frame = 0;
        if (edit->autoAddress) {
            mark = 1;
            other = 4;
        } else {
            mark = 2;
            other = 3;
        }
        if (data_02253AF4->lit[0] != 0) {
            frame = 1;
        }
        if (data_02253AF4->lit[1] != 0) {
            lit = TRUE;
        }
        func_ov03_0223D428(other, lit, row);
        break;
    case ROW_IP:
    case ROW_NETMASK:
    case ROW_GATEWAY:
        mark = 0;
        if (edit->autoAddress) {
            frame = 2;
        } else {
            frame = mark;
        }
        break;
    case ROW_AUTO_DNS:
        lit = FALSE;
        frame = 0;
        if (edit->autoDns) {
            mark = 1;
            other = 4;
        } else {
            if (!edit->autoAddress) {
                frame = 2;
            }
            mark = 2;
            other = 3;
        }
        if (data_02253AF4->lit[2] != 0) {
            frame = 1;
        }
        if (data_02253AF4->lit[3] != 0) {
            lit = TRUE;
        }
        func_ov03_0223D428(other, lit, row);
        break;
    case ROW_DNS1:
    case ROW_DNS2:
        mark = 0;
        if (edit->autoDns) {
            frame = 2;
        } else {
            frame = mark;
        }
        break;
    default:
        mark = 0;
        frame = 2;
        break;
    }
    func_ov03_0223D428(mark, frame, row);
}

/* 0x0223D54C DWCUtilAddressSettings_IsItemEnabled: not what AOSS or Rakuraku made, nor what DHCP gives */
BOOL func_ov03_0223D54C(s32 item)
{
    Ov03SettingsEdit *edit = func_ov03_02244CA8();
    BOOL result = TRUE;

    switch (item) {
    case ITEM_AUTO_DNS_YES:
        if (!edit->autoAddress) {
            result = FALSE;
        }
        break;
    case ITEM_SSID:
    case ITEM_WEP_KEY:
        if (OV03_CONNECTION(edit)->setType == OV03_SETUP_AOSS || OV03_CONNECTION(edit)->setType == OV03_SETUP_RAKU) {
            result = FALSE;
        }
        break;
    case ITEM_IP:
    case ITEM_NETMASK:
    case ITEM_GATEWAY:
        if (edit->autoAddress) {
            result = FALSE;
        }
        break;
    case ITEM_DNS1:
    case ITEM_DNS2:
        if (edit->autoDns) {
            result = FALSE;
        }
        break;
    }
    return result;
}

/* 0x0223D428 DWCUtilAddressSettings_ShowMark: the first answers of the DHCP rows have sprites of their own */
void func_ov03_0223D428(s32 mark, s32 frame, s32 row)
{
    u16 x[5];
    Ov03Oam **oam;

    x[0] = data_0224FE1C.x;
    x[1] = data_0224FE2C.x;
    x[2] = data_0224FE2C.x;
    x[3] = data_0224FE24.x;
    x[4] = data_0224FE24.x;
    oam = &data_02253AF4->marks[row];
    if (mark == 1 || mark == 2) {
        if (func_ov03_0223CD14(row) == ROW_AUTO_ADDRESS) {
            oam = &data_02253AF4->marks[5];
        } else {
            oam = &data_02253AF4->marks[6];
        }
    }
    if (data_0224FE68[mark][frame] != 0) {
        func_ov03_0224A9D0(0, data_0224FE68[mark][frame], *oam);
        Ov03SetObjPosition(*oam, x[mark], 0);
        Ov03SetObjPriority(*oam, 3);
        return;
    }
    Ov03SetObjPosition(*oam, 256, 0);
}

/* 0x0223D2CC DWCUtilAddressSettings_DrawString: in two lines if there are more than 16 characters */
void func_ov03_0223D2CC(u8 *str, s32 row)
{
    u16 line[17];
    s32 length;
    s32 count;
    s32 i;
    s32 y;

    sub_02007528(line, 0, sizeof(line));
    length = func_ov03_0224C8E8(str, 32);
    count = (length <= 16) ? length : 16;
    for (i = 0; i < count; i++) {
        if (str[i] == ' ') {
            line[i] = 0xe01d;
        } else {
            line[i] = str[i];
        }
    }
    y = row * ROW_HEIGHT + 2;
    if (length <= 16) {
        y += 5;
    }
    func_ov03_0224B06C(data_02253AF4->text, 72, y, 2, 8, line, 1);
    if (length > 16) {
        sub_02007528(line, 0, sizeof(line));
        count = length - 16;
        for (i = 0; i < count; i++) {
            if (str[16 + i] == ' ') {
                line[i] = 0xe01d;
            } else {
                line[i] = str[16 + i];
            }
        }
        func_ov03_0224B06C(data_02253AF4->text, 72, y + 12, 2, 8, line, 1);
    }
}

/* 0x0223D244 DWCUtilAddressSettings_DrawAddress */
void func_ov03_0223D244(const u8 *address, s32 row)
{
    u16 str[16];

    sub_02021b24(str, 16, L"%3d.%3d.%3d.%3d", address[0], address[1], address[2], address[3]);
    func_ov03_0224B06C(data_02253AF4->text, 95, row * ROW_HEIGHT + 8, 2, 7, str, 1);
}

/* 0x0223D00C setOffset: the sprites follow the list */
void func_ov03_0223D00C(void)
{
    s32 top;
    s32 y;
    s32 markY;
    s32 x;
    s32 oamY;
    s32 i;

    top = sub_02000d98(data_02253AF0, ROW_HEIGHT);
    y = 52 - sub_02000d40(data_02253AF0, ROW_HEIGHT);
    if (data_02253AF4->setupIcon != 0) {
        if (top == 0) {
            x = 38;
        } else {
            x = 256;
        }
        Ov03SetObjPosition(data_02253AF4->setupIcon, x, y);
    }
    for (i = 0, markY = y; i < ROWS_SHOWN + 1; i++, markY += ROW_HEIGHT) {
        Ov03GetObjPosition(data_02253AF4->marks[i], (u32 *)&x, (u32 *)&oamY);
        Ov03SetObjPosition(data_02253AF4->marks[i], x, markY);
    }
    if (top <= ROW_AUTO_ADDRESS) {
        Ov03GetObjPosition(data_02253AF4->marks[5], (u32 *)&x, (u32 *)&oamY);
        Ov03SetObjPosition(data_02253AF4->marks[5], x, y + (ROW_AUTO_ADDRESS - top) * ROW_HEIGHT);
    } else {
        Ov03SetObjPosition(data_02253AF4->marks[5], 256, 0);
    }
    if (top >= ROW_AUTO_ADDRESS && top <= ROW_AUTO_DNS) {
        Ov03GetObjPosition(data_02253AF4->marks[6], (u32 *)&x, (u32 *)&oamY);
        Ov03SetObjPosition(data_02253AF4->marks[6], x, y + (ROW_AUTO_DNS - top) * ROW_HEIGHT);
    } else {
        Ov03SetObjPosition(data_02253AF4->marks[6], 256, 0);
    }
    data_02253AF4->moved = TRUE;
}

/* 0x0223CD7C isPush: what the pen went down on */
s32 func_ov03_0223CD7C(void)
{
    Ov03TextBox box;
    s32 top;
    s32 i;

    if (!func_ov03_0224BDF8(&data_0225027C)) {
        return ITEM_NONE;
    }
    top = sub_02000d98(data_02253AF0, ROW_HEIGHT);
    box = data_0224FE1C;
    for (i = 0; i < ROWS_SHOWN; i++) {
        if (top != ROW_AUTO_ADDRESS && top != ROW_AUTO_DNS && func_ov03_0224BCD8(&box)) {
            return data_0224FE34[top];
        }
        top++;
        box.y += ROW_HEIGHT;
    }
    top = sub_02000d98(data_02253AF0, ROW_HEIGHT);
    for (i = 0; i < ROWS_SHOWN; i++) {
        if (top == ROW_AUTO_ADDRESS) {
            box = data_0224FE2C;
            box.y += i * ROW_HEIGHT;
            if (func_ov03_0224BCD8(&box)) {
                return ITEM_AUTO_ADDRESS_YES;
            }
            box = data_0224FE24;
            box.y += i * ROW_HEIGHT;
            if (func_ov03_0224BCD8(&box)) {
                return ITEM_AUTO_ADDRESS_NO;
            }
            break;
        }
        top++;
    }
    top = sub_02000d98(data_02253AF0, ROW_HEIGHT);
    for (i = 0; i < ROWS_SHOWN; i++) {
        if (top == ROW_AUTO_DNS) {
            box = data_0224FE2C;
            box.y += i * ROW_HEIGHT;
            if (func_ov03_0224BCD8(&box)) {
                return ITEM_AUTO_DNS_YES;
            }
            box = data_0224FE24;
            box.y += i * ROW_HEIGHT;
            if (func_ov03_0224BCD8(&box)) {
                return ITEM_AUTO_DNS_NO;
            }
            break;
        }
        top++;
    }
    for (i = 0; i < 3; i++) {
        if (func_ov03_0224BDF8(&data_0224FED4[i])) {
            return i + ITEM_TEST;
        }
    }
    return ITEM_NONE;
}

/* 0x0223CD38 calcColumnIdx: where a row of the list is on the screen, or -1 */
s32 func_ov03_0223CD38(s32 index)
{
    s32 i;
    s32 top = sub_02000d98(data_02253AF0, ROW_HEIGHT);

    for (i = 0; i < ROWS_SHOWN; i++, top++) {
        if (top == index) {
            return i;
        }
    }
    return -1;
}

/* 0x0223CD14 calcIdxColumn: the row of the list at a place on the screen */
s32 func_ov03_0223CD14(s32 row)
{
    s32 top = sub_02000d98(data_02253AF0, ROW_HEIGHT);

    return top + row;
}

/* 0x0223CC2C taskUp: scrolls up until a row is at the top */
void func_ov03_0223CC2C(Ov03Task *task, void *arg)
{
    s32 offset;

    func_ov03_02243A58();
    func_ov03_0222FD60();
    if (data_02253AF0 > 6) {
        data_02253AF0 -= 6;
    } else {
        data_02253AF0 = 0;
    }
    offset = sub_02000d40(data_02253AF0, ROW_HEIGHT);
    if (offset == ROW_HEIGHT - 6) {
        func_ov03_0223D8D0();
        return;
    }
    if (offset > ROW_HEIGHT - 6) {
        data_02253AF0 += ROW_HEIGHT - offset;
        offset = 0;
    }
    func_ov03_0223D00C();
    if (offset == 0) {
        func_ov03_02243A88(data_02253AF0 * BAR_LENGTH / SCROLL_MAX);
        func_ov03_02243A70();
        func_ov03_0223C938();
        data_02253AF4->scrollTask = 0;
        func_ov03_0224CC54(0, task);
    }
}

/* 0x0223CB80 taskDown */
void func_ov03_0223CB80(Ov03Task *task, void *arg)
{
    s32 offset;

    func_ov03_02243A58();
    func_ov03_0222FD60();
    data_02253AF0 += 6;
    offset = sub_02000d40(data_02253AF0, ROW_HEIGHT);
    if (offset >= 6) {
        func_ov03_0223D00C();
        return;
    }
    data_02253AF0 -= offset;
    func_ov03_0223D8D0();
    func_ov03_02243A88(data_02253AF0 * BAR_LENGTH / SCROLL_MAX);
    func_ov03_02243A70();
    func_ov03_0223C938();
    data_02253AF4->scrollTask = 0;
    func_ov03_0224CC54(0, task);
}

/* 0x0223CAEC taskVBlank: the backgrounds follow the list */
void func_ov03_0223CAEC(Ov03Task *task, void *arg)
{
    s32 top;
    s32 offset;

    if (data_02253AF4->moved) {
        top = sub_02000d98(data_02253AF0, ROW_HEIGHT);
        offset = sub_02000d40(data_02253AF0, ROW_HEIGHT);
        Ov03SetBg0Offset(0, offset - 51);
        Ov03SetBg2Offset(0, offset - 51 + data_0224FE40[top]);
        data_02253AF4->moved = FALSE;
    }
}

/* 0x0223CA04 dispFocus */
void func_ov03_0223CA04(void)
{
    u8 rects[14] = { 0, 0, 1, 2, 0, 0, 0, 1, 2, 0, 0, 3, 4, 5 };
    Ov03Rect rect;
    s32 index = rects[data_02253AE4];

    if (index >= 3) {
        func_ov03_0222FE8C(3, data_0224FEEC[index].left, data_0224FEEC[index].right, data_0224FEEC[index].top);
        return;
    }
    rect = data_0224FEEC[index];
    rect.top += data_02253AEC * ROW_HEIGHT;
    func_ov03_0222FE8C(1, rect.left, rect.right, rect.top);
}

/* 0x0223C938 applyForcus: the cursor on the item of its row, for DHCP on the answer that is set */
void func_ov03_0223C938(void)
{
    Ov03SettingsEdit *edit;
    s32 index;

    if (data_02253AE4 == ITEM_TEST || data_02253AE4 == ITEM_SAVE || data_02253AE4 == ITEM_BACK) {
        func_ov03_0223CA04();
        return;
    }
    edit = func_ov03_02244CA8();
    index = data_02253AEC + sub_02000d98(data_02253AF0, ROW_HEIGHT);
    switch (index) {
    case ROW_AUTO_ADDRESS:
        if (edit->autoAddress) {
            data_02253AE4 = ITEM_AUTO_ADDRESS_YES;
        } else {
            data_02253AE4 = ITEM_AUTO_ADDRESS_NO;
        }
        break;
    case ROW_AUTO_DNS:
        if (edit->autoDns) {
            data_02253AE4 = ITEM_AUTO_DNS_YES;
        } else {
            data_02253AE4 = ITEM_AUTO_DNS_NO;
        }
        break;
    default:
        data_02253AE4 = data_0224FE34[index];
        break;
    }
    func_ov03_0223CA04();
}

/* 0x0223C8FC applyForcus1 */
void func_ov03_0223C8FC(s32 item)
{
    data_02253AE4 = item;
    data_02253AEC = func_ov03_0223CD38(data_0224FE4C[item]);
    func_ov03_0223CA04();
}

/* 0x0223C5B8 moveFocus: 0 = left, 1 = up, 2 = right, 3 = down */
void func_ov03_0223C5B8(s32 direction)
{
    Ov03SettingsEdit *edit = func_ov03_02244CA8();
    u8 cursor = data_02253AE4;
    s32 moved = 0;

    if (cursor == ITEM_AUTO_DNS_NO && !edit->autoAddress) {
        if (direction == 0) {
            return;
        }
        if (direction == 2) {
            return;
        }
    }
    switch (cursor) {
    case ITEM_SSID:
        if (direction == 1) {
            data_02253AE4 = ITEM_TEST;
        } else if (direction == 3) {
            data_02253AEC++;
        } else {
            moved = 2;
        }
        break;
    case ITEM_DNS2:
        if (direction == 1) {
            data_02253AEC--;
        } else if (direction == 3) {
            data_02253AE4 = data_02253AF4->lastButton;
        } else {
            moved = 2;
        }
        break;
    case ITEM_TEST:
        if (direction == 1) {
            if (data_02253AF4->atEnd) {
                return;
            }
            func_ov03_02244D90(9);
            data_02253AF4->atEnd = TRUE;
            return;
        }
        if (direction == 3) {
            data_02253AE4 = ITEM_SSID;
            data_02253AEC = 0;
            data_02253AF0 = 0;
            func_ov03_0223D8D0();
            func_ov03_02243A88(0);
        } else {
            moved = 2;
        }
        break;
    case ITEM_SAVE:
    case ITEM_BACK:
        data_02253AF4->lastButton = cursor;
        if (direction == 1) {
            data_02253AE4 = ITEM_DNS2;
            data_02253AEC = ROWS_SHOWN - 1;
            data_02253AF0 = SCROLL_MAX;
            func_ov03_0223D8D0();
            func_ov03_02243A88(BAR_LENGTH);
        } else if (direction == 3) {
            if (data_02253AF4->atEnd) {
                return;
            }
            func_ov03_02244D90(9);
            data_02253AF4->atEnd = TRUE;
            return;
        } else if (cursor == ITEM_SAVE) {
            data_02253AE4 = ITEM_BACK;
        } else {
            data_02253AE4 = ITEM_SAVE;
        }
        break;
    default:
        if (direction == 1) {
            if (data_02253AEC != 0) {
                data_02253AEC--;
            } else {
                func_ov03_02244D90(0x13);
                data_02253AF4->scrollTask = func_ov03_0224CD08(0, func_ov03_0223CC2C, 0, 0x78);
                return;
            }
        } else if (direction == 3) {
            if (data_02253AEC < ROWS_SHOWN - 1) {
                data_02253AEC++;
            } else {
                func_ov03_02244D90(0x13);
                data_02253AF4->scrollTask = func_ov03_0224CD08(0, func_ov03_0223CB80, 0, 0x78);
                return;
            }
        } else {
            moved = 2;
            if (cursor == ITEM_AUTO_ADDRESS_YES) {
                data_02253AE4 = ITEM_AUTO_ADDRESS_NO;
            } else if (cursor == ITEM_AUTO_ADDRESS_NO) {
                data_02253AE4 = ITEM_AUTO_ADDRESS_YES;
            } else if (cursor == ITEM_AUTO_DNS_YES) {
                data_02253AE4 = ITEM_AUTO_DNS_NO;
            } else if (cursor == ITEM_AUTO_DNS_NO) {
                data_02253AE4 = ITEM_AUTO_DNS_YES;
            } else {
                break;
            }
            func_ov03_02244D90(8);
            func_ov03_0223CA04();
        }
        break;
    }
    if (moved != 2) {
        func_ov03_02244D90(8);
        if (moved == 0) {
            func_ov03_0223C938();
        }
    }
}

/* 0x0223C57C dispPushButton: lights up the button */
void func_ov03_0223C57C(void)
{
    func_ov03_02243320(data_02253AF4->palettes[1], data_0224FE0C[data_02253AE4 - ITEM_TEST],
                       data_0224FE0C[data_02253AE4 - ITEM_TEST]);
}

/* 0x0223C520 taskPushCount: the answers that were touched go out again */
void func_ov03_0223C520(Ov03Task *task, void *arg)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (data_02253AF4->lit[i] != 0) {
            data_02253AF4->lit[i]--;
            if (data_02253AF4->lit[i] == 0) {
                func_ov03_0223D8D0();
            }
        }
    }
}

/* 0x0223C460 pushButtonYesNo: lights up the answer at the cursor, and the other one of its row no longer */
void func_ov03_0223C460(void)
{
    u8 items[4] = { ITEM_AUTO_ADDRESS_YES, ITEM_AUTO_ADDRESS_NO, ITEM_AUTO_DNS_YES, ITEM_AUTO_DNS_NO };
    s32 i;

    for (i = 0; i < 4; i++) {
        if (data_02253AE4 == items[i]) {
            data_02253AF4->lit[i] = 20;
            if (i & 1) {
                data_02253AF4->lit[i - 1] = 0;
                return;
            }
            data_02253AF4->lit[i + 1] = 0;
            return;
        }
    }
}

/* 0x0223C3C0 isCorrect: there is an SSID, and the addresses that DHCP does not give can be used */
BOOL func_ov03_0223C3C0(void)
{
    Ov03SettingsEdit *edit = func_ov03_02244CA8();

    if (OV03_CONNECTION(edit)->ssid[0] == '\0') {
        return FALSE;
    }
    if (!edit->autoDns && !sub_020a9588(OV03_CONNECTION(edit)->dns[0]) && !sub_020a9588(OV03_CONNECTION(edit)->dns[1])) {
        return FALSE;
    }
    if (!edit->autoAddress) {
        if (!sub_020a9588(OV03_CONNECTION(edit)->ip)) {
            return FALSE;
        }
        if (!sub_020a9588(OV03_CONNECTION(edit)->gateway)) {
            return FALSE;
        }
        if (!sub_020a95b4(OV03_CONNECTION(edit)->ip, edit->netmask)) {
            return FALSE;
        }
    }
    return TRUE;
}

/* 0x0223C374 procError */
void func_ov03_0223C374(void)
{
    if (func_ov03_022469E0() == 0) {
        func_ov03_02244D90(6);
        func_ov03_022469F4();
        func_ov03_022432C4(data_02253AF4->palettes[0]);
        func_ov03_02233B00(func_ov03_0223C348);
    }
}

/* 0x0223C348 procError1 */
void func_ov03_0223C348(void)
{
    if (!func_ov03_022469C4()) {
        func_ov03_02233B00(func_ov03_0223E568);
    }
}

/* 0x0223C338 DWCi_SetListReturn */
void func_ov03_0223C338(s32 from)
{
    data_02253AE8 = from;
}

/* sceneSetList.c (ov03, 0x0223C338): the settings of one connection on the Wi-Fi setup screen, as a list that scrolls (scenesetlist.c of Nintendo's DWC
 * utility): SSID, WEP key, the addresses or DHCP, and the buttons for test, save and back. Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/scenesetlist.c for 0x0223D734, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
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
/* 0x02253AF4 */
Ov03ListScene *MemSsl;
/* 0x02253AE8 */
u8 RetScene; /* where the screen was opened from, see 0223C338 */
/* 0x02253AF0 */
u16 scenesetlist_Pos; /* the scroll of the list, in pixels */
/* 0x02253AE4 */
u8 scenesetlist_Focus; /* the cursor */
/* 0x02253AEC */
u8 FocusClm; /* the row of the cursor on the screen */

/* 0x0224FE0C */
const u8 scenesetlist_PALETTE_NUM[3] = { 6, 8, 7 }; /* the rows of the palette that light up each button */
/* where a row is touched: its field, "no" and "yes" */
/* 0x0224FE1C */
const Ov03TextBox A_EDIT = { 204, 52, 28, 24 };
/* 0x0224FE24 */
const Ov03TextBox A_NO = { 143, 52, 44, 24 };
/* 0x0224FE2C */
const Ov03TextBox A_YES = { 192, 52, 44, 24 };
/* 0x0224FE34 */
const u8 CLM2FCS_TBL[9] = { /* the item of each row */
    ITEM_SSID, ITEM_WEP_KEY, ITEM_NONE, ITEM_IP, ITEM_NETMASK, ITEM_GATEWAY, ITEM_NONE, ITEM_DNS1, ITEM_DNS2,
};
/* 0x0224FE40 */
const u8 OFS_BACK[9] = { 0, 5, 2, 7, 4, 1, 6, 3, 0 }; /* how far down the background of the names is, by the first row shown */
/* 0x0224FE14 */
const s8 scenesetlist_MSG_IDX[6] = { -1, 35, 39, -1, 35, 47 }; /* where the connection's number stands in the message, by language */
/* 0x0224FE4C */
const u8 FCS2CLM_TBL[11] = { /* the row of each item */
    ROW_SSID, ROW_WEP_KEY, ROW_AUTO_ADDRESS, ROW_AUTO_ADDRESS, ROW_IP, ROW_NETMASK, ROW_GATEWAY,
    ROW_AUTO_DNS, ROW_AUTO_DNS, ROW_DNS1, ROW_DNS2,
};
/* 0x0224FE68 */
const u8 scenesetlist_CELL_IDX[5][3] = { /* the cells of the marks */
    { 0, 0x29, 0x2c }, { 0x52, 0x53, 0x30 }, { 0, 0x2a, 0x30 }, { 0x54, 0x55, 0 }, { 0, 0x2b, 0 },
};
/* 0x0224FE78 */
const u16 BACK_POS[9] = { 0, 96, 224, 320, 448, 576, 672, 800, 928 }; /* in the back screen, by the first row shown */
/* 0x0224FED4 */
const Ov03Rect R_BUTTON[3] = { { 132, 27, 252, 44 }, { 132, 172, 252, 189 }, { 4, 172, 124, 189 } }; /* the buttons */
/* 0x0224FEEC */
const Ov03Rect scenesetlist_R_FOCUS[6] = { /* where the cursor goes: the field, "yes", "no", the buttons */
    { 200, 49, 224, 77 }, { 188, 49, 224, 77 }, { 139, 49, 175, 77 },
    { 130, 24, 238, 44 }, { 130, 169, 238, 189 }, { 2, 169, 110, 189 },
};

void scenesetlist_procError1(void);
void scenesetlist_procError(void);
BOOL scenesetlist_isCorrect(void);
void pushButtonYesNo(void);
void taskPushCount(Ov03Task *task, void *arg);
void scenesetlist_dispPushButton(void);
void scenesetlist_moveFocus(s32 direction);
void applyForcus1(s32 item);
void applyForcus(void);
void scenesetlist_dispFocus(void);
void scenesetlist_taskVBlank(Ov03Task *task, void *arg);
void scenesetlist_taskDown(Ov03Task *task, void *arg);
void scenesetlist_taskUp(Ov03Task *task, void *arg);
s32 calcIdxColumn(s32 row);
s32 calcColumnIdx(s32 index);
s32 isPush(void);
void scenesetlist_setOffset(void);
void scenesetlist_drawAddress(const u8 *address, s32 row);
void drawString(u8 *str, s32 row);
void dispObj(s32 mark, s32 frame, s32 row);
BOOL isEnablePush(s32 item);
void drawColumnObj(s32 index, s32 row);
void drawColumnChar(s32 index, s32 row);
void drawWindow(void);
void scenesetlist_endScene2(void);
void scenesetlist_endScene1(void);
void scenesetlist_endScene(void);
void scenesetlist_draw(void);
void pushDnsAuto(BOOL autoDns);
void pushIpAuto(BOOL autoAddress);
void pushWinButton(s32 item);
BOOL inputWinButton(void);
void scenesetlist_input(void);
void scenesetlist_procScene(void);
void scenesetlist_procInit1(void);
void scenesetlist_procInit(void);
void calcParam(void);
void scenesetlist_initGraphics(void);

/* 0x0223E890 DWCi_SceneSetList */
void DWCi_SceneSetList(void)
{
    Ov03SettingsEdit *edit = DWCi_SETTIGNlGet();
    s32 i;

    MemSsl = DWCi_HEAPlAllocEx(sizeof(Ov03ListScene), 4);
    MemSsl->savedAutoDns = edit->autoDns;
    MemSsl->lastButton = ITEM_SAVE;
    calcParam();
    scenesetlist_initGraphics();
    if (RetScene == 0) {
        DWCi_COMMENTlDispEx(0x30, scenesetlist_MSG_IDX[DWCi_Language()], edit->index + 1);
    } else {
        DWCi_COMMENTlDispEx(0x45, -1, 0);
    }
    DWCi_CMNlStep(1);
    DWCi_HLlLoadList();
    DWCi_SBlInit(2, 85, 241, 65, scenesetlist_Pos * BAR_LENGTH / SCROLL_MAX);
    MemSsl->text = DWCi_FNTlFormBgEx(0, 1);
    for (i = 0; i < 7; i++) {
        MemSsl->marks[i] = DWCi_CEINlSetExObj(0, scenesetlist_CELL_IDX[0][1]);
    }
    switch (OV03_CONNECTION(edit)->setType) {
    case OV03_SETUP_AOSS:
        MemSsl->setupIcon = DWCi_CEINlSetExObj(0, 0x50);
        Ov03SetObjPriority(MemSsl->setupIcon, 3);
        break;
    case OV03_SETUP_RAKU:
        MemSsl->setupIcon = DWCi_CEINlSetExObj(0, 0x51);
        Ov03SetObjPriority(MemSsl->setupIcon, 3);
        break;
    }
    MemSsl->vblankTask = DWCi_TSKlForm(1, scenesetlist_taskVBlank, 0, 0x6e);
    MemSsl->pushTask = DWCi_TSKlForm(0, taskPushCount, 0, 0x78);
    drawWindow();
    scenesetlist_dispFocus();
    DWCi_ChangeScene(scenesetlist_procInit);
}

/* 0x0223E678 initGraphics; matches only with the loader 0222FCB8 returning s32 */
void scenesetlist_initGraphics(void)
{
    char backPath[] = "char/jb3ListBack.nsc.l";
    char palettePath[] = "char/ybBgStep2.ncl.l";
    char buttonPath[] = "char/ybBgStep21.ncl.l";

    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0xe18;
    DWCi_CMNlLoadResource("char/ybObjKb.ncl.l", GX_LoadOBJPltt);
    DWCi_CMNlLoadResource("char/jbBgStep2.ncg.l", GX_LoadBG3Char);
    DWCi_CMNlLoadResource("char/jbBgStep21.ncg.l", GX_LoadBG2Char);
    DWCi_CMNlLoadResource(palettePath, GX_LoadBGPltt);
    DWCi_CMNlLoadResource("char/jb3List.nsc.l", GX_LoadBG3Scr);
    MemSsl->backScreen = DWCi_ARClReadEx(DWCi_Char(backPath), 0, 4);
    DWCi_SCREENlInit(MemSsl->backScreen);
    DWCi_SCREENlRenew();
    MemSsl->palettes[0] = DWCi_ARClReadEx(DWCi_Char(palettePath), 0, 4);
    MemSsl->palettes[1] = DWCi_ARClReadEx(DWCi_Char(buttonPath), 0, 4);
    Ov03SetSubBg0Priority(3);
    Ov03SetSubBg1Priority(3);
    Ov03SetBg0Priority(3);
    Ov03SetBg1Priority(2);
    Ov03SetBg2Priority(3);
    Ov03SetBg3Priority(2);
}

/* 0x0223E620 calcParam: at the top, but not when the player comes back from a row's own screen */
void calcParam(void)
{
    s32 again;

    DWCi_SETTIGNlGet();
    DWCi_GetParam2_(0, &again);
    if (again == 0) {
        scenesetlist_Pos = 0;
        scenesetlist_Focus = ITEM_SSID;
        FocusClm = 0;
    }
}

/* 0x0223E5C4 procInit */
void scenesetlist_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x1d, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x1d);
    DWCi_ChangeScene(scenesetlist_procInit1);
}

/* 0x0223E580 procInit1 */
void scenesetlist_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_ChangeScene(scenesetlist_procScene);
    }
}

/* 0x0223E568 procScene */
void scenesetlist_procScene(void)
{
    scenesetlist_input();
    scenesetlist_draw();
}

/* 0x0223E290 input: R and L scroll by a row */
void scenesetlist_input(void)
{
    if (MemSsl->scrollTask != 0 || MemSsl->dragging || inputWinButton()) {
        return;
    }
    if (DWCi_IPTlCheckTrigger(1)) {
        pushWinButton(scenesetlist_Focus);
        return;
    }
    if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_SNDlPlay(7);
        MemSsl->chosen = ITEM_BACK;
        DWCi_ChangeScene(scenesetlist_endScene);
        return;
    }
    if (DWCi_IPTlCheckRepeat(0x200)) {
        if (scenesetlist_Pos == SCROLL_MAX) {
            if (!MemSsl->atEnd) {
                DWCi_SNDlPlay(9);
                MemSsl->atEnd = TRUE;
            }
            return;
        }
        DWCi_SNDlPlay(0x13);
        MemSsl->scrollTask = DWCi_TSKlForm(0, scenesetlist_taskDown, 0, 0x78);
        return;
    }
    if (DWCi_IPTlCheckRelease(0x200)) {
        MemSsl->atEnd = FALSE;
        return;
    }
    if (DWCi_IPTlCheckRepeat(0x100)) {
        if (scenesetlist_Pos == 0) {
            if (!MemSsl->atEnd) {
                DWCi_SNDlPlay(9);
                MemSsl->atEnd = TRUE;
            }
            return;
        }
        DWCi_SNDlPlay(0x13);
        MemSsl->scrollTask = DWCi_TSKlForm(0, scenesetlist_taskUp, 0, 0x78);
        return;
    }
    if (DWCi_IPTlCheckRelease(0x100)) {
        MemSsl->atEnd = FALSE;
        return;
    }
    if (DWCi_IPTlCheckRepeat(0x40)) {
        scenesetlist_moveFocus(1);
        return;
    }
    if (DWCi_IPTlCheckRelease(0x40)) {
        MemSsl->atEnd = FALSE;
        return;
    }
    if (DWCi_IPTlCheckRepeat(0x80)) {
        scenesetlist_moveFocus(3);
        return;
    }
    if (DWCi_IPTlCheckRelease(0x80)) {
        MemSsl->atEnd = FALSE;
        return;
    }
    if (DWCi_IPTlCheckRepeat(0x20)) {
        scenesetlist_moveFocus(0);
        return;
    }
    if (DWCi_IPTlCheckRepeat(0x10)) {
        scenesetlist_moveFocus(2);
    }
}

/* 0x0223E20C inputWinButton: the pen went down on something */
BOOL inputWinButton(void)
{
    s32 item;

    DWCi_SETTIGNlGet();
    item = isPush();
    if (item == ITEM_NONE) {
        return FALSE;
    }
    if (!isEnablePush(item)) {
        DWCi_SNDlPlay(9);
        return TRUE;
    }
    applyForcus1(item);
    switch (item) {
    case ITEM_AUTO_ADDRESS_YES:
    case ITEM_AUTO_ADDRESS_NO:
    case ITEM_AUTO_DNS_YES:
    case ITEM_AUTO_DNS_NO:
        pushButtonYesNo();
    }
    pushWinButton(item);
    return TRUE;
}

/* 0x0223E08C pushWinButton */
void pushWinButton(s32 item)
{
    if (!isEnablePush(item)) {
        DWCi_SNDlPlay(9);
        return;
    }
    switch (item) {
    case ITEM_AUTO_ADDRESS_YES:
    case ITEM_AUTO_ADDRESS_NO:
        DWCi_SNDlPlay(6);
        pushIpAuto(((item - ITEM_AUTO_ADDRESS_YES) ^ 1) != 0);
        return;
    case ITEM_AUTO_DNS_YES:
    case ITEM_AUTO_DNS_NO:
        DWCi_SNDlPlay(6);
        pushDnsAuto(((item - ITEM_AUTO_DNS_YES) ^ 1) != 0);
        return;
    }
    MemSsl->chosen = item;
    if (item == ITEM_TEST || item == ITEM_SAVE) {
        scenesetlist_dispPushButton();
        if (!scenesetlist_isCorrect()) {
            DWCi_SNDlPlay(9);
            DWCi_WINlInitEx(6, 1, 1, -1, 0);
            DWCi_ChangeScene(scenesetlist_procError);
            return;
        }
        if (item == ITEM_TEST) {
            DWCi_SNDlPlay(6);
        } else {
            DWCi_SNDlPlay(0xe);
        }
    } else if (item == ITEM_BACK) {
        scenesetlist_dispPushButton();
        DWCi_SNDlPlay(7);
    } else {
        DWCi_SNDlPlay(6);
        dispObj(0, 1, calcColumnIdx(FCS2CLM_TBL[item]));
        scenesetlist_setOffset();
    }
    DWCi_SBlDisable();
    DWCi_ChangeScene(scenesetlist_endScene);
}

/* 0x0223E014 pushIpAuto: without it there is no automatic DNS either */
void pushIpAuto(BOOL autoAddress)
{
    Ov03SettingsEdit *edit = DWCi_SETTIGNlGet();
    BOOL autoDns;

    if (edit->autoAddress == autoAddress) {
        return;
    }
    if (autoAddress) {
        autoDns = MemSsl->savedAutoDns != 0;
    } else {
        MemSsl->savedAutoDns = edit->autoDns;
        autoDns = FALSE;
    }
    DWCi_SETTINGlSetIpAuto(autoAddress);
    DWCi_SETTINGlSetDnsAuto(autoDns);
    drawWindow();
}

/* 0x0223DFDC pushDnsAuto */
void pushDnsAuto(BOOL autoDns)
{
    Ov03SettingsEdit *edit = DWCi_SETTIGNlGet();

    if (edit->autoDns != autoDns) {
        MemSsl->savedAutoDns = autoDns;
        DWCi_SETTINGlSetDnsAuto(autoDns);
        drawWindow();
    }
}

/* 0x0223DD28 draw */
void scenesetlist_draw(void)
{
    s32 offset;

    if (MemSsl->scrollTask != 0) {
        return;
    }
    if (MemSsl->dragDelay != 0) {
        MemSsl->dragDelay--;
    }
    switch (DWCi_SBlGetState()) {
    case OV03_SCROLL_GRAB:
        MemSsl->dragging = TRUE;
        break;
    case OV03_SCROLL_DRAG:
        if (MemSsl->dragDelay == 0) {
            DWCi_FOCUSlDelete();
            scenesetlist_Pos = DWCi_SBlGet() * SCROLL_MAX / BAR_LENGTH;
            drawWindow();
            MemSsl->dragDelay = 4;
        }
        break;
    case OV03_SCROLL_RELEASE:
        MemSsl->dragging = FALSE;
        scenesetlist_Pos = DWCi_SBlGet() * SCROLL_MAX / BAR_LENGTH;
        DWCi_SNDlPlay(0x13);
        drawWindow();
        offset = FX_ModS32(scenesetlist_Pos, ROW_HEIGHT);
        if (offset == 0) {
            applyForcus();
        } else if (offset < 16) {
            MemSsl->scrollTask = DWCi_TSKlForm(0, scenesetlist_taskUp, 0, 0x78);
        } else {
            MemSsl->scrollTask = DWCi_TSKlForm(0, scenesetlist_taskDown, 0, 0x78);
        }
        break;
    case OV03_SCROLL_UP:
        if (scenesetlist_Pos == 0) {
            if (!MemSsl->barAtEnd) {
                DWCi_SNDlPlay(9);
                MemSsl->barAtEnd = TRUE;
            }
        } else {
            DWCi_SNDlPlay(0x13);
            MemSsl->scrollTask = DWCi_TSKlForm(0, scenesetlist_taskUp, 0, 0x78);
        }
        break;
    case OV03_SCROLL_DOWN:
        if (scenesetlist_Pos == SCROLL_MAX) {
            if (!MemSsl->barAtEnd) {
                DWCi_SNDlPlay(9);
                MemSsl->barAtEnd = TRUE;
            }
        } else {
            DWCi_SNDlPlay(0x13);
            MemSsl->scrollTask = DWCi_TSKlForm(0, scenesetlist_taskDown, 0, 0x78);
        }
        break;
    case OV03_SCROLL_UP_END:
    case OV03_SCROLL_DOWN_END:
        MemSsl->barAtEnd = FALSE;
        break;
    }
}

/* 0x0223DD00 endScene */
void scenesetlist_endScene(void)
{
    DWCi_SBlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(scenesetlist_endScene1);
}

/* 0x0223DCA8 endScene1 */
void scenesetlist_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_EFFlFade(3, 1, 1, 8);
        DWCi_EFFlFade(3, 0, 0x1d, 8);
        DWCi_ChangeScene(scenesetlist_endScene2);
    }
}

/* 0x0223D994 endScene2: on to what was chosen */
void scenesetlist_endScene2(void)
{
    s32 i;
    Ov03SettingsEdit *edit;

    if (DWCi_EFFlCheck(1) != 0 || DWCi_EFFlCheck(0) != 0) {
        return;
    }
    DWCi_TSKlDeleteEx(0, MemSsl->pushTask);
    DWCi_TSKlDeleteEx(1, MemSsl->vblankTask);
    for (i = 0; i < 7; i++) {
        DWCi_OBJlDelete(MemSsl->marks[i]);
    }
    if (MemSsl->setupIcon != 0) {
        DWCi_OBJlDelete(MemSsl->setupIcon);
    }
    DWCi_SBlEnd();
    DWCi_FNTlDeleteBgLcd(0);
    DWCi_FOCUSlDelete();
    if (MemSsl->chosen != ITEM_SAVE) {
        DWCi_COMMENTlDelete();
    }
    DWCi_SCREENlEnd();
    DWCi_ARClRelease(MemSsl->backScreen);
    for (i = 0; i < 2; i++) {
        DWCi_ARClRelease(MemSsl->palettes[i]);
    }
    DWCi_CMNlLoadResource("char/ybObjMain.ncl.l", GX_LoadOBJPltt);
    DWCi_GXlInvisible(1, 1);
    DWCi_GXlInvisible(0, 0x1d);
    reg_G2_BG0OFS = 0;
    reg_G2_BG2OFS = 0;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0xe10;
    switch (MemSsl->chosen) {
    case ITEM_SSID:
    case ITEM_WEP_KEY:
        DWCi_SetParam2_(MemSsl->chosen, 0);
        DWCi_SetParam_(2, 0);
        DWCi_ChangeScene(DWCi_SceneSetEdit32);
        break;
    case ITEM_IP:
    case ITEM_NETMASK:
    case ITEM_GATEWAY:
    case ITEM_DNS1:
    case ITEM_DNS2:
        i = MemSsl->chosen - ITEM_IP;
        if (MemSsl->chosen >= ITEM_DNS1) {
            i -= 2;
        }
        DWCi_SetParam_(2, 0);
        DWCi_SetParam2_(i, 0);
        DWCi_ChangeScene(DWCi_SceneSetEditAddress);
        break;
    case ITEM_TEST:
        edit = DWCi_SETTIGNlGet();
        OV03_CONNECTION(edit)->netmask = DWCi_BACKUPlConvMaskCidr(edit->netmask);
        if (edit->autoAddress) {
            MI_CpuFill8(OV03_CONNECTION(edit)->ip, 0, 4);
            MI_CpuFill8(OV03_CONNECTION(edit)->gateway, 0, 4);
            MI_CpuFill8(edit->netmask, 0, 4);
            OV03_CONNECTION(edit)->netmask = 0;
        }
        if (edit->autoDns) {
            MI_CpuFill8(OV03_CONNECTION(edit)->dns, 0, 8);
        }
        DWCi_SetParam_(2, 0);
        DWCi_SetParam2_(0, 0);
        DWCi_ChangeScene(DWCi_SceneSetTest);
        break;
    case ITEM_SAVE:
        DWCi_SetParam_(0, 0);
        DWCi_ChangeScene(DWCi_SceneSetListSave);
        break;
    case ITEM_BACK:
        if (RetScene == 0) {
            DWCi_SetParam_(2, 1);
            DWCi_ChangeScene(DWCi_SceneSetSelectAp);
        } else {
            DWCi_SETTINGlSetSetting(DWCi_SETTIGNlGet()->index);
            DWCi_SetParam_(0, 1);
            DWCi_ChangeScene(DWCi_SceneSetSelectWay);
        }
        break;
    }
    DWCi_HEAPlFree_(&MemSsl);
}

/* 0x0223D8D0 drawWindow */
void drawWindow(void)
{
    s32 top = FX_DivS32(scenesetlist_Pos, ROW_HEIGHT);
    s32 index;
    s32 i;

    DWCi_FNTlClear(MemSsl->text, 0);
    index = top;
    for (i = 0; i < ROWS_SHOWN + 1; i++, index++) {
        drawColumnChar(index, i);
    }
    DWCi_SCREENlCopy(MemSsl->backScreen + BACK_POS[top], 0, 30, 19);
    for (i = 0; i < ROWS_SHOWN + 1; i++, top++) {
        drawColumnObj(top, i);
    }
    DWCi_SCREENlRenew();
    DWCi_FNTlRenewBg(MemSsl->text);
    scenesetlist_setOffset();
}

/* 0x0223D734 DWCUtilAddressSettings_DrawRowText (public code): the WEP key as stars */
void drawColumnChar(s32 index, s32 row)
{
    Ov03SettingsEdit *edit = DWCi_SETTIGNlGet();
    u8 stars[33];
    s32 length;

    switch (index) {
    case ROW_SSID:
        drawString(OV03_CONNECTION(edit)->ssid, row);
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
        MI_CpuFill8(stars, 0, sizeof(stars));
        memset(stars, '*', length);
        drawString(stars, row);
        return;
    case ROW_IP:
        if (!edit->autoAddress) {
            scenesetlist_drawAddress(OV03_CONNECTION(edit)->ip, row);
        }
        break;
    case ROW_NETMASK:
        if (!edit->autoAddress) {
            scenesetlist_drawAddress(edit->netmask, row);
        }
        break;
    case ROW_GATEWAY:
        if (!edit->autoAddress) {
            scenesetlist_drawAddress(OV03_CONNECTION(edit)->gateway, row);
        }
        break;
    case ROW_DNS1:
        if (!edit->autoDns) {
            scenesetlist_drawAddress(OV03_CONNECTION(edit)->dns[0], row);
        }
        break;
    case ROW_DNS2:
        if (!edit->autoDns) {
            scenesetlist_drawAddress(OV03_CONNECTION(edit)->dns[1], row);
        }
    }
}

/* 0x0223D5E0 drawColumnObj: the arrow of a row, or its "yes" and "no" */
void drawColumnObj(s32 index, s32 row)
{
    Ov03SettingsEdit *edit = DWCi_SETTIGNlGet();
    s32 mark;
    s32 frame;
    s32 other;
    BOOL lit;

    switch (index) {
    case ROW_SSID:
    case ROW_WEP_KEY:
        mark = 0;
        frame = 0;
        if (isEnablePush(ITEM_SSID)) {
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
        if (MemSsl->lit[0] != 0) {
            frame = 1;
        }
        if (MemSsl->lit[1] != 0) {
            lit = TRUE;
        }
        dispObj(other, lit, row);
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
        if (MemSsl->lit[2] != 0) {
            frame = 1;
        }
        if (MemSsl->lit[3] != 0) {
            lit = TRUE;
        }
        dispObj(other, lit, row);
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
    dispObj(mark, frame, row);
}

/* 0x0223D54C isEnablePush: not what AOSS or Rakuraku made, nor what DHCP gives */
BOOL isEnablePush(s32 item)
{
    Ov03SettingsEdit *edit = DWCi_SETTIGNlGet();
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

/* 0x0223D428 dispObj: the first answers of the DHCP rows have sprites of their own */
void dispObj(s32 mark, s32 frame, s32 row)
{
    u16 x[5];
    Ov03Oam **oam;

    x[0] = A_EDIT.x;
    x[1] = A_YES.x;
    x[2] = A_YES.x;
    x[3] = A_NO.x;
    x[4] = A_NO.x;
    oam = &MemSsl->marks[row];
    if (mark == 1 || mark == 2) {
        if (calcIdxColumn(row) == ROW_AUTO_ADDRESS) {
            oam = &MemSsl->marks[5];
        } else {
            oam = &MemSsl->marks[6];
        }
    }
    if (scenesetlist_CELL_IDX[mark][frame] != 0) {
        DWCi_CEINlSet(0, scenesetlist_CELL_IDX[mark][frame], *oam);
        Ov03SetObjPosition(*oam, x[mark], 0);
        Ov03SetObjPriority(*oam, 3);
        return;
    }
    Ov03SetObjPosition(*oam, 256, 0);
}

/* 0x0223D2CC drawString: in two lines if there are more than 16 characters */
void drawString(u8 *str, s32 row)
{
    u16 line[17];
    s32 length;
    s32 count;
    s32 i;
    s32 y;

    MI_CpuFill8(line, 0, sizeof(line));
    length = DWCi_STRlNLen(str, 32);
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
    DWCi_FNTlDrawStringEx(MemSsl->text, 72, y, 2, 8, line, 1);
    if (length > 16) {
        MI_CpuFill8(line, 0, sizeof(line));
        count = length - 16;
        for (i = 0; i < count; i++) {
            if (str[16 + i] == ' ') {
                line[i] = 0xe01d;
            } else {
                line[i] = str[16 + i];
            }
        }
        DWCi_FNTlDrawStringEx(MemSsl->text, 72, y + 12, 2, 8, line, 1);
    }
}

/* 0x0223D244 drawAddress */
void scenesetlist_drawAddress(const u8 *address, s32 row)
{
    u16 str[16];

    swprintf(str, 16, L"%3d.%3d.%3d.%3d", address[0], address[1], address[2], address[3]);
    DWCi_FNTlDrawStringEx(MemSsl->text, 95, row * ROW_HEIGHT + 8, 2, 7, str, 1);
}

/* 0x0223D00C setOffset: the sprites follow the list */
void scenesetlist_setOffset(void)
{
    s32 top;
    s32 y;
    s32 markY;
    s32 x;
    s32 oamY;
    s32 i;

    top = FX_DivS32(scenesetlist_Pos, ROW_HEIGHT);
    y = 52 - FX_ModS32(scenesetlist_Pos, ROW_HEIGHT);
    if (MemSsl->setupIcon != 0) {
        if (top == 0) {
            x = 38;
        } else {
            x = 256;
        }
        Ov03SetObjPosition(MemSsl->setupIcon, x, y);
    }
    for (i = 0, markY = y; i < ROWS_SHOWN + 1; i++, markY += ROW_HEIGHT) {
        Ov03GetObjPosition(MemSsl->marks[i], (u32 *)&x, (u32 *)&oamY);
        Ov03SetObjPosition(MemSsl->marks[i], x, markY);
    }
    if (top <= ROW_AUTO_ADDRESS) {
        Ov03GetObjPosition(MemSsl->marks[5], (u32 *)&x, (u32 *)&oamY);
        Ov03SetObjPosition(MemSsl->marks[5], x, y + (ROW_AUTO_ADDRESS - top) * ROW_HEIGHT);
    } else {
        Ov03SetObjPosition(MemSsl->marks[5], 256, 0);
    }
    if (top >= ROW_AUTO_ADDRESS && top <= ROW_AUTO_DNS) {
        Ov03GetObjPosition(MemSsl->marks[6], (u32 *)&x, (u32 *)&oamY);
        Ov03SetObjPosition(MemSsl->marks[6], x, y + (ROW_AUTO_DNS - top) * ROW_HEIGHT);
    } else {
        Ov03SetObjPosition(MemSsl->marks[6], 256, 0);
    }
    MemSsl->moved = TRUE;
}

/* 0x0223CD7C isPush: what the pen went down on */
s32 isPush(void)
{
    Ov03TextBox box;
    s32 top;
    s32 i;

    if (!DWCi_TPlCheckTrigger(&DWCi_R_SCR)) {
        return ITEM_NONE;
    }
    top = FX_DivS32(scenesetlist_Pos, ROW_HEIGHT);
    box = A_EDIT;
    for (i = 0; i < ROWS_SHOWN; i++) {
        if (top != ROW_AUTO_ADDRESS && top != ROW_AUTO_DNS && DWCi_TPlCheckATrigger(&box)) {
            return CLM2FCS_TBL[top];
        }
        top++;
        box.y += ROW_HEIGHT;
    }
    top = FX_DivS32(scenesetlist_Pos, ROW_HEIGHT);
    for (i = 0; i < ROWS_SHOWN; i++) {
        if (top == ROW_AUTO_ADDRESS) {
            box = A_YES;
            box.y += i * ROW_HEIGHT;
            if (DWCi_TPlCheckATrigger(&box)) {
                return ITEM_AUTO_ADDRESS_YES;
            }
            box = A_NO;
            box.y += i * ROW_HEIGHT;
            if (DWCi_TPlCheckATrigger(&box)) {
                return ITEM_AUTO_ADDRESS_NO;
            }
            break;
        }
        top++;
    }
    top = FX_DivS32(scenesetlist_Pos, ROW_HEIGHT);
    for (i = 0; i < ROWS_SHOWN; i++) {
        if (top == ROW_AUTO_DNS) {
            box = A_YES;
            box.y += i * ROW_HEIGHT;
            if (DWCi_TPlCheckATrigger(&box)) {
                return ITEM_AUTO_DNS_YES;
            }
            box = A_NO;
            box.y += i * ROW_HEIGHT;
            if (DWCi_TPlCheckATrigger(&box)) {
                return ITEM_AUTO_DNS_NO;
            }
            break;
        }
        top++;
    }
    for (i = 0; i < 3; i++) {
        if (DWCi_TPlCheckTrigger(&R_BUTTON[i])) {
            return i + ITEM_TEST;
        }
    }
    return ITEM_NONE;
}

/* 0x0223CD38 calcColumnIdx: where a row of the list is on the screen, or -1 */
s32 calcColumnIdx(s32 index)
{
    s32 i;
    s32 top = FX_DivS32(scenesetlist_Pos, ROW_HEIGHT);

    for (i = 0; i < ROWS_SHOWN; i++, top++) {
        if (top == index) {
            return i;
        }
    }
    return -1;
}

/* 0x0223CD14 calcIdxColumn: the row of the list at a place on the screen */
s32 calcIdxColumn(s32 row)
{
    s32 top = FX_DivS32(scenesetlist_Pos, ROW_HEIGHT);

    return top + row;
}

/* 0x0223CC2C taskUp: scrolls up until a row is at the top */
void scenesetlist_taskUp(Ov03Task *task, void *arg)
{
    s32 offset;

    DWCi_SBlDisable();
    DWCi_FOCUSlDelete();
    if (scenesetlist_Pos > 6) {
        scenesetlist_Pos -= 6;
    } else {
        scenesetlist_Pos = 0;
    }
    offset = FX_ModS32(scenesetlist_Pos, ROW_HEIGHT);
    if (offset == ROW_HEIGHT - 6) {
        drawWindow();
        return;
    }
    if (offset > ROW_HEIGHT - 6) {
        scenesetlist_Pos += ROW_HEIGHT - offset;
        offset = 0;
    }
    scenesetlist_setOffset();
    if (offset == 0) {
        DWCi_SBlSet(scenesetlist_Pos * BAR_LENGTH / SCROLL_MAX);
        DWCi_SBlEnable();
        applyForcus();
        MemSsl->scrollTask = 0;
        DWCi_TSKlDelete(0, task);
    }
}

/* 0x0223CB80 taskDown */
void scenesetlist_taskDown(Ov03Task *task, void *arg)
{
    s32 offset;

    DWCi_SBlDisable();
    DWCi_FOCUSlDelete();
    scenesetlist_Pos += 6;
    offset = FX_ModS32(scenesetlist_Pos, ROW_HEIGHT);
    if (offset >= 6) {
        scenesetlist_setOffset();
        return;
    }
    scenesetlist_Pos -= offset;
    drawWindow();
    DWCi_SBlSet(scenesetlist_Pos * BAR_LENGTH / SCROLL_MAX);
    DWCi_SBlEnable();
    applyForcus();
    MemSsl->scrollTask = 0;
    DWCi_TSKlDelete(0, task);
}

/* 0x0223CAEC taskVBlank: the backgrounds follow the list */
void scenesetlist_taskVBlank(Ov03Task *task, void *arg)
{
    s32 top;
    s32 offset;

    if (MemSsl->moved) {
        top = FX_DivS32(scenesetlist_Pos, ROW_HEIGHT);
        offset = FX_ModS32(scenesetlist_Pos, ROW_HEIGHT);
        Ov03SetBg0Offset(0, offset - 51);
        Ov03SetBg2Offset(0, offset - 51 + OFS_BACK[top]);
        MemSsl->moved = FALSE;
    }
}

/* 0x0223CA04 dispFocus */
void scenesetlist_dispFocus(void)
{
    u8 rects[14] = { 0, 0, 1, 2, 0, 0, 0, 1, 2, 0, 0, 3, 4, 5 };
    Ov03Rect rect;
    s32 index = rects[scenesetlist_Focus];

    if (index >= 3) {
        DWCi_FOCUSlDisp(3, scenesetlist_R_FOCUS[index].left, scenesetlist_R_FOCUS[index].right, scenesetlist_R_FOCUS[index].top);
        return;
    }
    rect = scenesetlist_R_FOCUS[index];
    rect.top += FocusClm * ROW_HEIGHT;
    DWCi_FOCUSlDisp(1, rect.left, rect.right, rect.top);
}

/* 0x0223C938 applyForcus: the cursor on the item of its row, for DHCP on the answer that is set */
void applyForcus(void)
{
    Ov03SettingsEdit *edit;
    s32 index;

    if (scenesetlist_Focus == ITEM_TEST || scenesetlist_Focus == ITEM_SAVE || scenesetlist_Focus == ITEM_BACK) {
        scenesetlist_dispFocus();
        return;
    }
    edit = DWCi_SETTIGNlGet();
    index = FocusClm + FX_DivS32(scenesetlist_Pos, ROW_HEIGHT);
    switch (index) {
    case ROW_AUTO_ADDRESS:
        if (edit->autoAddress) {
            scenesetlist_Focus = ITEM_AUTO_ADDRESS_YES;
        } else {
            scenesetlist_Focus = ITEM_AUTO_ADDRESS_NO;
        }
        break;
    case ROW_AUTO_DNS:
        if (edit->autoDns) {
            scenesetlist_Focus = ITEM_AUTO_DNS_YES;
        } else {
            scenesetlist_Focus = ITEM_AUTO_DNS_NO;
        }
        break;
    default:
        scenesetlist_Focus = CLM2FCS_TBL[index];
        break;
    }
    scenesetlist_dispFocus();
}

/* 0x0223C8FC applyForcus1 */
void applyForcus1(s32 item)
{
    scenesetlist_Focus = item;
    FocusClm = calcColumnIdx(FCS2CLM_TBL[item]);
    scenesetlist_dispFocus();
}

/* 0x0223C5B8 moveFocus: 0 = left, 1 = up, 2 = right, 3 = down */
void scenesetlist_moveFocus(s32 direction)
{
    Ov03SettingsEdit *edit = DWCi_SETTIGNlGet();
    u8 cursor = scenesetlist_Focus;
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
            scenesetlist_Focus = ITEM_TEST;
        } else if (direction == 3) {
            FocusClm++;
        } else {
            moved = 2;
        }
        break;
    case ITEM_DNS2:
        if (direction == 1) {
            FocusClm--;
        } else if (direction == 3) {
            scenesetlist_Focus = MemSsl->lastButton;
        } else {
            moved = 2;
        }
        break;
    case ITEM_TEST:
        if (direction == 1) {
            if (MemSsl->atEnd) {
                return;
            }
            DWCi_SNDlPlay(9);
            MemSsl->atEnd = TRUE;
            return;
        }
        if (direction == 3) {
            scenesetlist_Focus = ITEM_SSID;
            FocusClm = 0;
            scenesetlist_Pos = 0;
            drawWindow();
            DWCi_SBlSet(0);
        } else {
            moved = 2;
        }
        break;
    case ITEM_SAVE:
    case ITEM_BACK:
        MemSsl->lastButton = cursor;
        if (direction == 1) {
            scenesetlist_Focus = ITEM_DNS2;
            FocusClm = ROWS_SHOWN - 1;
            scenesetlist_Pos = SCROLL_MAX;
            drawWindow();
            DWCi_SBlSet(BAR_LENGTH);
        } else if (direction == 3) {
            if (MemSsl->atEnd) {
                return;
            }
            DWCi_SNDlPlay(9);
            MemSsl->atEnd = TRUE;
            return;
        } else if (cursor == ITEM_SAVE) {
            scenesetlist_Focus = ITEM_BACK;
        } else {
            scenesetlist_Focus = ITEM_SAVE;
        }
        break;
    default:
        if (direction == 1) {
            if (FocusClm != 0) {
                FocusClm--;
            } else {
                DWCi_SNDlPlay(0x13);
                MemSsl->scrollTask = DWCi_TSKlForm(0, scenesetlist_taskUp, 0, 0x78);
                return;
            }
        } else if (direction == 3) {
            if (FocusClm < ROWS_SHOWN - 1) {
                FocusClm++;
            } else {
                DWCi_SNDlPlay(0x13);
                MemSsl->scrollTask = DWCi_TSKlForm(0, scenesetlist_taskDown, 0, 0x78);
                return;
            }
        } else {
            moved = 2;
            if (cursor == ITEM_AUTO_ADDRESS_YES) {
                scenesetlist_Focus = ITEM_AUTO_ADDRESS_NO;
            } else if (cursor == ITEM_AUTO_ADDRESS_NO) {
                scenesetlist_Focus = ITEM_AUTO_ADDRESS_YES;
            } else if (cursor == ITEM_AUTO_DNS_YES) {
                scenesetlist_Focus = ITEM_AUTO_DNS_NO;
            } else if (cursor == ITEM_AUTO_DNS_NO) {
                scenesetlist_Focus = ITEM_AUTO_DNS_YES;
            } else {
                break;
            }
            DWCi_SNDlPlay(8);
            scenesetlist_dispFocus();
        }
        break;
    }
    if (moved != 2) {
        DWCi_SNDlPlay(8);
        if (moved == 0) {
            applyForcus();
        }
    }
}

/* 0x0223C57C dispPushButton: lights up the button */
void scenesetlist_dispPushButton(void)
{
    DWCi_SCREENlCopyPalette(MemSsl->palettes[1], scenesetlist_PALETTE_NUM[scenesetlist_Focus - ITEM_TEST],
                       scenesetlist_PALETTE_NUM[scenesetlist_Focus - ITEM_TEST]);
}

/* 0x0223C520 taskPushCount: the answers that were touched go out again */
void taskPushCount(Ov03Task *task, void *arg)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (MemSsl->lit[i] != 0) {
            MemSsl->lit[i]--;
            if (MemSsl->lit[i] == 0) {
                drawWindow();
            }
        }
    }
}

/* 0x0223C460 pushButtonYesNo: lights up the answer at the cursor, and the other one of its row no longer */
void pushButtonYesNo(void)
{
    u8 items[4] = { ITEM_AUTO_ADDRESS_YES, ITEM_AUTO_ADDRESS_NO, ITEM_AUTO_DNS_YES, ITEM_AUTO_DNS_NO };
    s32 i;

    for (i = 0; i < 4; i++) {
        if (scenesetlist_Focus == items[i]) {
            MemSsl->lit[i] = 20;
            if (i & 1) {
                MemSsl->lit[i - 1] = 0;
                return;
            }
            MemSsl->lit[i + 1] = 0;
            return;
        }
    }
}

/* 0x0223C3C0 isCorrect: there is an SSID, and the addresses that DHCP does not give can be used */
BOOL scenesetlist_isCorrect(void)
{
    Ov03SettingsEdit *edit = DWCi_SETTIGNlGet();

    if (OV03_CONNECTION(edit)->ssid[0] == '\0') {
        return FALSE;
    }
    if (!edit->autoDns && !DWC_BACKUPlCheckAddress(OV03_CONNECTION(edit)->dns[0]) && !DWC_BACKUPlCheckAddress(OV03_CONNECTION(edit)->dns[1])) {
        return FALSE;
    }
    if (!edit->autoAddress) {
        if (!DWC_BACKUPlCheckAddress(OV03_CONNECTION(edit)->ip)) {
            return FALSE;
        }
        if (!DWC_BACKUPlCheckAddress(OV03_CONNECTION(edit)->gateway)) {
            return FALSE;
        }
        if (!DWC_BACKUPlCheckIp(OV03_CONNECTION(edit)->ip, edit->netmask)) {
            return FALSE;
        }
    }
    return TRUE;
}

/* 0x0223C374 procError */
void scenesetlist_procError(void)
{
    if (DWCi_WINlGet() == 0) {
        DWCi_SNDlPlay(6);
        DWCi_WINlEnd();
        DWCi_SCREENlSetPalette(MemSsl->palettes[0]);
        DWCi_ChangeScene(scenesetlist_procError1);
    }
}

/* 0x0223C348 procError1 */
void scenesetlist_procError1(void)
{
    if (!DWCi_WINlIsInit()) {
        DWCi_ChangeScene(scenesetlist_procScene);
    }
}

/* 0x0223C338 DWCi_SetListReturn */
void DWCi_SetListReturn(s32 from)
{
    RetScene = from;
}

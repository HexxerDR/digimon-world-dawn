/* sceneSetApList.c (ov03, 0x02238A58): the list of the access points that the scan found, on the Wi-Fi setup screen (scenesetaplist.c of Nintendo's DWC
 * utility): four rows with SSID, security and signal, a scroll bar, and a button above the list. Our own C, but for three functions:
 * Public code: pokebw2, lib/dwcutilui/src/scenesetaplist.c for 0x0223934C, 0x02239A10 and 0x02239FBC, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

#define ROWS 4 /* a fifth one is seen in part while the list scrolls */
#define ROW_HEIGHT 28
#define CURSOR_BUTTON 4

typedef struct {
    Ov03ApEntry *entries;
    void *backScreen; /* behind the rows */
    void *palette; /* its row 2 lights up the button */
    Ov03Text *text;
    Ov03Oam *securityOams[ROWS + 1]; /* 0x10: the icons of each row */
    Ov03Oam *signalOams[ROWS + 1]; /* 0x24 */
    Ov03Task *scrollTask; /* 0x38: scrolls by a row, 0 = the list rests */
    Ov03Task *vblankTask;
    u16 scrollMax; /* 0x40 */
    u16 securityChars[3]; /* 0x42: the characters of the icons */
    u16 signalChars[4]; /* 0x48 */
    s8 touched; /* 0x50: the row that the pen went down on, or -1 */
    u8 count; /* 0x51 */
    u8 chosen; /* 0x52 */
    u8 barLength; /* 0x53: the way of the scroll bar's handle */
    u8 confirmed; /* 0x54 */
    u8 dragDelay; /* 0x55 */
    u8 moved; /* 0x56: the backgrounds have to follow */
    u8 dragging; /* 0x57 */
    u8 barAtEnd; /* 0x58: the end of the list was heard, for the scroll bar's arrows */
    u8 atEnd; /* 0x59: for the buttons */
} Ov03ApScene;

/* the cells of the icons, by security and by signal */
/* 0x0224FCE0 */
const u8 CELL_WEP[3] = { 0x2e, 0x2d, 0x33 };
/* 0x0224FCE4 */
const u8 CELL_LV[4] = { 0x18, 0x17, 0x16, 0x15 };
/* where the cursor goes, and where the rows and the button are touched (the public version has these two the other way round; tables
 * of equal size stand in reverse order of definition, and the ROM has the cursor's last) */
/* 0x0224FD44 */
const Ov03Rect scenesetaplist_R_FOCUS[ROWS + 1] = {
    { 4, 46, 219, 63 }, { 4, 74, 219, 91 }, { 4, 102, 219, 119 }, { 4, 130, 219, 147 }, { 130, 24, 240, 44 },
};
/* 0x0224FD1C */
const Ov03Rect scenesetaplist_R_TOUCH[ROWS + 1] = {
    { 7, 50, 208, 76 }, { 7, 78, 208, 104 }, { 7, 106, 208, 132 }, { 7, 134, 208, 160 }, { 133, 27, 253, 44 },
};

/* 0x02253AD4 */
Ov03ApScene *MemSsal;
/* 0x02253AD0 */
u16 scenesetaplist_Pos; /* the scroll of the list, in pixels */
/* 0x02253ACC */
u8 scenesetaplist_Focus; /* the cursor: a row on the screen, or the button */

void scenesetaplist_procError1(void);
void scenesetaplist_procError(void);
void scenesetaplist_dispPushButton(void);
void scrollDown(void);
void scrollUp(void);
void scenesetaplist_moveFocus(s32 direction);
void scenesetaplist_dispFocus(void);
void scenesetaplist_taskVBlank(Ov03Task *task, void *arg);
void scenesetaplist_taskDown(Ov03Task *task, void *arg);
void scenesetaplist_taskUp(Ov03Task *task, void *arg);
void scenesetaplist_setOffset(void);
void drapApObj(s32 index, s32 row);
void drawAp(s32 index, s32 row);
void drawApInfo(void);
void scenesetaplist_endScene2(void);
void scenesetaplist_endScene1(void);
void scenesetaplist_endScene(void);
void scenesetaplist_button(void);
void scenesetaplist_draw(void);
void scenesetaplist_input(void);
void scenesetaplist_procScene(void);
void scenesetaplist_procInit2(void);
void scenesetaplist_procInit1(void);
void scenesetaplist_procInit(void);
void getCharName(void);
void initScrollBar(void);
void scenesetaplist_initGraphics(void);

/* The SDK's inline functions G2_SetBG0Offset, G2_SetBG2Offset (nitro/gx/g2.h) and G2_SetOBJCharName (nitro/gx/g2_oam.h) */
static inline void SetBg0Offset(s32 x, s32 y)
{
    reg_G2_BG0OFS = (u32)((x & 0x1ff) | ((y << 16) & 0x1ff0000));
}

static inline void SetBg2Offset(s32 x, s32 y)
{
    reg_G2_BG2OFS = (u32)((x & 0x1ff) | ((y << 16) & 0x1ff0000));
}

static inline void SetObjCharName(Ov03Oam *oam, s32 name)
{
    oam->attr2 = (u16)((oam->attr2 & ~0x3ff) | name);
}

/* 0x0223A11C DWCi_SceneSetApList */
void DWCi_SceneSetApList(void)
{
    s32 again;

    MemSsal = DWCi_HEAPlAllocEx(sizeof(Ov03ApScene), 4);
    DWCi_GetParam2_(&again, 0);
    if (again == 0) {
        scenesetaplist_Focus = 0;
        scenesetaplist_Pos = 0;
    }
    MemSsal->count = DWCi_SEARCHlGetApInfo(&MemSsal->entries);
    scenesetaplist_initGraphics();
    DWCi_HLlLoadSet();
    DWCi_COMMENTlDispEx(0x34, -1, 0);
    DWCi_CMNlStep(2);
    initScrollBar();
    getCharName();
    MemSsal->text = DWCi_FNTlFormBgEx(0, 0);
    MemSsal->vblankTask = DWCi_TSKlForm(1, scenesetaplist_taskVBlank, 0, 0x6e);
    drawApInfo();
    scenesetaplist_dispFocus();
    DWCi_ChangeScene(scenesetaplist_procInit);
}

/* 0x02239FBC initGraphics (public code) */
void scenesetaplist_initGraphics(void)
{
    char backPath[] = "char/xb4ApListBack.nsc.l";
    char palettePath[] = "char/ybBgStep31.ncl.l";

    DWCi_CMNlLoadResource("char/jb4ApList.nsc.l", GX_LoadBG3Scr);
    MemSsal->backScreen = DWCi_ARClReadEx(DWCi_Char(backPath), 0, 4);
    DWCi_SCREENlInit(MemSsal->backScreen);
    DWCi_SCREENlRenew();
    MemSsal->palette = DWCi_ARClReadEx(DWCi_Char(palettePath), 0, 4);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 2;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 2;
}

/* 0x02239F10 initScrollBar: two sizes of handle, none for up to four access points */
void initScrollBar(void)
{
    s32 position = 0;
    s32 kind;

    MemSsal->scrollMax = (MemSsal->count - ROWS) * ROW_HEIGHT;
    if (MemSsal->count <= ROWS) {
        kind = 0;
        MemSsal->barLength = 0;
    } else if (MemSsal->count <= ROWS * 2) {
        kind = 1;
        MemSsal->barLength = 0x1f;
    } else {
        kind = 2;
        MemSsal->barLength = 0x37;
    }
    if (kind != 0) {
        position = FX_DivS32(scenesetaplist_Pos * MemSsal->barLength, MemSsal->scrollMax);
    }
    DWCi_SBlInit(kind, 0x55, 0xec, 0x3f, position);
}

/* 0x02239D8C getCharName: makes the icons and notes the characters of their cells */
void getCharName(void)
{
    s32 rows = MemSsal->count;
    s32 i;
    const u8 *securityCell;
    const u8 *signalCell;
    u32 kind;
    u32 level;

    if (rows > ROWS + 1) {
        rows = ROWS + 1;
    }
    for (i = 0; i < rows; i++) {
        MemSsal->securityOams[i] = DWCi_CEINlSetExObj(0, CELL_WEP[0]);
        MemSsal->signalOams[i] = DWCi_CEINlSetExObj(0, CELL_LV[0]);
    }
    securityCell = CELL_WEP;
    for (kind = 0; kind < 3; kind++) {
        DWCi_CEINlSet(0, *securityCell, MemSsal->securityOams[0]);
        MemSsal->securityChars[kind] = MemSsal->securityOams[0]->attr2 & 0x3ff;
        securityCell++;
    }
    signalCell = CELL_LV;
    for (level = 0; level < 4; level++) {
        DWCi_CEINlSet(0, *signalCell, MemSsal->signalOams[0]);
        MemSsal->signalChars[level] = MemSsal->signalOams[0]->attr2 & 0x3ff;
        signalCell++;
    }
    for (i = 0; i < rows; i++) {
        Ov03SetObjPriority(MemSsal->securityOams[i], 3);
        Ov03SetObjPriority(MemSsal->signalOams[i], 3);
    }
}

/* 0x02239D30 procInit */
void scenesetaplist_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x1d, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x1d);
    DWCi_ChangeScene(scenesetaplist_procInit1);
}

/* 0x02239CE4 procInit1 */
void scenesetaplist_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(0);
        DWCi_ChangeScene(scenesetaplist_procInit2);
    }
}

/* 0x02239CB0 procInit2: waits for the buttons at the bottom */
void scenesetaplist_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(scenesetaplist_procScene);
    }
}

/* 0x02239C94 procScene */
void scenesetaplist_procScene(void)
{
    scenesetaplist_input();
    scenesetaplist_draw();
    scenesetaplist_button();
}

/* 0x02239A10 input (public code) */
void scenesetaplist_input(void)
{
    s32 i;

    if (MemSsal->scrollTask != 0 || MemSsal->dragging) {
        return;
    }
    if (DWCi_TPlCheckTrigger(&DWCi_R_SCR)) {
        MemSsal->touched = -1;
        for (i = 0; i < sizeof(scenesetaplist_R_TOUCH) / sizeof(scenesetaplist_R_TOUCH[0]); i++) {
            if (DWCi_TPlCheckTrigger(&scenesetaplist_R_TOUCH[i])) {
                if (i < ROWS) {
                    MemSsal->touched = i;
                    break;
                }
                DWCi_BTNlSet(1);
                scenesetaplist_Focus = i;
                scenesetaplist_dispFocus();
                return;
            }
        }
    }
    if (DWCi_TPlCheckRelease(&DWCi_R_SCR)) {
        for (i = 0; i < ROWS; i++) {
            if (DWCi_TPlCheckRelease(&scenesetaplist_R_TOUCH[i])) {
                if (MemSsal->touched != i) {
                    break;
                }
                if (i >= MemSsal->count) {
                    DWCi_SNDlPlay(9);
                    break;
                }
                DWCi_BTNlSet(1);
                scenesetaplist_Focus = i;
                scenesetaplist_dispFocus();
                return;
            }
        }
    }
    if (DWCi_IPTlCheckTrigger(1)) {
        DWCi_BTNlSet(1);
        DWCi_SBlDisable();
    } else if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
    } else if (DWCi_IPTlCheckRepeat(0x200)) {
        scrollDown();
    } else if (DWCi_IPTlCheckRelease(0x200)) {
        MemSsal->atEnd = FALSE;
    } else if (DWCi_IPTlCheckRepeat(0x100)) {
        scrollUp();
    } else if (DWCi_IPTlCheckRelease(0x100)) {
        MemSsal->atEnd = FALSE;
    } else if (DWCi_IPTlCheckRepeat(0x40)) {
        scenesetaplist_moveFocus(1);
    } else if (DWCi_IPTlCheckRelease(0x40)) {
        MemSsal->atEnd = FALSE;
    } else if (DWCi_IPTlCheckRepeat(0x80)) {
        scenesetaplist_moveFocus(3);
    } else if (DWCi_IPTlCheckRelease(0x80)) {
        MemSsal->atEnd = FALSE;
    }
}

/* 0x02239750 draw: the scroll bar */
void scenesetaplist_draw(void)
{
    s32 offset;

    if (MemSsal->scrollTask != 0) {
        return;
    }
    if (MemSsal->dragDelay != 0) {
        MemSsal->dragDelay--;
    }
    switch (DWCi_SBlGetState()) {
    case OV03_SCROLL_GRAB:
        MemSsal->dragging = TRUE;
        DWCi_BTNlDisable();
        break;
    case OV03_SCROLL_DRAG:
        if (MemSsal->dragDelay == 0) {
            DWCi_FOCUSlDelete();
            scenesetaplist_Pos = FX_DivS32(DWCi_SBlGet() * MemSsal->scrollMax, MemSsal->barLength);
            drawApInfo();
            MemSsal->dragDelay = 4;
        }
        break;
    case OV03_SCROLL_RELEASE:
        MemSsal->dragging = FALSE;
        DWCi_BTNlEnable();
        scenesetaplist_Pos = FX_DivS32(DWCi_SBlGet() * MemSsal->scrollMax, MemSsal->barLength);
        DWCi_SNDlPlay(0x13);
        drawApInfo();
        offset = FX_ModS32(scenesetaplist_Pos, ROW_HEIGHT);
        if (offset == 0) {
            scenesetaplist_dispFocus();
        } else if (offset < ROW_HEIGHT / 2) {
            MemSsal->scrollTask = DWCi_TSKlForm(0, scenesetaplist_taskUp, 0, 0x78);
        } else {
            MemSsal->scrollTask = DWCi_TSKlForm(0, scenesetaplist_taskDown, 0, 0x78);
        }
        break;
    case OV03_SCROLL_UP:
        if (scenesetaplist_Pos == 0) {
            if (!MemSsal->barAtEnd) {
                DWCi_SNDlPlay(9);
                MemSsal->barAtEnd = TRUE;
            }
        } else {
            DWCi_SNDlPlay(0x13);
            MemSsal->scrollTask = DWCi_TSKlForm(0, scenesetaplist_taskUp, 0, 0x78);
        }
        break;
    case OV03_SCROLL_DOWN:
        if (MemSsal->count <= ROWS || scenesetaplist_Pos == MemSsal->scrollMax) {
            if (!MemSsal->barAtEnd) {
                DWCi_SNDlPlay(9);
                MemSsal->barAtEnd = TRUE;
            }
        } else {
            DWCi_SNDlPlay(0x13);
            MemSsal->scrollTask = DWCi_TSKlForm(0, scenesetaplist_taskDown, 0, 0x78);
        }
        break;
    case OV03_SCROLL_UP_END:
    case OV03_SCROLL_DOWN_END:
        MemSsal->barAtEnd = FALSE;
        break;
    }
}

/* 0x02239614 button: 0 = back, 1 = the row or the button above the list */
void scenesetaplist_button(void)
{
    s32 index;

    if (MemSsal->scrollTask != 0 || MemSsal->dragging) {
        return;
    }
    switch (DWCi_BTNlGet()) {
    case 0:
        DWCi_SNDlPlay(7);
        break;
    case 1:
        if (scenesetaplist_Focus == CURSOR_BUTTON) {
            MemSsal->confirmed = TRUE;
            DWCi_SNDlPlay(6);
            scenesetaplist_dispPushButton();
        } else {
            index = scenesetaplist_Focus + FX_DivS32(scenesetaplist_Pos, ROW_HEIGHT);
            if (MemSsal->entries[index].security == OV03_AP_WPA) {
                DWCi_SNDlPlay(9);
                DWCi_SBlDisable();
                DWCi_BTNlDisable();
                DWCi_WINlInitEx(0xe, 1, 1, -1, 0);
                DWCi_ChangeScene(scenesetaplist_procError);
                return;
            }
            MemSsal->confirmed = TRUE;
            MemSsal->chosen = index;
            DWCi_SNDlPlay(6);
        }
        break;
    default:
        return;
    }
    DWCi_ChangeScene(scenesetaplist_endScene);
}

/* 0x022395EC endScene */
void scenesetaplist_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(scenesetaplist_endScene1);
}

/* 0x02239570 endScene1 */
void scenesetaplist_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        if (MemSsal->confirmed) {
            DWCi_BTNlEnd();
        } else {
            DWCi_BTNlDisable();
        }
        DWCi_EFFlFade(3, 1, 1, 8);
        DWCi_EFFlFade(3, 0, 0x1d, 8);
        DWCi_ChangeScene(scenesetaplist_endScene2);
    }
}

/* 0x0223934C endScene2: back, to a new scan, to the key of the access point or to the connection test (public code) */
void scenesetaplist_endScene2(void)
{
    s32 i;

    if (DWCi_EFFlCheck(1) != 0 || DWCi_EFFlCheck(0) != 0 || !DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_TSKlDeleteEx(1, MemSsal->vblankTask);
    for (i = 0; i < ROWS + 1; i++) {
        if (MemSsal->securityOams[i] != 0) {
            DWCi_OBJlDelete(MemSsal->securityOams[i]);
        }
        if (MemSsal->signalOams[i] != 0) {
            DWCi_OBJlDelete(MemSsal->signalOams[i]);
        }
    }
    DWCi_FNTlDeleteBg(MemSsal->text);
    DWCi_SBlEnd();
    DWCi_FOCUSlDelete();
    DWCi_COMMENTlDelete();
    DWCi_SCREENlEnd();
    DWCi_ARClRelease(MemSsal->backScreen);
    DWCi_ARClRelease(MemSsal->palette);
    DWCi_GXlInvisible(1, 1);
    DWCi_GXlInvisible(0, 0x1d);
    SetBg0Offset(0, 0);
    SetBg2Offset(0, 0);
    if (!MemSsal->confirmed) {
        DWCi_SEARCHlEnd();
        DWCi_SETTINGlSetSetting(DWCi_SETTIGNlGet()->index);
        DWCi_SetParam_(2, 0);
        DWCi_ChangeScene(DWCi_SceneSetSelectWay);
    } else if (scenesetaplist_Focus == CURSOR_BUTTON) {
        DWCi_SEARCHlEnd();
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneSetSearch);
    } else {
        DWCi_SETTINGlSetSsid(MemSsal->entries[MemSsal->chosen].ssid);
        DWCi_SetParam_(0, 0);
        if (MemSsal->entries[MemSsal->chosen].security != OV03_AP_OPEN) {
            DWCi_SetParam_(0, 1);
            DWCi_SetParam2_(1, 1);
            DWCi_ChangeScene(DWCi_SceneSetEdit32);
        } else {
            DWCi_SetParam_(0, 1);
            DWCi_SetParam2_(0, 1);
            DWCi_ChangeScene(DWCi_SceneSetTestConfirm);
        }
    }
    DWCi_HEAPlFree_(&MemSsal);
}

/* 0x02239298 drawApInfo: the rows on the screen */
void drawApInfo(void)
{
    s32 top = FX_DivS32(scenesetaplist_Pos, ROW_HEIGHT);
    s32 rows = MemSsal->count;
    s32 index;
    s32 row;

    DWCi_FNTlClear(MemSsal->text, 0);
    if (rows > ROWS + 1) {
        rows = ROWS + 1;
    }
    index = top;
    for (row = 0; row < rows; row++) {
        drawAp(index, row);
        index++;
    }
    index = top;
    for (row = 0; row < rows; row++) {
        drapApObj(index, row);
        index++;
    }
    DWCi_FNTlRenewBg(MemSsal->text);
    scenesetaplist_setOffset();
}

/* 0x02239120 drawAp: the SSID, on two lines when it is longer than 16 characters */
void drawAp(s32 index, s32 row)
{
    s32 length = DWCi_STRlNLen(MemSsal->entries[index].ssid, sizeof(MemSsal->entries[index].ssid));
    s32 y = row * ROW_HEIGHT;
    u16 line[17];
    s32 count;
    s32 i;

    if (index >= MemSsal->count) {
        return;
    }
    if (length <= 16) {
        y += 6;
    }
    MI_CpuFill8(line, 0, sizeof(line));
    count = length <= 16 ? length : 16;
    for (i = 0; i < count; i++) {
        line[i] = MemSsal->entries[index].ssid[i];
    }
    DWCi_FNTlDrawStringEx(MemSsal->text, 10, y, 2, 10, line, 1);
    if (length > 16) {
        MI_CpuFill8(line, 0, sizeof(line));
        count = length - 16;
        for (i = 0; i < count; i++) {
            line[i] = MemSsal->entries[index].ssid[16 + i];
        }
        y += 12;
        DWCi_FNTlDrawStringEx(MemSsal->text, 10, y, 2, 10, line, 1);
    }
}

/* 0x02239094 drapApObj: the icons of a row */
void drapApObj(s32 index, s32 row)
{
    if (index >= MemSsal->count) {
        return;
    }
    SetObjCharName(MemSsal->securityOams[row], MemSsal->securityChars[MemSsal->entries[index].security]);
    SetObjCharName(MemSsal->signalOams[row], MemSsal->signalChars[MemSsal->entries[index].linkLevel]);
}

/* 0x02238FD4 setOffset: moves the icons to their rows; the backgrounds follow in the next VBlank */
void scenesetaplist_setOffset(void)
{
    s32 y = 0x36 - FX_ModS32(scenesetaplist_Pos, ROW_HEIGHT);
    s32 rows = MemSsal->count;
    s32 row;

    if (rows > ROWS + 1) {
        rows = ROWS + 1;
    }
    for (row = 0; row < rows; row++) {
        Ov03SetObjPosition(MemSsal->securityOams[row], 0xb3, y - 2);
        Ov03SetObjPosition(MemSsal->signalOams[row], 0xd2, y + 1);
        y += ROW_HEIGHT;
    }
    MemSsal->moved = TRUE;
}

/* 0x02238EF8 taskUp: four pixels a frame, until the list rests on a row */
void scenesetaplist_taskUp(Ov03Task *task, void *arg)
{
    s32 offset;

    DWCi_SBlDisable();
    DWCi_FOCUSlDelete();
    if (scenesetaplist_Pos > 4) {
        scenesetaplist_Pos -= 4;
    } else {
        scenesetaplist_Pos = 0;
    }
    offset = FX_ModS32(scenesetaplist_Pos, ROW_HEIGHT);
    if (offset == ROW_HEIGHT - 4) {
        drawApInfo();
        return;
    }
    if (offset > ROW_HEIGHT - 4) {
        scenesetaplist_Pos += ROW_HEIGHT - offset;
        offset = 0;
    }
    scenesetaplist_setOffset();
    if (offset == 0) {
        DWCi_SBlSet(FX_DivS32(scenesetaplist_Pos * MemSsal->barLength, MemSsal->scrollMax));
        DWCi_SBlEnable();
        scenesetaplist_dispFocus();
        MemSsal->scrollTask = 0;
        DWCi_TSKlDelete(0, task);
    }
}

/* 0x02238E58 taskDown */
void scenesetaplist_taskDown(Ov03Task *task, void *arg)
{
    s32 offset;

    DWCi_SBlDisable();
    DWCi_FOCUSlDelete();
    scenesetaplist_Pos += 4;
    offset = FX_ModS32(scenesetaplist_Pos, ROW_HEIGHT);
    if (offset >= 4) {
        scenesetaplist_setOffset();
        return;
    }
    scenesetaplist_Pos -= offset;
    drawApInfo();
    DWCi_SBlSet(FX_DivS32(scenesetaplist_Pos * MemSsal->barLength, MemSsal->scrollMax));
    DWCi_SBlEnable();
    scenesetaplist_dispFocus();
    MemSsal->scrollTask = 0;
    DWCi_TSKlDelete(0, task);
}

/* 0x02238DE0 taskVBlank */
void scenesetaplist_taskVBlank(Ov03Task *task, void *arg)
{
    s32 y;

    if (MemSsal->moved) {
        y = FX_ModS32(scenesetaplist_Pos, ROW_HEIGHT) - 0x32;
        SetBg0Offset(0, y);
        SetBg2Offset(0, y);
        MemSsal->moved = FALSE;
    }
}

/* 0x02238D8C dispFocus */
void scenesetaplist_dispFocus(void)
{
    u32 cursor = scenesetaplist_Focus;
    s32 pair = cursor < ROWS ? 2 : 3;

    DWCi_FOCUSlDisp(pair, scenesetaplist_R_FOCUS[cursor].left, scenesetaplist_R_FOCUS[cursor].right, scenesetaplist_R_FOCUS[cursor].top);
}

/* 0x02238C28 moveFocus: 1 = up, 3 = down; scrolls the list at its ends */
void scenesetaplist_moveFocus(s32 direction)
{
    BOOL moved = TRUE;

    switch (scenesetaplist_Focus) {
    case 0:
        if (direction == 1) {
            if (scenesetaplist_Pos == 0) {
                scenesetaplist_Focus = CURSOR_BUTTON;
            } else {
                DWCi_SNDlPlay(0x13);
                MemSsal->scrollTask = DWCi_TSKlForm(0, scenesetaplist_taskUp, 0, 0x78);
                return;
            }
        } else if (MemSsal->count > 1) {
            scenesetaplist_Focus++;
        } else {
            moved = FALSE;
        }
        break;
    case 1:
    case 2:
        if (direction == 1) {
            scenesetaplist_Focus--;
        } else if (MemSsal->count > scenesetaplist_Focus + 1) {
            scenesetaplist_Focus++;
        } else {
            moved = FALSE;
        }
        break;
    case 3:
        if (direction == 1) {
            scenesetaplist_Focus--;
        } else {
            scrollDown();
            return;
        }
        break;
    case CURSOR_BUTTON:
        if (direction == 1) {
            moved = FALSE;
        } else {
            scenesetaplist_Pos = 0;
            scenesetaplist_Focus = 0;
            drawApInfo();
            DWCi_SBlSet(0);
        }
        break;
    }
    if (!moved) {
        if (!MemSsal->atEnd) {
            DWCi_SNDlPlay(9);
            MemSsal->atEnd = TRUE;
        }
    } else {
        DWCi_SNDlPlay(8);
        scenesetaplist_dispFocus();
    }
}

/* 0x02238B9C scrollUp */
void scrollUp(void)
{
    if (scenesetaplist_Pos == 0) {
        if (!MemSsal->atEnd) {
            DWCi_SNDlPlay(9);
            MemSsal->atEnd = TRUE;
        }
    } else {
        DWCi_SNDlPlay(0x13);
        MemSsal->scrollTask = DWCi_TSKlForm(0, scenesetaplist_taskUp, 0, 0x78);
    }
}

/* 0x02238B00 scrollDown */
void scrollDown(void)
{
    if (scenesetaplist_Pos == MemSsal->scrollMax || MemSsal->count <= ROWS) {
        if (!MemSsal->atEnd) {
            DWCi_SNDlPlay(9);
            MemSsal->atEnd = TRUE;
        }
    } else {
        DWCi_SNDlPlay(0x13);
        MemSsal->scrollTask = DWCi_TSKlForm(0, scenesetaplist_taskDown, 0, 0x78);
    }
}

/* 0x02238AC4 dispPushButton: lights up the button */
void scenesetaplist_dispPushButton(void)
{
    u8 rows[] = { 2 };

    DWCi_SCREENlCopyPalette(MemSsal->palette, rows[0], rows[0]);
}

/* 0x02238A8C procError */
void scenesetaplist_procError(void)
{
    if (DWCi_WINlGet() == 0) {
        DWCi_SNDlPlay(6);
        DWCi_WINlEnd();
        DWCi_ChangeScene(scenesetaplist_procError1);
    }
}

/* 0x02238A58 procError1 */
void scenesetaplist_procError1(void)
{
    if (!DWCi_WINlIsInit()) {
        DWCi_BTNlEnable();
        DWCi_SBlEnable();
        DWCi_ChangeScene(scenesetaplist_procScene);
    }
}

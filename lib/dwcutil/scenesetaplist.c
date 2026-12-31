/* ov03_02238a58: the list of the access points that the scan found, on the Wi-Fi setup screen (scenesetaplist.c of Nintendo's DWC
 * utility): four rows with SSID, security and signal, a scroll bar, and a button above the list. Our own C, but for three functions:
 * Public code: pokebw2, lib/dwcutilui/src/scenesetaplist.c for 0x0223934C, 0x02239A10 and 0x02239FBC, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_f.h"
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
const u8 data_0224FCE0[3] = { 0x2e, 0x2d, 0x33 };
const u8 data_0224FCE4[4] = { 0x18, 0x17, 0x16, 0x15 };
/* where the cursor goes, and where the rows and the button are touched (the public version has these two the other way round; tables
 * of equal size stand in reverse order of definition, and the ROM has the cursor's last) */
const Ov03Rect data_0224FD44[ROWS + 1] = {
    { 4, 46, 219, 63 }, { 4, 74, 219, 91 }, { 4, 102, 219, 119 }, { 4, 130, 219, 147 }, { 130, 24, 240, 44 },
};
const Ov03Rect data_0224FD1C[ROWS + 1] = {
    { 7, 50, 208, 76 }, { 7, 78, 208, 104 }, { 7, 106, 208, 132 }, { 7, 134, 208, 160 }, { 133, 27, 253, 44 },
};

Ov03ApScene *data_02253AD4;
u16 data_02253AD0; /* the scroll of the list, in pixels */
u8 data_02253ACC; /* the cursor: a row on the screen, or the button */

void func_ov03_02238A58(void);
void func_ov03_02238A8C(void);
void func_ov03_02238AC4(void);
void func_ov03_02238B00(void);
void func_ov03_02238B9C(void);
void func_ov03_02238C28(s32 direction);
void func_ov03_02238D8C(void);
void func_ov03_02238DE0(Ov03Task *task, void *arg);
void func_ov03_02238E58(Ov03Task *task, void *arg);
void func_ov03_02238EF8(Ov03Task *task, void *arg);
void func_ov03_02238FD4(void);
void func_ov03_02239094(s32 index, s32 row);
void func_ov03_02239120(s32 index, s32 row);
void func_ov03_02239298(void);
void func_ov03_0223934C(void);
void func_ov03_02239570(void);
void func_ov03_022395EC(void);
void func_ov03_02239614(void);
void func_ov03_02239750(void);
void func_ov03_02239A10(void);
void func_ov03_02239C94(void);
void func_ov03_02239CB0(void);
void func_ov03_02239CE4(void);
void func_ov03_02239D30(void);
void func_ov03_02239D8C(void);
void func_ov03_02239F10(void);
void func_ov03_02239FBC(void);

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
void func_ov03_0223A11C(void)
{
    s32 again;

    data_02253AD4 = func_ov03_0224BB24(sizeof(Ov03ApScene), 4);
    func_ov03_02233A88(&again, 0);
    if (again == 0) {
        data_02253ACC = 0;
        data_02253AD0 = 0;
    }
    data_02253AD4->count = func_ov03_02243E80(&data_02253AD4->entries);
    func_ov03_02239FBC();
    func_ov03_0222FFF0();
    func_ov03_0222F9DC(0x34, -1, 0);
    func_ov03_0222FC68(2);
    func_ov03_02239F10();
    func_ov03_02239D8C();
    data_02253AD4->text = func_ov03_0224B334(0, 0);
    data_02253AD4->vblankTask = func_ov03_0224CD08(1, func_ov03_02238DE0, 0, 0x6e);
    func_ov03_02239298();
    func_ov03_02238D8C();
    func_ov03_02233B00(func_ov03_02239D30);
}

/* 0x02239FBC initGraphics (public code) */
void func_ov03_02239FBC(void)
{
    char backPath[] = "char/xb4ApListBack.nsc.l";
    char palettePath[] = "char/ybBgStep31.ncl.l";

    func_ov03_0222FCB8("char/jb4ApList.nsc.l", sub_020031c4);
    data_02253AD4->backScreen = func_ov03_02249F1C(func_ov03_0222FD00(backPath), 0, 4);
    func_ov03_0224345C(data_02253AD4->backScreen);
    func_ov03_02243414();
    data_02253AD4->palette = func_ov03_02249F1C(func_ov03_0222FD00(palettePath), 0, 4);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 2;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & ~3) | 2;
}

/* 0x02239F10 initScrollBar: two sizes of handle, none for up to four access points */
void func_ov03_02239F10(void)
{
    s32 position = 0;
    s32 kind;

    data_02253AD4->scrollMax = (data_02253AD4->count - ROWS) * ROW_HEIGHT;
    if (data_02253AD4->count <= ROWS) {
        kind = 0;
        data_02253AD4->barLength = 0;
    } else if (data_02253AD4->count <= ROWS * 2) {
        kind = 1;
        data_02253AD4->barLength = 0x1f;
    } else {
        kind = 2;
        data_02253AD4->barLength = 0x37;
    }
    if (kind != 0) {
        position = sub_02000d98(data_02253AD0 * data_02253AD4->barLength, data_02253AD4->scrollMax);
    }
    func_ov03_02243AFC(kind, 0x55, 0xec, 0x3f, position);
}

/* 0x02239D8C getCharName: makes the icons and notes the characters of their cells */
void func_ov03_02239D8C(void)
{
    s32 rows = data_02253AD4->count;
    s32 i;
    const u8 *securityCell;
    const u8 *signalCell;
    u32 kind;
    u32 level;

    if (rows > ROWS + 1) {
        rows = ROWS + 1;
    }
    for (i = 0; i < rows; i++) {
        data_02253AD4->securityOams[i] = func_ov03_0224A998(0, data_0224FCE0[0]);
        data_02253AD4->signalOams[i] = func_ov03_0224A998(0, data_0224FCE4[0]);
    }
    securityCell = data_0224FCE0;
    for (kind = 0; kind < 3; kind++) {
        func_ov03_0224A9D0(0, *securityCell, data_02253AD4->securityOams[0]);
        data_02253AD4->securityChars[kind] = data_02253AD4->securityOams[0]->attr2 & 0x3ff;
        securityCell++;
    }
    signalCell = data_0224FCE4;
    for (level = 0; level < 4; level++) {
        func_ov03_0224A9D0(0, *signalCell, data_02253AD4->signalOams[0]);
        data_02253AD4->signalChars[level] = data_02253AD4->signalOams[0]->attr2 & 0x3ff;
        signalCell++;
    }
    for (i = 0; i < rows; i++) {
        Ov03SetObjPriority(data_02253AD4->securityOams[i], 3);
        Ov03SetObjPriority(data_02253AD4->signalOams[i], 3);
    }
}

/* 0x02239D30 procInit */
void func_ov03_02239D30(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x1d, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x1d);
    func_ov03_02233B00(func_ov03_02239CE4);
}

/* 0x02239CE4 procInit1 */
void func_ov03_02239CE4(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(0);
        func_ov03_02233B00(func_ov03_02239CB0);
    }
}

/* 0x02239CB0 procInit2: waits for the buttons at the bottom */
void func_ov03_02239CB0(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_02239C94);
    }
}

/* 0x02239C94 procScene */
void func_ov03_02239C94(void)
{
    func_ov03_02239A10();
    func_ov03_02239750();
    func_ov03_02239614();
}

/* 0x02239A10 input (public code) */
void func_ov03_02239A10(void)
{
    s32 i;

    if (data_02253AD4->scrollTask != 0 || data_02253AD4->dragging) {
        return;
    }
    if (func_ov03_0224BDF8(&data_0225027C)) {
        data_02253AD4->touched = -1;
        for (i = 0; i < sizeof(data_0224FD1C) / sizeof(data_0224FD1C[0]); i++) {
            if (func_ov03_0224BDF8(&data_0224FD1C[i])) {
                if (i < ROWS) {
                    data_02253AD4->touched = i;
                    break;
                }
                func_ov03_0222F838(1);
                data_02253ACC = i;
                func_ov03_02238D8C();
                return;
            }
        }
    }
    if (func_ov03_0224BD20(&data_0225027C)) {
        for (i = 0; i < ROWS; i++) {
            if (func_ov03_0224BD20(&data_0224FD1C[i])) {
                if (data_02253AD4->touched != i) {
                    break;
                }
                if (i >= data_02253AD4->count) {
                    func_ov03_02244D90(9);
                    break;
                }
                func_ov03_0222F838(1);
                data_02253ACC = i;
                func_ov03_02238D8C();
                return;
            }
        }
    }
    if (func_ov03_0224BF18(1)) {
        func_ov03_0222F838(1);
        func_ov03_02243A58();
    } else if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
    } else if (func_ov03_0224BEF4(0x200)) {
        func_ov03_02238B00();
    } else if (func_ov03_0224BED0(0x200)) {
        data_02253AD4->atEnd = FALSE;
    } else if (func_ov03_0224BEF4(0x100)) {
        func_ov03_02238B9C();
    } else if (func_ov03_0224BED0(0x100)) {
        data_02253AD4->atEnd = FALSE;
    } else if (func_ov03_0224BEF4(0x40)) {
        func_ov03_02238C28(1);
    } else if (func_ov03_0224BED0(0x40)) {
        data_02253AD4->atEnd = FALSE;
    } else if (func_ov03_0224BEF4(0x80)) {
        func_ov03_02238C28(3);
    } else if (func_ov03_0224BED0(0x80)) {
        data_02253AD4->atEnd = FALSE;
    }
}

/* 0x02239750 draw: the scroll bar */
void func_ov03_02239750(void)
{
    s32 offset;

    if (data_02253AD4->scrollTask != 0) {
        return;
    }
    if (data_02253AD4->dragDelay != 0) {
        data_02253AD4->dragDelay--;
    }
    switch (func_ov03_02243A94()) {
    case OV03_SCROLL_GRAB:
        data_02253AD4->dragging = TRUE;
        func_ov03_0222F7C8();
        break;
    case OV03_SCROLL_DRAG:
        if (data_02253AD4->dragDelay == 0) {
            func_ov03_0222FD60();
            data_02253AD0 = sub_02000d98(func_ov03_02243AA8() * data_02253AD4->scrollMax, data_02253AD4->barLength);
            func_ov03_02239298();
            data_02253AD4->dragDelay = 4;
        }
        break;
    case OV03_SCROLL_RELEASE:
        data_02253AD4->dragging = FALSE;
        func_ov03_0222F7E0();
        data_02253AD0 = sub_02000d98(func_ov03_02243AA8() * data_02253AD4->scrollMax, data_02253AD4->barLength);
        func_ov03_02244D90(0x13);
        func_ov03_02239298();
        offset = sub_02000d40(data_02253AD0, ROW_HEIGHT);
        if (offset == 0) {
            func_ov03_02238D8C();
        } else if (offset < ROW_HEIGHT / 2) {
            data_02253AD4->scrollTask = func_ov03_0224CD08(0, func_ov03_02238EF8, 0, 0x78);
        } else {
            data_02253AD4->scrollTask = func_ov03_0224CD08(0, func_ov03_02238E58, 0, 0x78);
        }
        break;
    case OV03_SCROLL_UP:
        if (data_02253AD0 == 0) {
            if (!data_02253AD4->barAtEnd) {
                func_ov03_02244D90(9);
                data_02253AD4->barAtEnd = TRUE;
            }
        } else {
            func_ov03_02244D90(0x13);
            data_02253AD4->scrollTask = func_ov03_0224CD08(0, func_ov03_02238EF8, 0, 0x78);
        }
        break;
    case OV03_SCROLL_DOWN:
        if (data_02253AD4->count <= ROWS || data_02253AD0 == data_02253AD4->scrollMax) {
            if (!data_02253AD4->barAtEnd) {
                func_ov03_02244D90(9);
                data_02253AD4->barAtEnd = TRUE;
            }
        } else {
            func_ov03_02244D90(0x13);
            data_02253AD4->scrollTask = func_ov03_0224CD08(0, func_ov03_02238E58, 0, 0x78);
        }
        break;
    case OV03_SCROLL_UP_END:
    case OV03_SCROLL_DOWN_END:
        data_02253AD4->barAtEnd = FALSE;
        break;
    }
}

/* 0x02239614 button: 0 = back, 1 = the row or the button above the list */
void func_ov03_02239614(void)
{
    s32 index;

    if (data_02253AD4->scrollTask != 0 || data_02253AD4->dragging) {
        return;
    }
    switch (func_ov03_0222F858()) {
    case 0:
        func_ov03_02244D90(7);
        break;
    case 1:
        if (data_02253ACC == CURSOR_BUTTON) {
            data_02253AD4->confirmed = TRUE;
            func_ov03_02244D90(6);
            func_ov03_02238AC4();
        } else {
            index = data_02253ACC + sub_02000d98(data_02253AD0, ROW_HEIGHT);
            if (data_02253AD4->entries[index].security == OV03_AP_WPA) {
                func_ov03_02244D90(9);
                func_ov03_02243A58();
                func_ov03_0222F7C8();
                func_ov03_02246A40(0xe, 1, 1, -1, 0);
                func_ov03_02233B00(func_ov03_02238A8C);
                return;
            }
            data_02253AD4->confirmed = TRUE;
            data_02253AD4->chosen = index;
            func_ov03_02244D90(6);
        }
        break;
    default:
        return;
    }
    func_ov03_02233B00(func_ov03_022395EC);
}

/* 0x022395EC endScene */
void func_ov03_022395EC(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_02239570);
}

/* 0x02239570 endScene1 */
void func_ov03_02239570(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        if (data_02253AD4->confirmed) {
            func_ov03_0222F86C();
        } else {
            func_ov03_0222F7C8();
        }
        func_ov03_0224ADEC(3, 1, 1, 8);
        func_ov03_0224ADEC(3, 0, 0x1d, 8);
        func_ov03_02233B00(func_ov03_0223934C);
    }
}

/* 0x0223934C endScene2: back, to a new scan, to the key of the access point or to the connection test (public code) */
void func_ov03_0223934C(void)
{
    s32 i;

    if (func_ov03_0224AECC(1) != 0 || func_ov03_0224AECC(0) != 0 || !func_ov03_0222F7F8()) {
        return;
    }
    func_ov03_0224CC48(1, data_02253AD4->vblankTask);
    for (i = 0; i < ROWS + 1; i++) {
        if (data_02253AD4->securityOams[i] != 0) {
            func_ov03_0224C4B8(data_02253AD4->securityOams[i]);
        }
        if (data_02253AD4->signalOams[i] != 0) {
            func_ov03_0224C4B8(data_02253AD4->signalOams[i]);
        }
    }
    func_ov03_0224B1CC(data_02253AD4->text);
    func_ov03_02243ABC();
    func_ov03_0222FD60();
    func_ov03_0222F998();
    func_ov03_0224342C();
    func_ov03_02249EE0(data_02253AD4->backScreen);
    func_ov03_02249EE0(data_02253AD4->palette);
    func_ov03_0224B9DC(1, 1);
    func_ov03_0224B9DC(0, 0x1d);
    SetBg0Offset(0, 0);
    SetBg2Offset(0, 0);
    if (!data_02253AD4->confirmed) {
        func_ov03_022440B4();
        func_ov03_02244768(func_ov03_02244CA8()->index);
        func_ov03_02233AEC(2, 0);
        func_ov03_02233B00(func_ov03_02241A08);
    } else if (data_02253ACC == CURSOR_BUTTON) {
        func_ov03_022440B4();
        func_ov03_02233AEC(0, 1);
        func_ov03_02233B00(func_ov03_022403E4);
    } else {
        func_ov03_02244C48(data_02253AD4->entries[data_02253AD4->chosen].ssid);
        func_ov03_02233AEC(0, 0);
        if (data_02253AD4->entries[data_02253AD4->chosen].security != OV03_AP_OPEN) {
            func_ov03_02233AEC(0, 1);
            func_ov03_02233AB0(1, 1);
            func_ov03_02233B00(func_ov03_0223ACD4);
        } else {
            func_ov03_02233AEC(0, 1);
            func_ov03_02233AB0(0, 1);
            func_ov03_02233B00(func_ov03_022424C0);
        }
    }
    func_ov03_0224BAD4(&data_02253AD4);
}

/* 0x02239298 drawApInfo: the rows on the screen */
void func_ov03_02239298(void)
{
    s32 top = sub_02000d98(data_02253AD0, ROW_HEIGHT);
    s32 rows = data_02253AD4->count;
    s32 index;
    s32 row;

    func_ov03_0224B01C(data_02253AD4->text, 0);
    if (rows > ROWS + 1) {
        rows = ROWS + 1;
    }
    index = top;
    for (row = 0; row < rows; row++) {
        func_ov03_02239120(index, row);
        index++;
    }
    index = top;
    for (row = 0; row < rows; row++) {
        func_ov03_02239094(index, row);
        index++;
    }
    func_ov03_0224AF54(data_02253AD4->text);
    func_ov03_02238FD4();
}

/* 0x02239120 drawAp: the SSID, on two lines when it is longer than 16 characters */
void func_ov03_02239120(s32 index, s32 row)
{
    s32 length = func_ov03_0224C8E8(data_02253AD4->entries[index].ssid, sizeof(data_02253AD4->entries[index].ssid));
    s32 y = row * ROW_HEIGHT;
    u16 line[17];
    s32 count;
    s32 i;

    if (index >= data_02253AD4->count) {
        return;
    }
    if (length <= 16) {
        y += 6;
    }
    sub_02007528(line, 0, sizeof(line));
    count = length <= 16 ? length : 16;
    for (i = 0; i < count; i++) {
        line[i] = data_02253AD4->entries[index].ssid[i];
    }
    func_ov03_0224B06C(data_02253AD4->text, 10, y, 2, 10, line, 1);
    if (length > 16) {
        sub_02007528(line, 0, sizeof(line));
        count = length - 16;
        for (i = 0; i < count; i++) {
            line[i] = data_02253AD4->entries[index].ssid[16 + i];
        }
        y += 12;
        func_ov03_0224B06C(data_02253AD4->text, 10, y, 2, 10, line, 1);
    }
}

/* 0x02239094 drapApObj: the icons of a row */
void func_ov03_02239094(s32 index, s32 row)
{
    if (index >= data_02253AD4->count) {
        return;
    }
    SetObjCharName(data_02253AD4->securityOams[row], data_02253AD4->securityChars[data_02253AD4->entries[index].security]);
    SetObjCharName(data_02253AD4->signalOams[row], data_02253AD4->signalChars[data_02253AD4->entries[index].linkLevel]);
}

/* 0x02238FD4 setOffset: moves the icons to their rows; the backgrounds follow in the next VBlank */
void func_ov03_02238FD4(void)
{
    s32 y = 0x36 - sub_02000d40(data_02253AD0, ROW_HEIGHT);
    s32 rows = data_02253AD4->count;
    s32 row;

    if (rows > ROWS + 1) {
        rows = ROWS + 1;
    }
    for (row = 0; row < rows; row++) {
        Ov03SetObjPosition(data_02253AD4->securityOams[row], 0xb3, y - 2);
        Ov03SetObjPosition(data_02253AD4->signalOams[row], 0xd2, y + 1);
        y += ROW_HEIGHT;
    }
    data_02253AD4->moved = TRUE;
}

/* 0x02238EF8 taskUp: four pixels a frame, until the list rests on a row */
void func_ov03_02238EF8(Ov03Task *task, void *arg)
{
    s32 offset;

    func_ov03_02243A58();
    func_ov03_0222FD60();
    if (data_02253AD0 > 4) {
        data_02253AD0 -= 4;
    } else {
        data_02253AD0 = 0;
    }
    offset = sub_02000d40(data_02253AD0, ROW_HEIGHT);
    if (offset == ROW_HEIGHT - 4) {
        func_ov03_02239298();
        return;
    }
    if (offset > ROW_HEIGHT - 4) {
        data_02253AD0 += ROW_HEIGHT - offset;
        offset = 0;
    }
    func_ov03_02238FD4();
    if (offset == 0) {
        func_ov03_02243A88(sub_02000d98(data_02253AD0 * data_02253AD4->barLength, data_02253AD4->scrollMax));
        func_ov03_02243A70();
        func_ov03_02238D8C();
        data_02253AD4->scrollTask = 0;
        func_ov03_0224CC54(0, task);
    }
}

/* 0x02238E58 taskDown */
void func_ov03_02238E58(Ov03Task *task, void *arg)
{
    s32 offset;

    func_ov03_02243A58();
    func_ov03_0222FD60();
    data_02253AD0 += 4;
    offset = sub_02000d40(data_02253AD0, ROW_HEIGHT);
    if (offset >= 4) {
        func_ov03_02238FD4();
        return;
    }
    data_02253AD0 -= offset;
    func_ov03_02239298();
    func_ov03_02243A88(sub_02000d98(data_02253AD0 * data_02253AD4->barLength, data_02253AD4->scrollMax));
    func_ov03_02243A70();
    func_ov03_02238D8C();
    data_02253AD4->scrollTask = 0;
    func_ov03_0224CC54(0, task);
}

/* 0x02238DE0 taskVBlank */
void func_ov03_02238DE0(Ov03Task *task, void *arg)
{
    s32 y;

    if (data_02253AD4->moved) {
        y = sub_02000d40(data_02253AD0, ROW_HEIGHT) - 0x32;
        SetBg0Offset(0, y);
        SetBg2Offset(0, y);
        data_02253AD4->moved = FALSE;
    }
}

/* 0x02238D8C dispFocus */
void func_ov03_02238D8C(void)
{
    u32 cursor = data_02253ACC;
    s32 pair = cursor < ROWS ? 2 : 3;

    func_ov03_0222FE8C(pair, data_0224FD44[cursor].left, data_0224FD44[cursor].right, data_0224FD44[cursor].top);
}

/* 0x02238C28 moveFocus: 1 = up, 3 = down; scrolls the list at its ends */
void func_ov03_02238C28(s32 direction)
{
    BOOL moved = TRUE;

    switch (data_02253ACC) {
    case 0:
        if (direction == 1) {
            if (data_02253AD0 == 0) {
                data_02253ACC = CURSOR_BUTTON;
            } else {
                func_ov03_02244D90(0x13);
                data_02253AD4->scrollTask = func_ov03_0224CD08(0, func_ov03_02238EF8, 0, 0x78);
                return;
            }
        } else if (data_02253AD4->count > 1) {
            data_02253ACC++;
        } else {
            moved = FALSE;
        }
        break;
    case 1:
    case 2:
        if (direction == 1) {
            data_02253ACC--;
        } else if (data_02253AD4->count > data_02253ACC + 1) {
            data_02253ACC++;
        } else {
            moved = FALSE;
        }
        break;
    case 3:
        if (direction == 1) {
            data_02253ACC--;
        } else {
            func_ov03_02238B00();
            return;
        }
        break;
    case CURSOR_BUTTON:
        if (direction == 1) {
            moved = FALSE;
        } else {
            data_02253AD0 = 0;
            data_02253ACC = 0;
            func_ov03_02239298();
            func_ov03_02243A88(0);
        }
        break;
    }
    if (!moved) {
        if (!data_02253AD4->atEnd) {
            func_ov03_02244D90(9);
            data_02253AD4->atEnd = TRUE;
        }
    } else {
        func_ov03_02244D90(8);
        func_ov03_02238D8C();
    }
}

/* 0x02238B9C scrollUp */
void func_ov03_02238B9C(void)
{
    if (data_02253AD0 == 0) {
        if (!data_02253AD4->atEnd) {
            func_ov03_02244D90(9);
            data_02253AD4->atEnd = TRUE;
        }
    } else {
        func_ov03_02244D90(0x13);
        data_02253AD4->scrollTask = func_ov03_0224CD08(0, func_ov03_02238EF8, 0, 0x78);
    }
}

/* 0x02238B00 scrollDown */
void func_ov03_02238B00(void)
{
    if (data_02253AD0 == data_02253AD4->scrollMax || data_02253AD4->count <= ROWS) {
        if (!data_02253AD4->atEnd) {
            func_ov03_02244D90(9);
            data_02253AD4->atEnd = TRUE;
        }
    } else {
        func_ov03_02244D90(0x13);
        data_02253AD4->scrollTask = func_ov03_0224CD08(0, func_ov03_02238E58, 0, 0x78);
    }
}

/* 0x02238AC4 dispPushButton: lights up the button */
void func_ov03_02238AC4(void)
{
    u8 rows[] = { 2 };

    func_ov03_02243320(data_02253AD4->palette, rows[0], rows[0]);
}

/* 0x02238A8C procError */
void func_ov03_02238A8C(void)
{
    if (func_ov03_022469E0() == 0) {
        func_ov03_02244D90(6);
        func_ov03_022469F4();
        func_ov03_02233B00(func_ov03_02238A58);
    }
}

/* 0x02238A58 procError1 */
void func_ov03_02238A58(void)
{
    if (!func_ov03_022469C4()) {
        func_ov03_0222F7E0();
        func_ov03_02243A70();
        func_ov03_02233B00(func_ov03_02239C94);
    }
}

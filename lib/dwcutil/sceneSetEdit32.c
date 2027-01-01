/* sceneSetEdit32.c (ov03, 0x0223A204): the keyboard screen of the Wi-Fi setup: an SSID or a WEP key of up to 32 characters (scenesetedit32.c of Nintendo's
 * DWC utility). Our own C, but for two functions:
 * Public code: pokebw2, lib/dwcutilui/src/scenesetedit32.c for 0x0223A28C and 0x0223A6CC, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

#define ROW_LENGTH 16
#define MAX_LENGTH (ROW_LENGTH * 2)
#define FONT_SPACE 0xe01d

enum { EDIT_CANCELLED, EDIT_ENTERED, EDIT_INVALID };

typedef struct {
    Ov03Text *text;
    Ov03Oam *cursor; /* 0x04 */
    u8 str[MAX_LENGTH + 1]; /* 0x08 */
    u8 length; /* 0x29 */
    u8 result; /* 0x2a: how the entry ended, then the answer to the question */
} Ov03TextEdit;

/* 0x02253AD8 */
Ov03TextEdit *MemSse;

void scenesetedit32_procError1(void);
void scenesetedit32_procError(void);
BOOL scenesetedit32_isCorrect(void);
void scenesetedit32_procWin1(void);
void scenesetedit32_procWin(void);
void scenesetedit32_dispCaret(void);
void drawSsid(void);
void scenesetedit32_endScene3(void);
void scenesetedit32_endScene2(void);
void scenesetedit32_endScene1(void);
void scenesetedit32_endScene(void);
void scenesetedit32_draw(void);
void scenesetedit32_input(void);
void scenesetedit32_procScene(void);
void scenesetedit32_procInit2(void);
void scenesetedit32_procInit1(void);
void scenesetedit32_procInit(void);
void scenesetedit32_initGraphics(void);

/* 0x0223ACD4 DWCi_SceneSetEdit32 */
void DWCi_SceneSetEdit32(void)
{
    u8 msgIndices[2] = { 0x3e, 0x3d };
    s32 field; /* 0 = SSID, 1 = WEP key */
    s32 fromList; /* the list of the access points asks for it */

    MemSse = DWCi_HEAPlAllocEx(sizeof(Ov03TextEdit), 4);
    DWCi_GetParam2_(&field, &fromList);
    if (field == 0) {
        DWCi_SETTINGlGetSsid(MemSse->str);
        MemSse->length = DWCi_STRlNLen(MemSse->str, MAX_LENGTH);
    }
    scenesetedit32_initGraphics();
    DWCi_HLlLoad(field + 9);
    if (fromList == 1) {
        DWCi_COMMENTlDispEx(0x35, -1, 0);
    } else {
        DWCi_COMMENTlDispEx(msgIndices[field], -1, 0);
    }
    DWCi_CMNlStep(2);
    MemSse->text = DWCi_FNTlFormBgEx(0, 0);
    MemSse->cursor = DWCi_CEINlSetExObj(0, 0x3e);
    Ov03SetObjPriority(MemSse->cursor, 3);
    scenesetedit32_dispCaret();
    drawSsid();
    DWCi_ChangeScene(scenesetedit32_procInit);
}

/* where the characters are drawn (behind the first function as in the public version: the ROM has the table of its messages first) */
/* 0x0224FD70 */
const u8 Y_IPT[2] = { 32, 49 }; /* y of each row */
/* 0x0224FD74 */
const u16 scenesetedit32_S_IPT[2] = { 14, 16 }; /* the size of a character */
/* 0x0224FD88 */
const u8 scenesetedit32_X_IPT[ROW_LENGTH] = { 8, 23, 38, 53, 68, 83, 98, 113, 128, 143, 158, 173, 188, 203, 218, 233 }; /* x */

/* 0x0223ABFC initGraphics */
void scenesetedit32_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/ybObjKb.ncl.l", GX_LoadOBJPltt);
    DWCi_CMNlLoadResource("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    DWCi_CMNlLoadResource("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    DWCi_CMNlLoadResource("char/xb4Edit.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223ABA0 procInit */
void scenesetedit32_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(scenesetedit32_procInit1);
}

/* 0x0223AB14 procInit1: opens the keyboard */
void scenesetedit32_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_KBlInit();
        DWCi_SNDlPlay(0x14);
        if (MemSse->length == 0) {
            DWCi_KBlSetErase(FALSE);
        }
        if (MemSse->length == MAX_LENGTH) {
            DWCi_KBlSetInput(FALSE);
        }
        DWCi_ChangeScene(scenesetedit32_procInit2);
    }
}

/* 0x0223AAE8 procInit2: waits for the keyboard */
void scenesetedit32_procInit2(void)
{
    if (DWCi_KBlGet() != 0xff) {
        DWCi_ChangeScene(scenesetedit32_procScene);
    }
}

/* 0x0223AAD0 procScene */
void scenesetedit32_procScene(void)
{
    scenesetedit32_input();
    scenesetedit32_draw();
}

/* 0x0223A90C input */
void scenesetedit32_input(void)
{
    s32 key = DWCi_KBlGet();

    switch (key) {
    case 0:
        break;
    case 0x80: /* erase */
        if (MemSse->length != 0) {
            DWCi_SNDlPlay(3);
            MemSse->length--;
            MemSse->str[MemSse->length] = '\0';
            if (MemSse->length == 0) {
                DWCi_KBlSetErase(FALSE);
            }
            DWCi_KBlSetInput(TRUE);
        }
        break;
    case 0x82: /* back */
        DWCi_SNDlPlay(7);
        MemSse->result = EDIT_CANCELLED;
        DWCi_ChangeScene(scenesetedit32_endScene);
        return;
    case 0x83: /* OK */
        if (scenesetedit32_isCorrect()) {
            DWCi_SNDlPlay(6);
            MemSse->result = EDIT_ENTERED;
        } else {
            MemSse->result = EDIT_INVALID;
            DWCi_SNDlPlay(9);
        }
        Ov03SetObjEffect(MemSse->cursor, 0x200, 0);
        DWCi_ChangeScene(scenesetedit32_endScene);
        return;
    case FONT_SPACE:
    default:
        if (MemSse->length != MAX_LENGTH) {
            DWCi_SNDlPlay(1);
            MemSse->str[MemSse->length] = key;
            MemSse->length++;
            DWCi_KBlSetErase(TRUE);
            if (MemSse->length == MAX_LENGTH) {
                DWCi_KBlSetInput(FALSE);
            }
        }
        break;
    }
    drawSsid();
    scenesetedit32_dispCaret();
}

/* 0x0223A908 draw */
void scenesetedit32_draw(void)
{
}

/* 0x0223A8E4 endScene */
void scenesetedit32_endScene(void)
{
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(scenesetedit32_endScene1);
}

/* 0x0223A8A8 endScene1 */
void scenesetedit32_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_KBlEnd();
        DWCi_SNDlPlay(0x15);
        DWCi_ChangeScene(scenesetedit32_endScene2);
    }
}

/* 0x0223A7D0 endScene2: when the keyboard is gone, asks whether to keep the text, or tells that it is no WEP key */
void scenesetedit32_endScene2(void)
{
    s32 msgIndices[2] = { 0x47, 0x48 };
    s32 fromList;

    if (!DWCi_KBlIsInit()) {
        if (MemSse->result == EDIT_CANCELLED) {
            DWCi_ChangeScene(scenesetedit32_endScene3);
            return;
        }
        if (MemSse->result == EDIT_INVALID) {
            DWCi_WINlInitEx(6, 3, 1, -1, 0);
            DWCi_ChangeScene(scenesetedit32_procError);
            return;
        }
        DWCi_GetParam2_(0, &fromList);
        DWCi_WINlInitEx(msgIndices[fromList], 2, 1, -1, 0);
        DWCi_ChangeScene(scenesetedit32_procWin);
    }
}

/* 0x0223A6CC endScene3 (public code): back to the settings or the list, or on to the test */
void scenesetedit32_endScene3(void)
{
    s32 field;
    s32 fromList;

    DWCi_COMMENTlDelete();
    DWCi_OBJlDelete(MemSse->cursor);
    DWCi_FNTlDeleteBgLcd(0);
    DWCi_CMNlLoadResource("char/ybObjMain.ncl.l", GX_LoadOBJPltt);
    DWCi_GXlInvisible(1, 1);
    DWCi_GXlInvisible(0, 0x15);
    DWCi_GetParam2_(&field, &fromList);
    if (fromList == 0) {
        DWCi_SetParam_(2, 1);
        DWCi_SetParam2_(0, field);
        DWCi_ChangeScene(DWCi_SceneSetList);
    } else if (MemSse->result == EDIT_CANCELLED) {
        DWCi_SetParam_(0, 1);
        DWCi_SetParam2_(1, 0);
        DWCi_ChangeScene(DWCi_SceneSetApList);
    } else {
        DWCi_SetParam_(0, 0);
        DWCi_SetParam2_(0, 1);
        DWCi_ChangeScene(DWCi_SceneSetTestConfirm);
    }
    DWCi_HEAPlFree_(&MemSse);
}

/* 0x0223A5BC drawSsid: each character as a string of its own */
void drawSsid(void)
{
    u16 rect[4] = { 0, 0, 0, 0 };
    u16 str[2];
    s32 column;
    s32 i;

    rect[1] = Y_IPT[0];
    rect[2] = scenesetedit32_S_IPT[0];
    rect[3] = scenesetedit32_S_IPT[1];
    DWCi_FNTlClear(MemSse->text, 0);
    str[1] = 0;
    for (i = 0, column = 0; i < MAX_LENGTH; i++, column++) {
        if (i == ROW_LENGTH) {
            rect[1] = Y_IPT[1];
            column = 0;
        }
        if (MemSse->str[i] == ' ') {
            str[0] = FONT_SPACE;
        } else {
            str[0] = MemSse->str[i];
        }
        rect[0] = scenesetedit32_X_IPT[column];
        DWCi_FNTlDrawRect(MemSse->text, rect[0], rect[1], rect[2], rect[3], 2, 0x480, str);
    }
    DWCi_FNTlRenewBg(MemSse->text);
}

/* 0x0223A540 dispCaret: the cursor behind the text */
void scenesetedit32_dispCaret(void)
{
    u8 length = MemSse->length;
    s32 column = length & 15;
    s32 row = length >> 4;

    if (length >= MAX_LENGTH) {
        column = 15;
        row = 1;
    }
    Ov03SetObjPosition(MemSse->cursor, scenesetedit32_X_IPT[column], Y_IPT[row]);
}

/* 0x0223A4D8 procWin: 0 = no, 1 = yes */
void scenesetedit32_procWin(void)
{
    MemSse->result = DWCi_WINlGet();
    switch (MemSse->result) {
    case 0:
        DWCi_SNDlPlay(7);
        break;
    case 1:
        DWCi_SNDlPlay(0xe);
        break;
    default:
        return;
    }
    DWCi_WINlEnd();
    DWCi_ChangeScene(scenesetedit32_procWin1);
}

/* 0x0223A428 procWin1: takes the text, or goes back to the keyboard */
void scenesetedit32_procWin1(void)
{
    void (*take[2])(const u8 *text) = { DWCi_SETTINGlSetSsid, DWCi_SETTINGlSetWep };
    s32 field;

    if (!DWCi_WINlIsInit()) {
        if (MemSse->result == 0) {
            Ov03SetObjEffect(MemSse->cursor, 0, 0);
            DWCi_ChangeScene(scenesetedit32_procInit1);
            return;
        }
        DWCi_GetParam2_(&field, 0);
        take[field](MemSse->str);
        DWCi_ChangeScene(scenesetedit32_endScene3);
    }
}

/* 0x0223A28C isCorrect (public code): an SSID that is not empty, or a WEP key of 5, 13 or 16 characters or 10, 26 or 32 hex digits */
BOOL scenesetedit32_isCorrect(void)
{
    s32 field;
    s32 fromList;
    s32 length;
    s32 i;

    DWCi_GetParam2_(&field, &fromList);
    if (fromList == 1) {
        DWCi_COMMENTlDispEx(0x35, -1, 0);
    }
    DWCi_GetParam2_(&field, &fromList);
    if (field == 0) {
        if (MemSse->str[0] != '\0') {
            return TRUE;
        }
        return FALSE;
    }
    if (fromList == 1 && MemSse->str[0] == '\0') {
        return FALSE;
    }
    length = DWCi_STRlNLen(MemSse->str, MAX_LENGTH);
    switch (length) {
    case 0:
    case 5:
    case 13:
    case 16:
        return TRUE;
    case 10:
    case 26:
    case 32:
        for (i = 0; i < length; i++) {
            u8 c = MemSse->str[i];

            if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f'))) {
                return FALSE;
            }
        }
        return TRUE;
    default:
        return FALSE;
    }
}

/* 0x0223A254 procError */
void scenesetedit32_procError(void)
{
    if (DWCi_WINlGet() == 0) {
        DWCi_SNDlPlay(6);
        DWCi_WINlEnd();
        DWCi_ChangeScene(scenesetedit32_procError1);
    }
}

/* 0x0223A204 procError1 */
void scenesetedit32_procError1(void)
{
    if (!DWCi_WINlIsInit()) {
        Ov03SetObjEffect(MemSse->cursor, 0, 0);
        DWCi_ChangeScene(scenesetedit32_procInit1);
    }
}

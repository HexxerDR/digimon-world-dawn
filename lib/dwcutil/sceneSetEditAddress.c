/* sceneSetEditAddress.c (ov03, 0x0223AE08): the number pad screen of the Wi-Fi setup: IP address, subnet mask, gateway and the two DNS servers
 * (sceneseteditaddress.c of Nintendo's DWC utility). Our own C, but for three functions:
 * Public code: pokebw2, lib/dwcutilui/src/sceneseteditaddress.c for 0x0223B080, 0x0223B534 and 0x0223BA8C, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

#define DIGITS 12
#define LAST_GROUP 3

enum { EDIT_CANCELLED, EDIT_ENTERED, EDIT_INVALID };

typedef struct {
    Ov03Text *text;
    Ov03Oam *cursor; /* 0x04 */
    u8 digits[DIGITS]; /* 0x08: four numbers of three digits each, on the right with blanks or 0 before them */
    u8 group; /* 0x14: the number that the cursor is on */
    u8 result; /* 0x15: how the entry ended, then the answer to the question */
} Ov03AddressEdit;

/* 0x0224FDB0 */
const u8 X_IPT[DIGITS] = { 49, 61, 73, 90, 102, 114, 131, 143, 155, 172, 184, 196 }; /* x of each digit */

/* 0x02253ADC */
Ov03AddressEdit *MemSsea;

void sceneseteditaddress_procError1(void);
void sceneseteditaddress_procError(void);
BOOL sceneseteditaddress_isCorrect(void);
void arrangeAddress(void);
void sceneseteditaddress_procWin1(void);
void sceneseteditaddress_procWin(void);
void sceneseteditaddress_dispCaret(void);
void sceneseteditaddress_drawAddress(void);
void sceneseteditaddress_endScene3(void);
void sceneseteditaddress_endScene2(void);
void sceneseteditaddress_endScene1(void);
void sceneseteditaddress_endScene(void);
void sceneseteditaddress_draw(void);
BOOL isOver(s32 min);
void sceneseteditaddress_input(void);
void sceneseteditaddress_procScene(void);
void sceneseteditaddress_procInit2(void);
void sceneseteditaddress_procInit1(void);
void sceneseteditaddress_procInit(void);
void sceneseteditaddress_initGraphics(void);

/* 0x0223BA8C DWCi_SceneSetEditAddress (public code) */
void DWCi_SceneSetEditAddress(void)
{
    void (*read[5])(u8 *digits) = {
        DWCi_SETTINGlGetIp, DWCi_SETTINGlGetNetMask, DWCi_SETTINGlGetGateway, DWCi_SETTINGlGetDnsP, DWCi_SETTINGlGetDnsS,
    };
    u8 msgIndices[5] = { 0x3f, 0x40, 0x41, 0x42, 0x43 };
    s32 field;
    Ov03AddressEdit *edit;

    MemSsea = DWCi_HEAPlAllocEx(sizeof(Ov03AddressEdit), 4);
    DWCi_GetParam2_(&field, 0);
    read[field](MemSsea->digits);
    edit = MemSsea;
    if (memcmp(edit->digits, "  0", 3) != 0) {
        edit->group = LAST_GROUP;
    } else {
        MI_CpuFill8(edit->digits, 0, sizeof(edit->digits));
        MemSsea->group = 0;
    }
    sceneseteditaddress_initGraphics();
    DWCi_HLlLoad(field + 0xb);
    DWCi_COMMENTlDispEx(msgIndices[field], -1, 0);
    DWCi_CMNlStep(2);
    MemSsea->text = DWCi_FNTlFormBgEx(0, 0);
    MemSsea->cursor = DWCi_CEINlSetExObj(0, 0x3f);
    Ov03SetObjPriority(MemSsea->cursor, 3);
    sceneseteditaddress_dispCaret();
    sceneseteditaddress_drawAddress();
    DWCi_ChangeScene(sceneseteditaddress_procInit);
}

/* 0x0223B9B4 initGraphics */
void sceneseteditaddress_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/ybObjKb.ncl.l", GX_LoadOBJPltt);
    DWCi_CMNlLoadResource("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    DWCi_CMNlLoadResource("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    DWCi_CMNlLoadResource("char/xb4EditAddr.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223B958 procInit */
void sceneseteditaddress_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(sceneseteditaddress_procInit1);
}

/* 0x0223B8BC procInit1: opens the number pad */
void sceneseteditaddress_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_KB10lInit();
        DWCi_SNDlPlay(0x14);
        if (MemSsea->group == 0) {
            DWCi_KB10lSetErase(FALSE);
            DWCi_KB10lSetShift(FALSE);
        } else {
            if (isOver(26)) {
                DWCi_KB10lSetInput(FALSE);
            }
            DWCi_KB10lSetShift(FALSE);
        }
        DWCi_ChangeScene(sceneseteditaddress_procInit2);
    }
}

/* 0x0223B890 procInit2: waits for the number pad */
void sceneseteditaddress_procInit2(void)
{
    if (DWCi_KB10lGet() != 0x1f) {
        DWCi_ChangeScene(sceneseteditaddress_procScene);
    }
}

/* 0x0223B878 procScene */
void sceneseteditaddress_procScene(void)
{
    sceneseteditaddress_input();
    sceneseteditaddress_draw();
}

/* 0x0223B534 input (public code) */
void sceneseteditaddress_input(void)
{
    s32 key = DWCi_KB10lGet();
    u8 *digits;
    s32 first;

    switch (key) {
    case 0:
        return;
    case 0x10: /* erase */
        if (MemSsea->group == 0 && MemSsea->digits[2] == 0) {
            break;
        }
        DWCi_SNDlPlay(3);
        if (MemSsea->digits[MemSsea->group * 3 + 2] == 0) {
            MemSsea->group--;
        }
        MI_CpuFill8(&MemSsea->digits[MemSsea->group * 3], 0, 3);
        if (MemSsea->group == 0 && MemSsea->digits[2] == 0) {
            DWCi_KB10lSetErase(FALSE);
        }
        DWCi_KB10lSetInput(TRUE);
        DWCi_KB10lSetShift(FALSE);
        break;
    case 0x11: /* the next number */
        if (MemSsea->group < LAST_GROUP && MemSsea->digits[MemSsea->group * 3 + 2] != 0) {
            DWCi_SNDlPlay(1);
            MemSsea->group++;
            DWCi_KB10lSetShift(FALSE);
        }
        break;
    case 0x12: /* back */
        MemSsea->result = EDIT_CANCELLED;
        DWCi_SNDlPlay(7);
        DWCi_ChangeScene(sceneseteditaddress_endScene);
        return;
    case 0x13: /* OK */
        if (sceneseteditaddress_isCorrect()) {
            DWCi_SNDlPlay(6);
            MemSsea->result = EDIT_ENTERED;
        } else {
            MemSsea->result = EDIT_INVALID;
            DWCi_SNDlPlay(9);
        }
        MemSsea->group = LAST_GROUP;
        Ov03SetObjEffect(MemSsea->cursor, 0x200, 0);
        sceneseteditaddress_dispCaret();
        arrangeAddress();
        DWCi_ChangeScene(sceneseteditaddress_endScene);
        return;
    default:
        if (MemSsea->group == LAST_GROUP && isOver(26)) {
            break;
        }
        DWCi_SNDlPlay(1);
        digits = MemSsea->digits;
        first = MemSsea->group * 3;
        if (digits[first + 2] == 0) {
            digits[first + 2] = key;
        } else if (digits[first + 1] == 0) {
            digits[first + 1] = digits[first + 2];
            digits[first + 2] = key;
            if (isOver(26)) {
                if (MemSsea->group < LAST_GROUP) {
                    MemSsea->group++;
                }
            }
        } else {
            digits[first] = digits[first + 1];
            digits[first + 1] = digits[first + 2];
            digits[first + 2] = key;
            if (MemSsea->group < LAST_GROUP) {
                MemSsea->group++;
            }
        }
        DWCi_KB10lSetErase(TRUE);
        if (MemSsea->group < LAST_GROUP) {
            DWCi_KB10lSetShift(TRUE);
        } else {
            DWCi_KB10lSetShift(FALSE);
        }
        if (MemSsea->group == LAST_GROUP && isOver(26)) {
            DWCi_KB10lSetInput(FALSE);
        }
        break;
    }
    sceneseteditaddress_drawAddress();
    sceneseteditaddress_dispCaret();
}

/* 0x0223B498 isOver: the number at the cursor has three digits, or is at least min */
BOOL isOver(s32 min)
{
    u8 number[4];
    u8 *group = &MemSsea->digits[MemSsea->group * 3];
    s32 i;

    if (group[0] != 0 && group[0] != ' ') {
        return TRUE;
    }
    MI_CpuCopy8(group, number, 3);
    number[3] = '\0';
    for (i = 0; i < 3; i++) {
        if (number[i] != 0) {
            break;
        }
        number[i] = ' ';
    }
    if (atol(number) >= min) {
        return TRUE;
    }
    return FALSE;
}

/* 0x0223B494 draw */
void sceneseteditaddress_draw(void)
{
}

/* 0x0223B470 endScene */
void sceneseteditaddress_endScene(void)
{
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(sceneseteditaddress_endScene1);
}

/* 0x0223B434 endScene1 */
void sceneseteditaddress_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_KB10lEnd();
        DWCi_SNDlPlay(0x15);
        DWCi_ChangeScene(sceneseteditaddress_endScene2);
    }
}

/* 0x0223B388 endScene2: when the number pad is gone, asks whether to keep the address, or tells that it is not valid */
void sceneseteditaddress_endScene2(void)
{
    if (!DWCi_KB10lIsInit()) {
        if (MemSsea->result == EDIT_CANCELLED) {
            DWCi_ChangeScene(sceneseteditaddress_endScene3);
            return;
        }
        if (MemSsea->result == EDIT_INVALID) {
            DWCi_WINlInitEx(6, 3, 1, -1, 0);
            DWCi_ChangeScene(sceneseteditaddress_procError);
            return;
        }
        DWCi_WINlInitEx(0x47, 2, 1, -1, 0);
        DWCi_ChangeScene(sceneseteditaddress_procWin);
    }
}

/* 0x0223B2E0 endScene3: back to the settings, to the row of the address (row 6 is a heading) */
void sceneseteditaddress_endScene3(void)
{
    s32 field;

    DWCi_COMMENTlDelete();
    DWCi_OBJlDelete(MemSsea->cursor);
    DWCi_FNTlDeleteBgLcd(0);
    DWCi_CMNlLoadResource("char/ybObjMain.ncl.l", GX_LoadOBJPltt);
    DWCi_GXlInvisible(1, 1);
    DWCi_GXlInvisible(0, 0x15);
    DWCi_GetParam2_(&field, 0);
    if (field >= 3) {
        field++;
    }
    DWCi_SetParam_(2, 1);
    DWCi_SetParam2_(0, field + 3);
    DWCi_ChangeScene(DWCi_SceneSetList);
    DWCi_HEAPlFree_(&MemSsea);
}

/* 0x0224FD9C */
const u16 sceneseteditaddress_S_IPT[2] = { 11, 16 }; /* the size of a digit (a static of the next function in the public version) */

/* 0x0223B1FC drawAddress: each digit as a string of its own */
void sceneseteditaddress_drawAddress(void)
{
    u16 rect[4] = { 0, 41, 0, 0 };
    u16 str[2];
    s32 i;

    rect[2] = sceneseteditaddress_S_IPT[0];
    rect[3] = sceneseteditaddress_S_IPT[1];
    DWCi_FNTlClear(MemSsea->text, 0);
    str[1] = 0;
    for (i = 0; i < DIGITS; i++) {
        str[0] = MemSsea->digits[i];
        rect[0] = X_IPT[i];
        DWCi_FNTlDrawRect(MemSsea->text, rect[0], rect[1], rect[2], rect[3], 2, 0x480, str);
    }
    DWCi_FNTlRenewBg(MemSsea->text);
}

/* 0x0223B19C dispCaret: the cursor under the last digit of its number */
void sceneseteditaddress_dispCaret(void)
{
    s32 group = MemSsea->group;

    if (group > LAST_GROUP) {
        group = LAST_GROUP;
    }
    Ov03SetObjPosition(MemSsea->cursor, X_IPT[group * 3 + 2], 40);
}

/* 0x0223B134 procWin: 0 = no, 1 = yes */
void sceneseteditaddress_procWin(void)
{
    MemSsea->result = DWCi_WINlGet();
    switch (MemSsea->result) {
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
    DWCi_ChangeScene(sceneseteditaddress_procWin1);
}

/* 0x0223B080 procWin1 (public code): takes the address, or goes back to the number pad */
void sceneseteditaddress_procWin1(void)
{
    void (*take[5])(const u8 *digits) = {
        DWCi_SETTINGlSetIp, DWCi_SETTINGlSetNetMask, DWCi_SETTINGlSetGateway, DWCi_SETTINGlSetDnsP, DWCi_SETTINGlSetDnsS,
    };
    s32 field;

    if (!DWCi_WINlIsInit()) {
        if (MemSsea->result == 0) {
            Ov03SetObjEffect(MemSsea->cursor, 0, 0);
            DWCi_ChangeScene(sceneseteditaddress_procInit1);
            return;
        }
        DWCi_GetParam2_(&field, 0);
        take[field](MemSsea->digits);
        DWCi_ChangeScene(sceneseteditaddress_endScene3);
    }
}

/* 0x0223AFF4 arrangeAddress: blanks before each number, and a 0 where none was entered */
void arrangeAddress(void)
{
    u8 *group;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        group = &MemSsea->digits[i * 3];
        for (j = 0; j < 3; j++) {
            if (group[j] != '0' && group[j] != ' ' && group[j] != 0) {
                break;
            }
            group[j] = j == 2 ? '0' : ' ';
        }
    }
    sceneseteditaddress_drawAddress();
}

/* 0x0223AE90 isCorrect: every number is at most 255, and the address is a mask without gaps, or one that can be used */
BOOL sceneseteditaddress_isCorrect(void)
{
    u8 *group;
    s32 i;
    u8 max[4] = "255";
    s32 field;
    u8 address[4];
    s32 j;
    BOOL result;

    for (i = 0; i < 4; i++) {
        group = &MemSsea->digits[i * 3];
        if (group[0] != ' ') {
            for (j = 0; j < 3; j++) {
                if (group[j] > max[j]) {
                    return FALSE;
                }
                if (group[j] < max[j]) {
                    break;
                }
            }
        }
    }
    DWCi_SETTINGlConvAddress(MemSsea->digits, address);
    DWCi_GetParam2_(&field, 0);
    if (field == 1) {
        result = FALSE;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 8; j++) {
                if (result) {
                    if (address[i] & (1 << (7 - j))) {
                        return FALSE;
                    }
                } else if (!(address[i] & (1 << (7 - j)))) {
                    result = TRUE;
                }
            }
        }
        return TRUE;
    }
    return DWC_BACKUPlCheckAddress(address) != 0;
}

/* 0x0223AE58 procError */
void sceneseteditaddress_procError(void)
{
    if (DWCi_WINlGet() == 0) {
        DWCi_SNDlPlay(6);
        DWCi_WINlEnd();
        DWCi_ChangeScene(sceneseteditaddress_procError1);
    }
}

/* 0x0223AE08 procError1 */
void sceneseteditaddress_procError1(void)
{
    if (!DWCi_WINlIsInit()) {
        Ov03SetObjEffect(MemSsea->cursor, 0, 0);
        DWCi_ChangeScene(sceneseteditaddress_procInit1);
    }
}

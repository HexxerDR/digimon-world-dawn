/* sceneSetError.c (ov03, 0x0223BC00): the error screen of the Wi-Fi setup: the error code and its message (sceneseterror.c of Nintendo's DWC utility).
 * Our own C; the chain of the codes in 0x0223BEA0 written as in the public version (pokebw2, lib/dwcutilui/src/sceneseterror.c).
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

/* by language */
/* 0x0224FDE4 */
const u8 FONT_TBL[6] = { 0, 1, 1, 1, 1, 1 }; /* the font of the message */
/* 0x0224FDF4 */
const Ov03Point C_CODE[6] = { { 98, 34 }, { 98, 34 }, { 61, 34 }, { 101, 34 }, { 108, 34 }, { 52, 34 } }; /* the code */
/* 0x0224FDEC */
const Ov03TextBox sceneseterror_A_MESSAGE = { 13, 60, 230, 94 }; /* the message */

/* 0x02253AE0 */
s32 ErrorCode; /* the error code, negative */

void sceneseterror_endScene2(void);
void sceneseterror_endScene1(void);
void sceneseterror_endScene(void);
void sceneseterror_button(void);
void sceneseterror_draw(void);
void sceneseterror_input(void);
void sceneseterror_procScene(void);
void sceneseterror_procInit2(void);
void sceneseterror_procInit1(void);
void sceneseterror_procInit(void);
void drawMessage(void);
void sceneseterror_initGraphics(void);

/* 0x0223C314 DWCi_SceneSetError */
void DWCi_SceneSetError(void)
{
    sceneseterror_initGraphics();
    drawMessage();
    DWCi_ChangeScene(sceneseterror_procInit);
}

/* 0x0223C278 initGraphics */
void sceneseterror_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/jb4Error.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223BEA0 drawMessage */
void drawMessage(void)
{
    s32 msgIndex;
    s32 from; /* 2 = an access point that the scan found */
    s32 code;
    Ov03Text *text;
    u16 *msg;
    u16 str[8];
    u16 x;
    u16 y;

    DWCi_GetParam2_(0, &from);
    code = ErrorCode;
    if (code >= -20099) {
        msgIndex = 0;
    } else if (code >= -20100) {
        msgIndex = 2;
    } else if (code >= -20101) {
        msgIndex = 0x13;
    } else if (code >= -20107) {
        msgIndex = 2;
    } else if (code >= -20108) {
        msgIndex = 0x12;
    } else if (code >= -20109) {
        msgIndex = 2;
    } else if (code >= -20110) {
        msgIndex = 3;
    } else if (code >= -20999) {
        msgIndex = 2;
    } else if (code >= -22999) {
        msgIndex = 0;
    } else if (code >= -23999) {
        msgIndex = 0x13;
    } else if (code >= -49999) {
        msgIndex = 0;
    } else if (code >= -50002) {
        msgIndex = 7;
    } else if (code >= -50003) {
        msgIndex = 5;
    } else if (code >= -50098) {
        msgIndex = 0;
    } else if (code >= -50099) {
        if (from == 2) {
            msgIndex = 5;
        } else {
            msgIndex = 7;
        }
    } else if (code >= -51098) {
        msgIndex = 0;
    } else if (code >= -51099) {
        if (from == 2) {
            msgIndex = 5;
        } else {
            msgIndex = 8;
        }
    } else if (code >= -51102) {
        msgIndex = 9;
    } else if (code >= -51103) {
        msgIndex = 5;
    } else if (code >= -51199) {
        msgIndex = 0;
    } else if (code >= -51299) {
        msgIndex = 0x14;
    } else if (code >= -51302) {
        msgIndex = 0x15;
    } else if (code >= -51303) {
        msgIndex = 4;
    } else if (code >= -51999) {
        msgIndex = 0;
    } else if (code >= -52002) {
        msgIndex = 0xa;
    } else if (code >= -52003) {
        msgIndex = 0x16;
    } else if (code >= -52099) {
        msgIndex = 0;
    } else if (code >= -52103) {
        msgIndex = 0xb;
    } else if (code >= -52199) {
        msgIndex = 0;
    } else if (code >= -52203) {
        msgIndex = 0xb;
    } else if (code >= -52299) {
        msgIndex = 0;
    } else if (code >= -52399) {
        msgIndex = 2;
    } else if (code >= -52999) {
        msgIndex = 0;
    } else if (code >= -53299) {
        msgIndex = 2;
    } else {
        msgIndex = 0;
    }
    text = DWCi_FNTlFormBgEx(0, FONT_TBL[DWCi_Language()]);
    msg = DWCi_MSGlGet(DWCiMsgCmn, msgIndex);
    swprintf(str, 8, L"%d", -ErrorCode);
    y = C_CODE[DWCi_Language()].y;
    x = C_CODE[DWCi_Language()].x;
    DWCi_FNTlDrawStringEx(text, x, y, 2, 10, str, 0);
    DWCi_FNTlDrawRect(text, sceneseterror_A_MESSAGE.x, sceneseterror_A_MESSAGE.y, sceneseterror_A_MESSAGE.width, sceneseterror_A_MESSAGE.height, 2, DWCi_CMNlFontFlag(),
                       msg);
    DWCi_FNTlRenewBg(text);
}

/* 0x0223BE64 procInit */
void sceneseterror_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(sceneseterror_procInit1);
}

/* 0x0223BE18 procInit1 */
void sceneseterror_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(4);
        DWCi_ChangeScene(sceneseterror_procInit2);
    }
}

/* 0x0223BDE4 procInit2: waits for the button at the bottom */
void sceneseterror_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(sceneseterror_procScene);
    }
}

/* 0x0223BDC8 procScene */
void sceneseterror_procScene(void)
{
    sceneseterror_input();
    sceneseterror_draw();
    sceneseterror_button();
}

/* 0x0223BD9C input */
void sceneseterror_input(void)
{
    if (DWCi_IPTlCheckTrigger(1)) {
        DWCi_BTNlSet(0);
    }
}

/* 0x0223BD98 draw */
void sceneseterror_draw(void)
{
}

/* 0x0223BD64 button */
void sceneseterror_button(void)
{
    if (DWCi_BTNlGet() == 0) {
        DWCi_SNDlPlay(6);
        DWCi_ChangeScene(sceneseterror_endScene);
    }
}

/* 0x0223BD3C endScene */
void sceneseterror_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(sceneseterror_endScene1);
}

/* 0x0223BCE0 endScene1 */
void sceneseterror_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_BTNlEnd();
        DWCi_EFFlFade(3, 1, 1, 8);
        DWCi_EFFlFade(3, 0, 0x15, 8);
        DWCi_ChangeScene(sceneseterror_endScene2);
    }
}

/* 0x0223BC10 endScene2: back to the choice of the connection, or to its settings */
void sceneseterror_endScene2(void)
{
    s32 from;

    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0 && DWCi_BTNlIsEnd()) {
        DWCi_FNTlDeleteBgLcd(0);
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(1, 1);
        DWCi_GXlInvisible(0, 0x15);
        DWCi_GetParam2_(0, &from);
        if (from != 0) {
            DWCi_SetParam_(2, 1);
            DWCi_ChangeScene(DWCi_SceneSetSelectAp);
        } else {
            DWCi_SetParam_(2, 0);
            DWCi_SetParam2_(0, 0);
            DWCi_SetListReturn(0);
            DWCi_ChangeScene(DWCi_SceneSetList);
        }
    }
}

/* 0x0223BC00 DWCi_SetErrorCode */
void DWCi_SetErrorCode(s32 code)
{
    ErrorCode = code;
}

/* ov03_0223bc00: the error screen of the Wi-Fi setup: the error code and its message (sceneseterror.c of Nintendo's DWC utility).
 * Our own C; the chain of the codes in 0x0223BEA0 written as in the public version (pokebw2, lib/dwcutilui/src/sceneseterror.c).
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_h.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

/* by language */
const u8 data_0224FDE4[6] = { 0, 1, 1, 1, 1, 1 }; /* the font of the message */
const Ov03Point data_0224FDF4[6] = { { 98, 34 }, { 98, 34 }, { 61, 34 }, { 101, 34 }, { 108, 34 }, { 52, 34 } }; /* the code */
const Ov03TextBox data_0224FDEC = { 13, 60, 230, 94 }; /* the message */

s32 data_02253AE0; /* the error code, negative */

void func_ov03_0223BC10(void);
void func_ov03_0223BCE0(void);
void func_ov03_0223BD3C(void);
void func_ov03_0223BD64(void);
void func_ov03_0223BD98(void);
void func_ov03_0223BD9C(void);
void func_ov03_0223BDC8(void);
void func_ov03_0223BDE4(void);
void func_ov03_0223BE18(void);
void func_ov03_0223BE64(void);
void func_ov03_0223BEA0(void);
void func_ov03_0223C278(void);

/* 0x0223C314 DWCi_SceneSetError */
void func_ov03_0223C314(void)
{
    func_ov03_0223C278();
    func_ov03_0223BEA0();
    func_ov03_02233B00(func_ov03_0223BE64);
}

/* 0x0223C278 initGraphics */
void func_ov03_0223C278(void)
{
    func_ov03_0222FCB8("char/jb4Error.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223BEA0 drawMessage */
void func_ov03_0223BEA0(void)
{
    s32 msgIndex;
    s32 from; /* 2 = an access point that the scan found */
    s32 code;
    Ov03Text *text;
    u16 *msg;
    u16 str[8];
    u16 x;
    u16 y;

    func_ov03_02233A88(0, &from);
    code = data_02253AE0;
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
    text = func_ov03_0224B334(0, data_0224FDE4[func_ov03_02233A78()]);
    msg = func_ov03_022340AC(data_02253A7C, msgIndex);
    sub_02021b24(str, 8, L"%d", -data_02253AE0);
    y = data_0224FDF4[func_ov03_02233A78()].y;
    x = data_0224FDF4[func_ov03_02233A78()].x;
    func_ov03_0224B06C(text, x, y, 2, 10, str, 0);
    func_ov03_0224B034(text, data_0224FDEC.x, data_0224FDEC.y, data_0224FDEC.width, data_0224FDEC.height, 2, func_ov03_0222FACC(),
                       msg);
    func_ov03_0224AF54(text);
}

/* 0x0223BE64 procInit */
void func_ov03_0223BE64(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_0223BE18);
}

/* 0x0223BE18 procInit1 */
void func_ov03_0223BE18(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(4);
        func_ov03_02233B00(func_ov03_0223BDE4);
    }
}

/* 0x0223BDE4 procInit2: waits for the button at the bottom */
void func_ov03_0223BDE4(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_0223BDC8);
    }
}

/* 0x0223BDC8 procScene */
void func_ov03_0223BDC8(void)
{
    func_ov03_0223BD9C();
    func_ov03_0223BD98();
    func_ov03_0223BD64();
}

/* 0x0223BD9C input */
void func_ov03_0223BD9C(void)
{
    if (func_ov03_0224BF18(1)) {
        func_ov03_0222F838(0);
    }
}

/* 0x0223BD98 draw */
void func_ov03_0223BD98(void)
{
}

/* 0x0223BD64 button */
void func_ov03_0223BD64(void)
{
    if (func_ov03_0222F858() == 0) {
        func_ov03_02244D90(6);
        func_ov03_02233B00(func_ov03_0223BD3C);
    }
}

/* 0x0223BD3C endScene */
void func_ov03_0223BD3C(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_0223BCE0);
}

/* 0x0223BCE0 endScene1 */
void func_ov03_0223BCE0(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0222F86C();
        func_ov03_0224ADEC(3, 1, 1, 8);
        func_ov03_0224ADEC(3, 0, 0x15, 8);
        func_ov03_02233B00(func_ov03_0223BC10);
    }
}

/* 0x0223BC10 endScene2: back to the choice of the connection, or to its settings */
void func_ov03_0223BC10(void)
{
    s32 from;

    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0 && func_ov03_0222F7F8()) {
        func_ov03_0224B1A0(0);
        func_ov03_0222F998();
        func_ov03_0224B9DC(1, 1);
        func_ov03_0224B9DC(0, 0x15);
        func_ov03_02233A88(0, &from);
        if (from != 0) {
            func_ov03_02233AEC(2, 1);
            func_ov03_02233B00(func_ov03_02241258);
        } else {
            func_ov03_02233AEC(2, 0);
            func_ov03_02233AB0(0, 0);
            func_ov03_0223C338(0);
            func_ov03_02233B00(func_ov03_0223E890);
        }
    }
}

/* 0x0223BC00 DWCi_SetErrorCode */
void func_ov03_0223BC00(s32 code)
{
    data_02253AE0 = code;
}

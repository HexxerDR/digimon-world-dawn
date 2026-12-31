/* ov03_02237838: "send the settings to this player?" of the Wi-Fi setup screen (sceneoptmovuser.c of Nintendo's DWC utility).
 * Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

/* nitro/mb.h, MBUserInfo: the player at the other console */
typedef struct {
    u8 color : 4;
    u8 playerNo : 4;
    u8 nameLength;
    u16 name[10];
} Ov03MoveUser;

const Ov03Rect data_0224FCD4 = { 8, 53, 248, 81 }; /* the player's name */
u8 data_02253AB4; /* the player has said yes */
u8 data_02253AB0; /* the move ended or failed during the question */

void func_ov03_02237838(s32 event);
void func_ov03_0223784C(void);
void func_ov03_02237934(void);
void func_ov03_022379AC(void);
void func_ov03_02237A14(void);
void func_ov03_02237A18(void);
void func_ov03_02237A1C(void);
void func_ov03_02237A98(void);
void func_ov03_02237AC8(void);
void func_ov03_02237B10(void);
void func_ov03_02237B4C(void);

/* 0x02237BE8 DWCi_SceneOptMovUser */
void func_ov03_02237BE8(void)
{
    const Ov03MoveUser *user;
    Ov03Text *text;
    u16 name[11];

    user = func_ov03_02234460();
    text = func_ov03_0224B334(0, 0);
    data_02253AB4 = FALSE;
    data_02253AB0 = FALSE;
    func_ov03_02237B4C();
    sub_02007444(0, name, sizeof(name));
    sub_0200745c(user->name, name, user->nameLength * 2);
    func_ov03_0224B034(text, data_0224FCD4.left, data_0224FCD4.top, data_0224FCD4.right - data_0224FCD4.left,
                       data_0224FCD4.bottom - data_0224FCD4.top, 2, 0x480, name);
    func_ov03_0224AF54(text);
    func_ov03_02234488(func_ov03_02237838);
    func_ov03_02233B00(func_ov03_02237B10);
}

/* 0x02237B4C initGraphics */
void func_ov03_02237B4C(void)
{
    func_ov03_0222FCB8("char/jb5Move.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02237B10 procInit */
void func_ov03_02237B10(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_02237AC8);
}

/* 0x02237AC8 procInit1: asks */
void func_ov03_02237AC8(void)
{
    if (func_ov03_0224AECC(0) == 0) {
        func_ov03_02246A40(0x1d, 4, 0, -1, 0);
        func_ov03_02233B00(func_ov03_02237A98);
    }
}

/* 0x02237A98 procInit2 */
void func_ov03_02237A98(void)
{
    if (func_ov03_022469E0() != -2) {
        func_ov03_02233B00(func_ov03_02237A1C);
    }
}

/* 0x02237A1C procScene */
void func_ov03_02237A1C(void)
{
    func_ov03_02237A18();
    func_ov03_02237A14();
    switch (func_ov03_022469E0()) {
    case 0:
        data_02253AB4 = FALSE;
        func_ov03_02244D90(7);
        break;
    case 1:
        data_02253AB4 = TRUE;
        func_ov03_02244D90(0xe);
        break;
    default:
        return;
    }
    func_ov03_02234488(0);
    func_ov03_022469F4();
    func_ov03_02233B00(func_ov03_022379AC);
}

/* 0x02237A18 input */
void func_ov03_02237A18(void)
{
}

/* 0x02237A14 draw */
void func_ov03_02237A14(void)
{
}

/* 0x022379AC endScene */
void func_ov03_022379AC(void)
{
    if (!func_ov03_022469C4()) {
        if (!data_02253AB4) {
            func_ov03_0224ADEC(3, 1, 1, 8);
        }
        func_ov03_0224ADEC(3, 0, 0x15, 8);
        func_ov03_02233B00(func_ov03_02237934);
    }
}

/* 0x02237934 endScene1: sends the settings, or ends the move */
void func_ov03_02237934(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        if (!data_02253AB0 && data_02253AB4 == TRUE) {
            func_ov03_0223447C();
        } else {
            func_ov03_022344F8();
        }
        func_ov03_02233B00(func_ov03_0223784C);
    }
}

/* 0x0223784C endScene2: waits for the end of the move, unless it goes on */
void func_ov03_0223784C(void)
{
    if ((data_02253AB0 || !data_02253AB4) && !func_ov03_022344A0()) {
        return;
    }
    func_ov03_0224B1A0(0);
    func_ov03_0224B9DC(0, 0x15);
    if (!data_02253AB4) {
        func_ov03_0222F998();
        func_ov03_0224B9DC(1, 1);
    }
    func_ov03_02233AEC(0, 1);
    if (data_02253AB0) {
        func_ov03_02233B00(func_ov03_022377F4);
    } else if (!data_02253AB4) {
        func_ov03_0224B9DC(1, 1);
        func_ov03_02233B00(func_ov03_022364EC);
    } else {
        func_ov03_02233B00(func_ov03_02236880);
    }
}

/* 0x02237838 cbMov: what move.c tells */
void func_ov03_02237838(s32 event)
{
    data_02253AB0 = TRUE;
}

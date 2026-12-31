/* ov03_02234884: the first scene of the Wi-Fi setup screen (sceneinit.c of Nintendo's DWC utility): loads the common files and fades in.
 * Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/sceneinit.c for 0x02234954, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "ov03_util.h"

/* the message files by language */
char *data_02250908[6] = {
    "msg/jap.bmg.l", "msg/eng.bmg.l", "msg/fre.bmg.l", "msg/ger.bmg.l", "msg/ita.bmg.l", "msg/spa.bmg.l",
};
Ov03Msg *data_02253A7C;

void func_ov03_02234884(void);
void func_ov03_02234910(void);

/* 0x02234954 DWCi_SceneInit (public code) */
void func_ov03_02234954(void)
{
    func_ov03_02244CD0();
    func_ov03_02234170();
    func_ov03_0222FF68();
    func_ov03_02230080();
    func_ov03_0222FAB8();
    if (func_ov03_02233A78() == 1 && func_ov03_02233A40(2)) {
        data_02253A7C = func_ov03_022340F8("msg/usa.bmg.l");
    } else {
        data_02253A7C = func_ov03_022340F8(data_02250908[func_ov03_02233A78()]);
    }
    func_ov03_0224AA8C(1, func_ov03_0222FD00("char/jtMain.nce.l"));
    func_ov03_0224AA8C(0, func_ov03_0222FD00("char/jbMain.nce.l"));
    func_ov03_0222FCB8("char/jtBgMain.ncg.l", sub_02002fbc);
    func_ov03_0222FCB8("char/jtBgMain.ncl.l", sub_020036f0);
    func_ov03_0222FCB8("char/jtObjMain.ncg.l", sub_0200349c);
    func_ov03_0222FCB8("char/xtObjMain.ncl.l", sub_02003620);
    func_ov03_0222FCB8("char/jbBgStep1.ncg.l", sub_02002f54);
    func_ov03_0222FCB8("char/jbBgStep1.ncl.l", sub_02003758);
    func_ov03_0222FCB8("char/jbObjMain.ncg.l", sub_020034fc);
    func_ov03_0222FCB8("char/ybObjMain.ncl.l", sub_02003688);
    switch (func_ov03_02233A60()) {
    case 0:
        func_ov03_0222FCB8("char/jtTop.nsc.l", sub_020032fc);
        break;
    case 1:
        func_ov03_0222FCB8("char/jtStep1.nsc.l", sub_020032fc);
        break;
    }
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    func_ov03_0224BA38(1, 2);
    func_ov03_0224BA38(0, 2);
    func_ov03_02233B00(func_ov03_02234910);
}

/* 0x02234910 procFade */
void func_ov03_02234910(void)
{
    func_ov03_0224ADEC(2, 1, 2, 20);
    func_ov03_0224ADEC(2, 0, 2, 20);
    func_ov03_02233B00(func_ov03_02234884);
}

/* 0x02234884 procWait: on to the main menu, or straight to the list of connections */
void func_ov03_02234884(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        switch (func_ov03_02233A60()) {
        case 0:
            func_ov03_02233AEC(0, 1);
            func_ov03_02233B00(func_ov03_022350F8);
            break;
        case 1:
            func_ov03_02233AEC(1, 1);
            func_ov03_02233B00(func_ov03_02241258);
            break;
        }
    }
}

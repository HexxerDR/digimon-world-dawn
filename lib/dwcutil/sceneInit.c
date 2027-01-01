/* sceneInit.c (ov03, 0x02234884): the first scene of the Wi-Fi setup screen (sceneinit.c of Nintendo's DWC utility): loads the common files and fades in.
 * Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/sceneinit.c for 0x02234954, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"

/* the message files by language */
/* 0x02250908 */
char *MSG_FILE[6] = {
    "msg/jap.bmg.l", "msg/eng.bmg.l", "msg/fre.bmg.l", "msg/ger.bmg.l", "msg/ita.bmg.l", "msg/spa.bmg.l",
};
/* 0x02253A7C */
Ov03Msg *DWCiMsgCmn;

void sceneinit_procWait(void);
void procFade(void);

/* 0x02234954 DWCi_SceneInit (public code) */
void DWCi_SceneInit(void)
{
    DWCi_SETTIGNlInit();
    DWCi_MSGlInit();
    DWCi_FOCUSlInit();
    DWCi_HLlInit();
    DWCi_COMMENTlInit();
    if (DWCi_Language() == 1 && DWCi_Flag(2)) {
        DWCiMsgCmn = DWCi_MSGlRead("msg/usa.bmg.l");
    } else {
        DWCiMsgCmn = DWCi_MSGlRead(MSG_FILE[DWCi_Language()]);
    }
    DWCi_CEINlRead(1, DWCi_Char("char/jtMain.nce.l"));
    DWCi_CEINlRead(0, DWCi_Char("char/jbMain.nce.l"));
    DWCi_CMNlLoadResource("char/jtBgMain.ncg.l", GXS_LoadBG1Char);
    DWCi_CMNlLoadResource("char/jtBgMain.ncl.l", GXS_LoadBGPltt);
    DWCi_CMNlLoadResource("char/jtObjMain.ncg.l", GXS_LoadOBJ);
    DWCi_CMNlLoadResource("char/xtObjMain.ncl.l", GXS_LoadOBJPltt);
    DWCi_CMNlLoadResource("char/jbBgStep1.ncg.l", GX_LoadBG2Char);
    DWCi_CMNlLoadResource("char/jbBgStep1.ncl.l", GX_LoadBGPltt);
    DWCi_CMNlLoadResource("char/jbObjMain.ncg.l", GX_LoadOBJ);
    DWCi_CMNlLoadResource("char/ybObjMain.ncl.l", GX_LoadOBJPltt);
    switch (DWCi_Entry()) {
    case 0:
        DWCi_CMNlLoadResource("char/jtTop.nsc.l", GXS_LoadBG1Scr);
        break;
    case 1:
        DWCi_CMNlLoadResource("char/jtStep1.nsc.l", GXS_LoadBG1Scr);
        break;
    }
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    DWCi_GXlVisible(1, 2);
    DWCi_GXlVisible(0, 2);
    DWCi_ChangeScene(procFade);
}

/* 0x02234910 procFade */
void procFade(void)
{
    DWCi_EFFlFade(2, 1, 2, 20);
    DWCi_EFFlFade(2, 0, 2, 20);
    DWCi_ChangeScene(sceneinit_procWait);
}

/* 0x02234884 procWait: on to the main menu, or straight to the list of connections */
void sceneinit_procWait(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        switch (DWCi_Entry()) {
        case 0:
            DWCi_SetParam_(0, 1);
            DWCi_ChangeScene(DWCi_SceneMenu);
            break;
        case 1:
            DWCi_SetParam_(1, 1);
            DWCi_ChangeScene(DWCi_SceneSetSelectAp);
            break;
        }
    }
}

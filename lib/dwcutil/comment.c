/* comment.c (ov03, 0x0222F998): a message on the sub screen of the Wi-Fi setup (comment.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"

/* 0x0224F7CC */
const Ov03Rect A_COMMENT = { 20, 0, 216, 64 }; /* x, y, width, height */
/* 0x0225041C */
char sBlankScreenPath[] = "char/jtNull.nsc.l";
/* 0x022539EC */
u8 Flag; /* a message is on the screen */

/* 0x0222FAB8 DWCi_COMMENTlInit */
void DWCi_COMMENTlInit(void)
{
    Flag = FALSE;
}

/* 0x0222F9DC DWCi_COMMENTlDispEx */
BOOL DWCi_COMMENTlDispEx(s32 msgIndex, s32 slot, s32 value)
{
    Ov03Text *text;
    u16 *str;
    u32 flags;

    if (Flag) {
        return FALSE;
    }
    DWCi_CMNlLoadResource(sBlankScreenPath, GXS_LoadBG0Scr);
    reg_G2S_DB_BG0OFS = 0x01920000;
    text = DWCi_FNTlFormBgEx(1, 0);
    str = DWCi_MSGlGetEx(DWCiMsgCmn, msgIndex, slot, value);
    flags = DWCi_CMNlFontFlag();
    DWCi_FNTlDrawRect(text, A_COMMENT.left, A_COMMENT.top, A_COMMENT.right, A_COMMENT.bottom, 2, flags, str);
    DWCi_FNTlRenewBg(text);
    Flag = TRUE;
    return TRUE;
}

/* 0x0222F998 DWCi_COMMENTlDelete */
BOOL DWCi_COMMENTlDelete(void)
{
    if (!Flag) {
        return FALSE;
    }
    DWCi_FNTlDeleteBgLcd(1);
    Flag = FALSE;
    return TRUE;
}

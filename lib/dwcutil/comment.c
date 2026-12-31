/* ov03_0222f998: a message on the sub screen of the Wi-Fi setup (comment.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"

const Ov03Rect data_0224F7CC = { 20, 0, 216, 64 }; /* x, y, width, height */
char data_0225041C[] = "char/jtNull.nsc.l";
u8 data_022539EC; /* a message is on the screen */

/* 0x0222FAB8 DWCi_COMMENTlInit */
void func_ov03_0222FAB8(void)
{
    data_022539EC = FALSE;
}

/* 0x0222F9DC DWCi_COMMENTlDispEx */
BOOL func_ov03_0222F9DC(s32 msgIndex, s32 slot, s32 value)
{
    Ov03Text *text;
    u16 *str;
    u32 flags;

    if (data_022539EC) {
        return FALSE;
    }
    func_ov03_0222FCB8(data_0225041C, sub_020033cc);
    reg_G2S_DB_BG0OFS = 0x01920000;
    text = func_ov03_0224B334(1, 0);
    str = func_ov03_02234070(data_02253A7C, msgIndex, slot, value);
    flags = func_ov03_0222FACC();
    func_ov03_0224B034(text, data_0224F7CC.left, data_0224F7CC.top, data_0224F7CC.right, data_0224F7CC.bottom, 2, flags, str);
    func_ov03_0224AF54(text);
    data_022539EC = TRUE;
    return TRUE;
}

/* 0x0222F998 DWCi_COMMENTlDelete */
BOOL func_ov03_0222F998(void)
{
    if (!data_022539EC) {
        return FALSE;
    }
    func_ov03_0224B1A0(1);
    data_022539EC = FALSE;
    return TRUE;
}

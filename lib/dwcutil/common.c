/* common.c (ov03, 0x0222FACC): files, buttons and text by language and layout, for the Wi-Fi setup screen (common.c of Nintendo's DWC utility).
 * Our own C. Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
#include "ov03_util.h"

typedef struct {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} Ov03TextBox;

/* per language */
/* 0x0224F7EC */
const u32 FONT_FLAG[6] = { 0x480, 0x280, 0x280, 0x280, 0x280, 0x280 };
/* 0x0224F804 */
const Ov03Point C_MESSAGE_U[6] = { { 107, 34 }, { 108, 34 }, { 124, 34 }, { 93, 34 }, { 95, 34 }, { 125, 34 } };
/* 0x0224F7E4 */
const Ov03TextBox A_MESSAGE_U = { 13, 60, 230, 94 }; /* the message under a string */
/* 0x0224F7DC */
const Ov03TextBox common_A_MESSAGE = { 13, 40, 230, 112 }; /* the message alone */
/* 0x0224F7D4 */
const char LANG_TBL[] = "jefgis";
/* 0x022539F0 */
char common_file[0x40];

/* 0x0222FD00 DWCi_Char: 'x' stands for no language, 'y' for one file for all but Japanese */
char *DWCi_Char(const char *path)
{
    s32 language;

    strncpy(common_file, path, sizeof(common_file) - 1);
    if (path[5] == 'x') {
        return common_file;
    }
    language = DWCi_Language();
    if (path[5] == 'y' && language != 0) {
        return common_file;
    }
    common_file[5] = LANG_TBL[language];
    return common_file;
}

/* 0x0222FCB8 DWCi_CMNlLoadResource; s32 without a return, see ov03_util.h */
s32 DWCi_CMNlLoadResource(const char *path, void (*upload)(const void *src, u32 offset, u32 size))
{
    u32 size;
    void *data;

    data = DWCi_ARClReadEx(DWCi_Char(path), &size, 4);
    DC_FlushRange(data, size);
    upload(data, 0, size);
    DWCi_ARClRelease(data);
}

/* 0x0222FC68 DWCi_CMNlStep */
void DWCi_CMNlStep(s32 variant)
{
    u32 layout;

    DWCi_GetParam_(&layout, 0);
    if (layout == 1) {
        DWCi_STEPlBegin(variant);
    } else if (layout == 2) {
        DWCi_STEPlChange(variant);
    }
}

/* 0x0222FC30 DWCi_CMNlButton */
void DWCi_CMNlButton(s32 variant)
{
    u32 layout;

    DWCi_GetParam_(0, &layout);
    if (layout == 1) {
        DWCi_BTNlInit(variant);
    }
}

/* 0x0222FBB4 DWCi_CMNlMsgDraw */
void DWCi_CMNlMsgDraw(s32 msgIndex)
{
    Ov03Text *text = DWCi_FNTlFormBgEx(0, 0);
    u16 *str = DWCi_MSGlGet(DWCiMsgCmn, msgIndex);

    DWCi_FNTlDrawRect(text, common_A_MESSAGE.x, common_A_MESSAGE.y, common_A_MESSAGE.width, common_A_MESSAGE.height, 2,
                       DWCi_CMNlFontFlag(), str);
    DWCi_FNTlRenewBg(text);
}

/* 0x0222FAEC DWCi_CMNlMsgNameDraw */
void DWCi_CMNlMsgNameDraw(const void *str, s32 msgIndex)
{
    Ov03Text *text = DWCi_FNTlFormBgEx(0, 0);
    u16 *msg = DWCi_MSGlGet(DWCiMsgCmn, msgIndex);

    DWCi_FNTlDrawRect(text, A_MESSAGE_U.x, A_MESSAGE_U.y, A_MESSAGE_U.width, A_MESSAGE_U.height, 2,
                       DWCi_CMNlFontFlag(), msg);
    DWCi_FNTlDraw(text, C_MESSAGE_U[DWCi_Language()].x, C_MESSAGE_U[DWCi_Language()].y, 2, 0x209, str);
    DWCi_FNTlRenewBg(text);
}

/* 0x0222FACC DWCi_CMNlFontFlag */
u32 DWCi_CMNlFontFlag(void)
{
    return FONT_FLAG[DWCi_Language()];
}

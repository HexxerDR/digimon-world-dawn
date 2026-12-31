/* ov03_0222facc: files, buttons and text by language and layout, for the Wi-Fi setup screen (common.c of Nintendo's DWC utility).
 * Our own C. Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib_e.h"
#include "ov03_util.h"

typedef struct {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} Ov03TextBox;

/* per language */
const u32 data_0224F7EC[6] = { 0x480, 0x280, 0x280, 0x280, 0x280, 0x280 };
const Ov03Point data_0224F804[6] = { { 107, 34 }, { 108, 34 }, { 124, 34 }, { 93, 34 }, { 95, 34 }, { 125, 34 } };
const Ov03TextBox data_0224F7E4 = { 13, 60, 230, 94 }; /* the message under a string */
const Ov03TextBox data_0224F7DC = { 13, 40, 230, 112 }; /* the message alone */
const char data_0224F7D4[] = "jefgis";
char data_022539F0[0x40];

/* 0x0222FD00 DWCi_Char: 'x' stands for no language, 'y' for one file for all but Japanese */
char *func_ov03_0222FD00(const char *path)
{
    s32 language;

    sub_0201dc40(data_022539F0, path, sizeof(data_022539F0) - 1);
    if (path[5] == 'x') {
        return data_022539F0;
    }
    language = func_ov03_02233A78();
    if (path[5] == 'y' && language != 0) {
        return data_022539F0;
    }
    data_022539F0[5] = data_0224F7D4[language];
    return data_022539F0;
}

/* 0x0222FCB8 DWCi_CMNlLoadResource; s32 without a return, see ov03_util.h */
s32 func_ov03_0222FCB8(const char *path, void (*upload)(const void *src, u32 offset, u32 size))
{
    u32 size;
    void *data;

    data = func_ov03_02249F1C(func_ov03_0222FD00(path), &size, 4);
    sub_02005ce4(data, size);
    upload(data, 0, size);
    func_ov03_02249EE0(data);
}

/* 0x0222FC68 DWCi_CMNlStep */
void func_ov03_0222FC68(s32 variant)
{
    u32 layout;

    func_ov03_02233AC4(&layout, 0);
    if (layout == 1) {
        func_ov03_02245904(variant);
    } else if (layout == 2) {
        func_ov03_02245364(variant);
    }
}

/* 0x0222FC30 DWCi_CMNlButton */
void func_ov03_0222FC30(s32 variant)
{
    u32 layout;

    func_ov03_02233AC4(0, &layout);
    if (layout == 1) {
        func_ov03_0222F89C(variant);
    }
}

/* 0x0222FBB4 DWCi_CMNlMsgDraw */
void func_ov03_0222FBB4(s32 msgIndex)
{
    Ov03Text *text = func_ov03_0224B334(0, 0);
    u16 *str = func_ov03_022340AC(data_02253A7C, msgIndex);

    func_ov03_0224B034(text, data_0224F7DC.x, data_0224F7DC.y, data_0224F7DC.width, data_0224F7DC.height, 2,
                       func_ov03_0222FACC(), str);
    func_ov03_0224AF54(text);
}

/* 0x0222FAEC DWCi_CMNlMsgNameDraw */
void func_ov03_0222FAEC(const void *str, s32 msgIndex)
{
    Ov03Text *text = func_ov03_0224B334(0, 0);
    u16 *msg = func_ov03_022340AC(data_02253A7C, msgIndex);

    func_ov03_0224B034(text, data_0224F7E4.x, data_0224F7E4.y, data_0224F7E4.width, data_0224F7E4.height, 2,
                       func_ov03_0222FACC(), msg);
    func_ov03_0224B178(text, data_0224F804[func_ov03_02233A78()].x, data_0224F804[func_ov03_02233A78()].y, 2, 0x209, str);
    func_ov03_0224AF54(text);
}

/* 0x0222FACC DWCi_CMNlFontFlag */
u32 func_ov03_0222FACC(void)
{
    return data_0224F7EC[func_ov03_02233A78()];
}

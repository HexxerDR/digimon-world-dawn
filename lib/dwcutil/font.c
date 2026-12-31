/* ov03_0224af54: the text of the Wi-Fi setup screen (font.c of Nintendo's DWC utility): its two fonts, and canvases that are either the
 * characters of BG 0 of a screen or a block of sprite characters. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define SPRITE_TEXTS 32
#define CHAR_BYTES 0x20 /* a character of 8 x 8 pixels in 16 colours */

/* The text drawing of the NitroSystem library (g2d), in the older version of the ROM: only what is used here */
typedef struct {
    s8 left;
    u8 glyphWidth;
    s8 charWidth;
} Ov03CharWidths; /* NNSG2dCharWidths */

typedef struct {
    u8 fontType;
    s8 linefeed;
    u16 alterCharIndex; /* stands for the characters that the font lacks */
} Ov03FontInfo; /* NNSG2dFontInformation */

typedef struct {
    Ov03FontInfo *info;
    void *getGlyphIndex;
    u16 isOldVersion; /* its widths have no charWidth */
    u16 widthsSize;
} Ov03Font; /* NNSG2dFont */

typedef struct Ov03CharCanvas {
    u8 *chars;
    s32 width; /* both in characters */
    s32 height;
    u8 bitsPerPixel;
    u8 reserved[3];
    u32 param; /* 0x10 */
    void *drawGlyph;
    void (*clear)(const struct Ov03CharCanvas *canvas, s32 cl); /* 0x18 */
    void *clearArea;
} Ov03CharCanvas; /* NNSG2dCharCanvas */

typedef struct {
    const Ov03CharCanvas *canvas;
    const Ov03Font *font;
    s32 hSpace;
    s32 vSpace;
} Ov03TextCanvas; /* NNSG2dTextCanvas */

const Ov03CharWidths *sub_020c8448(const Ov03Font *font, u16 index); /* NNS_G2dFontGetCharWidthsFromIndex */
u16 sub_020c84ac(const Ov03Font *font, u16 ch); /* NNS_G2dFontFindGlyphIndex: 0xffff = not in the font */
void sub_020c850c(Ov03Font *font, void *file); /* NNS_G2dFontInitAuto */
s32 sub_020c8628(Ov03Oam *oam, s32 width, s32 height, s32 x, s32 y, s32 color, s32 charName, s32 vramMode); /* NNS_G2dArrangeOBJ1D */
s32 sub_020c8958(s32 width, s32 height); /* NNSi_G2dCalcRequiredOBJ */
void sub_020c8a24(void *screen, s32 width, s32 height, s32 left, s32 top, s32 screenWidth, s32 charNo, s32 palette); /* NNS_G2dMapScrToCharText */
void sub_020c8ae8(Ov03CharCanvas *canvas, void *chars, s32 width, s32 height, s32 colorMode); /* NNS_G2dCharCanvasInitForOBJ1D */
void sub_020c8b78(Ov03CharCanvas *canvas, void *chars, s32 width, s32 height, s32 colorMode); /* NNS_G2dCharCanvasInitForBG */
s32 sub_020c8bc0(const Ov03CharCanvas *canvas, const Ov03Font *font, s32 x, s32 y, s32 cl, u16 ch); /* NNS_G2dCharCanvasDrawChar */
void sub_020c99d0(const Ov03TextCanvas *text, s32 x, s32 y, s32 w, s32 h, s32 cl, u32 flags, const void *str); /* NNSi_G2dTextCanvasDrawTextRect */
void sub_020c9a84(const Ov03TextCanvas *text, s32 x, s32 y, s32 cl, u32 flags, const void *str); /* NNSi_G2dTextCanvasDrawText */

/* NNS_G2dTextCanvasInit */
static inline void TextCanvasInit(Ov03TextCanvas *text, const Ov03CharCanvas *canvas, const Ov03Font *font, s32 hSpace, s32 vSpace)
{
    text->canvas = canvas;
    text->font = font;
    text->hSpace = hSpace;
    text->vSpace = vSpace;
}

/* NNS_G2dFontGetGlyphIndex */
static inline u16 FontGetGlyphIndex(const Ov03Font *font, u16 ch)
{
    u16 index = sub_020c84ac(font, ch);

    return index != 0xffff ? index : font->info->alterCharIndex;
}

/* NNS_G2dFontGetCharWidth: an old font has no width of its own for the character (as in the library's 0x020C8BC0) */
static inline s32 FontGetCharWidth(const Ov03Font *font, u16 ch)
{
    const Ov03CharWidths *widths = sub_020c8448(font, FontGetGlyphIndex(font, ch));

    if (font->isOldVersion) {
        return widths->left + widths->glyphWidth;
    }
    return widths->charWidth;
}

/* nitro/gx/g2.h of the SDK, only what is used here */
static inline void G2_BG0Mosaic(BOOL enable)
{
    if (enable) {
        reg_G2_BG0CNT |= 0x40;
    } else {
        reg_G2_BG0CNT &= ~0x40;
    }
}

static inline void G2S_BG0Mosaic(BOOL enable)
{
    if (enable) {
        reg_G2S_DB_BG0CNT |= 0x40;
    } else {
        reg_G2S_DB_BG0CNT &= ~0x40;
    }
}

static inline void G2_SetBG0Control(s32 screenSize, s32 colorMode, s32 screenBase, s32 charBase, s32 extPltt)
{
    reg_G2_BG0CNT = (u16)((reg_G2_BG0CNT & 0x43) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) | (charBase << 2) |
                          (extPltt << 13));
}

static inline void G2S_SetBG0Control(s32 screenSize, s32 colorMode, s32 screenBase, s32 charBase, s32 extPltt)
{
    reg_G2S_DB_BG0CNT = (u16)((reg_G2S_DB_BG0CNT & 0x43) | (screenSize << 14) | (colorMode << 7) | (screenBase << 8) |
                              (charBase << 2) | (extPltt << 13));
}

struct Ov03Text {
    Ov03CharCanvas canvas;
    Ov03TextCanvas text; /* 0x20 */
    void *buffer; /* 0x30: the characters of a background, or the block (Ov03VNode) of the sprites' */
    union {
        Ov03Task *task; /* background: copies the characters */
        struct {
            u16 charName;
            u8 width;
            u8 height;
        } sprite;
    } u; /* 0x34 */
};

typedef struct {
    Ov03Font fonts[2];
    Ov03Text spriteTexts[SPRITE_TEXTS]; /* 0x18 */
    Ov03Text bgTexts[2]; /* 0x718: by screen */
    Ov03Stack *unused; /* 0x788: of spriteTexts */
    void *files[2]; /* 0x78c */
    u8 changed[2]; /* 0x794: by screen */
} Ov03TextWork;

typedef struct {
    u16 width;
    u16 height;
} Ov03TextSize;

const char *data_022514E8[2] = { "msg/lc_m.NFTR.l", "msg/lc_s.NFTR.l" };

const Ov03TextSize data_02250274[2] = { { 32, 24 }, { 32, 12 } }; /* of the backgrounds, by screen */
const u16 data_02250270[2] = { 0, 0x180 }; /* their first character */

Ov03TextWork *data_02253BA4;

void func_ov03_0224B134(Ov03Text *text, s32 x, s32 y, s32 cl, u16 ch, s32 font);
void func_ov03_0224B25C(Ov03Task *task, void *arg);

/* 0x0224B614 DWCi_FNTlInit */
void func_ov03_0224B614(void)
{
    s32 i;

    data_02253BA4 = func_ov03_0224BB48(sizeof(Ov03TextWork), 4);
    data_02253BA4->unused = func_ov03_0224AB98(SPRITE_TEXTS, data_02253BA4->spriteTexts, sizeof(Ov03Text));
    for (i = 0; i < 2; i++) {
        data_02253BA4->files[i] = func_ov03_02249F1C(data_022514E8[i], 0, 4);
        sub_020c850c(&data_02253BA4->fonts[i], data_02253BA4->files[i]);
    }
}

/* 0x0224B5C4 DWCi_FNTlEnd */
void func_ov03_0224B5C4(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        func_ov03_02249EE0(data_02253BA4->files[i]);
    }
    func_ov03_0224AB74(data_02253BA4->unused);
    func_ov03_0224BAD4(&data_02253BA4);
}

/* 0x0224B4E8 DWCi_FNTlFormEx: a text of sprites */
Ov03Text *func_ov03_0224B4E8(s32 screen, s32 width, s32 height, s16 fromFront, s32 *objCount, s32 font)
{
    Ov03Text *text;
    u8 *chars;
    u32 charName;

    text = func_ov03_0224AABC(data_02253BA4->unused);
    text->u.sprite.width = width;
    text->u.sprite.height = height;
    text->buffer = func_ov03_0224C6AC(screen, width * height, fromFront, &charName);
    text->u.sprite.charName = charName;
    *objCount = sub_020c8958(width, height);
    chars = (u8 *)(screen == 1 ? 0x06600000 : 0x06400000);
    chars += charName * 0x80;
    sub_020c8ae8(&text->canvas, chars, width, height, 4);
    text->canvas.clear(&text->canvas, 0);
    TextCanvasInit(&text->text, &text->canvas, &data_02253BA4->fonts[font], 1, 1);
    return text;
}

/* 0x0224B4BC DWCi_FNTlDelete */
void func_ov03_0224B4BC(Ov03Text *text)
{
    func_ov03_0224C664(text->buffer);
    func_ov03_0224AB14(data_02253BA4->unused, text);
}

/* 0x0224B334 DWCi_FNTlFormBgEx: the text on BG 0 of a screen */
Ov03Text *func_ov03_0224B334(s32 screen, s32 font)
{
    Ov03Text *text;
    u16 height;
    u16 width;
    void *map;

    height = data_02250274[screen].height;
    width = data_02250274[screen].width;
    text = &data_02253BA4->bgTexts[screen];
    text->buffer = func_ov03_0224BB48(width * height * CHAR_BYTES, 0x20);
    if (screen == 1) {
        G2S_BG0Mosaic(0);
        G2S_SetBG0Control(0, 0, 12, 0, 0);
    } else {
        G2_BG0Mosaic(0);
        G2_SetBG0Control(0, 0, 12, 0, 0);
    }
    sub_020c8b78(&text->canvas, text->buffer, width, height, 4);
    TextCanvasInit(&text->text, &text->canvas, &data_02253BA4->fonts[font], 1, 1);
    if (screen == 1) {
        map = sub_020027a0();
    } else {
        map = sub_020027c0();
    }
    sub_020c8a24(map, width, height, 0, 0, 32, data_02250270[screen], 15);
    func_ov03_0224B01C(text, 0);
    text->u.task = func_ov03_0224CD08(1, func_ov03_0224B25C, &data_02253BA4->changed[screen], 200);
    return text;
}

/* 0x0224B25C: copies the characters of a background that has changed */
void func_ov03_0224B25C(Ov03Task *task, void *arg)
{
    u8 *changed = arg;
    s32 size;

    if (*changed) {
        if (changed == &data_02253BA4->changed[0]) {
            size = data_02250274[0].width * data_02250274[0].height * CHAR_BYTES;
            sub_02005ce4(data_02253BA4->bgTexts[0].buffer, size);
            sub_020030f4(data_02253BA4->bgTexts[0].buffer, data_02250270[0] * CHAR_BYTES, size);
        } else {
            size = data_02250274[1].width * data_02250274[1].height * CHAR_BYTES;
            sub_02005ce4(data_02253BA4->bgTexts[1].buffer, size);
            sub_0200308c(data_02253BA4->bgTexts[1].buffer, data_02250270[1] * CHAR_BYTES, size);
        }
        *changed = 0;
    }
}

/* 0x0224B1CC DWCi_FNTlDeleteBg. A mistake of the original: for the sub screen too it clears characters of the main screen. */
void func_ov03_0224B1CC(Ov03Text *text)
{
    func_ov03_0224CC48(1, text->u.task);
    if (text == &data_02253BA4->bgTexts[0]) {
        sub_02007444(0, sub_02002500(), data_02250274[0].width * data_02250274[0].height * CHAR_BYTES);
    } else {
        sub_02007444(0, sub_02002500(), data_02250274[1].width * data_02250274[1].height * CHAR_BYTES);
    }
    func_ov03_0224BAD4(&text->buffer);
}

/* 0x0224B1A0 DWCi_FNTlDeleteBgLcd */
void func_ov03_0224B1A0(s32 screen)
{
    func_ov03_0224B1CC(&data_02253BA4->bgTexts[screen]);
}

/* 0x0224B178 DWCi_FNTlDraw */
void func_ov03_0224B178(Ov03Text *text, s32 x, s32 y, s32 cl, u32 flags, const void *str)
{
    sub_020c9a84(&text->text, x, y, cl, flags, str);
}

/* 0x0224B134 DWCi_FNTlDrawCharEx */
void func_ov03_0224B134(Ov03Text *text, s32 x, s32 y, s32 cl, u16 ch, s32 font)
{
    sub_020c8bc0(&text->canvas, &data_02253BA4->fonts[font], x, y, cl, ch);
}

/* 0x0224B06C DWCi_FNTlDrawStringEx: every character in the middle of a column of the given width */
void func_ov03_0224B06C(Ov03Text *text, s32 x, s32 y, s32 cl, s32 width, const u16 *str, s32 font)
{
    while (*str != 0) {
        s32 charWidth = FontGetCharWidth(&data_02253BA4->fonts[font], *str);

        func_ov03_0224B134(text, x + ((width - charWidth) >> 1), y, cl, *str, font);
        str++;
        x += width;
    }
}

/* 0x0224B034 DWCi_FNTlDrawRect */
void func_ov03_0224B034(Ov03Text *text, s32 x, s32 y, s32 w, s32 h, s32 cl, u32 flags, const void *str)
{
    sub_020c99d0(&text->text, x, y, w, h, cl, flags, str);
}

/* 0x0224B01C DWCi_FNTlClear */
void func_ov03_0224B01C(Ov03Text *text, s32 cl)
{
    text->canvas.clear(&text->canvas, cl);
}

/* 0x0224AF84 DWCi_FNTlDisp */
void func_ov03_0224AF84(Ov03Text *text, s32 x, s32 y, Ov03Cell *cell, s32 priority)
{
    Ov03Oam *oam = func_ov03_0224A620(cell, 0);

    func_ov03_0224A560(cell, -1, 0, 0);
    func_ov03_0224A4D8(cell, -1, 0, 15);
    func_ov03_0224A358(cell, -1, priority);
    sub_020c8628(oam, text->u.sprite.width, text->u.sprite.height, x, y, 0, text->u.sprite.charName, 2);
}

/* 0x0224AF54 DWCi_FNTlRenewBg */
void func_ov03_0224AF54(Ov03Text *text)
{
    if (text == &data_02253BA4->bgTexts[0]) {
        data_02253BA4->changed[0] = 1;
    } else {
        data_02253BA4->changed[1] = 1;
    }
}

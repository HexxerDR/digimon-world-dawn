/* font.c (ov03, 0x0224AF54): the text of the Wi-Fi setup screen (font.c of Nintendo's DWC utility): its two fonts, and canvases that are either the
 * characters of BG 0 of a screen or a block of sprite characters. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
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

const Ov03CharWidths *NNS_G2dFontGetCharWidthsFromIndex(const Ov03Font *font, u16 index); /* NNS_G2dFontGetCharWidthsFromIndex */
u16 NNS_G2dFontFindGlyphIndex(const Ov03Font *font, u16 ch); /* NNS_G2dFontFindGlyphIndex: 0xffff = not in the font */
void NNS_G2dFontInitUTF16(Ov03Font *font, void *file); /* NNS_G2dFontInitAuto */
s32 NNS_G2dArrangeOBJ1D(Ov03Oam *oam, s32 width, s32 height, s32 x, s32 y, s32 color, s32 charName, s32 vramMode); /* NNS_G2dArrangeOBJ1D */
s32 NNSi_G2dCalcRequiredOBJ(s32 width, s32 height); /* NNSi_G2dCalcRequiredOBJ */
void NNS_G2dMapScrToCharText(void *screen, s32 width, s32 height, s32 left, s32 top, s32 screenWidth, s32 charNo, s32 palette); /* NNS_G2dMapScrToCharText */
void NNS_G2dCharCanvasInitForOBJ1D(Ov03CharCanvas *canvas, void *chars, s32 width, s32 height, s32 colorMode); /* NNS_G2dCharCanvasInitForOBJ1D */
void NNS_G2dCharCanvasInitForBG(Ov03CharCanvas *canvas, void *chars, s32 width, s32 height, s32 colorMode); /* NNS_G2dCharCanvasInitForBG */
s32 NNS_G2dCharCanvasDrawChar(const Ov03CharCanvas *canvas, const Ov03Font *font, s32 x, s32 y, s32 cl, u16 ch); /* NNS_G2dCharCanvasDrawChar */
void NNSi_G2dTextCanvasDrawTextRect(const Ov03TextCanvas *text, s32 x, s32 y, s32 w, s32 h, s32 cl, u32 flags, const void *str); /* NNSi_G2dTextCanvasDrawTextRect */
void NNSi_G2dTextCanvasDrawText(const Ov03TextCanvas *text, s32 x, s32 y, s32 cl, u32 flags, const void *str); /* NNSi_G2dTextCanvasDrawText */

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
    u16 index = NNS_G2dFontFindGlyphIndex(font, ch);

    return index != 0xffff ? index : font->info->alterCharIndex;
}

/* NNS_G2dFontGetCharWidth: an old font has no width of its own for the character (as in the library's 0x020C8BC0) */
static inline s32 FontGetCharWidth(const Ov03Font *font, u16 ch)
{
    const Ov03CharWidths *widths = NNS_G2dFontGetCharWidthsFromIndex(font, FontGetGlyphIndex(font, ch));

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

/* 0x022514E8 */
const char *FONT_FILE[2] = { "msg/lc_m.NFTR.l", "msg/lc_s.NFTR.l" };

/* 0x02250274 */
const Ov03TextSize S_CANV[2] = { { 32, 24 }, { 32, 12 } }; /* of the backgrounds, by screen */
/* 0x02250270 */
const u16 START_CHR[2] = { 0, 0x180 }; /* their first character */

/* 0x02253BA4 */
Ov03TextWork *MemFont;

void DWCi_FNTlDrawCharEx(Ov03Text *text, s32 x, s32 y, s32 cl, u16 ch, s32 font);
void font_taskLoad(Ov03Task *task, void *arg);

/* 0x0224B614 DWCi_FNTlInit */
void DWCi_FNTlInit(void)
{
    s32 i;

    MemFont = DWCi_HEAPlAlloc(sizeof(Ov03TextWork), 4);
    MemFont->unused = DWCi_QUElFormEx(SPRITE_TEXTS, MemFont->spriteTexts, sizeof(Ov03Text));
    for (i = 0; i < 2; i++) {
        MemFont->files[i] = DWCi_ARClReadEx(FONT_FILE[i], 0, 4);
        NNS_G2dFontInitUTF16(&MemFont->fonts[i], MemFont->files[i]);
    }
}

/* 0x0224B5C4 DWCi_FNTlEnd */
void DWCi_FNTlEnd(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        DWCi_ARClRelease(MemFont->files[i]);
    }
    DWCi_QUElDelete(MemFont->unused);
    DWCi_HEAPlFree_(&MemFont);
}

/* 0x0224B4E8 DWCi_FNTlFormEx: a text of sprites */
Ov03Text *DWCi_FNTlFormEx(s32 screen, s32 width, s32 height, s16 fromFront, s32 *objCount, s32 font)
{
    Ov03Text *text;
    u8 *chars;
    u32 charName;

    text = DWCi_QUElPopBack(MemFont->unused);
    text->u.sprite.width = width;
    text->u.sprite.height = height;
    text->buffer = DWCi_OVRlAlloc(screen, width * height, fromFront, &charName);
    text->u.sprite.charName = charName;
    *objCount = NNSi_G2dCalcRequiredOBJ(width, height);
    chars = (u8 *)(screen == 1 ? 0x06600000 : 0x06400000);
    chars += charName * 0x80;
    NNS_G2dCharCanvasInitForOBJ1D(&text->canvas, chars, width, height, 4);
    text->canvas.clear(&text->canvas, 0);
    TextCanvasInit(&text->text, &text->canvas, &MemFont->fonts[font], 1, 1);
    return text;
}

/* 0x0224B4BC DWCi_FNTlDelete */
void DWCi_FNTlDelete(Ov03Text *text)
{
    DWCi_OVRlFree(text->buffer);
    DWCi_QUElPushBack(MemFont->unused, text);
}

/* 0x0224B334 DWCi_FNTlFormBgEx: the text on BG 0 of a screen */
Ov03Text *DWCi_FNTlFormBgEx(s32 screen, s32 font)
{
    Ov03Text *text;
    u16 height;
    u16 width;
    void *map;

    height = S_CANV[screen].height;
    width = S_CANV[screen].width;
    text = &MemFont->bgTexts[screen];
    text->buffer = DWCi_HEAPlAlloc(width * height * CHAR_BYTES, 0x20);
    if (screen == 1) {
        G2S_BG0Mosaic(0);
        G2S_SetBG0Control(0, 0, 12, 0, 0);
    } else {
        G2_BG0Mosaic(0);
        G2_SetBG0Control(0, 0, 12, 0, 0);
    }
    NNS_G2dCharCanvasInitForBG(&text->canvas, text->buffer, width, height, 4);
    TextCanvasInit(&text->text, &text->canvas, &MemFont->fonts[font], 1, 1);
    if (screen == 1) {
        map = G2S_GetBG0ScrPtr();
    } else {
        map = G2_GetBG0ScrPtr();
    }
    NNS_G2dMapScrToCharText(map, width, height, 0, 0, 32, START_CHR[screen], 15);
    DWCi_FNTlClear(text, 0);
    text->u.task = DWCi_TSKlForm(1, font_taskLoad, &MemFont->changed[screen], 200);
    return text;
}

/* 0x0224B25C taskLoad: copies the characters of a background that has changed */
void font_taskLoad(Ov03Task *task, void *arg)
{
    u8 *changed = arg;
    s32 size;

    if (*changed) {
        if (changed == &MemFont->changed[0]) {
            size = S_CANV[0].width * S_CANV[0].height * CHAR_BYTES;
            DC_FlushRange(MemFont->bgTexts[0].buffer, size);
            GX_LoadBG0Char(MemFont->bgTexts[0].buffer, START_CHR[0] * CHAR_BYTES, size);
        } else {
            size = S_CANV[1].width * S_CANV[1].height * CHAR_BYTES;
            DC_FlushRange(MemFont->bgTexts[1].buffer, size);
            GXS_LoadBG0Char(MemFont->bgTexts[1].buffer, START_CHR[1] * CHAR_BYTES, size);
        }
        *changed = 0;
    }
}

/* 0x0224B1CC DWCi_FNTlDeleteBg. A mistake of the original: for the sub screen too it clears characters of the main screen. */
void DWCi_FNTlDeleteBg(Ov03Text *text)
{
    DWCi_TSKlDeleteEx(1, text->u.task);
    if (text == &MemFont->bgTexts[0]) {
        MIi_CpuClear16(0, G2_GetBG0CharPtr(), S_CANV[0].width * S_CANV[0].height * CHAR_BYTES);
    } else {
        MIi_CpuClear16(0, G2_GetBG0CharPtr(), S_CANV[1].width * S_CANV[1].height * CHAR_BYTES);
    }
    DWCi_HEAPlFree_(&text->buffer);
}

/* 0x0224B1A0 DWCi_FNTlDeleteBgLcd */
void DWCi_FNTlDeleteBgLcd(s32 screen)
{
    DWCi_FNTlDeleteBg(&MemFont->bgTexts[screen]);
}

/* 0x0224B178 DWCi_FNTlDraw */
void DWCi_FNTlDraw(Ov03Text *text, s32 x, s32 y, s32 cl, u32 flags, const void *str)
{
    NNSi_G2dTextCanvasDrawText(&text->text, x, y, cl, flags, str);
}

/* 0x0224B134 DWCi_FNTlDrawCharEx */
void DWCi_FNTlDrawCharEx(Ov03Text *text, s32 x, s32 y, s32 cl, u16 ch, s32 font)
{
    NNS_G2dCharCanvasDrawChar(&text->canvas, &MemFont->fonts[font], x, y, cl, ch);
}

/* 0x0224B06C DWCi_FNTlDrawStringEx: every character in the middle of a column of the given width */
void DWCi_FNTlDrawStringEx(Ov03Text *text, s32 x, s32 y, s32 cl, s32 width, const u16 *str, s32 font)
{
    while (*str != 0) {
        s32 charWidth = FontGetCharWidth(&MemFont->fonts[font], *str);

        DWCi_FNTlDrawCharEx(text, x + ((width - charWidth) >> 1), y, cl, *str, font);
        str++;
        x += width;
    }
}

/* 0x0224B034 DWCi_FNTlDrawRect */
void DWCi_FNTlDrawRect(Ov03Text *text, s32 x, s32 y, s32 w, s32 h, s32 cl, u32 flags, const void *str)
{
    NNSi_G2dTextCanvasDrawTextRect(&text->text, x, y, w, h, cl, flags, str);
}

/* 0x0224B01C DWCi_FNTlClear */
void DWCi_FNTlClear(Ov03Text *text, s32 cl)
{
    text->canvas.clear(&text->canvas, cl);
}

/* 0x0224AF84 DWCi_FNTlDisp */
void DWCi_FNTlDisp(Ov03Text *text, s32 x, s32 y, Ov03Cell *cell, s32 priority)
{
    Ov03Oam *oam = DWCi_CELLlGetObj(cell, 0);

    DWCi_CELLlSetEffect(cell, -1, 0, 0);
    DWCi_CELLlSetPalette(cell, -1, 0, 15);
    DWCi_CELLlSetPriority(cell, -1, priority);
    NNS_G2dArrangeOBJ1D(oam, text->u.sprite.width, text->u.sprite.height, x, y, 0, text->u.sprite.charName, 2);
}

/* 0x0224AF54 DWCi_FNTlRenewBg */
void DWCi_FNTlRenewBg(Ov03Text *text)
{
    if (text == &MemFont->bgTexts[0]) {
        MemFont->changed[0] = 1;
    } else {
        MemFont->changed[1] = 1;
    }
}

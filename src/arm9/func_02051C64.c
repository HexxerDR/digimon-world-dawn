#include "types.h"

typedef struct Text02051C64 {
    s32 flags;          /* 0x00 */
    u8 pad4[4];
    u16 color;          /* 0x08 */
    u8 padA[2];
    u16 font;           /* 0x0C */
    s16 spacing;        /* 0x0E */
    u16 fixedWidth;     /* 0x10 */
    s16 width;          /* 0x12: tiles */
    s16 height;         /* 0x14 */
    s16 x;              /* 0x16: pixels */
    s16 y;              /* 0x18 */
    u8 pad1A[2];
    u8 *buffer;         /* 0x1C */
} Text02051C64;

typedef struct FontInfo02051C64 {
    u8 pad0[4];
    u16 width;          /* 0x04 */
    u16 height;         /* 0x06 */
} FontInfo02051C64;

typedef struct Font02051C64 {
    u8 pad0[0x18];
    FontInfo02051C64 *info;
} Font02051C64;

typedef struct TextState02051C64 {
    u8 pad0[4];
    u16 flags;          /* 0x04 */
} TextState02051C64;

extern TextState02051C64 g_arm9_021699E8;
extern u16 g_arm9_021699EC;
extern s32 g_arm9_0218EA0C;
extern u32 g_arm9_0218EA10;

Font02051C64 *sub_0204f324(s32 font);
u16 *sub_02052388(s32 font, u16 code);
Font02051C64 *sub_0204f2c8(s32 font);
u16 *sub_02052344(s32 font, u16 code);
u8 *sub_020c6d68(s32 heap, u32 size, s32 align);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);
void sub_02051654(u8 *dst, u16 color, s32 tiles);
void sub_0200745c(const void *src, void *dst, u32 size);
void sub_02051afc(u8 *buf, s32 tiles, s32 from, s32 to);
void sub_0205227c(u8 *buf, s32 tiles, s32 shift, u16 color);
void sub_020521bc(u8 *src, u8 *dst, u16 color, s32 tiles);
void sub_020807cc(void);
void sub_020c6d28(s32 heap, u8 *ptr);

#define TEXT_FLAG(bit) ((g_arm9_021699EC & (bit)) || (text->flags & (bit)))

s32 func_arm9_02051C64(Text02051C64 *text, u16 code)
{
    u8 *buf;
    s16 w;
    s16 tiles;
    s16 h;
    s16 col;
    s16 row;
    u16 font;
    Font02051C64 *info;
    u16 *glyph;
    s32 i;

    if ((g_arm9_021699E8.flags | text->flags) & 0x10) {
        font = 1;
    } else {
        font = text->font;
    }
    if (text->flags & 1) {
        info = sub_0204f324(font);
        glyph = sub_02052388(font, code);
    } else {
        info = sub_0204f2c8(font);
        glyph = sub_02052344(font, code);
    }
    w = info->info->width / 8;
    h = info->info->height / 8;

    if (text->x + *glyph > text->width * 8) {
        text->x = 0;
        text->y += h * 8;
    }
    if (text->y + h * 8 > text->height * 8) {
        text->x = 0;
        text->y = 0;
        return 0;
    }

    if (w + text->x / 8 < text->width) {
        tiles = w + 1;
    } else {
        tiles = w;
    }
    buf = sub_020c6d68(g_arm9_0218EA0C, tiles * 32, 4);
    if (buf != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u32 used = sub_020807f4();

        g_arm9_0218EA10 = (used > g_arm9_0218EA10) ? used : g_arm9_0218EA10;
    }

    col = text->x / 8;
    row = text->y / 8;
    for (i = 0; i < h; i++) {
        sub_02051654(buf, text->color, tiles);
        sub_0200745c(&glyph[i * w * 16 + 1], buf, w * 32);
        if (font == 2 || font == 3) {
            if (TEXT_FLAG(0x40)) {
                sub_02051afc(buf, w, 1, 10);
                sub_02051afc(buf, w, 2, 2);
            } else if (TEXT_FLAG(0x20)) {
                sub_02051afc(buf, w, 1, 9);
                sub_02051afc(buf, w, 2, 12);
            } else if (TEXT_FLAG(0x80)) {
                sub_02051afc(buf, w, 1, 8);
                sub_02051afc(buf, w, 2, 4);
            } else if (TEXT_FLAG(0x400)) {
                sub_02051afc(buf, w, 1, 5);
                sub_02051afc(buf, w, 2, 4);
            } else if (TEXT_FLAG(0x100)) {
                sub_02051afc(buf, w, 1, 14);
                sub_02051afc(buf, w, 2, 15);
            } else if (TEXT_FLAG(0x200)) {
                sub_02051afc(buf, w, 1, 11);
                sub_02051afc(buf, w, 2, 12);
            } else if (TEXT_FLAG(0x4000)) {
                sub_02051afc(buf, w, 1, 4);
                sub_02051afc(buf, w, 2, 5);
            } else if (TEXT_FLAG(0x8000)) {
                sub_02051afc(buf, w, 1, 6);
                sub_02051afc(buf, w, 2, 7);
            }
        }
        if (text->color != 0) {
            sub_02051afc(buf, w, 0, text->color);
        }
        sub_0205227c(buf, tiles, text->x % 8, text->color);
        sub_020521bc(text->buffer + (text->width * (row + i) + col) * 32, buf, text->color, tiles);
        sub_0200745c(buf, text->buffer + (text->width * (row + i) + col) * 32, tiles * 32);
    }

    if (text->flags & 2) {
        text->x += text->fixedWidth;
    } else {
        text->x += *(s16 *)glyph + text->spacing;
    }
    if (buf != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C, buf);
    return 1;
}
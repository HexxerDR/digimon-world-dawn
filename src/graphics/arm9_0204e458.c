/* Merged source file: arm9 0x0204E458-0x020537DC, 122 functions, with the file's own variables.
 * Windows on the background layers, their graphics, texts, message boxes and bars.
 *   .rodata 0x021181D4-0x021182FC  .data 0x0211E118-0x0211E298  .bss 0x021699E8-0x0216C0F8
 * Needs -ipa file (the .bss is one list sorted by size, and the ROM reaches the single variables from its start) and
 * -str noreuse (the path of font00.ntp stands three times in the ROM). */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/globals.h"
#include "shared/heap.h"
#include "shared/globals_c.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/arm9_args.h"

/* The parts of the graphics files that this file reads. */
typedef struct PaletteData {
    s32 format;
    s32 extended;
    u32 size;
    void *data;             /* 0x0c */
} PaletteData;

typedef struct FontData {
    u8 pad0[4];
    u16 width;              /* 0x04: of a letter, pixels */
    u16 height;             /* 0x06 */
    u16 glyphs[1];          /* 0x08: per letter its width and then its tiles */
} FontData;

/* A loaded graphic or font, 0x2c bytes. */
typedef struct Graphic {
    u16 flags;              /* 0x00: 1 = in use, 2 = place in video memory taken here, 4 = sub screen, 8 = second layer,
                             *       0x10 = font (no screen), 0x20 = extended palette */
    u16 id;                 /* 0x02 */
    u8 bg;                  /* 0x04 */
    u8 pad5;
    s16 tile;               /* 0x06 */
    s16 refs;               /* 0x08 */
    s16 palette;            /* 0x0a */
    s16 spacing;            /* 0x0c */
    u16 width;              /* 0x0e */
    u16 h10;
    u16 pad12;
    void *paletteFile;      /* 0x14 */
    FontData *font;         /* 0x18: or the file with the characters */
    void *screenFile;       /* 0x1c */
    PaletteData *colors;    /* 0x20 */
    void *chars;            /* 0x24 */
    u16 *screen;            /* 0x28: width, height, from [6] the tiles */
} Graphic;

/* A window, 0x48 bytes: two layers with the frame and the text. */
typedef struct Window {
    u16 flags;              /* 0x00: 1 = sub screen, 0x200 = moves, 0x400 = closes, 0x4000 / 0x8000 = draw frame / text */
    s8 textBg;              /* 0x02 */
    s8 frameBg;             /* 0x03 */
    u16 textFill;           /* 0x04 */
    u16 frameFill;          /* 0x06 */
    u16 textTile;           /* 0x08: places in video memory, 0xffff = none */
    u16 frameTile;          /* 0x0a */
    u16 objTile;            /* 0x0c */
    s16 x;                  /* 0x0e */
    s16 y;                  /* 0x10 */
    s16 w;                  /* 0x12 */
    s16 h;                  /* 0x14 */
    s16 targetX;            /* 0x16 */
    s16 targetY;            /* 0x18 */
    s16 stepX;              /* 0x1a */
    s16 stepY;              /* 0x1c */
    u8 pad1e[2];
    u16 *frame;             /* 0x20 */
    u16 *text;              /* 0x24 */
    u8 index;               /* 0x28 */
    u8 graphic;             /* 0x29 */
    s16 graphicX;           /* 0x2a */
    s16 graphicY;           /* 0x2c */
    u8 sprites[0x14];       /* 0x2e: 0xff = none */
    u8 pad42[2];
    void (*callback)(u16 flags, struct Window *window); /* 0x44 */
} Window;

/* What 0204F510 makes a window from, 0x30 bytes: WindowDesc of structs_e.h, but the last word is the callback that goes to
 * Window.callback. */
typedef struct WindowSetup {
    u16 flags;              /* 0x00: as Window, and 2 = no text layer, 4 = no frame layer, 8 = text layer from the graphic,
                             *       0x2000 = frame layer empty */
    u16 unk2;
    s32 x;                  /* 0x04 */
    s32 y;                  /* 0x08 */
    u8 graphic;             /* 0x0c */
    u8 unkD[3];
    s32 graphicX;           /* 0x10 */
    s32 graphicY;           /* 0x14 */
    s32 w;                  /* 0x18 */
    s32 h;                  /* 0x1c */
    u16 textFill;           /* 0x20 */
    u16 frameFill;          /* 0x22 */
    u16 textTiles;          /* 0x24: number of tiles, 0xffff = none */
    u16 frameTiles;         /* 0x26 */
    u16 objTiles;           /* 0x28 */
    u16 unk2A;
    void (*callback)(u16 flags, Window *window); /* 0x2c */
} WindowSetup;

/* A part of a screen that is copied to a background layer. */
typedef struct ScreenCopy {
    u8 bg;                  /* 0x00 */
    s16 firstTile;          /* 0x02 */
    s16 palette;            /* 0x04 */
    s16 x;                  /* 0x06 */
    s16 y;                  /* 0x08 */
    s16 srcX;               /* 0x0a */
    s16 srcY;               /* 0x0c */
    s16 w;                  /* 0x0e */
    s16 h;                  /* 0x10 */
    u16 *src;               /* 0x14 */
    s16 srcW;               /* 0x18 */
    s16 srcH;               /* 0x1a */
} ScreenCopy;

/* The files of a font and the values that go with it. */
typedef struct FontFiles {
    const char *palette;
    const char *font;
    s16 spacing;
    u16 width;
    u16 h10;
    u16 unkE;
} FontFiles;

typedef struct TilePos {
    s16 x;
    s16 y;
} TilePos;

/* Task of a message box: 02050654 (closes by itself), 02050D10 (main screen), 02050F48 (sub screen). */
typedef struct MessageBox {
    u8 task[0x1c];
    s32 state;              /* 0x1c */
    s32 timer;              /* 0x20 */
    s8 graphic;             /* 0x24 */
    u8 window;              /* 0x25 */
    u16 id;                 /* 0x26: third argument of 0205093C */
    u16 number;             /* 0x28 */
    u16 h2a;
    u16 h2c;
    u16 mode;               /* 0x2e: second argument of 0205093C */
    u16 sprite0;            /* 0x30: 0xffff = none */
    u16 sprite1;            /* 0x32 */
    u16 sprite2;            /* 0x34 */
    u16 pad36;
    s32 text;               /* 0x38 */
    s32 mosaicH;            /* 0x3c */
    s32 mosaicV;            /* 0x40 */
} MessageBox;

/* A text that is drawn into a buffer of tiles, 0x28 bytes. */
typedef struct Text {
    u32 flags;              /* 0x00: 1 = sub screen, 2 = fixed width, 4 = centred, 8 = to the right, 0x10 - 0x8000 colours,
                             *       0x1000 / 0x2000 = palette / colour given by the caller, 0x10000000 = map in the memory of
                             *       one frame, 0x20000000 / 0x40000000 / 0x80000000 = tile / map / buffer taken here */
    u16 bg;                 /* 0x04: background layer, 4 = sprites */
    u16 palette;            /* 0x06 */
    u16 color;              /* 0x08: of the background */
    u16 tile;               /* 0x0a: 0xffff = take new ones */
    u16 font;               /* 0x0c */
    s16 spacing;            /* 0x0e */
    u16 fixedWidth;         /* 0x10 */
    s16 width;              /* 0x12: tiles */
    s16 height;             /* 0x14 */
    s16 x;                  /* 0x16: pixels */
    s16 y;                  /* 0x18 */
    u16 pad1a;
    u16 *buffer;            /* 0x1c: 0 = take new memory, TEXT_FRAME_MEMORY = memory of one frame */
    u16 *map;               /* 0x20: the same. For sprites their OAM values */
    u16 priority;           /* 0x24 */
    u16 objPriority;        /* 0x26 */
} Text;

#define TEXT_FRAME_MEMORY ((void *)-1)

/* One sprite as the hardware takes it. */
typedef struct OamEntry {
    u16 attr0;
    u16 attr1;
    u16 attr2;
    u16 attr3;
} OamEntry;

typedef struct OamPos {
    u32 y : 8;
    u32 mode : 8;
    u32 x : 9;
    u32 size : 7;
    u16 attr2;
    u16 attr3;
} OamPos;

/* A bar with two values, 0xa4 bytes. */
typedef struct Gauge {
    u8 kind;                /* 0x00: row of the colour tables */
    u8 bg;                  /* 0x01: background layer, 4 = sprites */
    u16 tile;               /* 0x02: 0xffff = take new ones */
    u8 palette;             /* 0x04 */
    u8 backColor;           /* 0x05 */
    s8 width;               /* 0x06: tiles */
    u8 pad7;
    s32 value;              /* 0x08 */
    s32 value2;             /* 0x0c */
    s32 max;                /* 0x10 */
    u16 objPriority;        /* 0x14 */
    u16 priority;           /* 0x16 */
    s16 x;                  /* 0x18 */
    s16 y;                  /* 0x1a */
    OamPos oam[16];         /* 0x1c: for a background layer the tiles of the row */
    u8 flags;               /* 0x9c: 1 = tile taken here, 2 = sub screen */
    u8 pad9d[3];
    u8 *buffer;             /* 0xa0 */
} Gauge;

/* The compiler sorts all of these by size (-ipa file -str noreuse); the order inside one size follows from the order here.
 * This order gives the ROM's order of the 16 paths and of everything else (heap sort model); others would do so too. */
const FontFiles D_0211827C[8] = {
    { "/dat/font/font_b00.ntp", "/dat/font/font_b00.ntt", -1, 10, 2, 0 },
    { "/dat/font/font_dg.ntp", "/dat/font/font_dg.ntt", 0, 8, 1, 0 },
    { "/dat/font/font00.ntp", "/dat/font/font00.ntt", 0, 8, 1, 0 },
    { "/dat/font/font_n.ntp", "/dat/font/font_n.ntt", 0, 5, 1, 0 },
    { "/dat/font/font00.ntp", "/dat/font/font_s.ntt", 0, 4, 0, 0 },
    { "/dat/font/font00.ntp", "/dat/font/font_s2.ntt", 0, 5, 0, 0 },
    { "/dat/font/font_b01.ntp", "/dat/font/font_b01.ntt", 0, 16, 2, 0 },
    { "/dat/font/font_b02.ntp", "/dat/font/font_b02.ntt", 0, 16, 2, 0 }
};
/* Colours of the eight pixel rows of a bar, per kind: the first and the second value. */
const u8 D_021181EC[5][8] = {
    { 0, 1, 13, 15, 14, 13, 1, 0 },
    { 0, 1, 11, 15, 12, 11, 1, 0 },
    { 0, 0, 12, 14, 13, 12, 0, 0 },
    { 15, 13, 14, 13, 12, 12, 12, 15 },
    { 0, 0, 9, 11, 10, 9, 0, 0 }
};
const u8 D_02118214[5][8] = {
    { 0, 1, 2, 2, 2, 2, 1, 0 },
    { 0, 1, 3, 3, 3, 3, 1, 0 },
    { 0, 15, 1, 1, 1, 1, 15, 0 },
    { 15, 1, 3, 3, 3, 3, 1, 15 },
    { 0, 1, 2, 2, 2, 2, 1, 0 }
};
/* Palettes of the bars: kinds 0 and 1, kinds 2 to 4. */
const u16 D_0211823C[2][16] = {
    { 0, 0, 17474, 8484, 992, 992, 992, 992, 992, 992, 992, 32110, 32308, 20453, 27637, 31711 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 20453, 27637, 31711, 351, 511, 671, 32767 }
};
/* Places for a message box, chosen with an id of 0xffff, 0xfffe, ... */
const TilePos D_021181D4[6] = {
    { 0, 0 }, { 4, 0 }, { 9, 0 }, { 0, 16 }, { 4, 16 }, { 9, 16 }
};

s8 D_021699E8;                          /* layer of the frames, main screen */
s8 D_021699E9;                          /* layer of the texts, sub screen */
s8 D_021699EA;                          /* layer of the texts, main screen */
s8 D_021699EB;                          /* layer of the frames, sub screen */
u16 D_021699EC;                         /* text flags for all texts */
u16 D_021699EE;
Window D_02169A98[8];
u16 D_0216B0F8[0x800];                  /* screens of the windows, main screen */
u16 D_0216A0F8[0x800];                  /* screens of the windows, sub screen */
s32 D_021699F8;                         /* id of the message box that closes by itself */
s32 D_021699FC;                         /* id of the message box, sub screen */
s32 D_021699F0;                         /* id of the message box, main screen */
s32 D_021699F4;                         /* id of the task of the windows */
u16 D_02169A00[0xc];                    /* one bit each */
u16 *D_02169A18[0x10];                  /* ends of the taken parts of 0216A0F8 */
u16 *D_02169A58[0x10];                  /* ends of the taken parts of 0216B0F8 */
Graphic D_02169CD8[0x18];

void func_arm9_0204E528(void);
void func_arm9_0204E9E4(char *const *files, s8 id, s32 tile, s8 palette, u8 bg);
void func_arm9_0204EB04(char *const *files, s8 id, s32 tile, s8 palette, u8 bg);
s32 func_arm9_0204EDBC(s32 idx, s32 slot, s32 palette);
s32 func_arm9_0204EF08(s32 idx, s32 slot, s32 palette);
s32 func_arm9_0204F054(u32 id, s8 palette);
s32 func_arm9_0204F0B4(u32 id, s8 palette);
s8 func_arm9_0204F114(void);
s8 func_arm9_0204F148(u32 id, u8 bg);
s8 func_arm9_0204F1A4(u32 id, u8 bg);
void func_arm9_0204F384(s32 slot);
Graphic *func_arm9_0204F4FC(s32 i);
void func_arm9_0204F8AC(void);
u16 *func_arm9_0204F8FC(s32 n, u32 flags);
void func_arm9_0204F944(u16 *p, u32 flags);
Window *func_arm9_0204FBDC(s32 id);
void func_arm9_0205006C(u8 id, s8 graphic, Rect16 rect, s16 x, s16 y, u16 *dst);
void func_arm9_02050378(s32 id, s32 slot, s32 c, s32 d);
void func_arm9_02050654(void);
void func_arm9_0205093C(Rect16 *out, u16 idx, u16 mode);
Rect16 func_arm9_02050ACC(Rect16 r, s32 mode);
void func_arm9_02050D10(void);
void func_arm9_02050F48(void);
void func_arm9_02051330(Text *text);
void func_arm9_02051654(void *dst, u16 color, s32 n);
void func_arm9_0205167C(Text *text);
void func_arm9_020517E8(u8 id, s32 x, s32 y, s32 w, s32 h, u16 *str, s32 tile, s32 palette, u8 color, u16 font, u16 flags);
void func_arm9_02051AFC(u16 *p, s32 n, s32 from, s32 to);
void func_arm9_02051BC4(Text *text);
s32 func_arm9_02051C64(Text *text, u16 code);
void func_arm9_02052174(Text *text, u16 id);
void func_arm9_020521BC(u16 *src, u16 *dst, s32 color, s32 n);
void func_arm9_0205227C(u16 *buf, s32 n, s32 shift, u32 color);
u16 *func_arm9_02052344(u16 id, s32 code);
u16 *func_arm9_02052388(u16 id, s32 code);
void func_arm9_02052518(Text *text, s16 x, s16 y, s32 id);
void func_arm9_020525B0(Text *text, s32 x, s32 y, s32 id);
s32 func_arm9_02052A0C(Text *text, u16 *str, u16 idx, s32 limit);
u16 func_arm9_02052E3C(Text *text, u16 *str, s16 width);
void func_arm9_02053068(Gauge *o);
void func_arm9_02053660(u16 tile, u16 n, u16 *src);
void func_arm9_02053700(u16 tile, u16 n, u16 *src);

/* 0x0204E458 */
void func_arm9_0204E458(s8 a, s8 b)
{
    s32 i;

    D_021699F4 = sub_020824b8(sub_02082320(func_arm9_0204E528, 0x120));
    D_021699EA = a;
    D_021699E8 = b;
    D_021699E9 = a;
    D_021699EB = b;
    for (i = 0; i < 0x18; i++) {
        D_02169CD8[i].flags = 0;
    }
    for (i = 0; i < 8; i++) {
        D_02169A98[i].flags = 0;
    }
    func_arm9_0204F8AC();
    D_0213E2A0 = 0xffff;
    D_0213E2A4 = 0;
    D_021699F0 = 0;
    D_021699FC = 0;
    D_021699F4 = 0;
    D_021699F8 = 0;
    D_021699EC = 0;
    D_021699EE = 0;
    sub_02007528(D_02169A00, 0, 0x18);
}

/* 0x0204E528 */
void func_arm9_0204E528(void)
{
    ScreenCopy c;
    s32 i;
    Window *s;

    for (i = 0; i < 8; i++) {
        s = func_arm9_0204FBDC(i);
        if (s->flags != 0) {
            if (s->flags & 0x200) {
                if (s->frame != 0) {
                    if (s->flags & 1) {
                        sub_0204a984(s->frameBg, s->x, s->y, s->w, s->h, s->frameFill);
                    } else {
                        sub_0204a8e0(s->frameBg, s->x, s->y, s->w, s->h, s->frameFill);
                    }
                }
                if (s->text != 0) {
                    if (s->flags & 1) {
                        sub_0204a984(s->textBg, s->x, s->y, s->w, s->h, s->textFill);
                    } else {
                        sub_0204a8e0(s->textBg, s->x, s->y, s->w, s->h, s->textFill);
                    }
                }
                if (s->stepX == 0) {
                    s->x = s->targetX;
                } else if (s->x < s->targetX) {
                    s->x = s->x + s->stepX;
                    if (s->x > s->targetX) s->x = s->targetX;
                } else {
                    s->x = s->x - s->stepX;
                    if (s->x < s->targetX) s->x = s->targetX;
                }
                if (s->stepY == 0) {
                    s->y = s->targetY;
                } else if (s->y < s->targetY) {
                    s->y = s->y + s->stepY;
                    if (s->y > s->targetY) s->y = s->targetY;
                } else {
                    s->y = s->y - s->stepY;
                    if (s->y < s->targetY) s->y = s->targetY;
                }
                if (s->x == s->targetX && s->y == s->targetY) {
                    s->flags &= ~0x200;
                }
                s->flags |= 0xc000;
            }
            if (s->callback != 0) {
                s->callback(s->flags, s);
            }
            if ((s->flags & 0x4000) && s->frame != 0) {
                c.bg = s->frameBg;
                c.firstTile = 0;
                c.palette = 0;
                c.x = s->x;
                c.y = s->y;
                c.srcX = 0;
                c.srcY = 0;
                c.w = s->w;
                c.h = s->h;
                c.src = s->frame;
                c.srcW = s->w;
                c.srcH = s->h;
                if (s->flags & 1) {
                    sub_0204a3d0(&c);
                } else {
                    sub_0204a3a4(&c);
                }
            }
            if ((s->flags & 0x8000) && s->text != 0) {
                c.bg = s->textBg;
                c.firstTile = 0;
                c.palette = 0;
                c.x = s->x;
                c.y = s->y;
                c.srcX = 0;
                c.srcY = 0;
                c.w = s->w;
                c.h = s->h;
                c.src = s->text;
                c.srcW = s->w;
                c.srcH = s->h;
                if (s->flags & 1) {
                    sub_0204a3d0(&c);
                } else {
                    sub_0204a3a4(&c);
                }
            }
            s->flags &= ~0xc000;
        }
    }
}

/* 0x0204E82C */
void func_arm9_0204E82C(s32 p0, s32 p1)
{
    D_021699EA = p0;
    D_021699E8 = p1;
    D_021699EC = 0;
}

/* 0x0204E848 */
void func_arm9_0204E848(s32 p0, s32 p1)
{
    D_021699E9 = p0;
    D_021699EB = p1;
    D_021699EC = 0;
}

/* 0x0204E864 */
void func_arm9_0204E864(s8 *p0, s8 *p1)
{
    *p0 = D_021699EA;
    *p1 = D_021699E8;
}

/* 0x0204E880 */
void func_arm9_0204E880(s8 *p0, s8 *p1)
{
    *p0 = D_021699E9;
    *p1 = D_021699EB;
}

/* 0x0204E89C */
void func_arm9_0204E89C(char *const *files, s8 id, s32 tile, s8 palette)
{
    func_arm9_0204E9E4(files, id, tile, palette, D_021699E8);
}

/* 0x0204E8B8 */
void func_arm9_0204E8B8(char *const *files, s8 id, s32 tile, s8 palette)
{
    func_arm9_0204EB04(files, id, tile, palette, D_021699EB);
}

/* 0x0204E8D4 */
/* Result of this one and of 0204E95C: s32, UNDECIDABLE beyond "likely" (ruling in arm9_game.h: only 020E946C needs it). The ROM cuts it to s8 here (+0x70 lsl, +0x78 asr) */
s32 func_arm9_0204E8D4(s32 h, s32 a, s32 b)
{
    s32 r;
    Graphic *o;

    r = func_arm9_0204F148(h, D_021699E8);
    if (r == -1) {
        r = func_arm9_0204F114();
    }
    o = func_arm9_0204F4FC(r);
    func_arm9_0204E9E4(sub_0205adf0(h), r, a, b, D_021699E8);
    o->id = h;
    return (s8)r;
}

/* 0x0204E95C */
s32 func_arm9_0204E95C(s32 h, s32 a, s32 b)
{
    s32 r;
    Graphic *o;

    r = func_arm9_0204F1A4(h, D_021699EB);
    if (r == -1) {
        r = func_arm9_0204F114();
    }
    o = func_arm9_0204F4FC(r);
    func_arm9_0204EB04(sub_0205adf0(h), r, a, b, D_021699EB);
    o->id = h;
    return (s8)r;
}

/* 0x0204E9E4 */
void func_arm9_0204E9E4(char *const *h, s8 id, s32 a, s8 b, u8 c)
{
    Graphic *o = func_arm9_0204F4FC(id);

    if ((o->flags & 1) != 0) {
        o->refs = o->refs + 1;
        return;
    }
    o->flags = 1;
    o->id = 0xffff;
    o->refs = 1;
    o->bg = c;
    o->font = sub_02081ebc(&o->chars, h[1]);
    o->paletteFile = 0;
    o->screenFile = 0;
    if (h[2] != 0) {
        o->screenFile = sub_02081fb8(&o->screen, h[2]);
        if (a == -1) {
            o->flags = o->flags | 2;
        }
        o->tile = sub_0204a32c(c, a, o->chars);
        o->font = 0;
    } else {
        o->flags = o->flags | 0x10;
    }
    if (b < 0) {
        o->palette = -b;
        return;
    }
    o->palette = b;
    if (*h != 0) {
        u32 t;
        PaletteData *w;
        o->paletteFile = sub_02081f64(&o->colors, *h);
        t = sub_0207e2e4(o->paletteFile, o->colors);
        w = o->colors;
        sub_0204cba0(b << 4, t >> 1, w->data);
        o->paletteFile = 0;
    }
}

/* 0x0204EB04 */
void func_arm9_0204EB04(char *const *files, s8 id, s32 a, s8 palSlot, u8 screen)
{
    Graphic *o = func_arm9_0204F4FC(id);
    u32 size;

    if (o->flags & 1) {
        o->refs++;
        return;
    }
    o->flags = 5;
    o->id = 0xffff;
    o->refs = 1;
    o->bg = screen;
    o->font = sub_02081ebc(&o->chars, files[1]);
    o->paletteFile = 0;
    o->screenFile = 0;
    if (files[2] != 0) {
        o->screenFile = sub_02081fb8(&o->screen, files[2]);
        if (a == -1) {
            o->flags |= 2;
        }
        o->tile = sub_0204a368(screen, a, o->chars);
        o->font = 0;
    } else {
        o->flags |= 0x10;
    }
    if (palSlot < 0) {
        o->palette = -palSlot;
        return;
    }
    o->palette = palSlot;
    if (files[0] != 0) {
        o->paletteFile = sub_02081f64(&o->colors, files[0]);
        size = sub_0207e2e4(o->paletteFile, o->colors);
        sub_0204cbb4(palSlot << 4, size >> 1, o->colors->data);
        o->paletteFile = 0;
    }
}

/* 0x0204EC2C */
void func_arm9_0204EC2C(char *const *a, s8 b, s32 c, s8 d)
{
    Graphic *p;
    p = func_arm9_0204F4FC(b);
    func_arm9_0204E9E4(a, b, c, d, D_021699EA);
    p->flags |= 8;
}

/* 0x0204EC88 */
void func_arm9_0204EC88(char *const *a, s8 b, s32 c, s8 d)
{
    Graphic *p;
    p = func_arm9_0204F4FC(b);
    func_arm9_0204EB04(a, b, c, d, D_021699E9);
    p->flags |= 8;
}

/* 0x0204ECE4 */
s8 func_arm9_0204ECE4(s32 a, s32 b, s32 c)
{
    s8 r;
    Graphic *p;
    r = func_arm9_0204F148(a, D_021699EA);
    if (r == -1) {
        r = func_arm9_0204F114();
    }
    p = func_arm9_0204F4FC(r);
    func_arm9_0204EC2C(sub_0205adf0(a), r, b, c);
    p->id = a;
    return r;
}

/* 0x0204ED50 */
s8 func_arm9_0204ED50(s32 a, s32 b, s32 c)
{
    s8 r;
    Graphic *p;
    r = func_arm9_0204F1A4(a, D_021699EA);
    if (r == -1) {
        r = func_arm9_0204F114();
    }
    p = func_arm9_0204F4FC(r);
    func_arm9_0204EC88(sub_0205adf0(a), r, b, c);
    p->id = a;
    return r;
}

/* 0x0204EDBC */
s32 func_arm9_0204EDBC(s32 idx, s32 slot, s32 p3)
{
    const FontFiles *t;
    Graphic *e;
    s32 r;
    u32 *q;

    t = &D_0211827C[idx];
    if (slot == -1) {
        r = func_arm9_0204F054(idx, p3);
        if (r != -1) {
            e = func_arm9_0204F4FC(r);
            e->refs = e->refs + 1;
            return r;
        }
        slot = func_arm9_0204F114();
    }
    e = func_arm9_0204F4FC(slot);
    e->refs = 1;
    e->flags = 0x11;
    e->tile = -1;
    e->palette = p3;
    e->spacing = t->spacing;
    e->width = t->width;
    e->h10 = t->h10;
    e->id = idx;
    e->font = 0;
    e->paletteFile = 0;
    e->screenFile = 0;
    if (t->font != 0) {
        e->font = sub_02081d00(t->font);
    }
    if (t->palette != 0 && p3 != -1) {
        q = e->paletteFile = sub_02081d00(t->palette);
        if (e->palette < 0x10) {
            sub_0204cba0(e->palette << 4, *q >> 1, q + 1);
        } else {
            e->flags |= 0x20;
            e->palette = e->palette - 0x10;
            sub_0204cba0(e->palette * 0x10 + 0x900, *q >> 1, q + 1);
        }
    }
    return slot;
}

/* 0x0204EF08 */
s32 func_arm9_0204EF08(s32 idx, s32 slot, s32 p3)
{
    const FontFiles *t;
    Graphic *e;
    s32 r;
    u32 *q;

    t = &D_0211827C[idx];
    if (slot == -1) {
        r = func_arm9_0204F0B4(idx, p3);
        if (r != -1) {
            e = func_arm9_0204F4FC(r);
            e->refs = e->refs + 1;
            return r;
        }
        slot = func_arm9_0204F114();
    }
    e = func_arm9_0204F4FC(slot);
    e->refs = 1;
    e->flags = 0x15;
    e->tile = -1;
    e->palette = p3;
    e->spacing = t->spacing;
    e->width = t->width;
    e->h10 = t->h10;
    e->id = idx;
    e->font = 0;
    e->paletteFile = 0;
    e->screenFile = 0;
    if (t->font != 0) {
        e->font = sub_02081d00(t->font);
    }
    if (t->palette != 0 && p3 != -1) {
        q = e->paletteFile = sub_02081d00(t->palette);
        if (e->palette < 0x10) {
            sub_0204cbb4(e->palette << 4, *q >> 1, q + 1);
        } else {
            e->flags |= 0x20;
            e->palette = e->palette - 0x10;
            sub_0204cbb4(e->palette * 0x10 + 0x900, *q >> 1, q + 1);
        }
    }
    return slot;
}

/* 0x0204F054 */
s32 func_arm9_0204F054(u32 id, s8 palette)
{
    s8 i = 0;
    do {
        Graphic *e = func_arm9_0204F4FC(i);
        u16 f = e->flags;
        if ((f & 1) != 0 && (f & 4) == 0 && (f & 0x10) != 0 && e->id == id) {
            break;
        }
        i = i + 1;
    } while (i < 0x18);
    if (i < 0x18) {
        return i;
    }
    return -1;
}

/* 0x0204F0B4 */
s32 func_arm9_0204F0B4(u32 id, s8 palette)
{
    s8 i = 0;
    do {
        Graphic *e = func_arm9_0204F4FC(i);
        u16 f = e->flags;
        if ((f & 1) != 0 && (f & 4) != 0 && (f & 0x10) != 0 && e->id == id) {
            break;
        }
        i = i + 1;
    } while (i < 0x18);
    if (i < 0x18) {
        return i;
    }
    return -1;
}

/* 0x0204F114 */
s8 func_arm9_0204F114(void)
{
    s8 i;
    Graphic *p;
    i = 0x17;
    do {
        p = func_arm9_0204F4FC(i);
        if ((p->flags & 1) == 0) {
            break;
        }
        i--;
    } while (i >= 0);
    return i;
}

/* 0x0204F148 */
s8 func_arm9_0204F148(u32 a, u8 b)
{
    s8 i;
    Graphic *p;
    i = 0;
    do {
        p = func_arm9_0204F4FC(i);
        if ((p->flags & 1) != 0) {
            if ((p->flags & 0x14) == 0 && p->id == a && p->bg == b) {
                return i;
            }
        }
        i++;
    } while (i < 0x18);
    return -1;
}

/* 0x0204F1A4 */
s8 func_arm9_0204F1A4(u32 a, u8 b)
{
    s8 i;
    Graphic *p;
    u16 f;
    for (i = 0; i < 0x18; i++) {
        p = func_arm9_0204F4FC(i);
        f = p->flags;
        if ((f & 1) && (f & 4) && (f & 0x10) == 0 && p->id == a && p->bg == b) {
            return i;
        }
    }
    return -1;
}

/* 0x0204F208 */
void func_arm9_0204F208(u32 key)
{
    s32 i = 0;
    do {
        Graphic *p = func_arm9_0204F4FC(i);
        u16 f = p->flags;
        if ((f & 1) && !(f & 4) && (f & 0x10) && p->id == key) {
            func_arm9_0204F384(i);
        }
        i++;
    } while (i < 0x18);
}

/* 0x0204F25C */
void func_arm9_0204F25C(u32 key)
{
    s32 i = 0;
    do {
        Graphic *p = func_arm9_0204F4FC(i);
        u16 f = p->flags;
        if ((f & 1) && (f & 4) && (f & 0x10) && p->id == key) {
            func_arm9_0204F384(i);
        }
        i++;
    } while (i < 0x18);
}

/* 0x0204F2B0 */
void func_arm9_0204F2B0(s32 slot)
{
    func_arm9_0204F384(slot);
}

/* 0x0204F2BC */
void func_arm9_0204F2BC(s32 slot)
{
    func_arm9_0204F384(slot);
}

/* 0x0204F2C8 */
Graphic *func_arm9_0204F2C8(u16 a)
{
    s32 i;
    Graphic *p;
    i = 0;
    do {
        p = func_arm9_0204F4FC(i);
        if ((p->flags & 1) != 0 && (p->flags & 0x10) != 0) {
            if ((p->flags & 4) == 0 && p->id == a) {
                break;
            }
        }
        i++;
    } while (i < 0x18);
    if (i == 0x18) {
        sub_02006fdc();
    }
    return p;
}

/* 0x0204F324 */
Graphic *func_arm9_0204F324(u16 id)
{
    s32 i = 0;
    Graphic *e;
    do {
        u16 f;
        e = func_arm9_0204F4FC(i);
        f = e->flags;
        if ((f & 1) != 0 && (f & 0x10) != 0 && (f & 4) != 0 && e->id == id) {
            break;
        }
        i++;
    } while (i < 0x18);
    if (i == 0x18) {
        sub_02006fdc();
    }
    return e;
}

/* 0x0204F384 */
void func_arm9_0204F384(s32 slot)
{
    Graphic *o = func_arm9_0204F4FC(slot);
    void *p;
    u16 f;

    if (o->flags == 0) {
        return;
    }
    o->refs = o->refs - 1;
    if (o->refs > 0) {
        return;
    }
    p = o->paletteFile;
    if (p != 0) {
        HeapFree(p);
    }
    p = o->font;
    if (p != 0) {
        HeapFree(p);
    }
    p = o->screenFile;
    if (p != 0) {
        HeapFree(p);
    }
    f = o->flags;
    if ((f & 2) != 0) {
        if ((f & 4) != 0) {
            if ((f & 8) != 0) {
                sub_0204b99c(D_021699E9, o->tile);
            } else {
                sub_0204b99c(D_021699EB, o->tile);
            }
        } else if ((f & 8) != 0) {
            sub_0204b934(D_021699EA, o->tile);
        } else {
            sub_0204b934(D_021699E8, o->tile);
        }
    }
    o->flags = 0;
}

/* 0x0204F4A4 */
void func_arm9_0204F4A4(s32 slot)
{
    func_arm9_0204F384(slot);
}

/* 0x0204F4B0 */
void func_arm9_0204F4B0(s32 p) {
    for (;;) {
        if (func_arm9_0204F4FC(p)->flags == 0) {
            return;
        }
        func_arm9_0204F4A4(p);
    }
}

/* 0x0204F4DC */
void func_arm9_0204F4DC(void)
{
    s32 i;
    for (i = 0; i < 0x18; i++) {
        func_arm9_0204F4B0(i);
    }
}

/* 0x0204F4FC */
Graphic *func_arm9_0204F4FC(s32 a)
{
    return &D_02169CD8[a];
}

/* 0x0204F510 */
u8 func_arm9_0204F510(WindowSetup *c)
{
    u8 i;
    Window *r;
    Graphic *a;
    s16 v;
    s32 j;

    i = 0;
    do {
        if (D_02169A98[i].flags == 0) {
            break;
        }
        i = i + 1;
    } while (i < 8);
    r = func_arm9_0204FBDC(i);
    r->flags = c->flags;
    r->index = i;
    if ((c->flags & 1) != 0) {
        r->textBg = D_021699E9;
        r->frameBg = D_021699EB;
    } else {
        r->textBg = D_021699EA;
        r->frameBg = D_021699E8;
    }
    r->textFill = c->textFill;
    r->frameFill = c->frameFill;
    r->x = c->x;
    r->y = c->y;
    r->w = c->w;
    r->h = c->h;
    r->targetX = 0;
    r->targetY = 0;
    r->stepX = 0;
    r->stepY = 0;
    r->graphic = c->graphic;
    r->graphicX = c->graphicX;
    r->graphicY = c->graphicY;
    r->callback = c->callback;
    r->textTile = 0xffff;
    r->frameTile = 0xffff;
    r->objTile = 0xffff;
    if ((c->flags & 1) != 0) {
        if (c->textTiles != 0xffff) {
            r->textTile = sub_0204b90c(r->textBg, c->textTiles);
        }
        if (c->frameTiles != 0xffff) {
            r->frameTile = sub_0204b90c(r->frameBg, c->frameTiles);
        }
        if (c->objTiles != 0xffff) {
            r->objTile = sub_0204baa0(4, c->objTiles);
        }
    } else {
        if (c->textTiles != 0xffff) {
            r->textTile = sub_0204b8e4(r->textBg, c->textTiles);
        }
        if (c->frameTiles != 0xffff) {
            r->frameTile = sub_0204b8e4(r->frameBg, c->frameTiles);
        }
        if (c->objTiles != 0xffff) {
            r->objTile = sub_0204ba28(4, c->objTiles);
        }
    }
    if ((c->flags & 4) != 0) {
        r->frame = 0;
    } else {
        r->frame = func_arm9_0204F8FC(c->w * c->h, c->flags);
        if ((c->flags & 0x2008) != 0) {
            sub_02007444(r->frameFill, r->frame, r->h * r->w * 2);
        } else {
            a = func_arm9_0204F4FC(r->graphic);
            v = 0;
            if (a->screen[0] > 0x100) {
                v++;
            }
            if (a->screen[1] > 0x100) {
                v += 2;
            }
            sub_0204add4(r->graphicX, r->graphicY, r->w, r->h, a->screen[0] / 8, a->screen + 6, r->frame, v, a->tile | (a->palette << 12));
        }
    }
    if ((c->flags & 2) != 0) {
        r->text = 0;
    } else {
        r->text = func_arm9_0204F8FC(c->w * c->h, c->flags);
        if ((c->flags & 8) != 0) {
            a = func_arm9_0204F4FC(r->graphic);
            v = 0;
            if (a->screen[0] > 0x100) {
                v++;
            }
            if (a->screen[1] > 0x100) {
                v += 2;
            }
            sub_0204add4(r->graphicX, r->graphicY, r->w, r->h, a->screen[0] / 8, a->screen + 6, r->text, v, a->tile | (a->palette << 12));
        } else {
            sub_02007444(r->textFill, r->text, r->h * r->w * 2);
        }
    }
    j = 0;
    do {
        r->sprites[j] = 0xff;
        j = j + 1;
    } while (j < 0x14);
    r->flags = r->flags | 0xc100;
    return i;
}

/* 0x0204F8AC */
void func_arm9_0204F8AC(void)
{
    s32 i = 0;
    do {
        D_02169A18[i] = 0;
        D_02169A58[i] = 0;
        i++;
    } while (i < 16);
    D_02169A18[0] = D_0216A0F8;
    D_02169A58[0] = D_0216B0F8;
}

/* 0x0204F8FC */
u16 *func_arm9_0204F8FC(s32 a, u32 flag)
{
    u16 **t;
    u16 *v;
    s32 i;

    if (flag & 1) {
        t = D_02169A18;
    } else {
        t = D_02169A58;
    }
    i = 15;
    do {
        if (t[i] != 0) break;
        i--;
    } while (i >= 0);
    v = t[i];
    if (i < 15) {
        t[i + 1] = v + a;
    }
    return v;
}

/* 0x0204F944 */
void func_arm9_0204F944(u16 *a, u32 b)
{
    u16 **t; u16 *x;
    s32 i;
    s32 j;
    if (b & 1) {
        t = D_02169A18;
    } else {
        t = D_02169A58;
    }
    for (i = 0; i < 16; i++) {
        x = t[i]; if (x != a) continue;
        j = i + 1;
        for (; j < 16; j++) {
            t[j] = 0;
        }
        return;
    }
}

/* 0x0204F99C */
void func_arm9_0204F99C(s32 id)
{
    Window *p;
    s32 i;
    u8 b;

    p = func_arm9_0204FBDC(id);
    if (p->flags == 0) {
        return;
    }
    if (p->callback != 0) {
        p->flags = p->flags | 0x400;
        p->callback(p->flags, p);
    }
    if (p->flags & 1) {
        if (p->textTile != 0xffff) {
            sub_0204b99c(p->textBg, p->textTile);
        }
        if (p->frameTile != 0xffff) {
            sub_0204b99c(p->frameBg, p->frameTile);
        }
        if (p->objTile != 0xffff) {
            sub_0204bb80(4, p->objTile);
        }
        i = 0;
        do {
            b = p->sprites[i];
            if (b != 0xff) {
                sub_0207ad14(b);
            }
            i = i + 1;
        } while (i < 0x14);
        if (p->frame != 0) {
            sub_0204a984(p->frameBg, p->x, p->y, p->w, p->h, p->frameFill);
        }
        if (p->text != 0) {
            sub_0204a984(p->textBg, p->x, p->y, p->w, p->h, p->textFill);
        }
    } else {
        if (p->textTile != 0xffff) {
            sub_0204b934(p->textBg, p->textTile);
        }
        if (p->frameTile != 0xffff) {
            sub_0204b934(p->frameBg, p->frameTile);
        }
        if (p->objTile != 0xffff) {
            sub_0204bb18(4, p->objTile);
        }
        i = 0;
        do {
            b = p->sprites[i];
            if (b != 0xff) {
                sub_0207ac54(b);
            }
            i = i + 1;
        } while (i < 0x14);
        if (p->frame != 0) {
            sub_0204a8e0(p->frameBg, p->x, p->y, p->w, p->h, p->frameFill);
        }
        if (p->text != 0) {
            sub_0204a8e0(p->textBg, p->x, p->y, p->w, p->h, p->textFill);
        }
    }
    if (p->frame != 0) {
        func_arm9_0204F944(p->frame, p->flags);
    }
    if (p->text != 0) {
        func_arm9_0204F944(p->text, p->flags);
    }
    p->flags = 0;
}

/* 0x0204FBBC */
void func_arm9_0204FBBC(void)
{
    s32 i;
    for (i = 0; i < 8; i++) {
        func_arm9_0204F99C(i);
    }
}

/* 0x0204FBDC */
Window *func_arm9_0204FBDC(s32 p0)
{
    if (p0 >= 8) { return 0; }
    return &D_02169A98[p0];
}

/* 0x0204FBF8 */
void func_arm9_0204FBF8(s32 a, s32 b, s32 c)
{
    Window *p;
    p = func_arm9_0204FBDC(a);
    p->targetX = b;
    p->targetY = c;
    p->stepX = 0;
    p->stepY = 0;
    p->flags = p->flags | 0xc200;
}

/* 0x0204FC2C */
void func_arm9_0204FC2C(u8 a, s32 b, s32 c, s32 d, s32 e)
{
    Window *p;
    p = func_arm9_0204FBDC(a);
    p->targetX = b;
    p->targetY = c;
    p->stepX = d;
    p->stepY = e;
    p->flags = p->flags | 0xc200;
}

/* 0x0204FC64 */
s32 func_arm9_0204FC64(u8 a) {
    Window *p = func_arm9_0204FBDC(a);
    if (p == 0 || (p->flags & 0x200) == 0) return 0;
    return 1;
}

/* 0x0204FC90 */
void func_arm9_0204FC90(s32 id, s32 x, s32 y, s32 w, s32 h, const u16 *src)
{
    Window *o;
    s32 j;
    s32 i;

    o = func_arm9_0204FBDC(id);
    if (o->frame == 0) {
        return;
    }
    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            o->frame[x + (y + j) * o->w + i] = src[j * w + i];
        }
    }
}

/* 0x0204FD1C */
void func_arm9_0204FD1C(s32 id, s32 x, s32 y, s32 w, s32 h, const u16 *src)
{
    Window *o;
    s32 j;
    s32 i;

    o = func_arm9_0204FBDC(id);
    if (o->text == 0) {
        return;
    }
    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            o->text[x + (y + j) * o->w + i] = src[j * w + i];
        }
    }
}

/* 0x0204FDA8 */
void func_arm9_0204FDA8(u8 id, s32 x, s16 y, s32 w, s16 h, s32 tile)
{
    Window *p;
    s32 i;
    s32 j;

    p = func_arm9_0204FBDC(id);
    if (p->frame == 0) {
        return;
    }
    if (x == -1) {
        x = 0;
    }
    if (y == -1) {
        y = 0;
    }
    if (w == -1) {
        w = p->w;
    }
    if (h == -1) {
        h = p->h;
    }
    if (tile == 0xffff) {
        tile = p->frameFill;
    }
    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            (p->frame + x)[p->w * (y + j) + i] = tile;
        }
    }
}

/* 0x0204FE74 */
void func_arm9_0204FE74(u8 id, s32 x, s16 y, s32 w, s16 h, s32 tile)
{
    Window *p;
    s32 i;
    s32 j;

    p = func_arm9_0204FBDC(id);
    if (p->text == 0) {
        return;
    }
    if (x == -1) {
        x = 0;
    }
    if (y == -1) {
        y = 0;
    }
    if (w == -1) {
        w = p->w;
    }
    if (h == -1) {
        h = p->h;
    }
    if (tile == 0xffff) {
        tile = p->textFill;
    }
    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            (p->text + x)[p->w * (y + j) + i] = tile;
        }
    }
}

/* 0x0204FF40 */
void func_arm9_0204FF40(s32 id)
{
    Window *p = func_arm9_0204FBDC(id);
    if (p->flags != 0) {
        p->flags = p->flags | 0xc000;
    }
}

/* 0x0204FF5C */
void func_arm9_0204FF5C(s32 id, s32 graphic, Rect16 rect, s32 x, s32 y)
{
    Window *p = func_arm9_0204FBDC(id);
    func_arm9_0205006C(id, graphic, rect, x, y, p->frame);
}

/* 0x0204FFE4 */
void func_arm9_0204FFE4(s32 id, s32 graphic, Rect16 rect, s32 x, s32 y)
{
    Window *p = func_arm9_0204FBDC(id);
    func_arm9_0205006C(id, graphic, rect, x, y, p->text);
}

/* 0x0205006C */
void func_arm9_0205006C(u8 id, s8 graphic, Rect16 rect, s16 x, s16 y, u16 *dst)
{
    Window *p;
    Graphic *g;
    s16 size;

    p = func_arm9_0204FBDC(id);
    if (graphic == -1) {
        graphic = p->graphic;
    }
    g = func_arm9_0204F4FC(graphic);
    size = 0;
    if (g->screen[0] > 0x100) {
        size += 1;
    }
    if (g->screen[1] > 0x100) {
        size += 2;
    }
    sub_0204ae50(rect, g->screen[0] / 8, g->screen + 6, x, y, p->w, dst, size, g->tile | (g->palette << 12));
}

/* 0x0205014C */
s32 func_arm9_0205014C(u16 a, s32 x, s32 y, s32 d, s32 e, s32 f, u16 g, s16 h, s32 id, s32 slot)
{
    Window *p;
    s32 i;
    s32 s;
    u8 *q;

    p = func_arm9_0204FBDC(id);
    if (p == 0) {
        return -1;
    }
    if (slot == -1) {
        for (i = 0; i < 0x14; i++) {
            if (p->sprites[i] == 0xff) {
                break;
            }
        }
        slot = (s8)i;
    }
    q = p->sprites;
    if (q[slot] != 0xff) {
        if (p->flags & 1) {
            sub_0207ad14(q[slot]);
        } else {
            sub_0207ac54(q[slot]);
        }
    }
    if (f < 0) {
        f = 0;
    }
    if (p->flags & 1) {
        s = sub_0207aaa8(a, x, y, (u16)d, e);
        sub_0207d298(s, g);
        sub_0207d358(s, f);
        sub_0207c078(s, h, -1);
    } else {
        s = sub_0207a944(a, x, y, d, e);
        sub_0207d260(s, g);
        sub_0207d320(s, f);
        sub_0207c034(s, h, -1);
    }
    q[slot] = s;
    return slot;
}

/* 0x020502A0 */
u8 func_arm9_020502A0(s32 id, s8 slot)
{
    Window *p = func_arm9_0204FBDC(id);
    if (p == 0 || p->sprites[slot] == 0xff) {
        return 0xff;
    }
    return p->sprites[slot];
}

/* 0x020502C4 */
void func_arm9_020502C4(u8 id, s32 slot)
{
    Window *p;
    u8 v;
    p = func_arm9_0204FBDC(id);
    if (p == 0) {
        return;
    }
    v = p->sprites[slot];
    if (v == 0xff) {
        return;
    }
    if (p->flags & 1) {
        sub_0207ad14(v);
    } else {
        sub_0207ac54(v);
    }
}

/* 0x02050304 */
void func_arm9_02050304(s32 id, s32 slot, s32 x, s32 y)
{
    Window *p = func_arm9_0204FBDC(id);
    u32 v;
    if (p != 0 && (v = p->sprites[slot]) != 0xff) {
        if (p->flags & 1) {
            sub_0207c3c8(v, (u16)x, (u16)y);
        } else {
            sub_0207c37c(v, (u16)x, (u16)y);
        }
    }
}

/* 0x02050368 */
void func_arm9_02050368(s32 id, s32 slot, s32 c)
{
    func_arm9_02050378(id, slot, c, -1);
}

/* 0x02050378 */
void func_arm9_02050378(s32 id, s32 slot, s32 c, s32 d)
{
    Window *p = func_arm9_0204FBDC(id);
    u32 v;
    if (p != 0 && (v = p->sprites[slot]) != 0xff) {
        if (p->flags & 1) {
            sub_0207c078(v, (s16)c, (s16)d);
        } else {
            sub_0207c034(v, (s16)c, (s16)d);
        }
    }
}

/* 0x020503DC */
void func_arm9_020503DC(u8 id, s8 slot)
{
    Window *p;
    u8 v;
    p = func_arm9_0204FBDC(id);
    if (p == 0) {
        return;
    }
    v = p->sprites[slot];
    if (v == 0xff) {
        return;
    }
    if (p->flags & 1) {
        sub_0207d4b0(v);
    } else {
        sub_0207d47c(v);
    }
}

/* 0x0205041C */
void func_arm9_0205041C(u8 id, s8 slot)
{
    Window *p;
    u8 v;
    p = func_arm9_0204FBDC(id);
    if (p == 0) {
        return;
    }
    v = p->sprites[slot];
    if (v == 0xff) {
        return;
    }
    if (p->flags & 1) {
        sub_0207d518(v);
    } else {
        sub_0207d4e4(v);
    }
}

/* 0x0205045C */
void func_arm9_0205045C(u16 *buf, s32 w, s32 h, u16 fill, s32 pct)
{
    s32 b;
    s32 i;
    s32 j;
    s32 a;
    s32 k;
    s32 t;
    s32 n;

    if (w % 2 != 0) {
        a = (u16)(w / 2 + 1);
        b = a;
    } else {
        a = (u16)(w / 2 - 1);
        b = (u16)(a + 1);
    }
    if (pct > 100) {
        pct = 100;
    }
    if (pct < 0) {
        pct = 0;
    }
    n = pct * w;
    k = (s16)(n / 100 / 2);
    for (i = 0; i < k; i++) {
        for (j = 0; j < h; j++) {
            t = a + j * w - i;
            buf[t] = buf[t - (w / 2 - k)];
            (buf + b)[j * w + i] = (buf + (w / 2 - k) + b)[j * w + i];
        }
    }
    for (i = k; i < w / 2; i++) {
        for (j = 0; j < h; j++) {
            buf[a + j * w - i] = fill;
            buf[j * w + b + i] = fill;
        }
    }
}

/* 0x020505F8 */
void func_arm9_020505F8(u16 number, u16 b, u16 c, u16 mode, u16 id)
{
    MessageBox *o = sub_02082320(func_arm9_02050654, 0x120);

    o->state = 0;
    o->timer = 0;
    o->number = number;
    o->h2c = b;
    o->h2a = c;
    o->id = id;
    o->mode = mode;
    D_021699F8 = sub_020824b8(o);
}

/* 0x02050654 */
void func_arm9_02050654(void)
{
    Rect16 q;
    WindowSetup c;
    Window *v;
    MessageBox *o;
    s32 side;
    s32 px, py;
    s32 pd, y1;
    s32 h;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        o->graphic = func_arm9_0204E8D4(0xab, -1, 0xc);
        o->state = o->state + 1;
        break;
    case 1:
        func_arm9_0205093C(&q, o->mode, o->id);
        y1 = q.y;
        px = q.w;
        pd = q.h;
        c.flags = 2;
        c.x = q.x;
        c.y = y1;
        c.graphic = o->graphic;
        c.graphicX = 0;
        c.graphicY = 0;
        c.w = 0x17;
        c.h = 8;
        c.textFill = 0;
        c.frameFill = 0;
        c.textTiles = 0xffff;
        c.frameTiles = 0xffff;
        c.objTiles = 0xffff;
        c.callback = 0;
        o->window = func_arm9_0204F510(&c);
        q.x = 0;
        q.y = (o->number % 10) << 2;
        q.w = 0xd;
        q.h = 4;
        func_arm9_0204FF5C(o->window, 1, q, 5, 2);
        v = func_arm9_0204FBDC(o->window);
        if (pd < (s16)(y1 << 3)) {
            side = 0;
            py = (s16)(v->y << 3);
            if (px < 0x40) {
                px = (s16)(v->x * 8 + 0x40);
            } else if (px > 0x77) {
                px = (s16)(v->x * 8 + 0x77);
            }
        } else {
            side = 1;
            py = (s16)(v->y * 8 + 0x30);
            if (px < 0x40) {
                px = (s16)(v->x * 8 + 0x31);
            } else if (px > 0x77) {
                px = (s16)(v->x * 8 + 0x77);
            }
        }
        h = sub_0207a944(0x15b, px, py, 0xb, 0);
        v->sprites[2] = h;
        sub_0207c034(h & 0xff, side, -1);
        o->timer = 0x5a;
        o->state = o->state + 1;
        break;
    case 2:
        o->timer = o->timer - 1;
        if (o->timer > 0) return;
        func_arm9_0204F99C(o->window);
        o->state = 10000;
        break;
    case 10000:
        func_arm9_0204F384(o->graphic);
        sub_020823d8(o);
        D_021699F8 = 0;
        break;
    }
}

/* 0x0205093C */
void func_arm9_0205093C(Rect16 *out, u16 idx, u16 mode)
{
    Rect16 r;

    if (idx > 0xfff0) {
        s32 k = -1 - (s16)idx;
        r.x = D_021181D4[k].x;
        r.y = D_021181D4[k].y;
        r.w = 0x80;
        r.h = 0x60;
    } else {
        r = sub_0202b618(idx);
        r = func_arm9_02050ACC(r, mode);
    }
    *out = r;
}

/* 0x02050A04 */
void func_arm9_02050A04(Rect16 *out, u16 idx, u16 mode)
{
    Rect16 r;

    if (idx > 0xfff0) {
        s32 k = -1 - (s16)idx;
        r.x = D_021181D4[k].x;
        r.y = D_021181D4[k].y;
        r.w = 0x80;
        r.h = 0x60;
    } else {
        r = sub_0202b6e8(idx);
        r = func_arm9_02050ACC(r, mode);
    }
    *out = r;
}

/* 0x02050ACC */
Rect16 func_arm9_02050ACC(Rect16 r, s32 mode)
{
    s32 v;
    s32 a;
    s32 cx;

    switch (mode) {
    case 1:
        if (r.y > 0x60) {
            v = (s16)(r.y / 8 - 11);
        } else {
            v = (s16)((r.y + r.h) / 8 + 3);
        }
        break;
    case 2:
        if (r.y + r.h < 0x68) {
            v = (s16)((r.y + r.h) / 8 + 3);
        } else {
            v = (s16)(r.y / 8 - 11);
        }
        break;
    case 0:
    case 3:
    default:
        if (r.y + r.h / 2 > 0x60) {
            v = (s16)(r.y / 8 - 11);
        } else {
            v = (s16)((r.y + r.h) / 8 + 3);
        }
        break;
    }
    cx = r.x + r.w / 2;
    a = (s16)(cx / 8 - 11);
    if (v > 0x10) {
        v = 0x10;
    }
    if (v < 1) {
        v = 1;
    }
    if (a > 7) {
        a = 7;
    }
    if (a < 0) {
        a = 0;
    }
    r.x = a;
    r.h = r.y + r.h / 2;
    r.y = v;
    r.w = cx;
    return r;
}

/* 0x02050C6C */
s32 func_arm9_02050C6C(void)
{
    return D_021699F8 != 0;
}

/* 0x02050C88 */
void func_arm9_02050C88(u16 mode, u16 id)
{
    MessageBox *o = sub_02082320(func_arm9_02050D10, 0x104);

    o->state = 0;
    o->timer = 0;
    o->id = id;
    o->mode = mode;
    D_021699F0 = sub_020824b8(o);
}

/* 0x02050CCC */
void func_arm9_02050CCC(u16 mode, u16 id)
{
    MessageBox *o = sub_02082320(func_arm9_02050F48, 0x104);

    o->state = 0;
    o->timer = 0;
    o->id = id;
    o->mode = mode;
    D_021699FC = sub_020824b8(o);
}

/* 0x02050D10 */
void func_arm9_02050D10(void)
{
    MessageBox *o;
    WindowSetup c;
    Rect16 pt;
    s32 s;

    o = sub_0208245c();
    s = o->state;
    switch (s) {
    case 0:
        sub_02049d94(1, 0, 3, 2);
        reg_G2_BLDCNT = 0;
        o->graphic = func_arm9_0204E8D4(0xab, -1, 0xe);
        func_arm9_0204EDBC(1, -1, 0xf);
        func_arm9_0204EDBC(2, -1, 0xf);
        o->state = o->state + 1;
        return;
    case 1:
        func_arm9_0205093C(&pt, o->mode, o->id);
        c.flags = 2;
        c.x = pt.x;
        c.y = pt.y;
        c.graphic = o->graphic;
        c.graphicX = 0;
        c.graphicY = 0;
        c.w = 0x17;
        c.h = 8;
        c.textFill = 0;
        c.frameFill = 0;
        c.textTiles = 0xffff;
        c.frameTiles = 0xffff;
        c.objTiles = 0xffff;
        c.callback = 0;
        o->window = func_arm9_0204F510(&c);
        o->sprite0 = 0xffff;
        o->sprite1 = 0xffff;
        o->sprite2 = 0xffff;
        o->text = 0;
        D_0214B004 = D_0214B004 & ~4;
        o->state = 300;
        return;
    case 300:
        return;
    case 10000:
        if (o->sprite2 != 0xffff) {
            sub_0207ac54(o->sprite2);
        }
        if (o->sprite1 != 0xffff) {
            sub_0207ac54(o->sprite1);
        }
        if (o->sprite0 != 0xffff) {
            sub_0207ac54(o->sprite0);
        }
        if (o->text != 0) {
            sub_0203d174(o->text);
        }
        func_arm9_0204F99C(o->window);
        func_arm9_0204F384(o->graphic);
        func_arm9_0204F208(1);
        func_arm9_0204F208(2);
        sub_02049d94(0, 1, 3, 2);
        sub_020823d8(o);
        D_0214B004 = D_0214B004 & ~5;
        D_021699F0 = 0;
        break;
    }
}

/* 0x02050F48 */
void func_arm9_02050F48(void)
{
    MessageBox *o;
    WindowSetup c;
    Rect16 pt;
    s32 s;

    o = sub_0208245c();
    s = o->state;
    switch (s) {
    case 0:
        func_arm9_0204E848(1, 0);
        o->graphic = func_arm9_0204E95C(0xab, -1, 0xe);
        func_arm9_0204EF08(1, -1, 0xf);
        func_arm9_0204EF08(2, -1, 0xf);
        o->state = o->state + 1;
        return;
    case 1:
        func_arm9_02050A04(&pt, o->mode, o->id);
        c.flags = 3;
        c.x = pt.x;
        c.y = pt.y;
        c.graphic = o->graphic;
        c.graphicX = 0;
        c.graphicY = 0;
        c.w = 0x17;
        c.h = 8;
        c.textFill = 0;
        c.frameFill = 0;
        c.textTiles = 0xffff;
        c.frameTiles = 0xffff;
        c.objTiles = 0xffff;
        c.callback = 0;
        o->window = func_arm9_0204F510(&c);
        o->sprite0 = 0xffff;
        o->sprite1 = 0xffff;
        o->sprite2 = 0xffff;
        o->text = 0;
        sub_0204bfa4(5);
        o->mosaicH = 10;
        o->mosaicV = 10;
        reg_G2S_DB_BG0CNT = reg_G2S_DB_BG0CNT | 0x40;
        o->state = o->state + 1;
    case 2:
        *(volatile u8 *)REG_DB_MOSAIC_ADDR = o->mosaicH | (o->mosaicV << 4);
        o->mosaicH = o->mosaicH - 2;
        o->mosaicV = o->mosaicV - 2;
        if (o->mosaicV >= 0) {
            return;
        }
        reg_G2S_DB_BG0CNT = reg_G2S_DB_BG0CNT & ~0x40;
        D_0214B004 = D_0214B004 & ~8;
        o->state = 300;
        return;
    case 300:
        return;
    case 10000:
        if (o->sprite2 != 0xffff) {
            sub_0207ad14(o->sprite2);
        }
        if (o->sprite1 != 0xffff) {
            sub_0207ad14(o->sprite1);
        }
        if (o->sprite0 != 0xffff) {
            sub_0207ad14(o->sprite0);
        }
        if (o->text != 0) {
            sub_0203d1c0(o->text);
        }
        o->sprite2 = 0xffff;
        o->sprite1 = 0xffff;
        o->sprite0 = 0xffff;
        o->text = 0;
        o->mosaicH = 0;
        o->mosaicV = 0;
        reg_G2S_DB_BG0CNT = reg_G2S_DB_BG0CNT | 0x40;
        o->state = o->state + 1;
    case 10001:
        *(volatile u8 *)REG_DB_MOSAIC_ADDR = o->mosaicH | (o->mosaicV << 4);
        o->mosaicH = o->mosaicH + 2;
        o->mosaicV = o->mosaicV + 1;
        if (o->mosaicH < 10) {
            return;
        }
        reg_G2S_DB_BG0CNT = reg_G2S_DB_BG0CNT & ~0x40;
        func_arm9_0204F99C(o->window);
        func_arm9_0204F384(o->graphic);
        func_arm9_0204F25C(1);
        func_arm9_0204F25C(2);
        sub_020823d8(o);
        D_0214B004 = D_0214B004 & ~0xa;
        D_021699FC = 0;
        return;
    }
}

/* 0x02051274 */
void func_arm9_02051274(void)
{
    MessageBox *o = sub_02082478(D_021699F0);

    if (o == 0) {
        return;
    }
    if (o->sprite2 != 0xffff) {
        sub_0207ac54(o->sprite2);
    }
    if (o->sprite1 != 0xffff) {
        sub_0207ac54(o->sprite1);
    }
    if (o->sprite0 != 0xffff) {
        sub_0207ac54(o->sprite0);
    }
    if (o->text != 0) {
        sub_0203d174(o->text);
    }
    func_arm9_0204F99C(o->window);
    func_arm9_0204F384(o->graphic);
    func_arm9_0204F208(1);
    func_arm9_0204F208(2);
    sub_0203d3dc();
    sub_020823d8(o);
    D_0214B004 &= ~5;
    D_021699F0 = 0;
}

/* 0x02051330 */
void func_arm9_02051330(Text *o)
{
    Graphic *e;
    u32 n;
    u32 m;
    void *r;
    u32 u;
    s32 i;

    if ((o->flags & 1) != 0) {
        e = func_arm9_0204F324(o->font);
    } else {
        e = func_arm9_0204F2C8(o->font);
    }
    o->x = 0;
    o->y = 0;
    if ((o->flags & 0x1000) == 0) {
        o->palette = e->palette;
    }
    if ((o->flags & 0x2000) == 0) {
        o->color = 0;
    }
    o->spacing = e->spacing;
    o->fixedWidth = e->width;
    if (o->tile == 0xffff) {
        if (o->bg < 4) {
            if ((o->flags & 1) != 0) {
                o->tile = sub_0204b90c(o->bg, o->height * o->width);
            } else {
                o->tile = sub_0204b8e4(o->bg, o->height * o->width);
            }
        } else {
            if ((o->flags & 1) != 0) {
                o->tile = sub_0204baa0(o->bg, ((o->height + 1) / 2 * (o->width + 1)) / 2);
            } else {
                o->tile = sub_0204ba28(o->bg, ((o->height + 1) / 2 * (o->width + 1)) / 2);
            }
        }
        o->flags = o->flags | 0x20000000;
    }
    if (o->bg < 4) {
        n = (o->width * o->height) << 5;
    } else {
        n = ((o->width + 1) / 2) << 7;
    }
    if (o->buffer == 0) {
        r = sub_020c6d68(g_0218EA0C, n, 4);
        if (r != 0) {
            sub_020807b4();
        }
        if (sub_0202a5f4() != 0) {
            u = sub_020807f4();
            if (u <= g_0218EA10) {
                u = g_0218EA10;
            }
            g_0218EA10 = u;
        }
        o->buffer = r;
        o->flags = o->flags | 0x80000000;
    } else if (o->buffer == TEXT_FRAME_MEMORY) {
        o->buffer = sub_0204a05c(n);
    }
    if (o->bg < 4) {
        m = (o->width * o->height) << 1;
    } else {
        m = ((o->width + 1) / 2) << 3;
    }
    if (o->map == 0) {
        r = sub_020c6d68(g_0218EA0C, m, 4);
        if (r != 0) {
            sub_020807b4();
        }
        if (sub_0202a5f4() != 0) {
            u = sub_020807f4();
            if (u <= g_0218EA10) {
                u = g_0218EA10;
            }
            g_0218EA10 = u;
        }
        o->map = r;
        o->flags = o->flags | 0x40000000;
    } else if (o->map == TEXT_FRAME_MEMORY) {
        o->map = sub_0204a05c(m);
        o->flags = o->flags | 0x10000000;
    }
    sub_02007444(o->color | (o->color << 4) | (o->color << 8) | (o->color << 12), o->buffer, n);
    if (o->bg >= 4) {
        return;
    }
    for (i = 0; i < o->width * o->height; i++) {
        o->map[i] = (o->tile + i) | (o->palette << 12);
    }
}

/* 0x02051654 */
void func_arm9_02051654(void *dst, u16 color, s32 n)
{
    u32 v = color | color << 4 | color << 8 | color << 12;

    sub_02007444(v, dst, n << 5);
}

/* 0x0205167C */
void func_arm9_0205167C(Text *text)
{
    s32 i;
    text->x = 0;
    text->y = 0;
    if (text->buffer != 0) {
        u16 v = text->color;
        sub_02007444(v | (v << 4) | (v << 8) | (v << 12), text->buffer, (text->width * text->height) << 5);
    }
    if (text->map == 0) {
        return;
    }
    for (i = 0; i < text->width * text->height; i++) {
        text->map[i] = (text->tile + i) | (text->palette << 12);
    }
}

/* 0x02051724 */
void func_arm9_02051724(s32 id, s32 x, s32 y, s32 w, s32 h, u16 *str, s32 tile, u16 font, u16 flags)
{
    Text s;
    Window *p = func_arm9_0204FBDC(id);

    if (p->flags & 1) {
        flags |= 1;
    }
    s.flags = flags;
    s.bg = p->textBg;
    if (tile >= 0x10000) {
        s.tile = tile - 0x10000;
    } else {
        s.tile = p->textTile + tile;
    }
    s.font = font;
    s.width = w;
    s.height = h;
    s.buffer = TEXT_FRAME_MEMORY;
    s.map = TEXT_FRAME_MEMORY;
    func_arm9_02051330(&s);
    func_arm9_02052E3C(&s, str, w << 3);
    func_arm9_020525B0(&s, (s16)x, (s16)y, id);
    func_arm9_02051BC4(&s);
}

/* 0x020517E8 */
void func_arm9_020517E8(u8 id, s32 x, s32 y, s32 w, s32 h, u16 *str, s32 tile, s32 palette, u8 color, u16 font, u16 flags)
{
    Text s;
    Window *p = func_arm9_0204FBDC(id);

    if (p->flags & 1) {
        flags |= 1;
    }
    s.flags = flags | 0x3000;
    s.bg = p->textBg;
    if (tile >= 0x10000) {
        s.tile = tile - 0x10000;
    } else {
        s.tile = p->textTile + tile;
    }
    s.font = font;
    s.palette = palette;
    s.color = color;
    s.width = w;
    s.height = h;
    s.buffer = TEXT_FRAME_MEMORY;
    s.map = TEXT_FRAME_MEMORY;
    func_arm9_02051330(&s);
    func_arm9_02052E3C(&s, str, w << 3);
    func_arm9_020525B0(&s, (s16)x, (s16)y, id);
    func_arm9_02051BC4(&s);
}

/* 0x020518C0 */
void func_arm9_020518C0(u8 id, s32 x, s32 y, s32 w, s32 h, u16 *str, s32 tile, s32 palette, u8 color, u16 font, u16 flags)
{
    Window *p = func_arm9_0204FBDC(id);
    Graphic *q = func_arm9_0204F4FC(p->graphic);
    func_arm9_020517E8(id, x, y, w, h, str, tile, palette + q->palette, color, font, flags);
}

/* 0x02051940 */
void func_arm9_02051940(u8 id, s32 x, s32 y, s32 w, s32 h, u16 *str, s32 tile, u16 font, u16 flags)
{
    Text s;
    Window *p = func_arm9_0204FBDC(id);

    if (p->flags & 1) {
        flags |= 1;
    }
    s.flags = flags;
    s.bg = p->frameBg;
    if (tile >= 0x10000) {
        s.tile = tile - 0x10000;
    } else {
        s.tile = p->frameTile + tile;
    }
    s.font = font;
    s.width = w;
    s.height = h;
    s.buffer = TEXT_FRAME_MEMORY;
    s.map = TEXT_FRAME_MEMORY;
    func_arm9_02051330(&s);
    func_arm9_02052E3C(&s, str, w << 3);
    func_arm9_02052518(&s, x, y, id);
    func_arm9_02051BC4(&s);
}

/* 0x02051A04 */
void func_arm9_02051A04(s32 id, s32 x, s32 y, s32 w, s32 h, u16 *str, s32 tile, s32 palette, u8 color, u16 font, u16 flags)
{
    Text s;
    Window *p;

    p = func_arm9_0204FBDC(id);
    if (palette == 0xff) {
        palette = func_arm9_0204F4FC(p->graphic)->palette;
    }
    if (p->flags & 1) {
        flags |= 1;
    }
    s.flags = flags | 0x3000;
    s.bg = p->frameBg;
    if (tile >= 0x10000) {
        s.tile = tile - 0x10000;
    } else {
        s.tile = p->frameTile + tile;
    }
    s.font = font;
    s.palette = palette;
    s.color = color;
    s.width = w;
    s.height = h;
    s.buffer = TEXT_FRAME_MEMORY;
    s.map = TEXT_FRAME_MEMORY;
    func_arm9_02051330(&s);
    func_arm9_02052E3C(&s, str, w << 3);
    func_arm9_02052518(&s, x, y, id);
    func_arm9_02051BC4(&s);
}

/* 0x02051AFC */
void func_arm9_02051AFC(u16 *p, s32 n, s32 from, s32 to)
{
    s32 i;

    if (from == to) {
        return;
    }
    for (i = 0; i < (n << 4); i++) {
        if (from == (p[i] & 0xf)) {
            p[i] = (p[i] & 0xfff0) | to;
        }
        if ((from << 4) == (p[i] & 0xf0)) {
            p[i] = (p[i] & 0xff0f) | (to << 4);
        }
        if ((from << 8) == (p[i] & 0xf00)) {
            p[i] = (p[i] & 0xf0ff) | (to << 8);
        }
        if ((from << 12) == (p[i] & 0xf000)) {
            p[i] = (p[i] & 0x0fff) | (to << 12);
        }
    }
}

/* 0x02051BC4 */
void func_arm9_02051BC4(Text *text)
{
    void *q;
    if (text->flags & 0x20000000) {
        if (text->flags & 1) {
            sub_0204b99c(text->bg, text->tile);
        } else {
            sub_0204b934(text->bg, text->tile);
        }
    }
    if (text->flags & 0x40000000) {
        q = text->map;
        HeapFree(q);
    }
    if (text->flags & 0x80000000) {
        q = text->buffer;
        HeapFree(q);
    }
    text->flags = 0;
}

#define TEXT_FLAG(bit) ((*g & (bit)) || (text->flags & (bit)))
/* 0x02051C64 */
s32 func_arm9_02051C64(Text *text, u16 code)
{
    u16 *buf;
    s16 w;
    s16 tiles;
    s16 h;
    s16 col;
    s16 row;
    u16 font;
    Graphic *info;
    u16 *glyph;
    s32 i;
    u16 *g = &D_021699EC;

    if ((*g | text->flags) & 0x10) {
        font = 1;
    } else {
        font = text->font;
    }
    if (text->flags & 1) {
        info = func_arm9_0204F324(font);
        glyph = func_arm9_02052388(font, code);
    } else {
        info = func_arm9_0204F2C8(font);
        glyph = func_arm9_02052344(font, code);
    }
    w = info->font->width / 8;
    h = info->font->height / 8;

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
    buf = sub_020c6d68(g_0218EA0C, tiles * 32, 4);
    if (buf != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u32 used = sub_020807f4();

        g_0218EA10 = (used > g_0218EA10) ? used : g_0218EA10;
    }

    col = text->x / 8;
    row = text->y / 8;
    for (i = 0; i < h; i++) {
        func_arm9_02051654(buf, text->color, tiles);
        sub_0200745c(&glyph[i * w * 16 + 1], buf, w * 32);
        if (font == 2 || font == 3) {
            if (TEXT_FLAG(0x40)) {
                func_arm9_02051AFC(buf, w, 1, 10);
                func_arm9_02051AFC(buf, w, 2, 2);
            } else if (TEXT_FLAG(0x20)) {
                func_arm9_02051AFC(buf, w, 1, 9);
                func_arm9_02051AFC(buf, w, 2, 12);
            } else if (TEXT_FLAG(0x80)) {
                func_arm9_02051AFC(buf, w, 1, 8);
                func_arm9_02051AFC(buf, w, 2, 4);
            } else if (TEXT_FLAG(0x400)) {
                func_arm9_02051AFC(buf, w, 1, 5);
                func_arm9_02051AFC(buf, w, 2, 4);
            } else if (TEXT_FLAG(0x100)) {
                func_arm9_02051AFC(buf, w, 1, 14);
                func_arm9_02051AFC(buf, w, 2, 15);
            } else if (TEXT_FLAG(0x200)) {
                func_arm9_02051AFC(buf, w, 1, 11);
                func_arm9_02051AFC(buf, w, 2, 12);
            } else if (TEXT_FLAG(0x4000)) {
                func_arm9_02051AFC(buf, w, 1, 4);
                func_arm9_02051AFC(buf, w, 2, 5);
            } else if (TEXT_FLAG(0x8000)) {
                func_arm9_02051AFC(buf, w, 1, 6);
                func_arm9_02051AFC(buf, w, 2, 7);
            }
        }
        if (text->color != 0) {
            func_arm9_02051AFC(buf, w, 0, text->color);
        }
        func_arm9_0205227C(buf, tiles, text->x % 8, text->color);
        func_arm9_020521BC(text->buffer + (text->width * (row + i) + col) * 16, buf, text->color, tiles);
        sub_0200745c(buf, text->buffer + (text->width * (row + i) + col) * 16, tiles * 32);
    }

    if (text->flags & 2) {
        text->x += text->fixedWidth;
    } else {
        text->x += *(s16 *)glyph + text->spacing;
    }
    HeapFree(buf);
    return 1;
}

/* 0x0205215C */
void func_arm9_0205215C(Text *text, u16 v)
{
    text->fixedWidth = v;
}

/* 0x02052164 */
void func_arm9_02052164(Text *text, u16 v)
{
    text->color = v;
}

/* 0x0205216C */
void func_arm9_0205216C(Text *text, u16 v)
{
    text->palette = v;
}

/* 0x02052174 */
void func_arm9_02052174(Text *text, u16 id)
{
    Graphic *e;

    if (text->flags & 1) {
        e = func_arm9_0204F324(id);
    } else {
        e = func_arm9_0204F2C8(id);
    }
    text->font = id;
    text->palette = e->palette;
    text->spacing = e->spacing;
    text->fixedWidth = e->width;
}

/* 0x020521BC */
void func_arm9_020521BC(u16 *src, u16 *dst, s32 color, s32 n)
{
    s32 i;
    s32 cnt = n << 4;

    for (i = 0; i < cnt; i++) {
        u16 s = src[i];
        u32 a = s & 0xf;
        u32 b;
        u32 c;
        u32 d;

        if (a != color) {
            dst[i] = a | (dst[i] & 0xfff0);
        }
        b = s & 0xf0;
        if (b != (color << 4)) {
            dst[i] = b | (dst[i] & 0xff0f);
        }
        c = s & 0xf00;
        if (c != (color << 8)) {
            dst[i] = c | (dst[i] & 0xf0ff);
        }
        d = s & 0xf000;
        if (d != (color << 12)) {
            dst[i] = d | (dst[i] & 0x0fff);
        }
    }
}

/* 0x0205227C */
void func_arm9_0205227C(u16 *buf, s32 n, s32 shift, u32 color)
{
    s32 i;
    s32 y;
    s32 j;
    s32 k;
    u16 t;
    u32 carry;

    for (i = 0; i < shift; i++) {
        for (y = n - 1; y >= 0; y--) {
            for (j = 0; j < 8; j++) {
                k = y * 16 + j * 2;
                t = (buf[k] >> 12) & 0xf;
                buf[k + 1] = (buf[k + 1] << 4) | t;
                if (y > 0) {
                    carry = (buf[(y - 1) * 16 + j * 2 + 1] >> 12) & 0xf;
                } else {
                    carry = color;
                }
                buf[k] = (buf[k] << 4) | carry;
            }
        }
    }
}

/* 0x02052344 */
u16 *func_arm9_02052344(u16 id, s32 code)
{
    FontData *p = func_arm9_0204F2C8(id)->font;
    u32 w = (u16)(p->width >> 3);
    u32 h = (u16)(p->height >> 3);
    return &((u16 *)p)[code * (w * h * 0x10 + 1) + 4];
}

/* 0x02052388 */
u16 *func_arm9_02052388(u16 id, s32 code)
{
    FontData *p = func_arm9_0204F324(id)->font;
    u32 w = (u16)(p->width >> 3);
    u32 h = (u16)(p->height >> 3);
    return &((u16 *)p)[code * (w * h * 0x10 + 1) + 4];
}

/* 0x020523CC */
u16 func_arm9_020523CC(u16 id, s32 code)
{
    Graphic *p = func_arm9_0204F2C8(id);
    if (p != 0) {
        FontData *q = p->font;
        u16 w = q->width >> 3;
        u16 h = q->height >> 3;
        return ((u16 *)q)[code * (w * h * 0x10 + 1) + 4];
    }
    return 0;
}

/* 0x02052420 */
u16 func_arm9_02052420(u16 id, s32 code)
{
    Graphic *p = func_arm9_0204F324(id);
    if (p != 0) {
        FontData *q = p->font;
        u16 w = q->width >> 3;
        u16 h = q->height >> 3;
        return ((u16 *)q)[code * (w * h * 0x10 + 1) + 4];
    }
    return 0;
}

/* 0x02052474 */
void func_arm9_02052474(s16 x, s16 y, Text *text)
{
    if (text->flags & 1) {
        sub_0204ab60(text->bg, x, y, text->width, text->height, text->map);
        sub_0204a1d8(text->bg, text->tile, text->width * text->height, text->buffer);
    } else {
        sub_0204ab0c(text->bg, x, y, text->width, text->height, text->map);
        sub_0204a084(text->bg, text->tile, text->width * text->height, text->buffer);
    }
}

/* 0x02052518 */
void func_arm9_02052518(Text *text, s16 x, s16 y, s32 id)
{
    Window *q = func_arm9_0204FBDC(id);
    func_arm9_0204FC90(id, x, y, text->width, text->height, text->map);
    if (q->flags & 1) {
        sub_0204a1d8(q->frameBg, text->tile, text->width * text->height, text->buffer);
    } else {
        sub_0204a084(q->frameBg, text->tile, text->width * text->height, text->buffer);
    }
    func_arm9_0204FF40(id);
}

/* 0x020525B0 */
void func_arm9_020525B0(Text *text, s32 x, s32 y, s32 id)
{
    Window *q = func_arm9_0204FBDC(id);
    func_arm9_0204FD1C(id, x, y, text->width, text->height, text->map);
    if (q->flags & 1) {
        sub_0204a1d8(q->textBg, text->tile, text->width * text->height, text->buffer);
    } else {
        sub_0204a084(q->textBg, text->tile, text->width * text->height, text->buffer);
    }
    func_arm9_0204FF40(id);
}

/* 0x02052648 */
void func_arm9_02052648(Text *text, s32 x, s32 y)
{
    s32 i;
    OamEntry *e;
    s32 off;
    OamPos *q;
    s32 left;

    if (text->map == 0) {
        text->map = sub_0204a05c(((text->width + 1) / 2) << 3);
    }
    e = (OamEntry *)text->map;
    i = 0;
    if (i < (text->width + 1) / 2) {
        off = i;
        q = (OamPos *)e;
        do {
            left = x + off;
            if (left <= 0x140 && y <= 0xc0) {
                e[i].attr0 = D_02101ECC[3][0];
                e[i].attr1 = D_02101ECC[3][1];
                e[i].attr2 = D_02101ECC[3][2] | (text->tile + i) | (text->objPriority << 10) | (text->palette << 12);
                e[i].attr3 = D_02101ECC[3][3];
                q->x = left;
                q->y = y;
                if (text->flags & 1) {
                    sub_020754a4(q, text->priority);
                } else {
                    sub_020752f8(q, text->priority);
                }
            }
            off += 16;
            q++;
            i++;
        } while (i < (text->width + 1) / 2);
    }
    if (text->flags & 0x10000000) {
        text->map = 0;
    }
    if (text->flags & 1) {
        func_arm9_02053700(text->tile, text->width, text->buffer);
    } else {
        func_arm9_02053660(text->tile, text->width, text->buffer);
    }
    text->flags = text->flags | 0x800;
}

/* 0x020527D8 */
void func_arm9_020527D8(Text *text, s32 x, s32 y)
{
    s32 i;
    OamEntry *e;
    s32 off;
    OamPos *q;
    s32 left;

    if (text->flags & 0x800) {
        text->flags = text->flags & ~0x800;
        return;
    }
    if (text->map == 0) {
        text->map = sub_0204a05c(((text->width + 1) / 2) << 3);
    }
    e = (OamEntry *)text->map;
    i = 0;
    if (i < (text->width + 1) / 2) {
        off = i;
        q = (OamPos *)e;
        do {
            left = x + off;
            if (left <= 0x140 && y <= 0xc0) {
                e[i].attr0 = D_02101ECC[3][0];
                e[i].attr1 = D_02101ECC[3][1];
                e[i].attr2 = D_02101ECC[3][2] | (text->tile + i) | (text->objPriority << 10) | (text->palette << 12);
                e[i].attr3 = D_02101ECC[3][3];
                q->x = left;
                q->y = y;
                if (text->flags & 1) {
                    sub_020754a4(q, text->priority);
                } else {
                    sub_020752f8(q, text->priority);
                }
            }
            off += 16;
            q++;
            i++;
        } while (i < (text->width + 1) / 2);
    }
    if (text->flags & 0x10000000) {
        text->map = 0;
    }
}

/* 0x0205294C */
void func_arm9_0205294C(void)
{
    D_021699EC = D_021699EC | 0x20;
}

/* 0x02052964 */
void func_arm9_02052964(void)
{
    D_021699EC = D_021699EC & ~0x20;
}

/* 0x0205297C */
void func_arm9_0205297C(void)
{
    D_021699EC = D_021699EC | 0x40;
}

/* 0x02052994 */
void func_arm9_02052994(void)
{
    D_021699EC = D_021699EC & ~0x40;
}

/* 0x020529AC */
void func_arm9_020529AC(void)
{
    D_021699EC = D_021699EC | 0x80;
}

/* 0x020529C4 */
void func_arm9_020529C4(void)
{
    D_021699EC = D_021699EC & ~0x80;
}

/* 0x020529DC */
void func_arm9_020529DC(void)
{
    D_021699EC = D_021699EC | 0x400;
}

/* 0x020529F4 */
void func_arm9_020529F4(void)
{
    D_021699EC = D_021699EC & ~0x400;
}

/* Start of the line for a centred text (4) and one to the right (8). */
static inline void calc02052A0C(Text *text, u16 *s)
{
    s32 n;
    if ((text->flags & 4) != 0) {
        if ((text->flags & 2) != 0) {
            n = sub_0203dab8(s);
            text->x = (text->width * 8 - n * text->fixedWidth) / 2;
        } else {
            n = sub_0203db04(s, text);
            text->x = (text->width * 8 - n) / 2;
        }
    }
    if ((text->flags & 8) != 0) {
        if ((text->flags & 2) != 0) {
            n = sub_0203dab8(s);
            text->x = text->width * 8 - n * text->fixedWidth;
        } else {
            n = sub_0203db04(s, text);
            text->x = text->width * 8 - n;
        }
        if (text->x < 0) {
            text->x = 0;
        }
    }
}

/* 0x02052A0C */
s32 func_arm9_02052A0C(Text *text, u16 *str, u16 idx, s32 limit)
{
    Graphic *src;
    u16 *g;
    s32 go;
    s32 cnt;
    FontData *q;

    if ((text->flags & 1) != 0) {
        src = func_arm9_0204F324(text->font);
    } else {
        src = func_arm9_0204F2C8(text->font);
    }
    go = 1;
    idx = idx & 0xfff;
    q = src->font;
    g = &D_021699EC;
    cnt = 0;
    calc02052A0C(text, str + idx);
    do {
        switch (str[idx]) {
        case 0xffff:
            idx = 0;
            go = 0;
            break;
        case 0xfffe:
            idx = 0x4000;
            go = 0;
            break;
        case 0xfffd:
            text->x = 0;
            text->y = text->y + q->height;
            calc02052A0C(text, str + (idx + 1));
            idx = idx + 1;
            break;
        case 0xfff0:
        case 0xfff1:
        case 0xfff2:
        case 0xfff3:
        case 0xfff4:
        case 0xfff5:
        case 0xfff6:
        case 0xfff7:
        case 0xfff8:
            idx = idx + 1;
            break;
        case 0xffef:
            if ((*g & 0x10) != 0) {
                *g = *g & ~0x10;
                func_arm9_02052174(text, 2);
            } else {
                *g = *g | 0x10;
                func_arm9_02052174(text, 1);
            }
            idx = idx + 1;
            break;
        case 0xffee:
            if ((*g & 0x20) != 0) {
                *g = *g & ~0x20;
            } else {
                *g = *g | 0x20;
            }
            idx = idx + 1;
            break;
        case 0xffeb:
            if ((*g & 0x40) != 0) {
                *g = *g & ~0x40;
            } else {
                *g = *g | 0x40;
            }
            idx = idx + 1;
            break;
        case 0xffe9:
            if ((*g & 0x80) != 0) {
                *g = *g & ~0x80;
            } else {
                *g = *g | 0x80;
            }
            idx = idx + 1;
            break;
        case 0xffea:
            if ((*g & 0x100) != 0) {
                *g = *g & ~0x100;
            } else {
                *g = *g | 0x100;
            }
            idx = idx + 1;
            break;
        case 0xffe8:
            if ((*g & 0x200) != 0) {
                *g = *g & ~0x200;
            } else {
                *g = *g | 0x200;
            }
            idx = idx + 1;
            break;
        case 0xffe6:
            if ((*g & 0x400) != 0) {
                *g = *g & ~0x400;
            } else {
                *g = *g | 0x400;
            }
            idx = idx + 1;
            break;
        default:
            if (func_arm9_02051C64(text, str[idx]) == 0) {
                idx = idx | 0x8000;
                go = 0;
            } else {
                cnt = cnt + 1;
                idx = idx + 1;
            }
            break;
        }
        if (cnt >= limit) {
            go = 0;
        }
    } while (go != 0);
    return idx;
}

/* 0x02052E08 */
u16 func_arm9_02052E08(Text *text, u16 *str)
{
    u16 *r;
    r = sub_0203c5e8(str);
    return func_arm9_02052A0C(text, r, 0, 0x270f);
}

/* 0x02052E3C */
u16 func_arm9_02052E3C(Text *text, u16 *str, s16 width)
{
    u16 *r;
    D_021699EC = 0;
    r = sub_0203c5e8(str);
    sub_0203c890(r, text, width);
    return func_arm9_02052A0C(text, r, 0, 0x270f);
}

/* 0x02052E94 */
u16 func_arm9_02052E94(Text *text, u16 *str)
{
    func_arm9_0205167C(text);
    return func_arm9_02052A0C(text, str, 0, 0x270f);
}

/* 0x02052EC8 */
void func_arm9_02052EC8(Gauge *p)
{
    u16 t;

    if (p->bg < 4) {
        t = p->palette << 4;
    } else {
        t = (p->palette << 4) + 0x900;
    }
    p->flags = 0;
    if (p->tile == 0xffff) {
        if (p->bg < 4) {
            p->tile = sub_0204b8e4(p->bg, p->width);
        } else {
            p->tile = sub_0204ba28(p->bg, (p->width + 1) / 2);
        }
        p->flags |= 1;
    }
    switch (p->kind) {
    case 0:
    case 1:
        sub_0204cba0(t, 0x10, D_0211823C[0]);
        break;
    case 2:
    case 3:
    case 4:
        sub_0204cba0(t, 0x10, D_0211823C[1]);
        break;
    }
}

/* 0x02052F98 */
void func_arm9_02052F98(Gauge *p)
{
    u16 t;

    if (p->bg < 4) {
        t = p->palette << 4;
    } else {
        t = (p->palette << 4) + 0x900;
    }
    p->flags = 2;
    if (p->tile == 0xffff) {
        if (p->bg < 4) {
            p->tile = sub_0204b90c(p->bg, p->width);
        } else {
            p->tile = sub_0204baa0(p->bg, (p->width + 1) / 2);
        }
        p->flags |= 1;
    }
    switch (p->kind) {
    case 0:
    case 1:
        sub_0204cbb4(t, 0x10, D_0211823C[0]);
        break;
    case 2:
    case 3:
    case 4:
        sub_0204cbb4(t, 0x10, D_0211823C[1]);
        break;
    }
}

/* 0x02053068 */
void func_arm9_02053068(Gauge *o)
{
    s32 off;
    s32 k;
    s32 x;
    s32 y;
    s32 i;
    s32 j;
    u16 hi;
    u16 v;
    s32 n; /* value cut to the maximum, later the pixel where the current part of the bar ends */
    s32 m2;
    OamEntry *e;

    if (o->bg < 4) {
        for (i = 0; i < o->width; i++) {
            ((u16 *)o)[14 + i] = o->tile + i | o->palette << 12;
        }
    } else {
        e = (OamEntry *)o->oam;
        for (i = 0; i < (o->width + 1) / 2; i++) {
            e[i].attr0 = D_02101ECC[3][0];
            e[i].attr1 = D_02101ECC[3][1];
            e[i].attr2 = D_02101ECC[3][2] | (o->tile + i) | o->objPriority << 10 | o->palette << 12;
            e[i].attr3 = D_02101ECC[3][3];
        }
    }
    o->buffer = sub_0204a05c((o->width + 1) << 5);
    sub_02007478(0, o->buffer, (o->width + 1) << 5);
    n = o->value;
    if (n > o->max) n = o->max;
    m2 = o->value2;
    if (m2 > o->max) m2 = o->max;
    x = (o->width * (n * 100 / o->max) * 8) / 100;
    y = (o->width * (m2 * 100 / o->max) * 8) / 100;
    if (o->value > 0) {
        x = x < 1 ? 1 : x;
    }
    if (o->value2 > 0) {
        y = y < 1 ? 1 : y;
    }
    for (j = 0; j < 8; j++) {
        v = D_021181EC[o->kind][j];
        if (v != 0) {
            off = j * 4;
            k = 0;
            n = x;
            hi = v << 4;
            while (k < n) {
                if (k & 1) {
                    o->buffer[off] |= hi;
                    if (((k + 1) & 7) == 0) off += 0x1d;
                    else off += 1;
                } else {
                    o->buffer[off] = v;
                }
                k++;
            }
            v = D_02118214[o->kind][j];
            hi = v << 4;
            n += y - x;
            while (k < n) {
                if (k & 1) {
                    o->buffer[off] |= hi;
                    if (((k + 1) & 7) == 0) off += 0x1d;
                    else off += 1;
                } else {
                    o->buffer[off] = v;
                }
                k++;
            }
        }
    }
    if (o->backColor != 0) {
        for (i = 0; i < (o->width << 5); i++) {
            if ((o->buffer[i] & 0xf) == 0) o->buffer[i] |= o->backColor;
            if ((o->buffer[i] & 0xf0) == 0) o->buffer[i] |= o->backColor << 4;
        }
    }
}

/* 0x0205335C */
void func_arm9_0205335C(Gauge *p)
{
    u8 f;
    u8 t;
    f = p->flags;
    if ((f & 1) == 0) {
        return;
    }
    t = p->bg;
    if ((f & 2) != 0) {
        if (t < 4) {
            sub_0204b99c(t, p->tile);
        } else {
            sub_0204bb80(t, p->tile);
        }
    } else {
        if (t < 4) {
            sub_0204b934(t, p->tile);
        } else {
            sub_0204bb18(t, p->tile);
        }
    }
}

/* 0x020533B4 */
void func_arm9_020533B4(Gauge *p, s32 x, s32 y, u8 id)
{
    Window *o;

    o = func_arm9_0204FBDC(id);
    func_arm9_02053068(p);
    func_arm9_0204FD1C(id, x, y, p->width, 1, (u16 *)p->oam);
    if ((o->flags & 1) != 0) {
        sub_0204a1d8(o->textBg, p->tile, p->width, p->buffer);
    } else {
        sub_0204a084(o->textBg, p->tile, p->width, p->buffer);
    }
    func_arm9_0204FF40(id);
}

/* 0x02053444 */
void func_arm9_02053444(Gauge *p, s32 a, s32 b)
{
    s32 i;
    OamPos *e;
    s32 off;
    OamPos *q;
    s32 x;
    s32 y;

    p->x = a;
    p->y = b;
    e = p->oam;
    i = 0;
    if (i < (p->width + 1) / 2) {
        off = i;
        q = e;
        do {
            if (e[i].attr3 != 0xffff) {
                x = (s16)(p->x + off);
                y = p->y;
                if (x < -64) x = -64;
                else if (x > 0x100) x = 0x100;
                if (y < -64) y = -64;
                else if (y > 0xc0) y = 0xc0;
                q->x = x;
                q->y = y;
                if (p->flags & 2) {
                    sub_020754a4(q, p->priority);
                } else {
                    sub_020752f8(q, p->priority);
                }
            }
            off += 16;
            q++;
            i++;
        } while (i < (p->width + 1) / 2);
    }
}

/* 0x0205353C */
void func_arm9_0205353C(Gauge *o)
{
    s32 i;
    OamPos *e;
    s32 off;
    OamPos *q;
    s32 n;
    s32 x;
    s32 y;

    func_arm9_02053068(o);
    e = o->oam;
    n = o->width;
    i = 0;
    if ((n + 1) / 2 > 0) {
        off = 0;
        q = e;
        do {
            if (e[i].attr3 != 0xffff) {
                x = (s16)(o->x + off);
                y = o->y;
                if (x < -64) x = -64;
                else if (x > 0x100) x = 0x100;
                if (y < -64) y = -64;
                else if (y > 0xc0) y = 0xc0;
                q->x = x;
                q->y = y;
                if (o->flags & 2) {
                    sub_020754a4(q, o->priority);
                } else {
                    sub_020752f8(q, o->priority);
                }
            }
            n = o->width;
            i++;
            off += 0x10;
            q++;
        } while (i < (n + 1) / 2);
    }
    if (o->flags & 2) {
        func_arm9_02053700(o->tile, n, (u16 *)o->buffer);
    } else {
        func_arm9_02053660(o->tile, n, (u16 *)o->buffer);
    }
}

/* 0x02053660 */
void func_arm9_02053660(u16 tile, u16 b, u16 *src)
{
    u16 *buf;
    s32 n;
    s32 sz;
    s32 j;
    s32 i;
    s32 d;
    s32 lim;

    n = b + 1;
    sz = n << 6;
    buf = sub_0204a05c(sz);
    sub_02007478(0, buf, sz);
    lim = b << 4;
    i = 0;
    if (lim > 0) {
        d = i;
        do {
            for (j = 0; j < 0x20; j++) {
                buf[d + j] = src[i + j];
            }
            d += 0x40;
            i += 0x20;
        } while (i < lim);
    }
    sub_0204a084(4, tile, (n / 2) << 2, buf);
}

/* 0x02053700 */
void func_arm9_02053700(u16 tile, u16 b, u16 *src)
{
    u16 *buf;
    s32 n;
    s32 sz;
    s32 j;
    s32 i;
    s32 d;
    s32 lim;

    n = b + 1;
    sz = n << 6;
    buf = sub_0204a05c(sz);
    sub_02007478(0, buf, sz);
    lim = b << 4;
    i = 0;
    if (lim > 0) {
        d = i;
        do {
            for (j = 0; j < 0x20; j++) {
                buf[d + j] = src[i + j];
            }
            d += 0x40;
            i += 0x20;
        } while (i < lim);
    }
    sub_0204a1d8(4, tile, (n / 2) << 2, buf);
}

/* 0x020537A0 */
void func_arm9_020537A0(s32 bit)
{
    sub_0202bd2c(bit, D_02169A00);
}

/* 0x020537B4 */
void func_arm9_020537B4(s32 bit)
{
    sub_0202bd68(bit, D_02169A00);
}

/* 0x020537C8 */
s32 func_arm9_020537C8(s32 bit)
{
    return sub_0202bdac(bit, D_02169A00);
}

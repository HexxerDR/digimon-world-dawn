/* arm9 0x0204E458-0x020537DC, 122 functions, with the file's own variables.
 * Windows on the background layers, their graphics, texts, message boxes and gauges. "Main" and "sub" in the names are the two
 * graphics engines, not the upper and the lower screen.
 *   .rodata 0x021181D4-0x021182FC  .data 0x0211E118-0x0211E298  .bss 0x021699E8-0x0216C0F8
 * Needs -ipa file (the .bss is one list sorted by size, and the ROM reaches the single variables from its start) and
 * -str noreuse (the path of font00.ntp stands three times in the ROM). */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/nitro_sdk.h"
#include "shared/script.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/video.h"
#include "shared/windows.h"

/* Graphic.flags */
enum {
    GRAPHIC_USED = 1,
    GRAPHIC_OWN_TILES = 2,      /* the place in the video memory was taken here and is given back */
    GRAPHIC_SUB = 4,
    GRAPHIC_TEXT_LAYER = 8,     /* on the layer of the texts, else on that of the frames */
    GRAPHIC_FONT = 0x10,        /* a font: characters without a screen */
    GRAPHIC_EXT_PALETTE = 0x20  /* palette of the sprites; nothing asks for it */
};

enum {
    GRAPHIC_COUNT = 24,
    WINDOW_COUNT = 8,
    WINDOW_SPRITES = 20,        /* per window */
    WINDOW_MAPS = 16,           /* parts of the memory for the maps of one screen */
    NO_GRAPHIC_ID = 0xffff,
    MAP_BLOCK_PIXELS = 256      /* a graphic with a wider or higher screen has more than one block of 32 x 32 tiles */
};

/* priorities of the tasks */
enum {
    MESSAGE_BOX_TASK = 0x104,
    WINDOW_TASK = 0x120         /* the picture box too */
};

/* Numbers of graphics for WindowGraphic_LoadMain */
enum {
    GRAPHIC_MESSAGE_BOX = 0xab
};

/* The message boxes and the picture box */
enum {
    MESSAGE_BOX_WIDTH = 23,         /* tiles */
    MESSAGE_BOX_HEIGHT = 8,
    SPRITE_MESSAGE_ARROW = 0x15b,
    NO_BOX_SPRITE = 0xffff,         /* MessageBox.arrow, nameFrame and face */
    FIXED_PLACES = 0xfff0,          /* a character above it is a row of gMessageBoxPlaces, counted back from 0xffff */
    BG_CONTROL_MOSAIC = 0x40
};

/* Gauge.flags */
enum {
    GAUGE_OWN_TILES = 1,
    GAUGE_SUB = 2
};

/* MessageBox.state. BOX_STATE_CLOSE is set from outside, by those who close the box. */
enum {
    BOX_STATE_LOAD = 0,
    BOX_STATE_SHOW = 1,
    BOX_STATE_WAIT = 2,         /* picture box: until the time is over; sub screen: the mosaic becomes finer */
    BOX_STATE_OPEN = 300,
    BOX_STATE_CLOSE = 10000,
    BOX_STATE_CLOSING = 10001   /* sub screen: the mosaic becomes coarser */
};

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
    u16 letters[1];         /* 0x08: per letter its width and then its tiles */
} FontData;

/* A loaded graphic or font, 0x2c bytes. */
typedef struct Graphic {
    u16 flags;              /* 0x00: GRAPHIC_ */
    u16 id;                 /* 0x02: number of the graphic or of the font */
    u8 bg;                  /* 0x04 */
    u8 pad5;
    s16 tile;               /* 0x06 */
    s16 refs;               /* 0x08: how often it was loaded; Graphic_Release counts back */
    s16 palette;            /* 0x0a */
    s16 spacing;            /* 0x0c: between two letters, pixels */
    u16 width;              /* 0x0e: width of every letter with DRAW_FIXED_WIDTH */
    u16 oamShape;           /* 0x10: row of gOamShapes with the size of a letter, for SpriteText_CreateMain and Sub */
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
    u16 flags;              /* 0x00: WINDOW_, 0 = free */
    s8 textBg;              /* 0x02 */
    s8 frameBg;             /* 0x03 */
    u16 textFill;           /* 0x04: map entry of an empty place */
    u16 frameFill;          /* 0x06 */
    u16 textTile;           /* 0x08: places in video memory, NO_TILES = none */
    u16 frameTile;          /* 0x0a */
    u16 objTile;            /* 0x0c */
    s16 x;                  /* 0x0e: tiles */
    s16 y;                  /* 0x10 */
    s16 width;              /* 0x12 */
    s16 height;             /* 0x14 */
    s16 targetX;            /* 0x16 */
    s16 targetY;            /* 0x18 */
    s16 stepX;              /* 0x1a: tiles per frame, 0 = at once */
    s16 stepY;              /* 0x1c */
    u8 pad1e[2];
    u16 *frame;             /* 0x20: the two maps */
    u16 *text;              /* 0x24 */
    u8 index;               /* 0x28 */
    u8 graphic;             /* 0x29: slot */
    s16 graphicX;           /* 0x2a: the part of the graphic that the window shows, tiles */
    s16 graphicY;           /* 0x2c */
    u8 sprites[WINDOW_SPRITES]; /* 0x2e: NO_WINDOW_SPRITE = none */
    u8 pad42[2];
    void (*callback)(u16 flags, struct Window *window); /* 0x44: called every frame and once more when the window closes */
} Window;

/* What Window_Open makes a window from, 0x30 bytes: WindowDesc of windows.h, but the last word is the callback that goes to
 * Window.callback. */
typedef struct WindowSetup {
    u16 flags;              /* 0x00: WINDOW_ */
    u16 pad2;
    s32 x;                  /* 0x04 */
    s32 y;                  /* 0x08 */
    u8 graphic;             /* 0x0c */
    u8 padD[3];
    s32 graphicX;           /* 0x10 */
    s32 graphicY;           /* 0x14 */
    s32 width;              /* 0x18 */
    s32 height;             /* 0x1c */
    u16 textFill;           /* 0x20 */
    u16 frameFill;          /* 0x22 */
    u16 textTiles;          /* 0x24: number of tiles, NO_TILES = none */
    u16 frameTiles;         /* 0x26 */
    u16 objTiles;           /* 0x28 */
    u16 pad2A;
    void (*callback)(u16 flags, Window *window); /* 0x2c */
} WindowSetup;

/* The files of a font and the values that go with it. */
typedef struct FontFiles {
    const char *palette;
    const char *font;
    s16 spacing;
    u16 width;              /* of every letter with DRAW_FIXED_WIDTH */
    u16 oamShape;           /* see Graphic.oamShape */
    u16 padE;
} FontFiles;

/* A text that is drawn into a buffer of tiles, 0x28 bytes. */
typedef struct Text {
    u32 flags;              /* 0x00: DRAW_, and the TEXT_ values below */
    u16 bg;                 /* 0x04: background layer, BG_SPRITES = sprites */
    u16 palette;            /* 0x06 */
    u16 color;              /* 0x08: of the background */
    u16 tile;               /* 0x0a: TEXT_NEW_TILES = take new ones */
    u16 font;               /* 0x0c */
    s16 spacing;            /* 0x0e */
    u16 fixedWidth;         /* 0x10 */
    s16 width;              /* 0x12: tiles */
    s16 height;             /* 0x14 */
    s16 x;                  /* 0x16: pixels; place of the next letter */
    s16 y;                  /* 0x18 */
    u16 pad1a;
    u16 *buffer;            /* 0x1c: 0 = take new memory, TEXT_FRAME_MEMORY = memory of one frame */
    u16 *map;               /* 0x20: the same. For sprites their OAM values */
    u16 priority;           /* 0x24: place in the order of the sprites */
    u16 objPriority;        /* 0x26: priority against the backgrounds */
} Text;

#define TEXT_FRAME_MEMORY ((void *)-1)

/* Upper part of Text.flags */
#define TEXT_SPRITES_SHOWN 0x800    /* the sprites are in the list for this frame already */
#define TEXT_FRAME_MAP 0x10000000   /* the map lies in the memory of one frame */
#define TEXT_OWN_TILES 0x20000000   /* tiles, map, buffer were taken here and are freed by Text_Free */
#define TEXT_OWN_MAP 0x40000000
#define TEXT_OWN_BUFFER 0x80000000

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
    u8 bg;                  /* 0x01: background layer, BG_SPRITES = sprites */
    u16 tile;               /* 0x02: TEXT_NEW_TILES = take new ones */
    u8 palette;             /* 0x04 */
    u8 backColor;           /* 0x05 */
    s8 width;               /* 0x06: tiles */
    u8 pad7;
    s32 value;              /* 0x08 */
    s32 value2;             /* 0x0c: the part between value and value2 has the second colours */
    s32 max;                /* 0x10 */
    u16 objPriority;        /* 0x14 */
    u16 priority;           /* 0x16 */
    s16 x;                  /* 0x18 */
    s16 y;                  /* 0x1a */
    OamPos oam[16];         /* 0x1c: for a background layer the tiles of the row */
    u8 flags;               /* 0x9c: GAUGE_ */
    u8 pad9d[3];
    u8 *buffer;             /* 0xa0 */
} Gauge;

/* The compiler sorts all of these by size (-ipa file -str noreuse); the order inside one size follows from the order here. */
/* 0x0211827C */
const FontFiles gFontFiles[8] = {
    { "/dat/font/font_b00.ntp", "/dat/font/font_b00.ntt", -1, 10, 2, 0 },
    { "/dat/font/font_dg.ntp", "/dat/font/font_dg.ntt", 0, 8, 1, 0 },
    { "/dat/font/font00.ntp", "/dat/font/font00.ntt", 0, 8, 1, 0 },
    { "/dat/font/font_n.ntp", "/dat/font/font_n.ntt", 0, 5, 1, 0 },
    { "/dat/font/font00.ntp", "/dat/font/font_s.ntt", 0, 4, 0, 0 },
    { "/dat/font/font00.ntp", "/dat/font/font_s2.ntt", 0, 5, 0, 0 },
    { "/dat/font/font_b01.ntp", "/dat/font/font_b01.ntt", 0, 16, 2, 0 },
    { "/dat/font/font_b02.ntp", "/dat/font/font_b02.ntt", 0, 16, 2, 0 }
};
/* 0x021181EC Colours of the eight pixel rows of a gauge, per kind: up to the first value */
const u8 gGaugeColors1[5][8] = {
    { 0, 1, 13, 15, 14, 13, 1, 0 },
    { 0, 1, 11, 15, 12, 11, 1, 0 },
    { 0, 0, 12, 14, 13, 12, 0, 0 },
    { 15, 13, 14, 13, 12, 12, 12, 15 },
    { 0, 0, 9, 11, 10, 9, 0, 0 }
};
/* 0x02118214 The same from there up to the second value */
const u8 gGaugeColors2[5][8] = {
    { 0, 1, 2, 2, 2, 2, 1, 0 },
    { 0, 1, 3, 3, 3, 3, 1, 0 },
    { 0, 15, 1, 1, 1, 1, 15, 0 },
    { 15, 1, 3, 3, 3, 3, 1, 15 },
    { 0, 1, 2, 2, 2, 2, 1, 0 }
};
/* 0x0211823C Palettes of the gauges: kinds 0 and 1, kinds 2 to 4 */
const u16 gGaugePalettes[2][16] = {
    { 0, 0, 17474, 8484, 992, 992, 992, 992, 992, 992, 992, 32110, 32308, 20453, 27637, 31711 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 20453, 27637, 31711, 351, 511, 671, 32767 }
};
/* 0x021181D4 Places for a message box, chosen with 0xffff, 0xfffe, ... instead of a character */
const TilePos gMessageBoxPlaces[6] = {
    { 0, 0 }, { 4, 0 }, { 9, 0 }, { 0, 16 }, { 4, 16 }, { 9, 16 }
};

s8 gFrameLayerMain;                     /* 0x021699E8: backgrounds of the frames and of the texts, 0 to 3 */
s8 gTextLayerSub;                       /* 0x021699E9 */
s8 gTextLayerMain;                      /* 0x021699EA */
s8 gFrameLayerSub;                      /* 0x021699EB */
u16 gTextFlags;                         /* 0x021699EC: DRAW_ flags that count for all texts */
u16 gUnusedTextWord;                    /* 0x021699EE: set to 0 once, no reader */
Window gWindows[WINDOW_COUNT];          /* 0x02169A98 */
u16 gWindowMapsMain[0x800];             /* 0x0216B0F8: memory for the maps of the windows, main screen */
u16 gWindowMapsSub[0x800];              /* 0x0216A0F8: sub screen */
s32 gPictureBoxTaskId;                  /* 0x021699F8: 0 = no box */
s32 gMessageBoxSubTaskId;               /* 0x021699FC */
s32 gMessageBoxMainTaskId;              /* 0x021699F0: the question dialog 0x0202D068 keeps its own id here too */
s32 gWindowTaskId;                      /* 0x021699F4: Window_Init sets it to 0 again, no reader */
u16 gOpenMenus[12];                     /* 0x02169A00: one bit per screen, window or box: MENU_ */
u16 *gWindowMapEndsSub[WINDOW_MAPS];    /* 0x02169A18: ends of the taken parts of gWindowMapsSub */
u16 *gWindowMapEndsMain[WINDOW_MAPS];   /* 0x02169A58: ends of the taken parts of gWindowMapsMain */
Graphic gGraphics[GRAPHIC_COUNT];       /* 0x02169CD8 */

void Window_Task(void);
void Graphic_LoadFilesMain(char *const *files, s8 slot, s32 tile, s8 palette, u8 bg);
void Graphic_LoadFilesSub(char *const *files, s8 slot, s32 tile, s8 palette, u8 bg);
s32 Font_FindSlotMain(u32 font, s8 palette);
s32 Font_FindSlotSub(u32 font, s8 palette);
s8 Graphic_FindFreeSlot(void);
s8 Graphic_FindSlotMain(u32 id, u8 bg);
s8 Graphic_FindSlotSub(u32 id, u8 bg);
void WindowMap_Init(void);
u16 *WindowMap_Alloc(s32 size, u32 flags);
void WindowMap_Free(u16 *map, u32 flags);
void Window_CopyGraphic(u8 id, s8 graphic, Rect16 rect, s16 x, s16 y, u16 *map);
void PictureBox_Task(void);
Rect16 MessageBox_ChoosePlace(Rect16 rect, s32 side);
void MessageBox_TaskMain(void);
void MessageBox_TaskSub(void);
void Text_ReplaceColor(u16 *tiles, s32 count, s32 from, s32 to);
s32 Text_DrawLetter(Text *text, u16 letter);
void Text_OverlayTiles(u16 *src, u16 *dst, s32 color, s32 count);
void Text_ShiftTiles(u16 *tiles, s32 count, s32 shift, u32 color);
u16 Text_DrawWrapped(Text *text, u16 *str, s16 width);
void Gauge_DrawTiles(Gauge *gauge);
void Text_CopySpriteTilesMain(u16 tile, u16 width, u16 *src);
void Text_CopySpriteTilesSub(u16 tile, u16 width, u16 *src);

/* 0x0204E458 Empties windows, graphics and maps, chooses the backgrounds of texts and frames for both screens and starts the task of
 * the windows */
void Window_Init(s8 textLayer, s8 frameLayer)
{
    s32 i;

    gWindowTaskId = Task_GetId(Task_Create(Window_Task, WINDOW_TASK));
    gTextLayerMain = textLayer;
    gFrameLayerMain = frameLayer;
    gTextLayerSub = textLayer;
    gFrameLayerSub = frameLayer;
    for (i = 0; i < GRAPHIC_COUNT; i++) {
        gGraphics[i].flags = 0;
    }
    for (i = 0; i < WINDOW_COUNT; i++) {
        gWindows[i].flags = 0;
    }
    WindowMap_Init();
    gLoadedTextFile = 0xffff;
    gLoadedTexts = 0;
    gMessageBoxMainTaskId = 0;
    gMessageBoxSubTaskId = 0;
    gWindowTaskId = 0;
    gPictureBoxTaskId = 0;
    gTextFlags = 0;
    gUnusedTextWord = 0;
    MI_CpuFill8(gOpenMenus, 0, sizeof(gOpenMenus));
}

/* 0x0204E528 Task, every frame for each window: moves it a step, calls its callback and copies the maps to the backgrounds when they
 * have changed */
void Window_Task(void)
{
    ScreenCopy copy;
    s32 i;
    Window *window;

    for (i = 0; i < WINDOW_COUNT; i++) {
        window = Window_Get(i);
        if (window->flags != 0) {
            if (window->flags & WINDOW_MOVING) {
                if (window->frame != 0) {
                    if (window->flags & WINDOW_SUB) {
                        Background_FillSub(window->frameBg, window->x, window->y, window->width, window->height, window->frameFill);
                    } else {
                        Background_FillMain(window->frameBg, window->x, window->y, window->width, window->height, window->frameFill);
                    }
                }
                if (window->text != 0) {
                    if (window->flags & WINDOW_SUB) {
                        Background_FillSub(window->textBg, window->x, window->y, window->width, window->height, window->textFill);
                    } else {
                        Background_FillMain(window->textBg, window->x, window->y, window->width, window->height, window->textFill);
                    }
                }
                if (window->stepX == 0) {
                    window->x = window->targetX;
                } else if (window->x < window->targetX) {
                    window->x += window->stepX;
                    if (window->x > window->targetX) {
                        window->x = window->targetX;
                    }
                } else {
                    window->x -= window->stepX;
                    if (window->x < window->targetX) {
                        window->x = window->targetX;
                    }
                }
                if (window->stepY == 0) {
                    window->y = window->targetY;
                } else if (window->y < window->targetY) {
                    window->y += window->stepY;
                    if (window->y > window->targetY) {
                        window->y = window->targetY;
                    }
                } else {
                    window->y -= window->stepY;
                    if (window->y < window->targetY) {
                        window->y = window->targetY;
                    }
                }
                if (window->x == window->targetX && window->y == window->targetY) {
                    window->flags &= ~WINDOW_MOVING;
                }
                window->flags |= WINDOW_DRAW;
            }
            if (window->callback != 0) {
                window->callback(window->flags, window);
            }
            if ((window->flags & WINDOW_DRAW_FRAME) && window->frame != 0) {
                copy.bg = window->frameBg;
                copy.firstTile = 0;
                copy.palette = 0;
                copy.x = window->x;
                copy.y = window->y;
                copy.srcX = 0;
                copy.srcY = 0;
                copy.width = window->width;
                copy.height = window->height;
                copy.src = window->frame;
                copy.srcWidth = window->width;
                copy.srcHeight = window->height;
                if (window->flags & WINDOW_SUB) {
                    Background_CopyScreenSub(&copy);
                } else {
                    Background_CopyScreenMain(&copy);
                }
            }
            if ((window->flags & WINDOW_DRAW_TEXT) && window->text != 0) {
                copy.bg = window->textBg;
                copy.firstTile = 0;
                copy.palette = 0;
                copy.x = window->x;
                copy.y = window->y;
                copy.srcX = 0;
                copy.srcY = 0;
                copy.width = window->width;
                copy.height = window->height;
                copy.src = window->text;
                copy.srcWidth = window->width;
                copy.srcHeight = window->height;
                if (window->flags & WINDOW_SUB) {
                    Background_CopyScreenSub(&copy);
                } else {
                    Background_CopyScreenMain(&copy);
                }
            }
            window->flags &= ~WINDOW_DRAW;
        }
    }
}

/* 0x0204E82C Chooses the backgrounds (0 to 3) for texts and frames of the main screen */
void Window_SetLayersMain(s32 textLayer, s32 frameLayer)
{
    gTextLayerMain = textLayer;
    gFrameLayerMain = frameLayer;
    gTextFlags = 0;
}

/* 0x0204E848 The same for the sub screen */
void Window_SetLayersSub(s32 textLayer, s32 frameLayer)
{
    gTextLayerSub = textLayer;
    gFrameLayerSub = frameLayer;
    gTextFlags = 0;
}

/* 0x0204E864 Gives the two numbers of the main screen, one byte each */
void Window_GetLayersMain(void *textLayerOut, void *frameLayerOut)
{
    s8 *textLayer = textLayerOut;
    s8 *frameLayer = frameLayerOut;

    *textLayer = gTextLayerMain;
    *frameLayer = gFrameLayerMain;
}

/* 0x0204E880 The same for the sub screen */
void Window_GetLayersSub(void *textLayerOut, void *frameLayerOut)
{
    s8 *textLayer = textLayerOut;
    s8 *frameLayer = frameLayerOut;

    *textLayer = gTextLayerSub;
    *frameLayer = gFrameLayerSub;
}

/* 0x0204E89C Loads a graphic from its files (palette, characters, screen) into a slot, for the frames of the main screen */
void WindowGraphic_LoadFilesMain(char *const *files, s8 slot, s32 tile, s8 palette)
{
    Graphic_LoadFilesMain(files, slot, tile, palette, gFrameLayerMain);
}

/* 0x0204E8B8 The same for the sub screen */
void WindowGraphic_LoadFilesSub(char *const *files, s8 slot, s32 tile, s8 palette)
{
    Graphic_LoadFilesSub(files, slot, tile, palette, gFrameLayerSub);
}

/* 0x0204E8D4 Loads the graphic with this number for the frames of the main screen, once only, and answers its slot.
 * tile NEW_TILES = take a free place; palette below 0 = the palette with the positive number is there already. That this one
 * and 0x0204E95C answer an s32 is only likely: the ROM cuts the slot to an s8, and only the caller 0x020E946C needs the s32 */
s32 WindowGraphic_LoadMain(s32 id, s32 tile, s32 palette)
{
    s32 slot;
    Graphic *graphic;

    slot = Graphic_FindSlotMain(id, gFrameLayerMain);
    if (slot == -1) {
        slot = Graphic_FindFreeSlot();
    }
    graphic = Graphic_Get(slot);
    Graphic_LoadFilesMain(Background_GetFiles(id), slot, tile, palette, gFrameLayerMain);
    graphic->id = id;
    return (s8)slot;
}

/* 0x0204E95C The same for the sub screen */
s32 WindowGraphic_LoadSub(s32 id, s32 tile, s32 palette)
{
    s32 slot;
    Graphic *graphic;

    slot = Graphic_FindSlotSub(id, gFrameLayerSub);
    if (slot == -1) {
        slot = Graphic_FindFreeSlot();
    }
    graphic = Graphic_Get(slot);
    Graphic_LoadFilesSub(Background_GetFiles(id), slot, tile, palette, gFrameLayerSub);
    graphic->id = id;
    return (s8)slot;
}

/* 0x0204E9E4 Loads the files of a graphic into a slot of the main screen: palette, characters, screen; without a screen file it counts as
 * a font. A slot in use is only counted up */
void Graphic_LoadFilesMain(char *const *files, s8 slot, s32 tile, s8 palette, u8 bg)
{
    Graphic *graphic = Graphic_Get(slot);

    if (graphic->flags & GRAPHIC_USED) {
        graphic->refs++;
        return;
    }
    graphic->flags = GRAPHIC_USED;
    graphic->id = NO_GRAPHIC_ID;
    graphic->refs = 1;
    graphic->bg = bg;
    graphic->font = File_LoadCharsForFrame(&graphic->chars, files[1]);
    graphic->paletteFile = 0;
    graphic->screenFile = 0;
    if (files[2] != 0) {
        graphic->screenFile = File_LoadScreen(&graphic->screen, files[2]);
        if (tile == NEW_TILES) {
            graphic->flags |= GRAPHIC_OWN_TILES;
        }
        graphic->tile = Video_LoadCharsMain(bg, tile, graphic->chars);
        graphic->font = 0;
    } else {
        graphic->flags |= GRAPHIC_FONT;
    }
    if (palette < 0) {
        graphic->palette = -palette;
        return;
    }
    graphic->palette = palette;
    if (files[0] != 0) {
        u32 size;

        graphic->paletteFile = File_LoadPaletteForFrame(&graphic->colors, files[0]);
        size = Palette_GetSize(graphic->paletteFile, graphic->colors);
        Palette_LoadMain(palette * 16, size / 2, graphic->colors->data);
        graphic->paletteFile = 0;
    }
}

/* 0x0204EB04 The same for the sub screen */
void Graphic_LoadFilesSub(char *const *files, s8 slot, s32 tile, s8 palette, u8 bg)
{
    Graphic *graphic = Graphic_Get(slot);
    u32 size;

    if (graphic->flags & GRAPHIC_USED) {
        graphic->refs++;
        return;
    }
    graphic->flags = GRAPHIC_USED | GRAPHIC_SUB;
    graphic->id = NO_GRAPHIC_ID;
    graphic->refs = 1;
    graphic->bg = bg;
    graphic->font = File_LoadCharsForFrame(&graphic->chars, files[1]);
    graphic->paletteFile = 0;
    graphic->screenFile = 0;
    if (files[2] != 0) {
        graphic->screenFile = File_LoadScreen(&graphic->screen, files[2]);
        if (tile == NEW_TILES) {
            graphic->flags |= GRAPHIC_OWN_TILES;
        }
        graphic->tile = Video_LoadCharsSub(bg, tile, graphic->chars);
        graphic->font = 0;
    } else {
        graphic->flags |= GRAPHIC_FONT;
    }
    if (palette < 0) {
        graphic->palette = -palette;
        return;
    }
    graphic->palette = palette;
    if (files[0] != 0) {
        graphic->paletteFile = File_LoadPaletteForFrame(&graphic->colors, files[0]);
        size = Palette_GetSize(graphic->paletteFile, graphic->colors);
        Palette_LoadSub(palette * 16, size / 2, graphic->colors->data);
        graphic->paletteFile = 0;
    }
}

/* 0x0204EC2C WindowGraphic_LoadFilesMain for the background of the texts */
void WindowGraphic_LoadFilesTextLayerMain(char *const *files, s8 slot, s32 tile, s8 palette)
{
    Graphic *graphic = Graphic_Get(slot);

    Graphic_LoadFilesMain(files, slot, tile, palette, gTextLayerMain);
    graphic->flags |= GRAPHIC_TEXT_LAYER;
}

/* 0x0204EC88 The same for the sub screen */
void WindowGraphic_LoadFilesTextLayerSub(char *const *files, s8 slot, s32 tile, s8 palette)
{
    Graphic *graphic = Graphic_Get(slot);

    Graphic_LoadFilesSub(files, slot, tile, palette, gTextLayerSub);
    graphic->flags |= GRAPHIC_TEXT_LAYER;
}

/* 0x0204ECE4 WindowGraphic_LoadMain for the background of the texts */
s8 WindowGraphic_LoadTextLayerMain(s32 id, s32 tile, s32 palette)
{
    s8 slot;
    Graphic *graphic;

    slot = Graphic_FindSlotMain(id, gTextLayerMain);
    if (slot == -1) {
        slot = Graphic_FindFreeSlot();
    }
    graphic = Graphic_Get(slot);
    WindowGraphic_LoadFilesTextLayerMain(Background_GetFiles(id), slot, tile, palette);
    graphic->id = id;
    return slot;
}

/* 0x0204ED50 The same for the sub screen. It looks for the graphic on the text layer of the main screen, probably a slip of the
 * original: with different layers the graphic is not found and gets a second slot */
s8 WindowGraphic_LoadTextLayerSub(s32 id, s32 tile, s32 palette)
{
    s8 slot;
    Graphic *graphic;

    slot = Graphic_FindSlotSub(id, gTextLayerMain);
    if (slot == -1) {
        slot = Graphic_FindFreeSlot();
    }
    graphic = Graphic_Get(slot);
    WindowGraphic_LoadFilesTextLayerSub(Background_GetFiles(id), slot, tile, palette);
    graphic->id = id;
    return slot;
}

/* 0x0204EDBC Loads a font (FONT_) for the main screen, with slot -1 once only, and answers its slot. palette: 0 to 15 of the backgrounds,
 * from 16 on those of the sprites, -1 = none */
s32 Font_LoadMain(s32 font, s32 slot, s32 palette)
{
    const FontFiles *files;
    Graphic *graphic;
    s32 found;
    u32 *file;

    files = &gFontFiles[font];
    if (slot == -1) {
        found = Font_FindSlotMain(font, palette);
        if (found != -1) {
            graphic = Graphic_Get(found);
            graphic->refs++;
            return found;
        }
        slot = Graphic_FindFreeSlot();
    }
    graphic = Graphic_Get(slot);
    graphic->refs = 1;
    graphic->flags = GRAPHIC_USED | GRAPHIC_FONT;
    graphic->tile = -1;
    graphic->palette = palette;
    graphic->spacing = files->spacing;
    graphic->width = files->width;
    graphic->oamShape = files->oamShape;
    graphic->id = font;
    graphic->font = 0;
    graphic->paletteFile = 0;
    graphic->screenFile = 0;
    if (files->font != 0) {
        graphic->font = File_Load(files->font);
    }
    if (files->palette != 0 && palette != -1) {
        file = graphic->paletteFile = File_Load(files->palette);
        if (graphic->palette < 16) {
            Palette_LoadMain(graphic->palette * 16, *file / 2, file + 1);
        } else {
            graphic->flags |= GRAPHIC_EXT_PALETTE;
            graphic->palette -= 16;
            Palette_LoadMain(graphic->palette * 16 + COLORS_OBJ, *file / 2, file + 1);
        }
    }
    return slot;
}

/* 0x0204EF08 The same for the sub screen */
s32 Font_LoadSub(s32 font, s32 slot, s32 palette)
{
    const FontFiles *files;
    Graphic *graphic;
    s32 found;
    u32 *file;

    files = &gFontFiles[font];
    if (slot == -1) {
        found = Font_FindSlotSub(font, palette);
        if (found != -1) {
            graphic = Graphic_Get(found);
            graphic->refs++;
            return found;
        }
        slot = Graphic_FindFreeSlot();
    }
    graphic = Graphic_Get(slot);
    graphic->refs = 1;
    graphic->flags = GRAPHIC_USED | GRAPHIC_SUB | GRAPHIC_FONT;
    graphic->tile = -1;
    graphic->palette = palette;
    graphic->spacing = files->spacing;
    graphic->width = files->width;
    graphic->oamShape = files->oamShape;
    graphic->id = font;
    graphic->font = 0;
    graphic->paletteFile = 0;
    graphic->screenFile = 0;
    if (files->font != 0) {
        graphic->font = File_Load(files->font);
    }
    if (files->palette != 0 && palette != -1) {
        file = graphic->paletteFile = File_Load(files->palette);
        if (graphic->palette < 16) {
            Palette_LoadSub(graphic->palette * 16, *file / 2, file + 1);
        } else {
            graphic->flags |= GRAPHIC_EXT_PALETTE;
            graphic->palette -= 16;
            Palette_LoadSub(graphic->palette * 16 + COLORS_OBJ, *file / 2, file + 1);
        }
    }
    return slot;
}

/* 0x0204F054 The slot that holds this font for the main screen, or -1. The palette is not looked at */
s32 Font_FindSlotMain(u32 font, s8 palette)
{
    s8 i;

    for (i = 0; i < GRAPHIC_COUNT; i++) {
        Graphic *graphic = Graphic_Get(i);
        u16 flags = graphic->flags;

        if ((flags & GRAPHIC_USED) && !(flags & GRAPHIC_SUB) && (flags & GRAPHIC_FONT) && graphic->id == font) {
            break;
        }
    }
    if (i < GRAPHIC_COUNT) {
        return i;
    }
    return -1;
}

/* 0x0204F0B4 The same for the sub screen */
s32 Font_FindSlotSub(u32 font, s8 palette)
{
    s8 i;

    for (i = 0; i < GRAPHIC_COUNT; i++) {
        Graphic *graphic = Graphic_Get(i);
        u16 flags = graphic->flags;

        if ((flags & GRAPHIC_USED) && (flags & GRAPHIC_SUB) && (flags & GRAPHIC_FONT) && graphic->id == font) {
            break;
        }
    }
    if (i < GRAPHIC_COUNT) {
        return i;
    }
    return -1;
}

/* 0x0204F114 The last free slot, or -1 */
s8 Graphic_FindFreeSlot(void)
{
    s8 i;
    Graphic *graphic;

    for (i = GRAPHIC_COUNT - 1; i >= 0; i--) {
        graphic = Graphic_Get(i);
        if ((graphic->flags & GRAPHIC_USED) == 0) {
            break;
        }
    }
    return i;
}

/* 0x0204F148 The slot that holds this graphic for this background of the main screen, or -1 */
s8 Graphic_FindSlotMain(u32 id, u8 bg)
{
    s8 i;
    Graphic *graphic;

    for (i = 0; i < GRAPHIC_COUNT; i++) {
        graphic = Graphic_Get(i);
        if ((graphic->flags & GRAPHIC_USED) && (graphic->flags & (GRAPHIC_SUB | GRAPHIC_FONT)) == 0 && graphic->id == id
                && graphic->bg == bg) {
            return i;
        }
    }
    return -1;
}

/* 0x0204F1A4 The same for the sub screen */
s8 Graphic_FindSlotSub(u32 id, u8 bg)
{
    s8 i;
    Graphic *graphic;
    u16 flags;

    for (i = 0; i < GRAPHIC_COUNT; i++) {
        graphic = Graphic_Get(i);
        flags = graphic->flags;
        if ((flags & GRAPHIC_USED) && (flags & GRAPHIC_SUB) && !(flags & GRAPHIC_FONT) && graphic->id == id && graphic->bg == bg) {
            return i;
        }
    }
    return -1;
}

/* 0x0204F208 Releases a font (FONT_) of the main screen */
void Font_ReleaseMain(u32 font)
{
    s32 i;

    for (i = 0; i < GRAPHIC_COUNT; i++) {
        Graphic *graphic = Graphic_Get(i);
        u16 flags = graphic->flags;

        if ((flags & GRAPHIC_USED) && !(flags & GRAPHIC_SUB) && (flags & GRAPHIC_FONT) && graphic->id == font) {
            Graphic_Release(i);
        }
    }
}

/* 0x0204F25C The same for the sub screen */
void Font_ReleaseSub(u32 font)
{
    s32 i;

    for (i = 0; i < GRAPHIC_COUNT; i++) {
        Graphic *graphic = Graphic_Get(i);
        u16 flags = graphic->flags;

        if ((flags & GRAPHIC_USED) && (flags & GRAPHIC_SUB) && (flags & GRAPHIC_FONT) && graphic->id == font) {
            Graphic_Release(i);
        }
    }
}

/* 0x0204F2B0 Releases a font by the slot that Font_LoadMain has answered */
void Font_ReleaseSlotMain(s32 slot)
{
    Graphic_Release(slot);
}

/* 0x0204F2BC The same with the slot from Font_LoadSub */
void Font_ReleaseSlotSub(s32 slot)
{
    Graphic_Release(slot);
}

/* 0x0204F2C8 A loaded font of the main screen; the game stops when it is not loaded */
void *Font_GetMain(u16 font)
{
    s32 i;
    Graphic *graphic;

    for (i = 0; i < GRAPHIC_COUNT; i++) {
        u16 flags;

        graphic = Graphic_Get(i);
        flags = graphic->flags;
        if ((flags & GRAPHIC_USED) && (flags & GRAPHIC_FONT) && !(flags & GRAPHIC_SUB) && graphic->id == font) {
            break;
        }
    }
    if (i == GRAPHIC_COUNT) {
        OS_Terminate();
    }
    return graphic;
}

/* 0x0204F324 The same for the sub screen */
void *Font_GetSub(u16 font)
{
    s32 i;
    Graphic *graphic;

    for (i = 0; i < GRAPHIC_COUNT; i++) {
        u16 flags;

        graphic = Graphic_Get(i);
        flags = graphic->flags;
        if ((flags & GRAPHIC_USED) && (flags & GRAPHIC_FONT) && (flags & GRAPHIC_SUB) && graphic->id == font) {
            break;
        }
    }
    if (i == GRAPHIC_COUNT) {
        OS_Terminate();
    }
    return graphic;
}

/* 0x0204F384 Counts a graphic or font down; the last one frees its files and its place in the video memory */
void Graphic_Release(s32 slot)
{
    Graphic *graphic = Graphic_Get(slot);
    u16 flags;

    if (graphic->flags == 0) {
        return;
    }
    graphic->refs--;
    if (graphic->refs > 0) {
        return;
    }
    if (graphic->paletteFile != 0) {
        HeapFree(graphic->paletteFile);
    }
    if (graphic->font != 0) {
        HeapFree(graphic->font);
    }
    if (graphic->screenFile != 0) {
        HeapFree(graphic->screenFile);
    }
    flags = graphic->flags;
    if ((flags & GRAPHIC_OWN_TILES) != 0) {
        if ((flags & GRAPHIC_SUB) != 0) {
            if ((flags & GRAPHIC_TEXT_LAYER) != 0) {
                Video_FreeTilesSub(gTextLayerSub, graphic->tile);
            } else {
                Video_FreeTilesSub(gFrameLayerSub, graphic->tile);
            }
        } else if ((flags & GRAPHIC_TEXT_LAYER) != 0) {
            Video_FreeTilesMain(gTextLayerMain, graphic->tile);
        } else {
            Video_FreeTilesMain(gFrameLayerMain, graphic->tile);
        }
    }
    graphic->flags = 0;
}

/* 0x0204F4A4 Releases a graphic by the slot that a WindowGraphic_Load function has answered */
void WindowGraphic_Release(s32 slot)
{
    Graphic_Release(slot);
}

/* 0x0204F4B0 Releases a graphic as often as it was loaded */
void Graphic_ReleaseFully(s32 slot)
{
    /* the ROM has the test at the start only, as this loop does */
    for (;;) {
        if (((Graphic *)Graphic_Get(slot))->flags == 0) {
            return;
        }
        WindowGraphic_Release(slot);
    }
}

/* 0x0204F4DC Releases all graphics and fonts */
void Graphic_ReleaseAll(void)
{
    s32 i;

    for (i = 0; i < GRAPHIC_COUNT; i++) {
        Graphic_ReleaseFully(i);
    }
}

/* 0x0204F4FC The record of a slot */
void *Graphic_Get(s32 slot)
{
    return &gGraphics[slot];
}

/* 0x0204F510 Opens a window from a WindowDesc and answers its number: takes its tiles and its two maps and fills the maps with the graphic
 * or with the fill entries. Eight windows at most; a ninth is not caught */
u8 Window_Open(void *desc)
{
    WindowSetup *setup = desc;
    u8 id;
    Window *window;
    Graphic *graphic;
    s16 screenSize;
    s32 i;

    for (id = 0; id < WINDOW_COUNT; id++) {
        if (gWindows[id].flags == 0) {
            break;
        }
    }
    window = Window_Get(id);
    window->flags = setup->flags;
    window->index = id;
    if ((setup->flags & WINDOW_SUB) != 0) {
        window->textBg = gTextLayerSub;
        window->frameBg = gFrameLayerSub;
    } else {
        window->textBg = gTextLayerMain;
        window->frameBg = gFrameLayerMain;
    }
    window->textFill = setup->textFill;
    window->frameFill = setup->frameFill;
    window->x = setup->x;
    window->y = setup->y;
    window->width = setup->width;
    window->height = setup->height;
    window->targetX = 0;
    window->targetY = 0;
    window->stepX = 0;
    window->stepY = 0;
    window->graphic = setup->graphic;
    window->graphicX = setup->graphicX;
    window->graphicY = setup->graphicY;
    window->callback = setup->callback;
    window->textTile = NO_TILES;
    window->frameTile = NO_TILES;
    window->objTile = NO_TILES;
    if ((setup->flags & WINDOW_SUB) != 0) {
        if (setup->textTiles != NO_TILES) {
            window->textTile = Video_AllocTilesSub(window->textBg, setup->textTiles);
        }
        if (setup->frameTiles != NO_TILES) {
            window->frameTile = Video_AllocTilesSub(window->frameBg, setup->frameTiles);
        }
        if (setup->objTiles != NO_TILES) {
            window->objTile = Video_AllocEndTilesSub(BG_SPRITES, setup->objTiles);
        }
    } else {
        if (setup->textTiles != NO_TILES) {
            window->textTile = Video_AllocTilesMain(window->textBg, setup->textTiles);
        }
        if (setup->frameTiles != NO_TILES) {
            window->frameTile = Video_AllocTilesMain(window->frameBg, setup->frameTiles);
        }
        if (setup->objTiles != NO_TILES) {
            window->objTile = Video_AllocEndTilesMain(BG_SPRITES, setup->objTiles);
        }
    }
    if ((setup->flags & WINDOW_NO_FRAME) != 0) {
        window->frame = 0;
    } else {
        window->frame = WindowMap_Alloc(setup->width * setup->height, setup->flags);
        if ((setup->flags & (WINDOW_EMPTY_FRAME | WINDOW_GRAPHIC_AS_TEXT)) != 0) {
            MIi_CpuClear16(window->frameFill, window->frame, window->height * window->width * 2);
        } else {
            graphic = Graphic_Get(window->graphic);
            screenSize = 0;
            if (graphic->screen[0] > MAP_BLOCK_PIXELS) {
                screenSize++;
            }
            if (graphic->screen[1] > MAP_BLOCK_PIXELS) {
                screenSize += 2;
            }
            ScreenData_CopyPart(window->graphicX, window->graphicY, window->width, window->height, graphic->screen[0] / 8,
                    graphic->screen + 6, window->frame, screenSize, graphic->tile | (graphic->palette << 12));
        }
    }
    if ((setup->flags & WINDOW_NO_TEXT) != 0) {
        window->text = 0;
    } else {
        window->text = WindowMap_Alloc(setup->width * setup->height, setup->flags);
        if ((setup->flags & WINDOW_GRAPHIC_AS_TEXT) != 0) {
            graphic = Graphic_Get(window->graphic);
            screenSize = 0;
            if (graphic->screen[0] > MAP_BLOCK_PIXELS) {
                screenSize++;
            }
            if (graphic->screen[1] > MAP_BLOCK_PIXELS) {
                screenSize += 2;
            }
            ScreenData_CopyPart(window->graphicX, window->graphicY, window->width, window->height, graphic->screen[0] / 8,
                    graphic->screen + 6, window->text, screenSize, graphic->tile | (graphic->palette << 12));
        } else {
            MIi_CpuClear16(window->textFill, window->text, window->height * window->width * 2);
        }
    }
    for (i = 0; i < WINDOW_SPRITES; i++) {
        window->sprites[i] = NO_WINDOW_SPRITE;
    }
    window->flags |= WINDOW_DRAW | WINDOW_OPEN;
    return id;
}

/* 0x0204F8AC Empties the memory for the maps of the windows: in both lists stands only its start */
void WindowMap_Init(void)
{
    s32 i;

    for (i = 0; i < WINDOW_MAPS; i++) {
        gWindowMapEndsSub[i] = 0;
        gWindowMapEndsMain[i] = 0;
    }
    gWindowMapEndsSub[0] = gWindowMapsSub;
    gWindowMapEndsMain[0] = gWindowMapsMain;
}

/* 0x0204F8FC Takes the next free part of the map memory, size entries long, and writes its end into the list. flags: those of the window */
u16 *WindowMap_Alloc(s32 size, u32 flags)
{
    u16 **ends;
    u16 *map;
    s32 i;

    if (flags & WINDOW_SUB) {
        ends = gWindowMapEndsSub;
    } else {
        ends = gWindowMapEndsMain;
    }
    for (i = WINDOW_MAPS - 1; i >= 0; i--) {
        if (ends[i] != 0) {
            break;
        }
    }
    map = ends[i];
    if (i < WINDOW_MAPS - 1) {
        ends[i + 1] = map + size;
    }
    return map;
}

/* 0x0204F944 Gives a part of the map memory back, and with it all that were taken after it */
void WindowMap_Free(u16 *map, u32 flags)
{
    u16 **ends;
    s32 i;
    s32 j;

    if (flags & WINDOW_SUB) {
        ends = gWindowMapEndsSub;
    } else {
        ends = gWindowMapEndsMain;
    }
    for (i = 0; i < WINDOW_MAPS; i++) {
        if (ends[i] == map) {
            for (j = i + 1; j < WINDOW_MAPS; j++) {
                ends[j] = 0;
            }
            return;
        }
    }
}

/* 0x0204F99C Closes a window: calls its callback a last time, deletes its sprites, clears its area and frees tiles and maps */
void Window_Close(s32 id)
{
    Window *window;
    s32 i;
    u8 sprite;

    window = Window_Get(id);
    if (window->flags == 0) {
        return;
    }
    if (window->callback != 0) {
        window->flags |= WINDOW_CLOSING;
        window->callback(window->flags, window);
    }
    if (window->flags & WINDOW_SUB) {
        if (window->textTile != NO_TILES) {
            Video_FreeTilesSub(window->textBg, window->textTile);
        }
        if (window->frameTile != NO_TILES) {
            Video_FreeTilesSub(window->frameBg, window->frameTile);
        }
        if (window->objTile != NO_TILES) {
            Video_FreeEndTilesSub(BG_SPRITES, window->objTile);
        }
        for (i = 0; i < WINDOW_SPRITES; i++) {
            sprite = window->sprites[i];
            if (sprite != NO_WINDOW_SPRITE) {
                Sprite_DeleteSub(sprite);
            }
        }
        if (window->frame != 0) {
            Background_FillSub(window->frameBg, window->x, window->y, window->width, window->height, window->frameFill);
        }
        if (window->text != 0) {
            Background_FillSub(window->textBg, window->x, window->y, window->width, window->height, window->textFill);
        }
    } else {
        if (window->textTile != NO_TILES) {
            Video_FreeTilesMain(window->textBg, window->textTile);
        }
        if (window->frameTile != NO_TILES) {
            Video_FreeTilesMain(window->frameBg, window->frameTile);
        }
        if (window->objTile != NO_TILES) {
            Video_FreeEndTilesMain(BG_SPRITES, window->objTile);
        }
        for (i = 0; i < WINDOW_SPRITES; i++) {
            sprite = window->sprites[i];
            if (sprite != NO_WINDOW_SPRITE) {
                Sprite_DeleteMain(sprite);
            }
        }
        if (window->frame != 0) {
            Background_FillMain(window->frameBg, window->x, window->y, window->width, window->height, window->frameFill);
        }
        if (window->text != 0) {
            Background_FillMain(window->textBg, window->x, window->y, window->width, window->height, window->textFill);
        }
    }
    if (window->frame != 0) {
        WindowMap_Free(window->frame, window->flags);
    }
    if (window->text != 0) {
        WindowMap_Free(window->text, window->flags);
    }
    window->flags = 0;
}

/* 0x0204FBBC Closes all windows */
void Window_CloseAll(void)
{
    s32 i;

    for (i = 0; i < WINDOW_COUNT; i++) {
        Window_Close(i);
    }
}

/* 0x0204FBDC The record of a window, 0 for a number from 8 on */
void *Window_Get(s32 id)
{
    if (id >= WINDOW_COUNT) {
        return 0;
    }
    return &gWindows[id];
}

/* 0x0204FBF8 Puts a window to another place (tiles) with the next frame */
void Window_MoveTo(s32 id, s32 x, s32 y)
{
    Window *window = Window_Get(id);

    window->targetX = x;
    window->targetY = y;
    window->stepX = 0;
    window->stepY = 0;
    window->flags |= WINDOW_DRAW | WINDOW_MOVING;
}

/* 0x0204FC2C Lets a window slide to another place, stepX and stepY tiles per frame; a step of 0 goes there at once */
void Window_SlideTo(u8 id, s32 x, s32 y, s32 stepX, s32 stepY)
{
    Window *window = Window_Get(id);

    window->targetX = x;
    window->targetY = y;
    window->stepX = stepX;
    window->stepY = stepY;
    window->flags |= WINDOW_DRAW | WINDOW_MOVING;
}

/* 0x0204FC64 1 while the window slides */
s32 Window_IsMoving(u8 id)
{
    Window *window = Window_Get(id);

    if (window == 0 || (window->flags & WINDOW_MOVING) == 0) {
        return 0;
    }
    return 1;
}

/* 0x0204FC90 Copies map entries into the frame map; the place counts from the corner of the window. Shown after Window_Redraw */
void Window_PutFrameTiles(s32 id, s32 x, s32 y, s32 width, s32 height, const u16 *src)
{
    Window *window;
    s32 row;
    s32 column;

    window = Window_Get(id);
    if (window->frame == 0) {
        return;
    }
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            window->frame[x + (y + row) * window->width + column] = src[row * width + column];
        }
    }
}

/* 0x0204FD1C The same for the text map */
void Window_PutTextTiles(s32 id, s32 x, s32 y, s32 width, s32 height, const u16 *src)
{
    Window *window;
    s32 row;
    s32 column;

    window = Window_Get(id);
    if (window->text == 0) {
        return;
    }
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            window->text[x + (y + row) * window->width + column] = src[row * width + column];
        }
    }
}

/* 0x0204FDA8 Fills an area of the frame map with one entry. WINDOW_ALL for place or size takes the whole window, WINDOW_FILL as entry its
 * own fill entry; this is how areas are emptied */
void Window_FillFrame(u8 id, s32 x, s16 y, s32 width, s16 height, s32 entry)
{
    Window *window;
    s32 column;
    s32 row;

    window = Window_Get(id);
    if (window->frame == 0) {
        return;
    }
    if (x == WINDOW_ALL) {
        x = 0;
    }
    if (y == WINDOW_ALL) {
        y = 0;
    }
    if (width == WINDOW_ALL) {
        width = window->width;
    }
    if (height == WINDOW_ALL) {
        height = window->height;
    }
    if (entry == WINDOW_FILL) {
        entry = window->frameFill;
    }
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            (window->frame + x)[window->width * (y + row) + column] = entry;
        }
    }
}

/* 0x0204FE74 The same for the text map; nearly every screen removes its texts this way */
void Window_FillText(u8 id, s32 x, s16 y, s32 width, s16 height, s32 entry)
{
    Window *window;
    s32 column;
    s32 row;

    window = Window_Get(id);
    if (window->text == 0) {
        return;
    }
    if (x == WINDOW_ALL) {
        x = 0;
    }
    if (y == WINDOW_ALL) {
        y = 0;
    }
    if (width == WINDOW_ALL) {
        width = window->width;
    }
    if (height == WINDOW_ALL) {
        height = window->height;
    }
    if (entry == WINDOW_FILL) {
        entry = window->textFill;
    }
    for (row = 0; row < height; row++) {
        for (column = 0; column < width; column++) {
            (window->text + x)[window->width * (y + row) + column] = entry;
        }
    }
}

/* 0x0204FF40 Has both maps of an open window copied to the backgrounds with the next frame */
void Window_Redraw(s32 id)
{
    Window *window = Window_Get(id);

    if (window->flags != 0) {
        window->flags |= WINDOW_DRAW;
    }
}

/* 0x0204FF5C Copies a part of a graphic (rect, tiles) into the frame map at x, y. graphic: slot, or WINDOW_OWN_GRAPHIC */
void Window_DrawFrameGraphic(s32 id, s32 graphic, Rect16 rect, s32 x, s32 y)
{
    Window *window = Window_Get(id);

    Window_CopyGraphic(id, graphic, rect, x, y, window->frame);
}

/* 0x0204FFE4 The same into the text map */
void Window_DrawTextGraphic(s32 id, s32 graphic, Rect16 rect, s32 x, s32 y)
{
    Window *window = Window_Get(id);

    Window_CopyGraphic(id, graphic, rect, x, y, window->text);
}

/* 0x0205006C Copies a part of a graphic into a map of the window */
void Window_CopyGraphic(u8 id, s8 graphicSlot, Rect16 rect, s16 x, s16 y, u16 *map)
{
    Window *window;
    Graphic *graphic;
    s16 screenSize;

    window = Window_Get(id);
    if (graphicSlot == WINDOW_OWN_GRAPHIC) {
        graphicSlot = window->graphic;
    }
    graphic = Graphic_Get(graphicSlot);
    screenSize = 0;
    if (graphic->screen[0] > MAP_BLOCK_PIXELS) {
        screenSize++;
    }
    if (graphic->screen[1] > MAP_BLOCK_PIXELS) {
        screenSize += 2;
    }
    ScreenData_CopyPartTo(rect, graphic->screen[0] / 8, graphic->screen + 6, x, y, window->width, map, screenSize,
            graphic->tile | (graphic->palette << 12));
}

/* 0x0205014C Creates a sprite that belongs to a window and goes with it, and answers its place in the window's list. slot -1 = the first
 * free place, else the sprite that stands there is replaced. x, y: pixels on the screen; key: sprites with the same files and the same
 * key share them (0x0207B320) */
s32 Window_AddSprite(u16 spriteId, s32 x, s32 y, s32 palette, s32 key, s32 order, u16 priority, s16 anim, s32 id, s32 slot)
{
    Window *window;
    s32 i;
    s32 sprite;
    u8 *sprites;

    window = Window_Get(id);
    if (window == 0) {
        return -1;
    }
    if (slot == -1) {
        for (i = 0; i < WINDOW_SPRITES; i++) {
            if (window->sprites[i] == NO_WINDOW_SPRITE) {
                break;
            }
        }
        slot = (s8)i;
    }
    sprites = window->sprites;
    if (sprites[slot] != NO_WINDOW_SPRITE) {
        if (window->flags & WINDOW_SUB) {
            Sprite_DeleteSub(sprites[slot]);
        } else {
            Sprite_DeleteMain(sprites[slot]);
        }
    }
    if (order < 0) {
        order = 0;
    }
    if (window->flags & WINDOW_SUB) {
        sprite = Sprite_CreateSub(spriteId, x, y, (u16)palette, key);
        Sprite_SetPrioritySub(sprite, priority);
        Sprite_SetOrderSub(sprite, order);
        Sprite_SetAnimSub(sprite, anim, -1);
    } else {
        sprite = Sprite_CreateMain(spriteId, x, y, palette, key);
        Sprite_SetPriorityMain(sprite, priority);
        Sprite_SetOrderMain(sprite, order);
        Sprite_SetAnimMain(sprite, anim, -1);
    }
    sprites[slot] = sprite;
    return slot;
}

/* 0x020502A0 The number of a sprite of the window, or NO_WINDOW_SPRITE */
u8 Window_GetSprite(s32 id, s8 slot)
{
    Window *window = Window_Get(id);

    if (window == 0 || window->sprites[slot] == NO_WINDOW_SPRITE) {
        return NO_WINDOW_SPRITE;
    }
    return window->sprites[slot];
}

/* 0x020502C4 Deletes a sprite of the window. Its place in the list keeps the old number */
void Window_DeleteSprite(u8 id, s32 slot)
{
    Window *window = Window_Get(id);
    u8 sprite;

    if (window == 0) {
        return;
    }
    sprite = window->sprites[slot];
    if (sprite == NO_WINDOW_SPRITE) {
        return;
    }
    if (window->flags & WINDOW_SUB) {
        Sprite_DeleteSub(sprite);
    } else {
        Sprite_DeleteMain(sprite);
    }
}

/* 0x02050304 Moves a sprite of the window to a place on the screen, pixels */
void Window_SetSpritePosition(s32 id, s32 slot, s32 x, s32 y)
{
    Window *window = Window_Get(id);
    u8 sprite;

    if (window == 0) {
        return;
    }
    sprite = window->sprites[slot];
    if (sprite == NO_WINDOW_SPRITE) {
        return;
    }
    if (window->flags & WINDOW_SUB) {
        Sprite_SetPosSub(sprite, (u16)x, (u16)y);
    } else {
        Sprite_SetPosMain(sprite, (u16)x, (u16)y);
    }
}

/* 0x02050368 Starts an animation of a sprite of the window, without end */
void Window_SetSpriteAnim(s32 id, s32 slot, s32 anim)
{
    Window_SetSpriteAnimLoops(id, slot, anim, -1);
}

/* 0x02050378 The same with a number of rounds, -1 = without end */
void Window_SetSpriteAnimLoops(s32 id, s32 slot, s32 anim, s32 loops)
{
    Window *window = Window_Get(id);
    u8 sprite;

    if (window == 0) {
        return;
    }
    sprite = window->sprites[slot];
    if (sprite == NO_WINDOW_SPRITE) {
        return;
    }
    if (window->flags & WINDOW_SUB) {
        Sprite_SetAnimSub(sprite, (s16)anim, (s16)loops);
    } else {
        Sprite_SetAnimMain(sprite, (s16)anim, (s16)loops);
    }
}

/* 0x020503DC Makes a sprite of the window translucent; a list shows the choices that are not selected this way */
void Window_SetSpriteTranslucent(u8 id, s8 slot)
{
    Window *window = Window_Get(id);
    u8 sprite;

    if (window == 0) {
        return;
    }
    sprite = window->sprites[slot];
    if (sprite == NO_WINDOW_SPRITE) {
        return;
    }
    if (window->flags & WINDOW_SUB) {
        Sprite_SetTranslucentSub(sprite);
    } else {
        Sprite_SetTranslucentMain(sprite);
    }
}

/* 0x0205041C Makes it solid again */
void Window_ClearSpriteTranslucent(u8 id, s8 slot)
{
    Window *window = Window_Get(id);
    u8 sprite;

    if (window == 0) {
        return;
    }
    sprite = window->sprites[slot];
    if (sprite == NO_WINDOW_SPRITE) {
        return;
    }
    if (window->flags & WINDOW_SUB) {
        Sprite_ClearTranslucentSub(sprite);
    } else {
        Sprite_ClearTranslucentMain(sprite);
    }
}

/* 0x0205045C Shows a window partly open: moves the left and the right edge of a map towards the middle and fills the rest outside with
 * one entry. percent 0 = closed, 100 = open */
void Window_OpenTilesFromMiddle(u16 *map, s32 width, s32 height, u16 fill, s32 percent)
{
    s32 right;
    s32 column;
    s32 row;
    s32 left;
    s32 half;
    s32 place;
    s32 visible;

    if (width % 2 != 0) {
        left = (u16)(width / 2 + 1);
        right = left;
    } else {
        left = (u16)(width / 2 - 1);
        right = (u16)(left + 1);
    }
    if (percent > 100) {
        percent = 100;
    }
    if (percent < 0) {
        percent = 0;
    }
    visible = percent * width;
    half = (s16)(visible / 100 / 2);
    for (column = 0; column < half; column++) {
        for (row = 0; row < height; row++) {
            place = left + row * width - column;
            map[place] = map[place - (width / 2 - half)];
            (map + right)[row * width + column] = (map + (width / 2 - half) + right)[row * width + column];
        }
    }
    for (column = half; column < width / 2; column++) {
        for (row = 0; row < height; row++) {
            map[left + row * width - column] = fill;
            map[row * width + right + column] = fill;
        }
    }
}

/* 0x020505F8 Shows a picture in a message box at a character of the map for 90 frames (script commands 0x020420B0 and 0x02042128).
 * unusedA and unusedB are kept but never read */
void PictureBox_Open(u16 picture, u16 unusedA, u16 unusedB, u16 character, u16 side)
{
    MessageBox *box = Task_Create(PictureBox_Task, WINDOW_TASK);

    box->state = BOX_STATE_LOAD;
    box->timer = 0;
    box->picture = picture;
    box->unusedA = unusedA;
    box->unusedB = unusedB;
    box->side = side;
    box->character = character;
    gPictureBoxTaskId = Task_GetId(box);
}

/* 0x02050654 Task of the picture box: opens a window at the character, copies the picture (13 x 4 tiles, one below the other in the
 * graphic of slot 1) into it, adds the arrow and closes everything after 90 frames */
void PictureBox_Task(void)
{
    Rect16 rect;
    WindowSetup setup;
    Window *window;
    MessageBox *box;
    s32 arrow;
    s32 x, y;
    s32 characterY, top;
    s32 sprite;

    box = Task_GetCurrent();
    switch (box->state) {
    case BOX_STATE_LOAD:
        box->graphic = WindowGraphic_LoadMain(GRAPHIC_MESSAGE_BOX, NEW_TILES, 12);
        box->state++;
        break;
    case BOX_STATE_SHOW:
        MessageBox_GetPlaceMain(&rect, box->character, box->side);
        top = rect.y;
        x = rect.w;
        characterY = rect.h;
        setup.flags = WINDOW_NO_TEXT;
        setup.x = rect.x;
        setup.y = top;
        setup.graphic = box->graphic;
        setup.graphicX = 0;
        setup.graphicY = 0;
        setup.width = MESSAGE_BOX_WIDTH;
        setup.height = MESSAGE_BOX_HEIGHT;
        setup.textFill = 0;
        setup.frameFill = 0;
        setup.textTiles = NO_TILES;
        setup.frameTiles = NO_TILES;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        box->window = Window_Open(&setup);
        rect.x = 0;
        rect.y = box->picture % 10 * 4;
        rect.w = 13;
        rect.h = 4;
        Window_DrawFrameGraphic(box->window, 1, rect, 5, 2);
        window = Window_Get(box->window);
        if (characterY < (s16)(top * 8)) {
            arrow = 0;
            y = (s16)(window->y * 8);
            if (x < 64) {
                x = (s16)(window->x * 8 + 64);
            } else if (x > 119) {
                x = (s16)(window->x * 8 + 119);
            }
        } else {
            arrow = 1;
            y = (s16)(window->y * 8 + 48);
            if (x < 64) {
                x = (s16)(window->x * 8 + 49);
            } else if (x > 119) {
                x = (s16)(window->x * 8 + 119);
            }
        }
        sprite = Sprite_CreateMain(SPRITE_MESSAGE_ARROW, x, y, 11, 0);
        window->sprites[2] = sprite;
        Sprite_SetAnimMain(sprite & 0xff, arrow, -1);
        box->timer = 90;
        box->state++;
        break;
    case BOX_STATE_WAIT:
        box->timer--;
        if (box->timer > 0) {
            return;
        }
        Window_Close(box->window);
        box->state = BOX_STATE_CLOSE;
        break;
    case BOX_STATE_CLOSE:
        Graphic_Release(box->graphic);
        Task_End(box);
        gPictureBoxTaskId = 0;
        break;
    }
}

/* 0x0205093C Where a message box stands on the main screen: x, y = its corner in tiles, w, h = middle of the character in pixels (for
 * the arrow). character: a character of the map, or 0xffff, 0xfffe, ... for a row of gMessageBoxPlaces. side: BOX_ */
void MessageBox_GetPlaceMain(void *rectOut, u16 character, u16 side)
{
    Rect16 *out = rectOut;
    Rect16 rect;

    if (character > FIXED_PLACES) {
        s32 place = -1 - (s16)character;

        rect.x = gMessageBoxPlaces[place].x;
        rect.y = gMessageBoxPlaces[place].y;
        rect.w = SCREEN_WIDTH / 2;
        rect.h = SCREEN_HEIGHT / 2;
    } else {
        rect = Character_GetBoxMain(character);
        rect = MessageBox_ChoosePlace(rect, side);
    }
    *out = rect;
}

/* 0x02050A04 The same for the sub screen */
void MessageBox_GetPlaceSub(void *rectOut, u16 character, u16 side)
{
    Rect16 *out = rectOut;
    Rect16 rect;

    if (character > FIXED_PLACES) {
        s32 place = -1 - (s16)character;

        rect.x = gMessageBoxPlaces[place].x;
        rect.y = gMessageBoxPlaces[place].y;
        rect.w = SCREEN_WIDTH / 2;
        rect.h = SCREEN_HEIGHT / 2;
    } else {
        rect = Character_GetBoxSub(character);
        rect = MessageBox_ChoosePlace(rect, side);
    }
    *out = rect;
}

/* 0x02050ACC The place of a box (23 x 8 tiles) for the rectangle of a character in pixels: above or below it, as far to its middle as
 * the screen allows. Answer as in MessageBox_GetPlaceMain */
Rect16 MessageBox_ChoosePlace(Rect16 rect, s32 side)
{
    s32 y;
    s32 x;
    s32 middleX;

    switch (side) {
    case BOX_ABOVE:
        if (rect.y > 96) {
            y = (s16)(rect.y / 8 - 11);
        } else {
            y = (s16)((rect.y + rect.h) / 8 + 3);
        }
        break;
    case BOX_BELOW:
        if (rect.y + rect.h < 104) {
            y = (s16)((rect.y + rect.h) / 8 + 3);
        } else {
            y = (s16)(rect.y / 8 - 11);
        }
        break;
    case BOX_AUTO:
    case 3:
    default:
        if (rect.y + rect.h / 2 > SCREEN_HEIGHT / 2) {
            y = (s16)(rect.y / 8 - 11);
        } else {
            y = (s16)((rect.y + rect.h) / 8 + 3);
        }
        break;
    }
    middleX = rect.x + rect.w / 2;
    x = (s16)(middleX / 8 - 11);
    if (y > 16) {
        y = 16;
    }
    if (y < 1) {
        y = 1;
    }
    if (x > 7) {
        x = 7;
    }
    if (x < 0) {
        x = 0;
    }
    rect.x = x;
    rect.h = rect.y + rect.h / 2;
    rect.y = y;
    rect.w = middleX;
    return rect;
}

/* 0x02050C6C Whether a picture box stands on the screen */
s32 PictureBox_IsOpen(void)
{
    return gPictureBoxTaskId != 0;
}

/* 0x02050C88 Opens the message box of the main screen at a character (parameters as in MessageBox_GetPlaceMain) */
void MessageBox_OpenMain(u16 character, u16 side)
{
    MessageBox *box = Task_Create(MessageBox_TaskMain, MESSAGE_BOX_TASK);

    box->state = BOX_STATE_LOAD;
    box->timer = 0;
    box->side = side;
    box->character = character;
    gMessageBoxMainTaskId = Task_GetId(box);
}

/* 0x02050CCC The same for the sub screen */
void MessageBox_OpenSub(u16 character, u16 side)
{
    MessageBox *box = Task_Create(MessageBox_TaskSub, MESSAGE_BOX_TASK);

    box->state = BOX_STATE_LOAD;
    box->timer = 0;
    box->side = side;
    box->character = character;
    gMessageBoxSubTaskId = Task_GetId(box);
}

/* 0x02050D10 Task of the message box of the main screen: loads frame and fonts, opens the window and waits. The script system puts text and
 * sprites into it and sets BOX_STATE_CLOSE at the end */
void MessageBox_TaskMain(void)
{
    MessageBox *box;
    WindowSetup setup;
    Rect16 rect;
    s32 state;

    box = Task_GetCurrent();
    state = box->state;
    switch (state) {
    case BOX_STATE_LOAD:
        Background_SetPrioritiesMain(1, 0, 3, 2);
        reg_G2_BLDCNT = 0;
        box->graphic = WindowGraphic_LoadMain(GRAPHIC_MESSAGE_BOX, NEW_TILES, 14);
        Font_LoadMain(FONT_DG, -1, 15);
        Font_LoadMain(FONT_00, -1, 15);
        box->state++;
        return;
    case BOX_STATE_SHOW:
        MessageBox_GetPlaceMain(&rect, box->character, box->side);
        setup.flags = WINDOW_NO_TEXT;
        setup.x = rect.x;
        setup.y = rect.y;
        setup.graphic = box->graphic;
        setup.graphicX = 0;
        setup.graphicY = 0;
        setup.width = MESSAGE_BOX_WIDTH;
        setup.height = MESSAGE_BOX_HEIGHT;
        setup.textFill = 0;
        setup.frameFill = 0;
        setup.textTiles = NO_TILES;
        setup.frameTiles = NO_TILES;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        box->window = Window_Open(&setup);
        box->arrow = NO_BOX_SPRITE;
        box->nameFrame = NO_BOX_SPRITE;
        box->face = NO_BOX_SPRITE;
        box->name = 0;
        gScriptBoxState &= ~SCRIPT_BOX_OPENING_MAIN;
        box->state = BOX_STATE_OPEN;
        return;
    case BOX_STATE_OPEN:
        return;
    case BOX_STATE_CLOSE:
        if (box->face != NO_BOX_SPRITE) {
            Sprite_DeleteMain(box->face);
        }
        if (box->nameFrame != NO_BOX_SPRITE) {
            Sprite_DeleteMain(box->nameFrame);
        }
        if (box->arrow != NO_BOX_SPRITE) {
            Sprite_DeleteMain(box->arrow);
        }
        if (box->name != 0) {
            SpriteText_DeleteMain(box->name);
        }
        Window_Close(box->window);
        Graphic_Release(box->graphic);
        Font_ReleaseMain(FONT_DG);
        Font_ReleaseMain(FONT_00);
        Background_SetPrioritiesMain(0, 1, 3, 2);
        Task_End(box);
        gScriptBoxState &= ~(SCRIPT_BOX_OPENING_MAIN | SCRIPT_BOX_MAIN);
        gMessageBoxMainTaskId = 0;
        break;
    }
}

/* 0x02050F48 The same for the sub screen; here the box comes and goes with the mosaic of the hardware */
void MessageBox_TaskSub(void)
{
    MessageBox *box;
    WindowSetup setup;
    Rect16 rect;
    s32 state;

    box = Task_GetCurrent();
    state = box->state;
    switch (state) {
    case BOX_STATE_LOAD:
        Window_SetLayersSub(1, 0);
        box->graphic = WindowGraphic_LoadSub(GRAPHIC_MESSAGE_BOX, NEW_TILES, 14);
        Font_LoadSub(FONT_DG, -1, 15);
        Font_LoadSub(FONT_00, -1, 15);
        box->state++;
        return;
    case BOX_STATE_SHOW:
        MessageBox_GetPlaceSub(&rect, box->character, box->side);
        setup.flags = WINDOW_SUB | WINDOW_NO_TEXT;
        setup.x = rect.x;
        setup.y = rect.y;
        setup.graphic = box->graphic;
        setup.graphicX = 0;
        setup.graphicY = 0;
        setup.width = MESSAGE_BOX_WIDTH;
        setup.height = MESSAGE_BOX_HEIGHT;
        setup.textFill = 0;
        setup.frameFill = 0;
        setup.textTiles = NO_TILES;
        setup.frameTiles = NO_TILES;
        setup.objTiles = NO_TILES;
        setup.callback = 0;
        box->window = Window_Open(&setup);
        box->arrow = NO_BOX_SPRITE;
        box->nameFrame = NO_BOX_SPRITE;
        box->face = NO_BOX_SPRITE;
        box->name = 0;
        Sound_PlayEffect(5);
        box->mosaicH = 10;
        box->mosaicV = 10;
        reg_G2S_DB_BG0CNT |= BG_CONTROL_MOSAIC;
        box->state++;
        /* falls through */
    case BOX_STATE_WAIT:
        *(volatile u8 *)REG_DB_MOSAIC_ADDR = box->mosaicH | (box->mosaicV << 4);
        box->mosaicH -= 2;
        box->mosaicV -= 2;
        if (box->mosaicV >= 0) {
            return;
        }
        reg_G2S_DB_BG0CNT &= ~BG_CONTROL_MOSAIC;
        gScriptBoxState &= ~SCRIPT_BOX_OPENING_SUB;
        box->state = BOX_STATE_OPEN;
        return;
    case BOX_STATE_OPEN:
        return;
    case BOX_STATE_CLOSE:
        if (box->face != NO_BOX_SPRITE) {
            Sprite_DeleteSub(box->face);
        }
        if (box->nameFrame != NO_BOX_SPRITE) {
            Sprite_DeleteSub(box->nameFrame);
        }
        if (box->arrow != NO_BOX_SPRITE) {
            Sprite_DeleteSub(box->arrow);
        }
        if (box->name != 0) {
            SpriteText_DeleteSub(box->name);
        }
        box->face = NO_BOX_SPRITE;
        box->nameFrame = NO_BOX_SPRITE;
        box->arrow = NO_BOX_SPRITE;
        box->name = 0;
        box->mosaicH = 0;
        box->mosaicV = 0;
        reg_G2S_DB_BG0CNT |= BG_CONTROL_MOSAIC;
        box->state++;
        /* falls through */
    case BOX_STATE_CLOSING:
        *(volatile u8 *)REG_DB_MOSAIC_ADDR = box->mosaicH | (box->mosaicV << 4);
        box->mosaicH += 2;
        box->mosaicV++;
        if (box->mosaicH < 10) {
            return;
        }
        reg_G2S_DB_BG0CNT &= ~BG_CONTROL_MOSAIC;
        Window_Close(box->window);
        Graphic_Release(box->graphic);
        Font_ReleaseSub(FONT_DG);
        Font_ReleaseSub(FONT_00);
        Task_End(box);
        gScriptBoxState &= ~(SCRIPT_BOX_OPENING_SUB | SCRIPT_BOX_SUB);
        gMessageBoxSubTaskId = 0;
        return;
    }
}

/* 0x02051274 Closes the message box of the main screen at once, without its task */
void MessageBox_CloseMain(void)
{
    MessageBox *box = Task_GetById(gMessageBoxMainTaskId);

    if (box == 0) {
        return;
    }
    if (box->face != NO_BOX_SPRITE) {
        Sprite_DeleteMain(box->face);
    }
    if (box->nameFrame != NO_BOX_SPRITE) {
        Sprite_DeleteMain(box->nameFrame);
    }
    if (box->arrow != NO_BOX_SPRITE) {
        Sprite_DeleteMain(box->arrow);
    }
    if (box->name != 0) {
        SpriteText_DeleteMain(box->name);
    }
    Window_Close(box->window);
    Graphic_Release(box->graphic);
    Font_ReleaseMain(FONT_DG);
    Font_ReleaseMain(FONT_00);
    TextFile_Close();
    Task_End(box);
    gScriptBoxState &= ~(SCRIPT_BOX_OPENING_MAIN | SCRIPT_BOX_MAIN);
    gMessageBoxMainTaskId = 0;
}

/* 0x02051330 Prepares a text area: the caller sets flags, bg, tile, font, width, height, buffer and map (with their own flags palette and
 * color), this function fills in the values of the font, takes tiles and memory that were not given and colours the area */
void Text_Init(void *textArg)
{
    Text *text = textArg;
    Graphic *font;
    u32 bufferSize;
    u32 mapSize;
    s32 i;

    if (text->flags & DRAW_SUB) {
        font = Font_GetSub(text->font);
    } else {
        font = Font_GetMain(text->font);
    }
    text->x = 0;
    text->y = 0;
    if ((text->flags & DRAW_OWN_PALETTE) == 0) {
        text->palette = font->palette;
    }
    if ((text->flags & DRAW_OWN_BACK_COLOR) == 0) {
        text->color = 0;
    }
    text->spacing = font->spacing;
    text->fixedWidth = font->width;
    if (text->tile == TEXT_NEW_TILES) {
        if (text->bg < BG_SPRITES) {
            if ((text->flags & DRAW_SUB) != 0) {
                text->tile = Video_AllocTilesSub(text->bg, text->height * text->width);
            } else {
                text->tile = Video_AllocTilesMain(text->bg, text->height * text->width);
            }
        } else {
            if ((text->flags & DRAW_SUB) != 0) {
                text->tile = Video_AllocEndTilesSub(text->bg, ((text->height + 1) / 2 * (text->width + 1)) / 2);
            } else {
                text->tile = Video_AllocEndTilesMain(text->bg, ((text->height + 1) / 2 * (text->width + 1)) / 2);
            }
        }
        text->flags |= TEXT_OWN_TILES;
    }
    if (text->bg < BG_SPRITES) {
        bufferSize = text->width * text->height * TILE_BYTES_16;
    } else {
        bufferSize = (text->width + 1) / 2 * (4 * TILE_BYTES_16);
    }
    if (text->buffer == 0) {
        text->buffer = HeapAlloc(bufferSize, 4);
        text->flags |= TEXT_OWN_BUFFER;
    } else if (text->buffer == TEXT_FRAME_MEMORY) {
        text->buffer = Video_AllocForFrame(bufferSize);
    }
    if (text->bg < BG_SPRITES) {
        mapSize = text->width * text->height * sizeof(u16);
    } else {
        mapSize = (text->width + 1) / 2 * sizeof(OamEntry);
    }
    if (text->map == 0) {
        text->map = HeapAlloc(mapSize, 4);
        text->flags |= TEXT_OWN_MAP;
    } else if (text->map == TEXT_FRAME_MEMORY) {
        text->map = Video_AllocForFrame(mapSize);
        text->flags |= TEXT_FRAME_MAP;
    }
    MIi_CpuClear16(text->color | (text->color << 4) | (text->color << 8) | (text->color << 12), text->buffer, bufferSize);
    if (text->bg >= BG_SPRITES) {
        return;
    }
    for (i = 0; i < text->width * text->height; i++) {
        text->map[i] = (text->tile + i) | (text->palette << 12);
    }
}

/* 0x02051654 Fills tiles with one colour (0 to 15) */
void Text_FillTiles(void *dst, u16 color, s32 count)
{
    u32 pixels = color | (color << 4) | (color << 8) | (color << 12);

    MIi_CpuClear16(pixels, dst, count * TILE_BYTES_16);
}

/* 0x0205167C Empties a text area; the next letter stands at its start again */
void Text_Clear(void *textArg)
{
    Text *text = textArg;
    s32 i;

    text->x = 0;
    text->y = 0;
    if (text->buffer != 0) {
        u16 color = text->color;

        MIi_CpuClear16(color | (color << 4) | (color << 8) | (color << 12), text->buffer,
                text->width * text->height * TILE_BYTES_16);
    }
    if (text->map == 0) {
        return;
    }
    for (i = 0; i < text->width * text->height; i++) {
        text->map[i] = (text->tile + i) | (text->palette << 12);
    }
}

/* 0x02051724 Draws a text into the text map of a window. x, y, width, height: tiles; tile: first of the window's text tiles to use, the
 * area takes width x height of them; font: FONT_; flags: DRAW_ */
void Window_DrawText(s32 id, s32 x, s32 y, s32 width, s32 height, u16 *str, s32 tile, u16 font, u16 flags)
{
    Text text;
    Window *window = Window_Get(id);

    if (window->flags & WINDOW_SUB) {
        flags |= DRAW_SUB;
    }
    text.flags = flags;
    text.bg = window->textBg;
    if (tile >= ABSOLUTE_TILE) {
        text.tile = tile - ABSOLUTE_TILE;
    } else {
        text.tile = window->textTile + tile;
    }
    text.font = font;
    text.width = width;
    text.height = height;
    text.buffer = TEXT_FRAME_MEMORY;
    text.map = TEXT_FRAME_MEMORY;
    Text_Init(&text);
    Text_DrawWrapped(&text, str, width * 8);
    Text_ShowInWindow(&text, (s16)x, (s16)y, id);
    Text_Free(&text);
}

/* 0x020517E8 The same with a palette and a colour behind the letters */
void Window_DrawTextColored(u8 id, s32 x, s32 y, s32 width, s32 height, u16 *str, s32 tile, s32 palette, u8 color,
        u16 font, u16 flags)
{
    Text text;
    Window *window = Window_Get(id);

    if (window->flags & WINDOW_SUB) {
        flags |= DRAW_SUB;
    }
    text.flags = flags | (DRAW_OWN_PALETTE | DRAW_OWN_BACK_COLOR);
    text.bg = window->textBg;
    if (tile >= ABSOLUTE_TILE) {
        text.tile = tile - ABSOLUTE_TILE;
    } else {
        text.tile = window->textTile + tile;
    }
    text.font = font;
    text.palette = palette;
    text.color = color;
    text.width = width;
    text.height = height;
    text.buffer = TEXT_FRAME_MEMORY;
    text.map = TEXT_FRAME_MEMORY;
    Text_Init(&text);
    Text_DrawWrapped(&text, str, width * 8);
    Text_ShowInWindow(&text, (s16)x, (s16)y, id);
    Text_Free(&text);
}

/* 0x020518C0 The same; the palette counts from that of the window's graphic */
void Window_DrawTextGraphicPalette(u8 id, s32 x, s32 y, s32 width, s32 height, u16 *str, s32 tile, s32 palette, u8 color,
        u16 font, u16 flags)
{
    Window *window = Window_Get(id);
    Graphic *graphic = Graphic_Get(window->graphic);

    Window_DrawTextColored(id, x, y, width, height, str, tile, palette + graphic->palette, color, font, flags);
}

/* 0x02051940 Window_DrawText for the frame map */
void Window_DrawFrameText(u8 id, s32 x, s32 y, s32 width, s32 height, u16 *str, s32 tile, u16 font, u16 flags)
{
    Text text;
    Window *window = Window_Get(id);

    if (window->flags & WINDOW_SUB) {
        flags |= DRAW_SUB;
    }
    text.flags = flags;
    text.bg = window->frameBg;
    if (tile >= ABSOLUTE_TILE) {
        text.tile = tile - ABSOLUTE_TILE;
    } else {
        text.tile = window->frameTile + tile;
    }
    text.font = font;
    text.width = width;
    text.height = height;
    text.buffer = TEXT_FRAME_MEMORY;
    text.map = TEXT_FRAME_MEMORY;
    Text_Init(&text);
    Text_DrawWrapped(&text, str, width * 8);
    Text_ShowOnFrame(&text, x, y, id);
    Text_Free(&text);
}

/* 0x02051A04 Window_DrawTextColored for the frame map; palette 0xff = that of the window's graphic */
void Window_DrawFrameTextColored(s32 id, s32 x, s32 y, s32 width, s32 height, u16 *str, s32 tile, s32 palette, u8 color,
        u16 font, u16 flags)
{
    Text text;
    Window *window;

    window = Window_Get(id);
    if (palette == 0xff) {
        palette = ((Graphic *)Graphic_Get(window->graphic))->palette;
    }
    if (window->flags & WINDOW_SUB) {
        flags |= DRAW_SUB;
    }
    text.flags = flags | (DRAW_OWN_PALETTE | DRAW_OWN_BACK_COLOR);
    text.bg = window->frameBg;
    if (tile >= ABSOLUTE_TILE) {
        text.tile = tile - ABSOLUTE_TILE;
    } else {
        text.tile = window->frameTile + tile;
    }
    text.font = font;
    text.palette = palette;
    text.color = color;
    text.width = width;
    text.height = height;
    text.buffer = TEXT_FRAME_MEMORY;
    text.map = TEXT_FRAME_MEMORY;
    Text_Init(&text);
    Text_DrawWrapped(&text, str, width * 8);
    Text_ShowOnFrame(&text, x, y, id);
    Text_Free(&text);
}

/* 0x02051AFC Changes one colour into another in count tiles */
void Text_ReplaceColor(u16 *tiles, s32 count, s32 from, s32 to)
{
    s32 i;

    if (from == to) {
        return;
    }
    for (i = 0; i < count * 16; i++) {
        if (from == (tiles[i] & 0xf)) {
            tiles[i] = (tiles[i] & 0xfff0) | to;
        }
        if ((from << 4) == (tiles[i] & 0xf0)) {
            tiles[i] = (tiles[i] & 0xff0f) | (to << 4);
        }
        if ((from << 8) == (tiles[i] & 0xf00)) {
            tiles[i] = (tiles[i] & 0xf0ff) | (to << 8);
        }
        if ((from << 12) == (tiles[i] & 0xf000)) {
            tiles[i] = (tiles[i] & 0x0fff) | (to << 12);
        }
    }
}

/* 0x02051BC4 Frees what Text_Init has taken for a text */
void Text_Free(void *textArg)
{
    Text *text = textArg;

    if (text->flags & TEXT_OWN_TILES) {
        if (text->flags & DRAW_SUB) {
            Video_FreeTilesSub(text->bg, text->tile);
        } else {
            Video_FreeTilesMain(text->bg, text->tile);
        }
    }
    if (text->flags & TEXT_OWN_MAP) {
        HeapFree(text->map);
    }
    if (text->flags & TEXT_OWN_BUFFER) {
        HeapFree(text->buffer);
    }
    text->flags = 0;
}

/* Text_DrawLetter: whether a flag is set for all texts or for this one */
#define TEXT_FLAG(bit) ((*allFlags & (bit)) || (text->flags & (bit)))

/* 0x02051C64 Draws one letter into the text's buffer and goes on by its width. A letter that does not fit the line begins the next one;
 * when there is none, the place goes back to the start and the answer is 0. In font00 and font_n colour 1 is the letter and 2 its shadow */
s32 Text_DrawLetter(Text *text, u16 letter)
{
    u16 *tiles;
    s16 width;
    s16 count;
    s16 height;
    s16 column;
    s16 row;
    u16 font;
    Graphic *info;
    u16 *glyph;
    s32 i;
    u16 *allFlags = &gTextFlags;

    if ((*allFlags | text->flags) & DRAW_FONT_DG) {
        font = FONT_DG;
    } else {
        font = text->font;
    }
    if (text->flags & DRAW_SUB) {
        info = Font_GetSub(font);
        glyph = Font_GetLetterSub(font, letter);
    } else {
        info = Font_GetMain(font);
        glyph = Font_GetLetterMain(font, letter);
    }
    width = info->font->width / 8;
    height = info->font->height / 8;

    if (text->x + *glyph > text->width * 8) {
        text->x = 0;
        text->y += height * 8;
    }
    if (text->y + height * 8 > text->height * 8) {
        text->x = 0;
        text->y = 0;
        return 0;
    }

    if (width + text->x / 8 < text->width) {
        count = width + 1;
    } else {
        count = width;
    }
    tiles = HeapAlloc(count * TILE_BYTES_16, 4);

    column = text->x / 8;
    row = text->y / 8;
    for (i = 0; i < height; i++) {
        Text_FillTiles(tiles, text->color, count);
        MIi_CpuCopy16(&glyph[i * width * 16 + 1], tiles, width * TILE_BYTES_16);
        if (font == FONT_00 || font == FONT_N) {
            if (TEXT_FLAG(DRAW_GREY)) {
                Text_ReplaceColor(tiles, width, 1, 10);
                Text_ReplaceColor(tiles, width, 2, 2);
            } else if (TEXT_FLAG(DRAW_RED)) {
                Text_ReplaceColor(tiles, width, 1, 9);
                Text_ReplaceColor(tiles, width, 2, 12);
            } else if (TEXT_FLAG(DRAW_WHITE)) {
                Text_ReplaceColor(tiles, width, 1, 8);
                Text_ReplaceColor(tiles, width, 2, 4);
            } else if (TEXT_FLAG(DRAW_CYAN)) {
                Text_ReplaceColor(tiles, width, 1, 5);
                Text_ReplaceColor(tiles, width, 2, 4);
            } else if (TEXT_FLAG(DRAW_GREEN)) {
                Text_ReplaceColor(tiles, width, 1, 14);
                Text_ReplaceColor(tiles, width, 2, 15);
            } else if (TEXT_FLAG(DRAW_ORANGE)) {
                Text_ReplaceColor(tiles, width, 1, 11);
                Text_ReplaceColor(tiles, width, 2, 12);
            } else if (TEXT_FLAG(DRAW_BLUE)) {
                Text_ReplaceColor(tiles, width, 1, 4);
                Text_ReplaceColor(tiles, width, 2, 5);
            } else if (TEXT_FLAG(DRAW_LIGHT_BLUE)) {
                Text_ReplaceColor(tiles, width, 1, 6);
                Text_ReplaceColor(tiles, width, 2, 7);
            }
        }
        if (text->color != 0) {
            Text_ReplaceColor(tiles, width, 0, text->color);
        }
        Text_ShiftTiles(tiles, count, text->x % 8, text->color);
        Text_OverlayTiles(text->buffer + (text->width * (row + i) + column) * 16, tiles, text->color, count);
        MIi_CpuCopy16(tiles, text->buffer + (text->width * (row + i) + column) * 16, count * TILE_BYTES_16);
    }

    if (text->flags & DRAW_FIXED_WIDTH) {
        text->x += text->fixedWidth;
    } else {
        text->x += *(s16 *)glyph + text->spacing;
    }
    HeapFree(tiles);
    return 1;
}

/* 0x0205215C Another width (pixels) for the letters with DRAW_FIXED_WIDTH; after Text_Init */
void Text_SetFixedWidth(void *textArg, u16 width)
{
    Text *text = textArg;

    text->fixedWidth = width;
}

/* 0x02052164 The colour behind the letters */
void Text_SetBackColor(void *textArg, u16 color)
{
    Text *text = textArg;

    text->color = color;
}

/* 0x0205216C Another palette; Text_Clear writes it into the map */
void Text_SetPalette(void *textArg, u16 palette)
{
    Text *text = textArg;

    text->palette = palette;
}

/* 0x02052174 Another font (FONT_) with its palette, spacing and width */
void Text_SetFont(void *textArg, u16 font)
{
    Text *text = textArg;
    Graphic *graphic;

    if (text->flags & DRAW_SUB) {
        graphic = Font_GetSub(font);
    } else {
        graphic = Font_GetMain(font);
    }
    text->font = font;
    text->palette = graphic->palette;
    text->spacing = graphic->spacing;
    text->fixedWidth = graphic->width;
}

/* 0x020521BC Puts all pixels of src over dst that do not have the background colour */
void Text_OverlayTiles(u16 *src, u16 *dst, s32 color, s32 count)
{
    s32 i;
    s32 size = count * 16;

    for (i = 0; i < size; i++) {
        u16 pixels = src[i];
        u32 pixel0 = pixels & 0xf;
        u32 pixel1;
        u32 pixel2;
        u32 pixel3;

        if (pixel0 != color) {
            dst[i] = pixel0 | (dst[i] & 0xfff0);
        }
        pixel1 = pixels & 0xf0;
        if (pixel1 != (color << 4)) {
            dst[i] = pixel1 | (dst[i] & 0xff0f);
        }
        pixel2 = pixels & 0xf00;
        if (pixel2 != (color << 8)) {
            dst[i] = pixel2 | (dst[i] & 0xf0ff);
        }
        pixel3 = pixels & 0xf000;
        if (pixel3 != (color << 12)) {
            dst[i] = pixel3 | (dst[i] & 0x0fff);
        }
    }
}

/* 0x0205227C Moves a row of tiles to the right by shift pixels (0 to 7); from the left comes the background colour */
void Text_ShiftTiles(u16 *tiles, s32 count, s32 shift, u32 color)
{
    s32 i;
    s32 tile;
    s32 row;
    s32 place;
    u16 middle;
    u32 carry;

    for (i = 0; i < shift; i++) {
        for (tile = count - 1; tile >= 0; tile--) {
            for (row = 0; row < 8; row++) {
                place = tile * 16 + row * 2;
                middle = (tiles[place] >> 12) & 0xf;
                tiles[place + 1] = (tiles[place + 1] << 4) | middle;
                if (tile > 0) {
                    carry = (tiles[(tile - 1) * 16 + row * 2 + 1] >> 12) & 0xf;
                } else {
                    carry = color;
                }
                tiles[place] = (tiles[place] << 4) | carry;
            }
        }
    }
}

/* 0x02052344 The record of a letter in a font of the main screen: its width, then its tiles */
u16 *Font_GetLetterMain(u16 font, s32 letter)
{
    FontData *data = ((Graphic *)Font_GetMain(font))->font;
    u32 width = (u16)(data->width / 8);
    u32 height = (u16)(data->height / 8);

    /* 4: FontData.letters; with the field itself the ROM's code does not come out */
    return &((u16 *)data)[letter * (width * height * 16 + 1) + 4];
}

/* 0x02052388 The same for the sub screen */
u16 *Font_GetLetterSub(u16 font, s32 letter)
{
    FontData *data = ((Graphic *)Font_GetSub(font))->font;
    u32 width = (u16)(data->width / 8);
    u32 height = (u16)(data->height / 8);

    /* 4: FontData.letters; with the field itself the ROM's code does not come out */
    return &((u16 *)data)[letter * (width * height * 16 + 1) + 4];
}

/* 0x020523CC The width of a letter in pixels, main screen */
u16 Font_GetLetterWidthMain(u16 font, s32 letter)
{
    Graphic *graphic = Font_GetMain(font);

    if (graphic != 0) {
        FontData *data = graphic->font;
        u16 width = data->width / 8;
        u16 height = data->height / 8;

        return ((u16 *)data)[letter * (width * height * 16 + 1) + 4];
    }
    return 0;
}

/* 0x02052420 The same for the sub screen */
u16 Font_GetLetterWidthSub(u16 font, s32 letter)
{
    Graphic *graphic = Font_GetSub(font);

    if (graphic != 0) {
        FontData *data = graphic->font;
        u16 width = data->width / 8;
        u16 height = data->height / 8;

        return ((u16 *)data)[letter * (width * height * 16 + 1) + 4];
    }
    return 0;
}

/* 0x02052474 Shows a drawn text directly on its background at x, y (tiles), without a window */
void Text_ShowOnBackground(s16 x, s16 y, void *textArg)
{
    Text *text = textArg;

    if (text->flags & DRAW_SUB) {
        Background_CopyMapSub(text->bg, x, y, text->width, text->height, text->map);
        Video_CopyCharsSub(text->bg, text->tile, text->width * text->height, text->buffer);
    } else {
        Background_CopyMapMain(text->bg, x, y, text->width, text->height, text->map);
        Video_CopyCharsMain(text->bg, text->tile, text->width * text->height, text->buffer);
    }
}

/* 0x02052518 Shows a drawn text in the frame map of a window */
void Text_ShowOnFrame(void *textArg, s16 x, s16 y, s32 id)
{
    Text *text = textArg;
    Window *window = Window_Get(id);

    Window_PutFrameTiles(id, x, y, text->width, text->height, text->map);
    if (window->flags & WINDOW_SUB) {
        Video_CopyCharsSub(window->frameBg, text->tile, text->width * text->height, text->buffer);
    } else {
        Video_CopyCharsMain(window->frameBg, text->tile, text->width * text->height, text->buffer);
    }
    Window_Redraw(id);
}

/* 0x020525B0 Shows a drawn text in the text map of a window */
void Text_ShowInWindow(void *textArg, s32 x, s32 y, s32 id)
{
    Text *text = textArg;
    Window *window = Window_Get(id);

    Window_PutTextTiles(id, x, y, text->width, text->height, text->map);
    if (window->flags & WINDOW_SUB) {
        Video_CopyCharsSub(window->textBg, text->tile, text->width * text->height, text->buffer);
    } else {
        Video_CopyCharsMain(window->textBg, text->tile, text->width * text->height, text->buffer);
    }
    Window_Redraw(id);
}

/* 0x02052648 Shows a drawn text with sprites of 16 x 8 at x, y (pixels) for this frame and copies its pixels to their tiles. In the
 * following frames Text_UpdateSprites is enough */
void Text_ShowAsSprites(void *textArg, s32 x, s32 y)
{
    Text *text = textArg;
    s32 i;
    OamEntry *entries;
    s32 offset;
    OamPos *oam;
    s32 left;

    if (text->map == 0) {
        text->map = Video_AllocForFrame((text->width + 1) / 2 * sizeof(OamEntry));
    }
    entries = (OamEntry *)text->map;
    i = 0;
    /* the ROM sets offset and oam only after the first test; a for loop does it before */
    if (i < (text->width + 1) / 2) {
        offset = 0;
        oam = (OamPos *)entries;
        do {
            left = x + offset;
            if (left <= SCREEN_WIDTH + 64 && y <= SCREEN_HEIGHT) {
                entries[i].attr0 = gOamShapes[3][0];
                entries[i].attr1 = gOamShapes[3][1];
                entries[i].attr2 = gOamShapes[3][2] | (text->tile + i) | (text->objPriority << 10) | (text->palette << 12);
                entries[i].attr3 = gOamShapes[3][3];
                oam->x = left;
                oam->y = y;
                if (text->flags & DRAW_SUB) {
                    Oam_AddSub(oam, text->priority);
                } else {
                    Oam_AddMain(oam, text->priority);
                }
            }
            offset += 16;
            oam++;
            i++;
        } while (i < (text->width + 1) / 2);
    }
    if (text->flags & TEXT_FRAME_MAP) {
        text->map = 0;
    }
    if (text->flags & DRAW_SUB) {
        Text_CopySpriteTilesSub(text->tile, text->width, text->buffer);
    } else {
        Text_CopySpriteTilesMain(text->tile, text->width, text->buffer);
    }
    text->flags |= TEXT_SPRITES_SHOWN;
}

/* 0x020527D8 Shows the sprites of a text for one more frame, every frame anew; not in the frame of Text_ShowAsSprites, which has done it */
void Text_UpdateSprites(void *textArg, s32 x, s32 y)
{
    Text *text = textArg;
    s32 i;
    OamEntry *entries;
    s32 offset;
    OamPos *oam;
    s32 left;

    if (text->flags & TEXT_SPRITES_SHOWN) {
        text->flags &= ~TEXT_SPRITES_SHOWN;
        return;
    }
    if (text->map == 0) {
        text->map = Video_AllocForFrame((text->width + 1) / 2 * sizeof(OamEntry));
    }
    entries = (OamEntry *)text->map;
    i = 0;
    /* the ROM sets offset and oam only after the first test; a for loop does it before */
    if (i < (text->width + 1) / 2) {
        offset = 0;
        oam = (OamPos *)entries;
        do {
            left = x + offset;
            if (left <= SCREEN_WIDTH + 64 && y <= SCREEN_HEIGHT) {
                entries[i].attr0 = gOamShapes[3][0];
                entries[i].attr1 = gOamShapes[3][1];
                entries[i].attr2 = gOamShapes[3][2] | (text->tile + i) | (text->objPriority << 10) | (text->palette << 12);
                entries[i].attr3 = gOamShapes[3][3];
                oam->x = left;
                oam->y = y;
                if (text->flags & DRAW_SUB) {
                    Oam_AddSub(oam, text->priority);
                } else {
                    Oam_AddMain(oam, text->priority);
                }
            }
            offset += 16;
            oam++;
            i++;
        } while (i < (text->width + 1) / 2);
    }
    if (text->flags & TEXT_FRAME_MAP) {
        text->map = 0;
    }
}

/* 0x0205294C From here on all texts are red, until Text_EndRed; every Text_DrawWrapped, and with it the Window_Draw functions, ends all
 * such colours. The next six work the same way */
void Text_StartRed(void)
{
    gTextFlags |= DRAW_RED;
}

/* 0x02052964 */
void Text_EndRed(void)
{
    gTextFlags &= ~DRAW_RED;
}

/* 0x0205297C */
void Text_StartGrey(void)
{
    gTextFlags |= DRAW_GREY;
}

/* 0x02052994 */
void Text_EndGrey(void)
{
    gTextFlags &= ~DRAW_GREY;
}

/* 0x020529AC */
void Text_StartWhite(void)
{
    gTextFlags |= DRAW_WHITE;
}

/* 0x020529C4 */
void Text_EndWhite(void)
{
    gTextFlags &= ~DRAW_WHITE;
}

/* 0x020529DC */
void Text_StartCyan(void)
{
    gTextFlags |= DRAW_CYAN;
}

/* 0x020529F4 */
void Text_EndCyan(void)
{
    gTextFlags &= ~DRAW_CYAN;
}

/* Where the line begins that starts with str: for DRAW_CENTERED and DRAW_RIGHT its length is measured first. */
static inline void Text_AlignLine(Text *text, const u16 *str)
{
    s32 size; /* letters or pixels */

    if ((text->flags & DRAW_CENTERED) != 0) {
        if ((text->flags & DRAW_FIXED_WIDTH) != 0) {
            size = Text_CountLetters(str);
            text->x = (text->width * 8 - size * text->fixedWidth) / 2;
        } else {
            size = Text_GetLineWidth(str, text);
            text->x = (text->width * 8 - size) / 2;
        }
    }
    if ((text->flags & DRAW_RIGHT) != 0) {
        if ((text->flags & DRAW_FIXED_WIDTH) != 0) {
            size = Text_CountLetters(str);
            text->x = text->width * 8 - size * text->fixedWidth;
        } else {
            size = Text_GetLineWidth(str, text);
            text->x = text->width * 8 - size;
        }
        if (text->x < 0) {
            text->x = 0;
        }
    }
}

/* 0x02052A0C Draws str from letter number place on, at most limit letters, and obeys the control codes. Answer: 0 = done, TEXT_PAGE_END,
 * else the place to go on from, with TEXT_AREA_FULL when the area has no more room. The inserts must be expanded before */
s32 Text_Draw(void *textArg, const u16 *str, u16 place, s32 limit)
{
    Text *text = textArg;
    Graphic *font;
    u16 *allFlags;
    s32 more;
    s32 drawn;
    FontData *data;

    if ((text->flags & DRAW_SUB) != 0) {
        font = Font_GetSub(text->font);
    } else {
        font = Font_GetMain(text->font);
    }
    more = 1;
    place &= TEXT_PLACE;
    data = font->font;
    allFlags = &gTextFlags;
    drawn = 0;
    Text_AlignLine(text, str + place);
    do {
        switch (str[place]) {
        case LETTER_END:
            place = 0;
            more = 0;
            break;
        case CODE_PAGE_END:
            place = TEXT_PAGE_END;
            more = 0;
            break;
        case CODE_NEW_LINE:
            text->x = 0;
            text->y += data->height;
            Text_AlignLine(text, str + (place + 1));
            place++;
            break;
        case CODE_INSERT_0:
        case CODE_INSERT_1:
        case CODE_INSERT_2:
        case CODE_INSERT_3:
        case CODE_INSERT_4:
        case CODE_INSERT_5:
        case CODE_INSERT_6:
        case CODE_INSERT_7:
        case CODE_SKIPPED:
            place++;
            break;
        case CODE_FONT_DG:
            if ((*allFlags & DRAW_FONT_DG) != 0) {
                *allFlags &= ~DRAW_FONT_DG;
                Text_SetFont(text, FONT_00);
            } else {
                *allFlags |= DRAW_FONT_DG;
                Text_SetFont(text, FONT_DG);
            }
            place++;
            break;
        case CODE_RED:
            if ((*allFlags & DRAW_RED) != 0) {
                *allFlags &= ~DRAW_RED;
            } else {
                *allFlags |= DRAW_RED;
            }
            place++;
            break;
        case CODE_GREY:
            if ((*allFlags & DRAW_GREY) != 0) {
                *allFlags &= ~DRAW_GREY;
            } else {
                *allFlags |= DRAW_GREY;
            }
            place++;
            break;
        case CODE_WHITE:
            if ((*allFlags & DRAW_WHITE) != 0) {
                *allFlags &= ~DRAW_WHITE;
            } else {
                *allFlags |= DRAW_WHITE;
            }
            place++;
            break;
        case CODE_GREEN:
            if ((*allFlags & DRAW_GREEN) != 0) {
                *allFlags &= ~DRAW_GREEN;
            } else {
                *allFlags |= DRAW_GREEN;
            }
            place++;
            break;
        case CODE_ORANGE:
            if ((*allFlags & DRAW_ORANGE) != 0) {
                *allFlags &= ~DRAW_ORANGE;
            } else {
                *allFlags |= DRAW_ORANGE;
            }
            place++;
            break;
        case CODE_CYAN:
            if ((*allFlags & DRAW_CYAN) != 0) {
                *allFlags &= ~DRAW_CYAN;
            } else {
                *allFlags |= DRAW_CYAN;
            }
            place++;
            break;
        default:
            if (Text_DrawLetter(text, str[place]) == 0) {
                place |= TEXT_AREA_FULL;
                more = 0;
            } else {
                drawn++;
                place++;
            }
            break;
        }
        if (drawn >= limit) {
            more = 0;
        }
    } while (more != 0);
    return place;
}

/* 0x02052E08 Expands the inserts and names of a text and draws it */
u16 Text_DrawExpanded(void *text, u16 *str)
{
    u16 *expanded = Text_Expand(str);

    return Text_Draw(text, expanded, 0, TEXT_NO_LIMIT);
}

/* 0x02052E3C The same with its lines broken at width pixels; ends all colours that were started before */
u16 Text_DrawWrapped(Text *text, u16 *str, s16 width)
{
    u16 *expanded;

    gTextFlags = 0;
    expanded = Text_Expand(str);
    Text_WrapLines(expanded, text, width);
    return Text_Draw(text, expanded, 0, TEXT_NO_LIMIT);
}

/* 0x02052E94 Empties a text area and draws another text into it, as it is */
u16 Text_Redraw(void *text, u16 *str)
{
    Text_Clear(text);
    return Text_Draw(text, str, 0, TEXT_NO_LIMIT);
}

/* 0x02052EC8 Prepares a gauge of the main screen: takes its tiles if none are given and loads the palette of its kind */
void Gauge_InitMain(void *gaugeArg)
{
    Gauge *gauge = gaugeArg;
    u16 color;

    if (gauge->bg < BG_SPRITES) {
        color = gauge->palette * 16;
    } else {
        color = gauge->palette * 16 + COLORS_OBJ;
    }
    gauge->flags = 0;
    if (gauge->tile == TEXT_NEW_TILES) {
        if (gauge->bg < BG_SPRITES) {
            gauge->tile = Video_AllocTilesMain(gauge->bg, gauge->width);
        } else {
            gauge->tile = Video_AllocEndTilesMain(gauge->bg, (gauge->width + 1) / 2);
        }
        gauge->flags |= GAUGE_OWN_TILES;
    }
    switch (gauge->kind) {
    case 0:
    case 1:
        Palette_LoadMain(color, 16, gGaugePalettes[0]);
        break;
    case 2:
    case 3:
    case 4:
        Palette_LoadMain(color, 16, gGaugePalettes[1]);
        break;
    }
}

/* 0x02052F98 The same for the sub screen */
void Gauge_InitSub(void *gaugeArg)
{
    Gauge *gauge = gaugeArg;
    u16 color;

    if (gauge->bg < BG_SPRITES) {
        color = gauge->palette * 16;
    } else {
        color = gauge->palette * 16 + COLORS_OBJ;
    }
    gauge->flags = GAUGE_SUB;
    if (gauge->tile == TEXT_NEW_TILES) {
        if (gauge->bg < BG_SPRITES) {
            gauge->tile = Video_AllocTilesSub(gauge->bg, gauge->width);
        } else {
            gauge->tile = Video_AllocEndTilesSub(gauge->bg, (gauge->width + 1) / 2);
        }
        gauge->flags |= GAUGE_OWN_TILES;
    }
    switch (gauge->kind) {
    case 0:
    case 1:
        Palette_LoadSub(color, 16, gGaugePalettes[0]);
        break;
    case 2:
    case 3:
    case 4:
        Palette_LoadSub(color, 16, gGaugePalettes[1]);
        break;
    }
}

/* 0x02053068 Draws a gauge into a buffer and writes its map entries or sprites: up to value in the first colours, from there to value2 in
 * the second. A value above 0 is always at least one pixel wide */
void Gauge_DrawTiles(Gauge *gauge)
{
    s32 place;
    s32 x;
    s32 end;
    s32 end2;
    s32 i;
    s32 row;
    u16 high;
    u16 color;
    s32 n; /* value cut to the maximum, later the pixel where the current part of the bar ends */
    s32 value2;
    OamEntry *entries;

    if (gauge->bg < BG_SPRITES) {
        for (i = 0; i < gauge->width; i++) {
            ((u16 *)gauge->oam)[i] = (gauge->tile + i) | (gauge->palette << 12);
        }
    } else {
        entries = (OamEntry *)gauge->oam;
        for (i = 0; i < (gauge->width + 1) / 2; i++) {
            entries[i].attr0 = gOamShapes[3][0];
            entries[i].attr1 = gOamShapes[3][1];
            entries[i].attr2 = gOamShapes[3][2] | (gauge->tile + i) | (gauge->objPriority << 10) | (gauge->palette << 12);
            entries[i].attr3 = gOamShapes[3][3];
        }
    }
    gauge->buffer = Video_AllocForFrame((gauge->width + 1) * TILE_BYTES_16);
    MIi_CpuClear32(0, gauge->buffer, (gauge->width + 1) * TILE_BYTES_16);
    n = gauge->value;
    if (n > gauge->max) {
        n = gauge->max;
    }
    value2 = gauge->value2;
    if (value2 > gauge->max) {
        value2 = gauge->max;
    }
    end = (gauge->width * (n * 100 / gauge->max) * 8) / 100;
    end2 = (gauge->width * (value2 * 100 / gauge->max) * 8) / 100;
    if (gauge->value > 0) {
        end = end < 1 ? 1 : end;
    }
    if (gauge->value2 > 0) {
        end2 = end2 < 1 ? 1 : end2;
    }
    for (row = 0; row < 8; row++) {
        color = gGaugeColors1[gauge->kind][row];
        if (color != 0) {
            place = row * 4;
            n = end;
            high = color << 4;
            for (x = 0; x < n; x++) {
                if (x & 1) {
                    gauge->buffer[place] |= high;
                    if (((x + 1) & 7) == 0) {
                        place += 29; /* the same row of the next tile */
                    } else {
                        place++;
                    }
                } else {
                    gauge->buffer[place] = color;
                }
            }
            color = gGaugeColors2[gauge->kind][row];
            high = color << 4;
            n += end2 - end;
            for (; x < n; x++) {
                if (x & 1) {
                    gauge->buffer[place] |= high;
                    if (((x + 1) & 7) == 0) {
                        place += 29;
                    } else {
                        place++;
                    }
                } else {
                    gauge->buffer[place] = color;
                }
            }
        }
    }
    if (gauge->backColor != 0) {
        for (i = 0; i < gauge->width * TILE_BYTES_16; i++) {
            if ((gauge->buffer[i] & 0xf) == 0) {
                gauge->buffer[i] |= gauge->backColor;
            }
            if ((gauge->buffer[i] & 0xf0) == 0) {
                gauge->buffer[i] |= gauge->backColor << 4;
            }
        }
    }
}

/* 0x0205335C Frees the tiles that Gauge_InitMain or Gauge_InitSub has taken */
void Gauge_Free(void *gaugeArg)
{
    Gauge *gauge = gaugeArg;
    u8 flags;
    u8 bg;

    flags = gauge->flags;
    if ((flags & GAUGE_OWN_TILES) == 0) {
        return;
    }
    bg = gauge->bg;
    if ((flags & GAUGE_SUB) != 0) {
        if (bg < BG_SPRITES) {
            Video_FreeTilesSub(bg, gauge->tile);
        } else {
            Video_FreeEndTilesSub(bg, gauge->tile);
        }
    } else {
        if (bg < BG_SPRITES) {
            Video_FreeTilesMain(bg, gauge->tile);
        } else {
            Video_FreeEndTilesMain(bg, gauge->tile);
        }
    }
}

/* 0x020533B4 Draws a gauge into the text map of a window at x, y (tiles) */
void Gauge_ShowInWindow(void *gaugeArg, s32 x, s32 y, u8 id)
{
    Gauge *gauge = gaugeArg;
    Window *window;

    window = Window_Get(id);
    Gauge_DrawTiles(gauge);
    Window_PutTextTiles(id, x, y, gauge->width, 1, (u16 *)gauge->oam);
    if ((window->flags & WINDOW_SUB) != 0) {
        Video_CopyCharsSub(window->textBg, gauge->tile, gauge->width, gauge->buffer);
    } else {
        Video_CopyCharsMain(window->textBg, gauge->tile, gauge->width, gauge->buffer);
    }
    Window_Redraw(id);
}

/* 0x02053444 Shows the sprites of a gauge at x, y (pixels) for this frame, as they were drawn last */
void Gauge_MoveSprites(void *gaugeArg, s32 newX, s32 newY)
{
    Gauge *gauge = gaugeArg;
    s32 i;
    OamPos *entries;
    s32 x;
    s32 y;

    gauge->x = newX;
    gauge->y = newY;
    entries = gauge->oam;
    for (i = 0; i < (gauge->width + 1) / 2; i++) {
        if (entries[i].attr3 != 0xffff) {
            x = (s16)(gauge->x + i * 16);
            y = gauge->y;
            if (x < -64) {
                x = -64;
            } else if (x > SCREEN_WIDTH) {
                x = SCREEN_WIDTH;
            }
            if (y < -64) {
                y = -64;
            } else if (y > SCREEN_HEIGHT) {
                y = SCREEN_HEIGHT;
            }
            entries[i].x = x;
            entries[i].y = y;
            if (gauge->flags & GAUGE_SUB) {
                Oam_AddSub(&entries[i], gauge->priority);
            } else {
                Oam_AddMain(&entries[i], gauge->priority);
            }
        }
    }
}

/* 0x0205353C Draws a gauge for its values, shows its sprites for this frame and copies the pixels to their tiles */
void Gauge_UpdateSprites(void *gaugeArg)
{
    Gauge *gauge = gaugeArg;
    s32 i;
    OamPos *entries;
    s32 x;
    s32 y;

    Gauge_DrawTiles(gauge);
    entries = gauge->oam;
    for (i = 0; i < (gauge->width + 1) / 2; i++) {
        if (entries[i].attr3 != 0xffff) {
            x = (s16)(gauge->x + i * 16);
            y = gauge->y;
            if (x < -64) {
                x = -64;
            } else if (x > SCREEN_WIDTH) {
                x = SCREEN_WIDTH;
            }
            if (y < -64) {
                y = -64;
            } else if (y > SCREEN_HEIGHT) {
                y = SCREEN_HEIGHT;
            }
            entries[i].x = x;
            entries[i].y = y;
            if (gauge->flags & GAUGE_SUB) {
                Oam_AddSub(&entries[i], gauge->priority);
            } else {
                Oam_AddMain(&entries[i], gauge->priority);
            }
        }
    }
    if (gauge->flags & GAUGE_SUB) {
        Text_CopySpriteTilesSub(gauge->tile, gauge->width, (u16 *)gauge->buffer);
    } else {
        Text_CopySpriteTilesMain(gauge->tile, gauge->width, (u16 *)gauge->buffer);
    }
}

/* 0x02053660 Copies a row of tiles to the tiles of the sprites of the main screen; behind every two tiles stay two empty ones */
void Text_CopySpriteTilesMain(u16 tile, u16 width, u16 *src)
{
    u16 *buffer;
    s32 count;
    s32 size;
    s32 j;
    s32 from;
    s32 to;
    s32 end;

    count = width + 1;
    size = count * (2 * TILE_BYTES_16);
    buffer = Video_AllocForFrame(size);
    MIi_CpuClear32(0, buffer, size);
    end = width * 16;
    from = 0;
    /* the ROM sets to only after the first test; a for loop does it before */
    if (end > 0) {
        to = 0;
        do {
            for (j = 0; j < 32; j++) {
                buffer[to + j] = src[from + j];
            }
            to += 64;
            from += 32;
        } while (from < end);
    }
    Video_CopyCharsMain(BG_SPRITES, tile, count / 2 * 4, buffer);
}

/* 0x02053700 The same for the sub screen */
void Text_CopySpriteTilesSub(u16 tile, u16 width, u16 *src)
{
    u16 *buffer;
    s32 count;
    s32 size;
    s32 j;
    s32 from;
    s32 to;
    s32 end;

    count = width + 1;
    size = count * (2 * TILE_BYTES_16);
    buffer = Video_AllocForFrame(size);
    MIi_CpuClear32(0, buffer, size);
    end = width * 16;
    from = 0;
    /* the ROM sets to only after the first test; a for loop does it before */
    if (end > 0) {
        to = 0;
        do {
            for (j = 0; j < 32; j++) {
                buffer[to + j] = src[from + j];
            }
            to += 64;
            from += 32;
        } while (from < end);
    }
    Video_CopyCharsSub(BG_SPRITES, tile, count / 2 * 4, buffer);
}

/* 0x020537A0 Notes that a screen, window or box is open, so that it is not opened a second time. menu: MENU_...; every caller
 * is a dialog, menu or box */
void Menu_SetOpen(s32 menu)
{
    Bits_Set(menu, gOpenMenus);
}

/* 0x020537B4 Notes that it is closed */
void Menu_SetClosed(s32 menu)
{
    Bits_Clear(menu, gOpenMenus);
}

/* 0x020537C8 Whether it is open */
s32 Menu_IsOpen(s32 menu)
{
    return Bits_Test(menu, gOpenMenus);
}

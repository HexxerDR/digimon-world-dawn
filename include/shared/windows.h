/* Windows and what stands in them: texts, letters, gauges, message boxes, scroll bars. */
#ifndef SHARED_WINDOWS_H
#define SHARED_WINDOWS_H
#include "types.h"
#include "shared/common.h"

/* ---- constants ---- */

/* WindowDesc.flags, handed to Window_Open; the upper ones are set by the functions of the windows themselves */
enum {
    WINDOW_SUB = 1,                 /* on the sub screen */
    WINDOW_NO_TEXT = 2,             /* has no text map */
    WINDOW_NO_FRAME = 4,            /* has no frame map */
    WINDOW_GRAPHIC_AS_TEXT = 8,     /* the graphic goes into the text map, the frame map is empty */
    WINDOW_OPEN = 0x100,            /* set for every open window; nothing asks for it */
    WINDOW_MOVING = 0x200,
    WINDOW_CLOSING = 0x400,         /* only for the last call of the window's callback */
    WINDOW_EMPTY_FRAME = 0x2000,    /* the frame map is filled with frameFill instead of the graphic */
    WINDOW_DRAW_FRAME = 0x4000,     /* copy the frame map to the background with the next frame */
    WINDOW_DRAW_TEXT = 0x8000,      /* the same for the text map */
    WINDOW_DRAW = 0xc000
};

/* Special values for the functions of the windows */
enum {
    WINDOW_ALL = -1,                /* Window_FillFrame, Window_FillText: from the edge on, whole width, whole height */
    WINDOW_FILL = 0xffff,           /* the same two: the fill entry that the window was opened with */
    WINDOW_OWN_GRAPHIC = -1,        /* Window_DrawFrameGraphic, Window_DrawTextGraphic: the graphic of the window */
    NO_WINDOW_SPRITE = 0xff,        /* Window_GetSprite */
    NO_TILES = 0xffff,              /* WindowDesc.textTiles, frameTiles, objTiles: take none */
    TEXT_NEW_TILES = 0xffff,        /* Text.tile and Gauge.tile: take new ones (NEW_TILES in 16 bits). Their bg can be BG_SPRITES */
    ABSOLUTE_TILE = 0x10000         /* Window_DrawText and its sisters: tile + this counts from the start of the video memory, not
                                       from the window's tiles */
};

/* The fonts, named after their files in /dat/font. Fonts 2 and 3 can change their colours with the DRAW_ flags. */
enum {
    FONT_B00 = 0,                   /* 16 x 16 pixels */
    FONT_DG = 1,                    /* 8 x 16, coloured letters */
    FONT_00 = 2,                    /* 8 x 16, the usual one */
    FONT_N = 3,                     /* 8 x 16, narrow, digits and capitals */
    FONT_S = 4,                     /* 8 x 8, digits and capitals */
    FONT_S2 = 5,                    /* 8 x 8, digits */
    FONT_B01 = 6,                   /* 16 x 16, colours from white to orange */
    FONT_B02 = 7                    /* the same with an outline */
};

/* Flags of a text: Text.flags and the last parameter of Window_DrawText and its sisters. The colours are those of the palette of
 * font00; when several are set, the first of this order counts: grey, red, white, cyan, green, orange, blue, light blue. */
enum {
    DRAW_NORMAL = 0,
    DRAW_SUB = 1,                   /* on the sub screen */
    DRAW_FIXED_WIDTH = 2,           /* every letter takes the same width */
    DRAW_CENTERED = 4,
    DRAW_RIGHT = 8,                 /* ends at the right edge */
    DRAW_FONT_DG = 0x10,            /* with FONT_DG */
    DRAW_RED = 0x20,
    DRAW_GREY = 0x40,
    DRAW_WHITE = 0x80,
    DRAW_GREEN = 0x100,
    DRAW_ORANGE = 0x200,
    DRAW_CYAN = 0x400,
    DRAW_OWN_PALETTE = 0x1000,      /* Text.palette is given by the caller */
    DRAW_OWN_BACK_COLOR = 0x2000,   /* Text.color is given by the caller */
    DRAW_BLUE = 0x4000,
    DRAW_LIGHT_BLUE = 0x8000
};

/* Text_Draw: its answer is 0 when the text is done, else the place to go on from with one of these; its last parameter */
enum {
    TEXT_PLACE = 0xfff,             /* the bits of the place */
    TEXT_PAGE_END = 0x4000,         /* stands alone, without a place */
    TEXT_AREA_FULL = 0x8000,
    TEXT_NO_LIMIT = 9999            /* as many letters as there are */
};

/* Last parameter of MessageBox_GetPlaceMain and MessageBox_GetPlaceSub: on which side of the character the box stands */
enum {
    BOX_AUTO = 0,                   /* above a character in the lower half of the screen, else below */
    BOX_ABOVE = 1,                  /* above it when there is room */
    BOX_BELOW = 2                   /* below it when there is room */
};

/* Numbers of Menu_SetOpen, Menu_SetClosed and Menu_IsOpen: menus and panels that other parts ask for */
enum {
    MENU_DIGIMON_INFO_MAIN = 0,
    MENU_DIALOG = 1,                /* the box of Dialog_Open */
    MENU_TITLE = 3,
    MENU_DIGIMON_COMPARE = 7,
    MENU_DIGIMON_INFO_SUB = 0xa,
    MENU_EGG_INFO = 0xc,
    MENU_EGG_RANKING = 0xd,
    MENU_EGG_LIST = 0xe,
    MENU_EGG_BOOK = 0xf,
    MENU_QUEST_SCREEN = 0x10,       /* the whole screen, QuestScreen_ */
    MENU_QUEST_MENU = 0x11,         /* the menu in it, QuestMenu_ */
    MENU_QUEST_INFO = 0x12          /* the window with the content of a quest, QuestInfo_ */
};

/* ---- types ---- */

/* What Window_Open makes a window from */
typedef struct WindowDesc {
    u16 flags;      /* 0x00: WINDOW_... */
    u16 pad2;
    s32 x;          /* 0x04: place and size in tiles */
    s32 y;
    u8 graphic;     /* 0x0c: slot of the graphic for the frame map */
    u8 padD[3];
    s32 graphicX;   /* 0x10: where in the graphic the part for the window begins, tiles */
    s32 graphicY;
    s32 width;
    s32 height;
    u16 textFill;   /* 0x20: map entry that fills the text map at the start */
    u16 frameFill;  /* the same for a frame map without a graphic */
    u16 textTiles;  /* 0x24: how many tiles to take for texts, NO_TILES = none; then the same for frame map and sprites */
    u16 frameTiles;
    u16 objTiles;
    u16 pad2A;
    s32 callback;   /* 0x2c: function that the window calls in every frame, 0 = none */
} WindowDesc; /* 0x30 */

/* Second parameter of ScrollBar_Create: the settings of a new bar; places in pixels */
typedef struct ScrollBarSetup {
    s16 value;
    s16 visible;            /* rows on the screen */
    s16 count;              /* all rows; the largest value is count - visible */
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    s32 knobSprite;         /* 0x10: number of a sprite of the main screen */
    s16 knobOffsetX;
    s16 knobOffsetY;
} ScrollBarSetup;

/* A place in tiles inside a window */
typedef struct TilePos {
    s16 x;
    s16 y;
} TilePos;

/* Task of a message box: PictureBox_Task (closes by itself), MessageBox_TaskMain, MessageBox_TaskSub */
typedef struct MessageBox {
    u8 task[0x1c];
    s32 state;              /* 0x1c: BOX_STATE_ of windows.c; the script system writes 10000 to close it */
    s32 timer;              /* 0x20 */
    s8 graphic;             /* 0x24: slot */
    u8 window;              /* 0x25 */
    u16 side;               /* 0x26: BOX_AUTO, BOX_ABOVE, BOX_BELOW */
    u16 picture;            /* 0x28: number of the picture in the picture box */
    u16 unusedB;            /* 0x2a: third and second parameter of PictureBox_Open; always 0xffff, no reader */
    u16 unusedA;            /* 0x2c */
    u16 character;          /* 0x2e: number of the character on the map that the box stands at, above 0xfff0 a fixed place */
    u16 arrow;              /* 0x30: sprites, 0xffff = none; filled by the script system (0x0203E12C) */
    u16 nameFrame;          /* 0x32 */
    u16 face;               /* 0x34 */
    u16 pad36;
    s32 name;               /* 0x38: task id of the SpriteText with the speaker's name, 0 = none */
    s32 mosaicH;            /* 0x3c */
    s32 mosaicV;            /* 0x40 */
} MessageBox;               /* 0x44 */

/* ---- variables ---- */

extern s8 gTextLayerSub;            /* number of the background for texts */
extern s8 gTextLayerMain;
extern s32 gMessageBoxMainTaskId;
extern s32 gMessageBoxSubTaskId;

/* ---- functions, by the file that defines them ---- */

/* graphics/windows.c */
void Window_Init(s8 textLayer, s8 frameLayer);
void Window_SetLayersMain(s32 textLayer, s32 frameLayer);
void Window_SetLayersSub(s32 textLayer, s32 frameLayer);
void Window_GetLayersMain(void *textLayer, void *frameLayer); /* writes one byte through each */
void Window_GetLayersSub(void *textLayer, void *frameLayer);
/* files: a result of Background_GetFiles. tile: NEW_TILES = take free ones. palette: below 0 = it is loaded already. id: number of the
   background, which is loaded once only. They return the slot of the graphic */
void WindowGraphic_LoadFilesMain(char *const *files, s8 slot, s32 tile, s8 palette);
void WindowGraphic_LoadFilesSub(char *const *files, s8 slot, s32 tile, s8 palette);
s32 WindowGraphic_LoadMain(s32 id, s32 tile, s32 palette);
s32 WindowGraphic_LoadSub(s32 id, s32 tile, s32 palette);
s8 WindowGraphic_LoadTextLayerMain(s32 id, s32 tile, s32 palette);
s8 WindowGraphic_LoadTextLayerSub(s32 id, s32 tile, s32 palette);
s32 Font_LoadMain(s32 font, s32 slot, s32 palette); /* font: FONT_...; slot -1 = load it once only. Returns the slot */
s32 Font_LoadSub(s32 font, s32 slot, s32 palette);
void Font_ReleaseMain(u32 font);
void Font_ReleaseSub(u32 font);
void Font_ReleaseSlotMain(s32 slot);
void Font_ReleaseSlotSub(s32 slot);
void *Font_GetMain(u16 font); /* record of 0x2c bytes, never 0 */
void *Font_GetSub(u16 font);
void Graphic_Release(s32 slot);
void WindowGraphic_Release(s32 slot);
void Graphic_ReleaseAll(void);
void *Graphic_Get(s32 slot); /* record of 0x2c bytes */
u8 Window_Open(void *desc); /* WindowDesc; returns the number of the window */
void Window_Close(s32 id);
void Window_CloseAll(void);
void *Window_Get(s32 id); /* record of 0x48 bytes or 0 */
void Window_MoveTo(s32 id, s32 x, s32 y);
void Window_SlideTo(u8 id, s32 x, s32 y, s32 stepX, s32 stepY);
s32 Window_IsMoving(u8 id);
void Window_PutFrameTiles(s32 id, s32 x, s32 y, s32 width, s32 height, const u16 *src);
void Window_PutTextTiles(s32 id, s32 x, s32 y, s32 width, s32 height, const u16 *src);
void Window_FillFrame(u8 id, s32 x, s16 y, s32 width, s16 height, s32 entry); /* WINDOW_ALL, WINDOW_FILL */
void Window_FillText(u8 id, s32 x, s16 y, s32 width, s16 height, s32 entry);
void Window_Redraw(s32 id);
void Window_DrawFrameGraphic(s32 id, s32 graphic, Rect16 rect, s32 x, s32 y);
void Window_DrawTextGraphic(s32 id, s32 graphic, Rect16 rect, s32 x, s32 y);
s32 Window_AddSprite(u16 spriteId, s32 x, s32 y, s32 palette, s32 key, s32 order, u16 priority, s16 anim, s32 id, s32 slot);
u8 Window_GetSprite(s32 id, s8 slot);
void Window_DeleteSprite(u8 id, s32 slot);
void Window_SetSpritePosition(s32 id, s32 slot, s32 x, s32 y);
void Window_SetSpriteAnim(s32 id, s32 slot, s32 anim);
void Window_SetSpriteAnimLoops(s32 id, s32 slot, s32 anim, s32 loops);
void Window_SetSpriteTranslucent(u8 id, s8 slot);
void Window_ClearSpriteTranslucent(u8 id, s8 slot);
void Window_OpenTilesFromMiddle(u16 *map, s32 width, s32 height, u16 fill, s32 percent);
void PictureBox_Open(u16 picture, u16 unusedA, u16 unusedB, u16 character, u16 side);
void MessageBox_GetPlaceMain(void *rectOut, u16 character, u16 side); /* rectOut: a Rect16; side: BOX_... */
void MessageBox_GetPlaceSub(void *out, u16 character, u16 side);
s32 PictureBox_IsOpen(void);
void MessageBox_OpenMain(u16 character, u16 side);
void MessageBox_OpenSub(u16 character, u16 side);
void MessageBox_CloseMain(void);
void Text_Init(void *text);
void Text_FillTiles(void *dst, u16 color, s32 count);
void Text_Clear(void *text);
/* font: FONT_..., flags: DRAW_... */
void Window_DrawText(s32 id, s32 x, s32 y, s32 width, s32 height, u16 *str, s32 tile, u16 font, u16 flags);
void Window_DrawTextColored(u8 id, s32 x, s32 y, s32 width, s32 height, u16 *str, s32 tile, s32 palette, u8 color, u16 font, u16 flags);
void Window_DrawTextGraphicPalette(u8 id, s32 x, s32 y, s32 width, s32 height, u16 *str, s32 tile, s32 palette, u8 color, u16 font, u16 flags);
void Window_DrawFrameText(u8 id, s32 x, s32 y, s32 width, s32 height, u16 *str, s32 tile, u16 font, u16 flags);
void Window_DrawFrameTextColored(s32 id, s32 x, s32 y, s32 width, s32 height, u16 *str, s32 tile, s32 palette, u8 color, u16 font, u16 flags);
void Text_Free(void *text);
void Text_SetFixedWidth(void *text, u16 width);
void Text_SetBackColor(void *text, u16 color);
void Text_SetPalette(void *text, u16 palette);
void Text_SetFont(void *text, u16 font); /* FONT_... */
u16 *Font_GetLetterMain(u16 font, s32 letter);
u16 *Font_GetLetterSub(u16 font, s32 letter);
u16 Font_GetLetterWidthMain(u16 font, s32 letter);
u16 Font_GetLetterWidthSub(u16 font, s32 letter);
void Text_ShowOnBackground(s16 x, s16 y, void *text);
void Text_ShowOnFrame(void *text, s16 x, s16 y, s32 id);
void Text_ShowInWindow(void *text, s32 x, s32 y, s32 id);
void Text_ShowAsSprites(void *text, s32 x, s32 y);
void Text_UpdateSprites(void *text, s32 x, s32 y);
void Text_StartRed(void);
void Text_EndRed(void);
void Text_StartGrey(void);
void Text_EndGrey(void);
void Text_StartWhite(void);
void Text_EndWhite(void);
void Text_StartCyan(void);
void Text_EndCyan(void);
/* returns 0 = the text is done, or the place to go on from with TEXT_PAGE_END or TEXT_AREA_FULL */
s32 Text_Draw(void *text, const u16 *str, u16 place, s32 limit);
u16 Text_DrawExpanded(void *text, u16 *str);
u16 Text_Redraw(void *text, u16 *str);
void Gauge_InitMain(void *gauge);
void Gauge_InitSub(void *gauge);
void Gauge_Free(void *gauge);
void Gauge_ShowInWindow(void *gauge, s32 x, s32 y, u8 id);
void Gauge_MoveSprites(void *gauge, s32 x, s32 y);
void Gauge_UpdateSprites(void *gauge);
void Menu_SetOpen(s32 menu); /* MENU_... */
void Menu_SetClosed(s32 menu);
s32 Menu_IsOpen(s32 menu);

/* graphics/scroll_bar.c */
void ScrollBar_InitAll(void);
s32 ScrollBar_Create(s32 callback, void *settings); /* callback: address of a function or 0 */
void ScrollBar_Delete(s32 id);
void ScrollBar_Hide(s32 id);
void ScrollBar_Show(s32 id);
s32 ScrollBar_GetValue(s32 id);
void ScrollBar_SetValue(s32 id, s32 value);

#endif

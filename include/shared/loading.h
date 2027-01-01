/* Loading files, maps and pictures into the memory; dials and lists of callbacks. */
#ifndef SHARED_LOADING_H
#define SHARED_LOADING_H
#include "types.h"
#include "shared/common.h"
#include "shared/maps.h"
#include "shared/save_data.h"

struct BgGraphics;

/* ---- constants ---- */

/* What is loaded: numbers of Module_SetReady, Module_ClearReady and Module_IsReady */
enum {
    MODULE_MAP_MAIN = 0,
    MODULE_MAP_SUB = 1,
    MODULE_BG_EFFECTS = 6,      /* pictures of /dat/bgeff (background_effects.c) */
    MODULE_EFFECT_SCRIPT = 8,   /* script of /dat/wz: backgrounds and sprites of a move (effect_scripts.c) */
    MODULE_MOVIE_BUFFER = 9,    /* the buffer of the movie player */
    MODULE_MOVIE_TASK = 10      /* its task */
};

/* ---- types ---- */

/* Scroll state of the battle background (battle_background.c); pixels in the upper half */
typedef struct BgScroll {
    Split32 backX;      /* back picture */
    Split32 frontX;     /* front picture */
    Split32 backY;
    Split32 frontY;
    u16 backWidth;      /* tiles */
    u16 frontWidth;
    u16 backHeight;
    u16 frontHeight;
    s32 task;           /* id of BattleBg_Task */
} BgScroll;

/* What BattlePicture_GetOffset returns: how far the big picture of a Digimon is moved */
typedef struct PictureOffset {
    u16 picture;
    s16 x;
    s16 y;
} PictureOffset;

/* Settings of a new dial, parameter of Dial_Create */
typedef struct DialSetup {
    s16 centerX;
    s16 centerY;
    s16 outer;
    s16 inner;
    s16 notchWidth;
    s16 count;
    s16 selected;
} DialSetup;

/* ---- variables ---- */

extern s32 gMapPaletteEffectsMain[8];   /* numbers of palette effects, -1 = none */
extern s32 gMapPaletteEffectsSub[8];
extern u8 gFrameListSubMarks[0x20];
extern u8 gFrameListMainMarks[0x20];
extern MapConfig *gMapConfigMain;
extern MapConfig *gMapConfigSub;
extern u8 gBattleBgTouchScroll;         /* 1 = the pen moves the battle background */
/* Screen data before it is copied to the video memory, two layers */
extern u8 gMapTilesMain[2][0x1000];
extern u8 gMapTilesSub[2][0x1000];
extern BgScroll gBattleBgScroll;
extern MapScroll gMapScrollMain;
extern MapScroll gMapScrollSub;

/* ---- functions, by the file that defines them ---- */

/* engine/background_loading.c */
/* Lists of four words per entry, 0 = end, -1 = free */
void CallbackList_Init(void *list, u32 count);
/* update, destroy: functions; the first is called in every frame */
s32 CallbackList_Add(void *list, void *update, void *entryOut, void *bufferOut, s32 bufferSize, void (*destroy)(void *entry, void *buffer));
s32 CallbackList_RemoveAll(void *list);
s32 CallbackList_Run(void *list);
void CallbackList_Remove(void *entry);
void WifiSettings_Open(void);
void DigiconvertList_Open(void);
void Module_SetReady(s32 module); /* MODULE_... */
void Module_ClearReady(s32 module);
u8 Module_IsReady(s32 module);
void Game_InitModules(void);
void Background_LoadPalette(s32 layer, void *palette); /* layer of these two: LAYER_... */
void Background_LoadChars(s32 layer, void *chars, s32 offset, s32 size);
/* Only screen, width and height are used */
void ScreenData_JoinBlocks(s32 layer, void *screen, s32 x, s32 y, void *buffer, s32 srcX, s32 srcY, u16 width, u16 height);
void *File_LoadTemp(const char *path); /* the file in memory or 0 */
s32 File_Read(const char *path, void *out); /* reads a whole file, returns its size */
u32 File_LoadCompressed(void *out, const char *path); /* writes the address through out, returns the size */
u32 File_LoadCompressedTemp(void *out, const char *path);
void String_Join(void *out, const void *first, const void *second); /* joins two strings (bytes, not the game's letters) */
void Palette_AddColor(u16 *colors, s32 first, s32 last, u16 color);
void Palette_SubtractColor(u16 *colors, s32 first, s32 last, u16 color);
void Pixels_Expand4To8(const void *packed, void *out, u8 paletteOffset, u32 size);
u32 Palette_GetSize(void *file, void *palette);
void Dial_InitAll(void);
s32 Dial_Create(void *setup);
void Dial_Delete(s32 id);
void *Dial_Get(s32 id);
s16 Dial_GetAngle(s32 id);
void Dial_Turn(s32 id, s32 amount);
s16 Dial_GetSelected(s32 id);
/* mapWidth, mapHeight: tiles */
void Map_CopyVisibleTiles(const void *map, void *out, s32 x, s32 y, u16 mapWidth, u16 mapHeight);
/* x, y: a word each; width, height: a halfword each */
void Map_GetScrollMain(void *x, void *y, void *width, void *height);
void Map_GetScrollSub(void *x, void *y, void *width, void *height);
void Heap_FreeLater(void *block);
void Window_ClearTextLayerMain(s16 x, s16 y, s16 width, s16 height);
void Window_ClearTextLayerSub(s16 x, s16 y, s16 width, s16 height);
void Text_DrawLineSub(s16 x, s16 y, u16 *text, s32 font, u16 tile);
void Text_DrawLine(s16 x, s16 y, void *text, s32 font, u16 tile, u32 flags, s16 width);
/* graphic: number for Background_GetFiles; layer: 0 to 3. The Part functions copy srcX, srcY, width, height out of a tile map of
   mapWidth x mapHeight */
void Background_LoadMain(void *graphics, s32 graphic, u16 layer, u16 palette);
void Background_LoadSub(void *graphics, s32 graphic, s32 layer, s32 palette);
void Background_LoadPartMain(struct BgGraphics *graphics, s32 graphic, u16 layer, u16 palette, s16 x, s16 y, s16 srcX, s16 srcY, s16 width, s16 height, s16 mapWidth, s16 mapHeight);
void Background_LoadPartSub(struct BgGraphics *graphics, s32 graphic, s32 layer, s32 palette, s16 x, s16 y, s16 srcX, s16 srcY, s16 width, s16 height, s16 mapWidth, s16 mapHeight);
void Background_LoadPartAtTileMain(void *graphics, s32 graphic, s32 layer, s32 palette, s16 x, s16 y, s16 srcX, s16 srcY, s16 width, s16 height, s16 mapWidth, s16 mapHeight, s16 firstTile);
void Background_ShowPartMain(void *graphics, s32 layer, s32 palette, s32 x, s16 y, s16 srcX, s16 srcY, s16 width, s16 height, s16 mapWidth, s16 mapHeight);
void Background_ShowPartSub(void *graphics, s32 layer, s32 palette, s32 x, s16 y, s16 srcX, s16 srcY, s16 width, s16 height, s16 mapWidth, s16 mapHeight);
void Background_ShowPartAtTileMain(void *graphics, s32 layer, s32 palette, s32 x, s16 y, s16 srcX, s16 srcY, s16 width, s16 height, s16 mapWidth, s16 mapHeight, s16 firstTile);
void Background_Free(void *graphics);
void DigimonRename_Start(void *digimon);
u8 DigimonRename_IsClosed(void);
s32 Touch_IsTapInside(s32 x, s32 y, s32 width, s32 height);
void *BattlePicture_GetOffset(u16 picture); /* PictureOffset */
s32 Stub_GetFriendCount(void);
/* index: number of a part of a pack file */
s32 Pak_LoadCompressed(void *out, const char *path, s32 index); /* out: address of the pointer that receives the block */
void Pak_ReadFile(const char *path, s32 index, void *out);

/* engine/file_loading.c */
void *File_Load(const char *path); /* address of the loaded file or 0 */
/* They return the loaded block or 0. out: address of the pointer that receives the address of the unpacked data inside the block.
   ..ForFrame: the memory is only good for one frame and is not freed */
void *File_LoadChars(void *out, const char *path);
void *File_LoadCharsForFrame(void *out, const char *path);
void *File_LoadPalette(void *out, const char *path);
void *File_LoadPaletteForFrame(void *out, const char *path);
void *File_LoadScreen(void *out, const char *path);
void *File_LoadScreenForFrame(void *out, const char *path);
s32 Angle_Add(s32 angle, s32 amount); /* sum of two angles in degrees, 0 to 359 */
s32 Random_Below(s32 n); /* 0 to n - 1 */
s32 Random_BelowSigned(s32 n); /* the same with both signs */

#endif

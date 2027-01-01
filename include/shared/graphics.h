/* Screens, backgrounds, palettes and video memory; pictures and films for the background. */
#ifndef SHARED_GRAPHICS_H
#define SHARED_GRAPHICS_H
#include "types.h"
#include "shared/common.h"

struct BgLoad;
struct MovieFrame;
struct VramTransfer;

/* ---- constants ---- */

/* gGameFlags: what NitroMain does about the keys L + R + START + SELECT and about a closed lid */
enum {
    GAME_FLAG_RESET_ALLOWED = 2,        /* Game_AllowReset; both reset flags are needed */
    GAME_FLAG_SLEEP_ALLOWED = 4,        /* the lid puts the console to sleep, else it only pauses the game */
    GAME_FLAG_LID_PAUSE = 8,            /* Lid_Pause has stopped the game */
    GAME_FLAG_TEXT_FILE = 0x40,         /* somebody uses the text file (TextFile_Open, TextFile_Close) */
    GAME_FLAG_LID_IGNORED = 0x80,
    GAME_FLAG_RESET_KEYS = 0x100        /* Game_UnlockResetKeys */
};

/* The eight backgrounds as one number (Background_LoadChars, Background_LoadPalette, DebugText_Start). Functions for one screen
 * (..Main, ..Sub) count 0 to 3. "Main" and "sub" are the two graphics engines, not the upper and the lower screen. */
enum {
    LAYER_MAIN_BG0 = 0,
    LAYER_MAIN_BG1 = 1,
    LAYER_MAIN_BG2 = 2,
    LAYER_MAIN_BG3 = 3,
    LAYER_SUB_BG0 = 4,
    LAYER_SUB_BG1 = 5,
    LAYER_SUB_BG2 = 6,
    LAYER_SUB_BG3 = 7
};

/* Numbers of the first colour, for the palette functions (each screen has 0x1200 colours) */
enum {
    COLORS_BG = 0,              /* 16 palettes of 16 */
    COLORS_BG_EXT = 0x100,      /* extended palettes of the backgrounds */
    COLORS_OBJ = 0x900,         /* sprites */
    COLORS_OBJ_EXT = 0xa00      /* extended palettes of the sprites */
};

/* How many colours belong to COLORS_BG and COLORS_OBJ, and to the two extended ones */
enum {
    PALETTE_COLORS = 0x100,
    EXT_PALETTE_COLORS = 0x800
};

/* Bytes of a tile of 8 x 8 pixels with 16 and with 256 colours */
enum {
    TILE_BYTES_16 = 32,
    TILE_BYTES_256 = 64
};

/* Where a function takes a background from 0 to 3 for its tiles, this number means the sprites of that screen */
enum {
    BG_SPRITES = 4
};

/* As first tile: take new tiles (Video_AllocTilesMain, ..Sub) and return their number */
enum {
    NEW_TILES = -1
};

/* VramRequest.flags of Video_QueueCopy */
enum {
    VRAM_COPY_ROWS = 1,                 /* rows of a tile map, 32 tiles apart */
    VRAM_COPY_NO_FLUSH = 2              /* the caller flushes the source from the cache */
};

/* Bits that can be added to the number of the first colour of Palette_LoadMain, ..Sub */
enum {
    PALETTE_KEEP_FIRST_COLOR = 0x4000,  /* else the first colour of the palette becomes black */
    PALETTE_LOAD_HIDDEN = 0x8000        /* not copied to the hardware until something else marks the colours as changed */
};

/* Palette effects: instead of the number of one; instead of a number of turns (also negative) or times */
enum {
    PALETTE_EFFECT_ALL = -1,
    PALETTE_ENDLESS = 10000
};

/* Palette_SetBrightnessMain and Sub: the row or button that is chosen */
enum {
    CHOSEN_BRIGHTNESS = 8
};

/* Backgrounds (Background_GetFiles, Background_LoadMain and its sisters) */
enum {
    BACKGROUND_PATTERN = 0x59,      /* fills the screen behind the windows, dark red */
    BACKGROUND_LOWER_FRAME = 0x60,  /* main screen: the frame at the lower edge, around the button hints and the title */
    BACKGROUND_WHEEL = 0x7d         /* the round picture of the dial */
};

/* Width x height of a hardware sprite, from the first two attributes read as one word: bits 14, 15 the shape, bits 30, 31 the size */
enum {
    OAM_SIZE_MASK = 0xc000c000,
    OAM_SIZE_8X8 = 0,
    OAM_SIZE_16X8 = 0x00004000,
    OAM_SIZE_8X16 = 0x00008000,
    OAM_SIZE_16X16 = 0x40000000,
    OAM_SIZE_32X8 = 0x40004000,
    OAM_SIZE_8X32 = 0x40008000,
    OAM_SIZE_32X32 = 0x80000000,
    OAM_SIZE_32X16 = 0x80004000,
    OAM_SIZE_16X32 = 0x80008000,
    OAM_SIZE_64X64 = 0xc0000000,
    OAM_SIZE_64X32 = 0xc0004000,
    OAM_SIZE_32X64 = 0xc0008000
};

/* ---- types ---- */

/* One entry of gBgEffectFiles (background_effect_files.c): the file names of one background effect */
typedef struct BgEffectFiles {
    const char *const *screens; /* 0x00: tile maps */
    const char *const *images;  /* 0x04 */
    const char *palette;        /* 0x08 */
    const char *info;           /* 0x0C */
} BgEffectFiles;

/* The task that plays a movie, a row of pictures on a background (movie_player.c) */
typedef struct MovieTask {
    u8 pad0[0x10];
    void (*onEnd)(void);
    u8 pad14[8];
    u16 state;                  /* 0x1c: MOVIE_... in movie_player.c */
    u16 movieNumber;            /* 0x1e: stays the first one after Movie_Switch */
    u16 firstFrame;             /* 0x20: first frame of the range that runs */
    u16 lastFrame;              /* 0x22: its last frame */
    u16 frame;                  /* 0x24: the frame that is read next */
    u16 frameCount;             /* 0x26: frames of the movie */
    s16 rounds;                 /* 0x28: rounds of the range, -1 = for ever */
    s16 roundsDone;             /* 0x2a */
    const struct MovieFrame *frames; /* 0x2c: file names of the movie */
    u8 *spareBuffer;            /* 0x30: the last 0x800 bytes of the buffer; nothing reads it */
    u8 *packedFrame;            /* 0x34: where the packed frame is read to */
    u8 *unpackedFrame;          /* 0x38: where it is unpacked to */
    u16 nextFirst;              /* 0x3c: range for the next frame */
    u16 nextLast;
    s16 nextRounds;
    u16 afterRoundFirst;        /* 0x42: range for the end of the round */
    u16 afterRoundLast;
    s16 afterRoundRounds;
    u16 afterEndFirst;          /* 0x48: range for the end of the last round; nothing in the ROM fills it */
    u16 afterEndLast;
    s16 afterEndRounds;
    u16 switchMovie;            /* 0x4e: movie to go on with; nothing in the ROM fills it */
    u16 switchFirst;            /* 0x50: the frames between the two movies; Movie_Switch ignores both */
    u16 switchLast;             /* 0x52: see switchFirst */
    s16 switchRounds;           /* 0x54 */
    u8 stop;                    /* 0x56: 1 = end the task */
    u8 hasNext;                 /* 0x57: 1 = the range is filled; so the next two */
    u8 hasAfterRound;
    u8 hasAfterEnd;
    u8 hasSwitch;               /* 0x5a: 1 = switchMovie is filled */
    u8 roundDone;               /* 0x5b: 1 = the last frame of a round was shown and the next one is not read yet */
} MovieTask;

/* ---- variables ---- */

extern u16 gGameFlags;                          /* GAME_FLAG_... */
extern struct VramTransfer *gVramCopiesEnd;     /* end of the queue of copies to the video memory, 0 = empty */
extern MovieTask *gMovieTask;
/* Offset of the background effects and their sprites, in tiles */
extern u8 gBgEffectOffsetOff;                   /* 1 = the offset is not added */
extern s16 gBgEffectOffsetY;
extern s16 gBgEffectOffsetX;

/* ---- functions, by the file that defines them ---- */

/* graphics/display.c */
void Video_StartTasks(void);
void Game_UnlockResetKeys(void);
void Game_AllowReset(void);
void Game_ForbidReset(void);
void Game_Restart(void);
void Game_Reset(s32 parameter);
u32 Game_GetResetParameter(void);
void Game_AllowSleep(void);
void Game_ForbidSleep(void);
void Game_IgnoreLid(void);
void Game_WatchLid(void);
void Video_SetReady(void);
void VBlank_Call(void *function);
/* layers: one bit for each background, 0x10 the sprites */
void Video_SetLayersMain(u8 layers);
void Video_SetLayersSub(u8 layers);
void Video_ShowLayersMain(u8 layers);
void Video_ShowLayersSub(u8 layers);
void Video_HideLayersMain(u8 layers);
void Video_HideLayersSub(u8 layers);
void Background_SetPrioritiesMain(s32 bg0, s32 bg1, s32 bg2, s32 bg3);
void Background_SetPrioritiesSub(s32 bg0, s32 bg1, s32 bg2, s32 bg3);
void Video_QueueCopy(void *request); /* VramRequest */
void *Video_AllocForFrame(s32 size);
/* firstTile: NEW_TILES = take free ones. They return the first tile */
s32 Video_CopyCharsMain(s32 bg, s32 firstTile, s32 count, const void *chars);
s32 Video_CopyCharsSub(s32 bg, s32 firstTile, s32 count, const void *chars);
s32 Video_LoadCharsMain(s32 bg, s32 firstTile, void *chars);
s32 Video_LoadCharsSub(long bg, s32 firstTile, void *chars);
u16 *Background_CopyScreenMain(void *copy); /* ScreenCopy */
u16 *Background_CopyScreenSub(void *copy);
void Background_LoadForFrame(s32 graphic, void *graphics);
void Background_FillMain(s32 bg, s32 x, s32 y, s32 width, s16 height, u16 tile);
void Background_FillSub(long bg, s32 x, s32 y, s32 width, s16 height, u16 tile);
void Background_CopyMapMain(u8 bg, s16 x, s16 y, s16 width, s16 height, u16 *tiles);
void Background_CopyMapSub(u8 bg, s16 x, s16 y, s16 width, s16 height, u16 *tiles);
void ScreenData_CopyPart(s16 srcX, s16 srcY, s16 width, s16 height, s16 srcWidth, void *src, void *dst, s16 size, u16 tile);
void ScreenData_CopyPartTo(Rect16 rect, s16 srcWidth, void *src, s16 x, s16 y, s16 dstWidth, u16 *dst, s16 size, u16 tile);
u16 *Background_LoadPictureMain(struct BgLoad *load); /* BgLoad stands in display.c, which alone knows it */
u16 *Background_LoadPictureSub(struct BgLoad *load);
u16 Background_ShowMain(void *graphics, s8 bg, u16 firstTile, s8 palette, s16 x, s16 y, s16 width, s16 height, s16 srcX, s16 srcY);
u16 Background_ShowSub(void *graphics, s8 bg, u16 firstTile, s8 palette, s16 x, s16 y, s16 width, s16 height, s16 srcX, s16 srcY);
void Background_ResetScroll(void);
void Background_SetScrollMain(s32 bg, s16 x, s16 y);
void Background_SetScrollSub(s32 bg, s16 x, s16 y);
void Background_GetScrollMain(s32 bg, s16 *x, s16 *y);
void Background_GetScrollSub(s32 bg, s16 *x, s16 *y);
void Video_ResetTilesMain(s16 bg0, s16 bg1, s16 bg2, s16 bg3, s16 sprites);
void Video_ResetTilesSub(s16 bg0, s16 bg1, s16 bg2, s16 bg3, s16 sprites);
s16 Video_AllocTilesMain(u8 bg, s32 count);
s16 Video_AllocTilesSub(u8 bg, s32 count);
void Video_FreeTilesMain(u8 bg, u16 firstTile);
void Video_FreeTilesSub(u8 bg, u16 firstTile);
void Video_PopTilesMain(s32 bg);
s32 Video_AllocEndTilesMain(u8 bg, s32 count);
s32 Video_AllocEndTilesSub(u8 bg, s32 count);
void Video_FreeEndTilesMain(s32 bg, u32 firstTile);
void Video_FreeEndTilesSub(s32 bg, u32 firstTile);
void Palette_ClearMain(void);
void Palette_ClearSub(void);
void Palette_LockMain(void);
void Palette_LockSub(void);
void Palette_UnlockMain(void);
void Palette_UnlockSub(void);
void Palette_MarkChangedMain(void);
void Palette_MarkChangedSub(void);
void Palette_UnmarkChangedMain(void);
void Palette_UnmarkChangedSub(void);
void Palette_MarkStandardChangedSub(void);
/* first, count: in colours; first: COLORS_... + number */
void Palette_SetBrightnessMain(s32 first, s32 count, s16 amount);
void Palette_SetBrightnessSub(s32 first, s32 count, s16 amount);
void Palette_MoveToColor(u32 goal, s32 count, s16 step, u16 *colors);
void Palette_LoadMain(s32 first, s32 count, const void *colors);
void Palette_LoadSub(s32 first, s32 count, const void *colors);
/* They return the number of the effect */
s32 Palette_FadeInMain(s32 first, s32 count, u16 color, s16 interval, s16 step);
s32 Palette_FadeInSub(s32 first, s32 count, u16 color, s16 interval, s16 step);
s32 Palette_FadeOutMain(s32 first, s32 count, u16 color, s16 interval, s16 step);
s32 Palette_FadeOutSub(s32 first, s32 count, u16 color, s16 interval, s16 step);
s32 Palette_IsAnyFadingMain(void);
s32 Palette_IsAnyFadingSub(void);
s32 Palette_IsAnyFading(void);
s32 Palette_IsFadingMain(s32 effect);
s32 Palette_IsFadingSub(s32 effect);
void PaletteEffect_EndMain(s32 effect);
void PaletteEffect_EndSub(s32 effect);
void PaletteEffect_PauseMain(s32 effect);
void PaletteEffect_PauseSub(s32 effect);
void PaletteEffect_ResumeMain(s32 effect);
void PaletteEffect_ResumeSub(s32 effect);
/* places: how far the colours move at once. turns: how often they go round, below 0 = downwards, PALETTE_ENDLESS = without end.
   They return the number of the effect */
s32 PaletteCycle_StartMain(s16 first, s16 count, s16 interval, s32 places, s16 turns);
s32 PaletteCycle_StartSub(s16 first, s16 count, s16 interval, s32 places, s16 turns);
void PaletteCycle_StopMain(s32 effect);
void PaletteCycle_StopSub(s32 effect);
s32 PaletteSwing_StartMain(s16 first, s16 count, s16 interval, s32 places, s16 turns);
s32 PaletteSwing_StartSub(s16 first, s16 count, s16 interval, s32 places, s16 turns);
s32 PaletteBlink_StartMain(s32 first, s32 count, s32 color, s32 percent, s16 interval, s16 step, s16 times);
s32 PaletteBlink_StartSub(s32 first, s32 count, s32 color, s32 percent, s16 interval, s16 step, s16 times);
void Palette_RestoreMain(s32 first, s32 count);
void Palette_RestoreSub(s32 first, s32 count);
u16 *Palette_GetShownMain(s32 color);
u16 *Palette_GetShownSub(s32 color);
u16 *Palette_GetLoadedMain(s32 color);
u16 *Palette_GetLoadedSub(s32 color);

/* graphics/backgrounds.c */
void Background_InitAffine(void);
/* The paths of palette, characters and screen of a background, or 0 */
char *const *Background_GetFiles(s32 number);
s32 Background_IsAffineMain2(void);
s32 Background_IsAffineMain3(void);
s32 Background_IsAffineSub2(void);
s32 Background_IsAffineSub3(void);
void Background_SetAffineScrollMain(s32 x, s32 y);
void Background_SetAffineScrollSub(s32 x, s32 y);
void Background_SetAffineCenterMain(s32 x, s32 y);
void Background_SetAffineCenterSub(s32 x, s32 y);
void Background_RotateMain(u8 angle);
void Background_RotateScaleSub(s16 scale, u8 angle);
s32 Trade_GetRefusal(void *digimon); /* REFUSAL_..., REFUSAL_NONE = it can be traded */
void LinkStub_Begin(s32 unused); /* does nothing */
s32 LinkStub_IsConnected(void);
s32 LinkStub_IsClosed(void);
s32 LinkStub_GetError(void);
void LinkStub_Cancel(void);
void LinkStub_Close(void);
u32 LinkPartner_GetPlayerId(void);
void *LinkPartner_GetName(void);
void LinkIcon_ShowMain(s32 palette, s32 paletteRow);
void LinkIcon_ShowSub(s32 palette, s32 paletteRow);
void LinkIcon_HideMain(void);
void LinkIcon_HideSub(void);

/* graphics/movie_player.c */
/* rounds: -1 = for ever */
void Movie_Play(s16 movie, u16 first, u16 last, s32 rounds);
void Movie_Stop(void);
void Movie_SetNextRange(u16 first, u16 last, s16 rounds);
void Movie_SetRangeAfterRound(u16 first, u16 last, s16 rounds);
s32 Movie_IsRoundDone(void);

/* graphics/oam.c */
void Oam_Init(void);
/* entry: the two words of a sprite */
void Oam_AddMain(void *entry, u16 order);
void Oam_AddSub(void *entry, u16 order);
/* param: content of an animation frame */
s32 Oam_AddAffineMain(void *param);
s32 Oam_AddAffineSub(void *param);
s32 Oam_AddRotationMain(void *param);
s32 Oam_AddRotationSub(void *param);

/* graphics/backdrop.c */
void Backdrop_Start(s32 kind, s16 paletteMain, s16 paletteSub);
void Backdrop_Stop(void);
s32 Backdrop_IsOver(void);

/* graphics/background_effects.c */
void BgEffect_Init(void);
void BgEffect_StartMain(void);
void BgEffect_StartSub(void);
void BgEffect_EndMain(void);
void BgEffect_EndSub(void);
void BgEffect_LoadMain(u16 id, u16 set, u16 palette);
void BgEffect_LoadSub(u16 id, u16 set, u16 palette);
void BgEffect_UnloadMain(u16 id);
void BgEffect_UnloadSub(u16 id);
void BgEffect_PlayMain(u16 id, s32 set, s16 x, s16 y, u16 rounds, u32 slot);
void BgEffect_PlaySub(u16 id, s32 set, s16 x, s16 y, u16 rounds, u32 slot);
u8 BgEffect_IsDoneMain(s32 slot);
u8 BgEffect_IsDoneSub(s32 slot);
void BgEffect_SetOffset(s16 x, s16 y);
void BgEffect_UseOffset(void);
void BgEffect_IgnoreOffset(void);

#endif

/* Overlay 1, first file: 0x021FA900-0x021FC2A8, 39 functions. The background effects: animated pictures of /dat/bgeff on the background of
 * a screen, 161 of them, played by the scripts of effect_scripts.c.
 * .rodata 0x02200030-0x022000BC, .data 0x02201B20-0x02201B74, .bss 0x02207540. The file names stand in
 * background_effect_files.c. Needs -str noreuse: the ROM holds the folder name seven times, once for each function.
 * An effect is loaded once for both screens. It can be loaded with several sets of tiles, and 16 effects can play on each screen. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"
#include "shared/runtime.h"
#include "shared/sprites.h"

enum {
    BG_EFFECTS = 161,
    PLAYING_EFFECTS = 16,       /* slots of a screen */
    EFFECT_TILE_SETS = 8,
    EFFECT_IMAGES = 16,
    EFFECT_SCREENS = 32,
    NO_PALETTE_YET = 0xffff,    /* sBgEffectPaletteNumbersMain, sBgEffectPaletteNumbersSub */
    ROUNDS_ENDLESS = 0xffff,    /* BgEffect.rounds */
    FRAMES_END = 0xffff,        /* BgEffectFrame.duration behind the last frame */
    SCREEN_FILE_DATA = 0xc,     /* a loaded tile map: the tiles stand behind a head of 12 bytes */
    BEHIND_BG0 = GX_BLEND_ALL - GX_BLEND_PLANEMASK_BG0          /* everything else shines through background 0 */
};

/* BgEffect.flags */
enum {
    EFFECT_IN_USE = 1,
    EFFECT_STOP_LATER = 0x10000000      /* the task stops it with the next frame */
};

/* BgEffectInfo.kind */
enum {
    EFFECT_BY_SCREENS = 0,      /* each picture has a tile map, all have the same image */
    EFFECT_BY_IMAGES = 1        /* each picture has an image, all have the same tile map */
};

typedef struct {
    u16 duration;               /* in frames of the screen, or FRAMES_END */
    u16 picture;
    u16 blendA;                 /* strength of background 0 and of what is behind it, 0 to 16 */
    u16 blendB;
} BgEffectFrame;

/* Loaded info file of an effect (sBgEffectInfos). The unused fields: nothing reads them */
typedef struct {
    u16 unused0;
    u16 kind;               /* 0x02: EFFECT_BY_SCREENS, EFFECT_BY_IMAGES */
    u16 unused4;
    u16 count;              /* 0x06: tile maps or images */
    u16 unused8;
    u16 width;              /* 0x0A: in tiles */
    u16 height;             /* 0x0C */
    BgEffectFrame frames[1];        /* 0x0E: here they begin, up to FRAMES_END */
} BgEffectInfo;

typedef struct {
    u8 pad0[0x10];
    u32 size;               /* 0x10 */
    u8 *data;               /* 0x14 */
} CharacterData;

typedef struct {
    u8 pad0[0xc];
    const void *data;       /* 0x0C: the colours */
} PaletteData;

/* An effect that plays, 16 per screen. */
typedef struct {
    s16 x;                  /* 0x00: in tiles */
    s16 y;
    u16 startX;             /* 0x04: x once more at the start; nothing reads it */
    u16 startY;             /* the same with y */
    u32 flags;              /* 0x08: EFFECT_IN_USE, EFFECT_STOP_LATER */
    u16 id;                 /* 0x0C: place in gBgEffectFiles */
    u16 unusedE;            /* nothing touches it */
    u32 slot;               /* 0x10 */
    s16 picture;            /* 0x14: tile map or image */
    s16 drawnPicture;
    s16 timer;              /* 0x18: frames since the round began */
    s16 rounds;             /* 0x1A: ROUNDS_ENDLESS or how often it plays */
    s16 roundsDone;
    u16 bg;                 /* 0x1E */
    s16 firstTile;          /* 0x20 */
    u16 palette;
    CharacterData *images[EFFECT_IMAGES]; /* 0x24 */
    u8 *screens[EFFECT_SCREENS];        /* 0x64 */
    BgEffectInfo *info;     /* 0xE4 */
    BgEffectFrame *frames;  /* 0xE8 */
    PaletteData *paletteData;           /* 0xEC */
} BgEffect;

/* Three views of the ScreenCopy of display.c for Background_CopyScreenMain and ..Sub: a part of a tile map, all in tiles. The machine code
 * of the functions needs different types of the fields */
typedef struct {
    u8 bg;
    u8 pad1;
    u16 firstTile;
    u16 palette;
    s16 x;
    s16 y;
    s16 srcX;
    s16 srcY;
    s16 width;
    s16 height;
    u8 pad12[2];
    void *src;                  /* 0 = firstTile everywhere */
    u16 srcWidth;
    u16 srcHeight;
} PlayScreenCopy;

typedef struct {
    u8 bg;
    u16 firstTile;
    u16 palette;
    s16 x;
    s16 y;
    u16 srcX;
    u16 srcY;
    u16 width;
    u16 height;
    void *src;
    u16 srcWidth;
    u16 srcHeight;
} ScreenCopy;

typedef struct {
    u8 bg;
    u8 pad1;
    u16 firstTile;
    u16 palette;
    s16 x;
    s16 y;
    u16 srcX;
    u16 srcY;
    u16 width;
    u16 height;
    u8 *src;
    u16 srcWidth;
    u16 srcHeight;
} SubScreenCopy;

/* Request for Video_QueueCopy */
typedef struct {
    u32 flags;
    u8 *src;
    u8 *dst;
    u32 dstTile;
    u32 rows;
    u16 size;
    u16 pad16;
} VramRequest;

typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);        /* 0x10 */
} TaskHead;

/* .bss 0x02207540-0x0221A94D. The five small ones have a start value: the ROM reaches them through one literal, the start of
 * the section, and they stand first, sorted by size. The arrays have none: a literal each, last defined = first in memory */
/* 0x02207540 */
u8 gBgEffectOffsetOff = 0;      /* 1 = the offset is not added */
/* 0x02207542 */
s16 gBgEffectOffsetY = 0;       /* in tiles */
/* 0x02207544 */
s16 gBgEffectOffsetX = 0;
/* 0x0220754C */
void *sBgEffectTaskSub = 0;
/* 0x02207548 */
void *sBgEffectTaskMain = 0;
/* 0x0221A8AC from here on by the number of the effect; -1 = not loaded for this screen */
s8 sBgEffectBgMain[BG_EFFECTS];
/* 0x0221A808 */
s8 sBgEffectBgSub[BG_EFFECTS];
/* 0x02215788 */
u8 *sBgEffectScreens[BG_EFFECTS][EFFECT_SCREENS];
/* 0x02210708 */
void *sBgEffectScreenFiles[BG_EFFECTS][EFFECT_SCREENS];
/* 0x0220DEC8 */
void *sBgEffectImageFiles[BG_EFFECTS][EFFECT_IMAGES];
/* 0x0220B688 */
CharacterData *sBgEffectImages[BG_EFFECTS][EFFECT_IMAGES];
/* 0x0220A788 */
BgEffect sBgEffectsSub[PLAYING_EFFECTS];
/* 0x02209888 */
BgEffect sBgEffectsMain[PLAYING_EFFECTS];
/* 0x02208E78 first tile of each set, -1 = none */
s16 sBgEffectTilesMain[BG_EFFECTS][EFFECT_TILE_SETS];
/* 0x02208468 */
s16 sBgEffectTilesSub[BG_EFFECTS][EFFECT_TILE_SETS];
/* 0x022081E4 */
BgEffectInfo *sBgEffectInfos[BG_EFFECTS];
/* 0x02207F60 */
void *sBgEffectPaletteFiles[BG_EFFECTS];
/* 0x02207CDC */
PaletteData *sBgEffectPalettes[BG_EFFECTS];
/* 0x02207B9A ..Users: how often the files were loaded */
s16 sBgEffectScreenUsers[BG_EFFECTS];
/* 0x02207A58 */
s16 sBgEffectInfoUsers[BG_EFFECTS];
/* 0x02207916 the background palette that holds the colours */
u16 sBgEffectPaletteNumbersMain[BG_EFFECTS];
/* 0x022077D4 */
u16 sBgEffectPaletteNumbersSub[BG_EFFECTS];
/* 0x02207692 */
s16 sBgEffectImageUsers[BG_EFFECTS];
/* 0x02207550 */
s16 sBgEffectPaletteUsers[BG_EFFECTS];
/* .rodata: the memory of the four backgrounds of a screen, by BgEffect.bg. Main and sub screen, both screens twice */
void *(*const sBgEffectPlayMainAddress[4])(void) = {
    G2_GetBG0CharPtr, G2_GetBG1CharPtr, G2_GetBG2CharPtr, G2_GetBG3CharPtr,
};
void *(*const sBgEffectTaskSubAddress[4])(void) = {
    G2S_GetBG0CharPtr, G2S_GetBG1CharPtr, G2S_GetBG2CharPtr, G2S_GetBG3CharPtr,
};
void *(*const sBgEffectPlaySubAddress[8])(void) = {
    G2S_GetBG0CharPtr, G2S_GetBG1CharPtr, G2S_GetBG2CharPtr, G2S_GetBG3CharPtr,
    G2_GetBG0CharPtr, G2_GetBG1CharPtr, G2_GetBG2CharPtr, G2_GetBG3CharPtr,
};
void *(*const sBgEffectTaskMainAddress[8])(void) = {
    G2_GetBG0CharPtr, G2_GetBG1CharPtr, G2_GetBG2CharPtr, G2_GetBG3CharPtr,
    G2S_GetBG0CharPtr, G2S_GetBG1CharPtr, G2S_GetBG2CharPtr, G2S_GetBG3CharPtr,
};
/* 0x02200090 guess: nothing refers to these 44 bytes behind the four tables, so their type can not be known; as numbers of 16 bits
 * they are all small */
const u16 sBgEffectUnusedNumbers[22] = { 0, 0, 0, 14, 11, 1, 4, 0, 0, 0, 0, 1, 0, 8, 0, 11, 1, 2, 0, 11, 1, 27 };
extern const BgEffectFiles gBgEffectFiles[BG_EFFECTS];

s32 BgEffect_LoadImagesMain(u16 id, u16 bg, u16 set, BgEffectInfo *info);
s32 BgEffect_LoadImagesSub(u16 id, u16 bg, u16 set, BgEffectInfo *info);
s16 BgEffect_GetTileMain(s32 id, s32 set);
s16 BgEffect_GetTileSub(s32 id, s32 set);
void BgEffect_LoadScreensMain(u16 id, BgEffectInfo *info);
void BgEffect_LoadScreensSub(u16 id, BgEffectInfo *info);
void BgEffect_LoadInfo(s32 id);
void BgEffect_LoadPaletteMain(s32 id, s32 palette);
void BgEffect_LoadPaletteSub(s32 id, s32 palette);
u16 BgEffect_GetPaletteMain(s32 id);
u16 BgEffect_GetPaletteSub(s32 id);
void BgEffect_Release(s32 id);
void BgEffect_StopMain(u32 slot);
void BgEffect_StopSub(u32 slot);
void BgEffect_StopLaterMain(u32 slot);
void BgEffect_StopLaterSub(u32 slot);
void BgEffect_StopAllMain(void);
void BgEffect_StopAllSub(void);
void BgEffect_OnTaskEndMain(void);
void BgEffect_OnTaskEndSub(void);
void *BgEffect_FindFrame(BgEffect *effect);
void BgEffect_TaskMain(void);
void BgEffect_TaskSub(void);

/* 0x021FA900 once for both screens: nothing is loaded, nothing plays, no offset */
void BgEffect_Init(void)
{
    if (Module_IsReady(MODULE_BG_EFFECTS) != 0) {
        return;
    }
    Module_SetReady(MODULE_BG_EFFECTS);
    __builtin__clear(sBgEffectsMain, sizeof(sBgEffectsMain));
    __builtin__clear(sBgEffectsSub, sizeof(sBgEffectsSub));
    __builtin__clear(sBgEffectImageFiles, sizeof(sBgEffectImageFiles));
    __builtin__clear(sBgEffectImages, sizeof(sBgEffectImages));
    memset(sBgEffectTilesMain, -1, sizeof(sBgEffectTilesMain));
    memset(sBgEffectTilesSub, -1, sizeof(sBgEffectTilesSub));
    memset(sBgEffectImageUsers, 0, sizeof(sBgEffectImageUsers));
    memset(sBgEffectBgMain, -1, sizeof(sBgEffectBgMain));
    memset(sBgEffectBgSub, -1, sizeof(sBgEffectBgSub));
    __builtin__clear(sBgEffectScreenFiles, sizeof(sBgEffectScreenFiles));
    __builtin__clear(sBgEffectScreens, sizeof(sBgEffectScreens));
    memset(sBgEffectScreenUsers, 0, sizeof(sBgEffectScreenUsers));
    __builtin__clear(sBgEffectInfos, sizeof(sBgEffectInfos));
    memset(sBgEffectInfoUsers, 0, sizeof(sBgEffectInfoUsers));
    /* the original clears sBgEffectPalettes twice and sBgEffectPaletteFiles never */
    __builtin__clear(sBgEffectPalettes, sizeof(sBgEffectPalettes));
    __builtin__clear(sBgEffectPalettes, sizeof(sBgEffectPalettes));
    memset(sBgEffectPaletteNumbersMain, 0xff, sizeof(sBgEffectPaletteNumbersMain));
    memset(sBgEffectPaletteNumbersSub, 0xff, sizeof(sBgEffectPaletteNumbersSub));
    memset(sBgEffectPaletteUsers, 0, sizeof(sBgEffectPaletteUsers));
    sBgEffectTaskMain = 0;
    sBgEffectTaskSub = 0;
    gBgEffectOffsetX = 0;
    gBgEffectOffsetY = 0;
    gBgEffectOffsetOff = 0;
}

/* 0x021FABA0 starts the task of the main screen, and the sprites of the effects */
void BgEffect_StartMain(void)
{
    TaskHead *task;

    BgEffect_Init();
    task = Task_Create(BgEffect_TaskMain, 0x123);
    sBgEffectTaskMain = task;
    task->onEnd = BgEffect_OnTaskEndMain;
    EffectSprite_Start();
}

/* 0x021FABDC */
void BgEffect_StartSub(void)
{
    TaskHead *task;

    BgEffect_Init();
    task = Task_Create(BgEffect_TaskSub, 0x123);
    sBgEffectTaskSub = task;
    task->onEnd = BgEffect_OnTaskEndSub;
}

/* 0x021FAC14 */
void BgEffect_EndMain(void)
{
    Task_End(sBgEffectTaskMain);
    EffectSprite_End();
}

/* 0x021FAC30 */
void BgEffect_EndSub(void)
{
    Task_End(sBgEffectTaskSub);
}

/* 0x021FAC48 loads all files of an effect for background 0. set: which of its EFFECT_TILE_SETS gets the tiles; palette: background
 * palette for the colours */
void BgEffect_LoadMain(u16 id, u16 set, u16 palette)
{
    BgEffect_LoadInfo(id);
    BgEffect_LoadImagesMain(id, 0, set, sBgEffectInfos[id]);
    BgEffect_LoadScreensMain(id, sBgEffectInfos[id]);
    BgEffect_LoadPaletteMain(id, palette);
}

/* 0x021FAC98 */
void BgEffect_LoadSub(u16 id, u16 set, u16 palette)
{
    BgEffect_LoadInfo(id);
    BgEffect_LoadImagesSub(id, 0, set, sBgEffectInfos[id]);
    BgEffect_LoadScreensSub(id, sBgEffectInfos[id]);
    BgEffect_LoadPaletteSub(id, palette);
}

/* 0x021FACE8 frees an effect, however often it was loaded, on both screens: the partner for the sub screen does the same */
void BgEffect_UnloadMain(u16 id)
{
    sBgEffectImageUsers[id] = 0;
    sBgEffectScreenUsers[id] = 0;
    sBgEffectPaletteUsers[id] = 0;
    sBgEffectInfoUsers[id] = 0;
    BgEffect_Release(id);
}

/* 0x021FAD2C */
void BgEffect_UnloadSub(u16 id)
{
    sBgEffectImageUsers[id] = 0;
    sBgEffectScreenUsers[id] = 0;
    sBgEffectPaletteUsers[id] = 0;
    sBgEffectInfoUsers[id] = 0;
    BgEffect_Release(id);
}

/* 0x021FAD70 loads the images, takes tiles for the first one if the set has none yet, and answers the first tile. An image of 1024 tiles
 * loses its last four */
s32 BgEffect_LoadImagesMain(u16 id, u16 bg, u16 set, BgEffectInfo *info)
{
    char path[0x40];
    s32 count;
    s32 i = 0;

    count = info->kind == EFFECT_BY_IMAGES ? info->count : 1;
    for (; i < count; i++) {
        if (sBgEffectImages[id][i] == NULL) {
            String_Join(path, "/dat/bgeff/", gBgEffectFiles[id].images[i]);
            File_LoadCompressed(&sBgEffectImageFiles[id][i], path);
            NNS_G2dGetUnpackedCharacterData(sBgEffectImageFiles[id][i], &sBgEffectImages[id][i]);
        }
    }
    if (sBgEffectTilesMain[id][set] == -1) {
        CharacterData *image = sBgEffectImages[id][0];

        if (image->size / TILE_BYTES_16 == 1024) {
            image->size -= 4 * TILE_BYTES_16;
        }
        sBgEffectTilesMain[id][set] = Video_AllocTilesMain(bg, sBgEffectImages[id][0]->size / TILE_BYTES_16);
    }
    if (sBgEffectBgMain[id] == -1) {
        sBgEffectBgMain[id] = bg;
    }
    sBgEffectImageUsers[id]++;
    return sBgEffectTilesMain[id][set];
}

/* 0x021FAEDC the same, without the case of 1024 tiles */
s32 BgEffect_LoadImagesSub(u16 id, u16 bg, u16 set, BgEffectInfo *info)
{
    char path[0x40];
    s32 count;
    s32 i = 0;

    count = info->kind == EFFECT_BY_IMAGES ? info->count : 1;
    for (; i < count; i++) {
        if (sBgEffectImages[id][i] == NULL) {
            String_Join(path, "/dat/bgeff/", gBgEffectFiles[id].images[i]);
            File_LoadCompressed(&sBgEffectImageFiles[id][i], path);
            NNS_G2dGetUnpackedCharacterData(sBgEffectImageFiles[id][i], &sBgEffectImages[id][i]);
        }
    }
    if (sBgEffectTilesSub[id][set] == -1) {
        sBgEffectTilesSub[id][set] = Video_AllocTilesSub(bg, sBgEffectImages[id][0]->size / TILE_BYTES_16);
    }
    if (sBgEffectBgSub[id] == -1) {
        sBgEffectBgSub[id] = bg;
    }
    sBgEffectImageUsers[id]++;
    return sBgEffectTilesSub[id][set];
}

/* 0x021FB02C first tile of a set */
s16 BgEffect_GetTileMain(s32 id, s32 set)
{
    return sBgEffectTilesMain[id][set];
}

/* 0x021FB044 */
s16 BgEffect_GetTileSub(s32 id, s32 set)
{
    return sBgEffectTilesSub[id][set];
}

/* 0x021FB05C loads the tile maps */
void BgEffect_LoadScreensMain(u16 id, BgEffectInfo *info)
{
    s32 i = 0;
    s32 count;
    char path[0x40];

    count = info->kind == EFFECT_BY_SCREENS ? info->count : 1;
    for (; i < count; i++) {
        if (sBgEffectScreens[id][i] == 0) {
            String_Join(path, "/dat/bgeff/", gBgEffectFiles[id].screens[i]);
            File_LoadCompressed(&sBgEffectScreenFiles[id][i], path);
            NNS_G2dGetUnpackedScreenData(sBgEffectScreenFiles[id][i], &sBgEffectScreens[id][i]);
        }
    }
    sBgEffectScreenUsers[id]++;
}

/* 0x021FB128 */
void BgEffect_LoadScreensSub(u16 id, BgEffectInfo *info)
{
    s32 i = 0;
    s32 count;
    char path[0x40];

    count = info->kind == EFFECT_BY_SCREENS ? info->count : 1;
    for (; i < count; i++) {
        if (sBgEffectScreens[id][i] == 0) {
            String_Join(path, "/dat/bgeff/", gBgEffectFiles[id].screens[i]);
            File_LoadCompressed(&sBgEffectScreenFiles[id][i], path);
            NNS_G2dGetUnpackedScreenData(sBgEffectScreenFiles[id][i], &sBgEffectScreens[id][i]);
        }
    }
    sBgEffectScreenUsers[id]++;
}

/* 0x021FB1F4 loads the file with the size and the frames */
void BgEffect_LoadInfo(s32 id)
{
    char path[0x40];

    if (sBgEffectInfos[id] == 0 && sBgEffectInfoUsers[id] == 0) {
        String_Join(path, "/dat/bgeff/", gBgEffectFiles[id].info);
        File_LoadCompressed(&sBgEffectInfos[id], path);
    }
    sBgEffectInfoUsers[id]++;
}

/* 0x021FB274 loads the colours and puts them into a background palette, but only the first time on this screen */
void BgEffect_LoadPaletteMain(s32 id, s32 palette)
{
    char path[0x40];

    if (sBgEffectPalettes[id] == 0 && sBgEffectPaletteUsers[id] == 0) {
        String_Join(path, "/dat/bgeff/", gBgEffectFiles[id].palette);
        File_LoadCompressed(&sBgEffectPaletteFiles[id], path);
        NNS_G2dGetUnpackedPaletteData(sBgEffectPaletteFiles[id], &sBgEffectPalettes[id]);
    }
    if (sBgEffectPaletteNumbersMain[id] == NO_PALETTE_YET) {
        sBgEffectPaletteNumbersMain[id] = (s16)palette;
        Palette_LoadMain(palette * 16, 16,sBgEffectPalettes[id]->data);
    }
    sBgEffectPaletteUsers[id]++;
}

/* 0x021FB34C */
void BgEffect_LoadPaletteSub(s32 id, s32 palette)
{
    char path[0x40];

    if (sBgEffectPalettes[id] == 0 && sBgEffectPaletteUsers[id] == 0) {
        String_Join(path, "/dat/bgeff/", gBgEffectFiles[id].palette);
        File_LoadCompressed(&sBgEffectPaletteFiles[id], path);
        NNS_G2dGetUnpackedPaletteData(sBgEffectPaletteFiles[id], &sBgEffectPalettes[id]);
    }
    if (sBgEffectPaletteNumbersSub[id] == NO_PALETTE_YET) {
        sBgEffectPaletteNumbersSub[id] = (s16)palette;
        Palette_LoadSub(palette * 16, 16,sBgEffectPalettes[id]->data);
    }
    sBgEffectPaletteUsers[id]++;
}

/* 0x021FB424 number of the background palette with the colours of the effect */
u16 BgEffect_GetPaletteMain(s32 id)
{
    return sBgEffectPaletteNumbersMain[id];
}

/* 0x021FB438 */
u16 BgEffect_GetPaletteSub(s32 id)
{
    return sBgEffectPaletteNumbersSub[id];
}

/* 0x021FB44C counts one user less and frees the files, tiles and palettes that nobody uses any more */
void BgEffect_Release(s32 id)
{
    s32 i;

    sBgEffectImageUsers[id]--;
    if (sBgEffectImageUsers[id] <= 0) {
        sBgEffectImageUsers[id] = 0;
        for (i = 0; i < EFFECT_IMAGES; i++) {
            if (sBgEffectImages[id][i] != 0) {
                HeapFree(sBgEffectImageFiles[id][i]);
                sBgEffectImageFiles[id][i] = 0;
                sBgEffectImages[id][i] = 0;
            }
        }
        if (sBgEffectImages[id][0] == 0) {
            for (i = 0; i < EFFECT_TILE_SETS; i++) {
                Video_FreeTilesMain(0, sBgEffectTilesMain[id][i]);
                Video_FreeTilesSub(0, sBgEffectTilesSub[id][i]);
                sBgEffectTilesMain[id][i] = -1;
                sBgEffectTilesSub[id][i] = -1;
            }
            sBgEffectBgMain[id] = -1;
            sBgEffectBgSub[id] = -1;
        }
    }
    sBgEffectScreenUsers[id]--;
    if (sBgEffectScreenUsers[id] <= 0) {
        sBgEffectScreenUsers[id] = 0;
        for (i = 0; i < EFFECT_SCREENS; i++) {
            if (sBgEffectScreens[id][i] != 0) {
                HeapFree(sBgEffectScreenFiles[id][i]);
                sBgEffectScreenFiles[id][i] = 0;
                sBgEffectScreens[id][i] = 0;
            }
        }
    }
    sBgEffectInfoUsers[id]--;
    if (sBgEffectInfoUsers[id] <= 0) {
        sBgEffectInfoUsers[id] = 0;
        if (sBgEffectInfos[id] != 0) {
            HeapFree(sBgEffectInfos[id]);
            sBgEffectInfos[id] = 0;
        }
    }
    sBgEffectPaletteUsers[id]--;
    if (sBgEffectPaletteUsers[id] <= 0) {
        sBgEffectPaletteUsers[id] = 0;
        if (sBgEffectPalettes[id] != 0) {
            HeapFree(sBgEffectPaletteFiles[id]);
            sBgEffectPaletteFiles[id] = 0;
            sBgEffectPalettes[id] = 0;
            sBgEffectPaletteNumbersMain[id] = NO_PALETTE_YET;
            sBgEffectPaletteNumbersSub[id] = NO_PALETTE_YET;
        }
    }
}

/* 0x021FB6F8 plays a loaded effect at a place in tiles, moved by the offset. set: as in BgEffect_LoadMain; rounds: ROUNDS_ENDLESS or how
 * often; slot: what played there stops */
void BgEffect_PlayMain(u16 id, s32 set, s16 x, s16 y, u16 rounds, u32 slot)
{
    PlayScreenCopy copy;
    VramRequest request = {0};
    BgEffect *effect;
    u8 offsetOff;

    if (slot >= PLAYING_EFFECTS) {
        return;
    }
    if (sBgEffectsMain[slot].flags & EFFECT_IN_USE) {
        BgEffect_StopMain(slot);
    }
    effect = &sBgEffectsMain[slot];
    effect->flags |= EFFECT_IN_USE;
    effect->id = id;
    effect->slot = slot;
    effect->x = x;
    effect->y = y;
    effect->startX = x;
    effect->startY = y;
    effect->picture = 0;
    effect->drawnPicture = 0;
    effect->timer = 0;
    effect->rounds = rounds;
    effect->roundsDone = 0;
    effect->bg = sBgEffectBgMain[effect->id];
    effect->firstTile = BgEffect_GetTileMain(effect->id, set);
    effect->palette = BgEffect_GetPaletteMain(effect->id);
    memcpy(effect->images, sBgEffectImages[effect->id], sizeof(effect->images));
    memcpy(effect->screens, sBgEffectScreens[effect->id], sizeof(effect->screens));
    offsetOff = gBgEffectOffsetOff;
    copy.bg = 0;
    effect->info = sBgEffectInfos[effect->id];
    effect->frames = effect->info->frames;
    effect->paletteData = sBgEffectPalettes[effect->id];
    copy.firstTile = effect->firstTile;
    copy.palette = effect->palette;
    copy.x = effect->x + (offsetOff ? 0 : gBgEffectOffsetX);
    copy.y = effect->y + (offsetOff ? 0 : gBgEffectOffsetY);
    copy.srcX = 0;
    copy.srcY = 0;
    copy.width = effect->info->width;
    copy.height = effect->info->height;
    copy.src = sBgEffectScreens[id][0] + SCREEN_FILE_DATA;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    Background_CopyScreenMain(&copy);
    request.src = sBgEffectImages[effect->id][0]->data;
    request.dst = (u8 *)sBgEffectPlayMainAddress[effect->bg]() + effect->firstTile * TILE_BYTES_16;
    request.size = sBgEffectImages[effect->id][0]->size;
    Video_QueueCopy(&request);
}

/* 0x021FB938 the same; on the sub screen the offset is never added */
void BgEffect_PlaySub(u16 id, s32 set, s16 x, s16 y, u16 rounds, u32 slot)
{
    PlayScreenCopy copy;
    VramRequest request = {0};
    BgEffect *effect;

    if (slot >= PLAYING_EFFECTS) {
        return;
    }
    if (sBgEffectsSub[slot].flags & EFFECT_IN_USE) {
        BgEffect_StopSub(slot);
    }
    effect = &sBgEffectsSub[slot];
    effect->flags |= EFFECT_IN_USE;
    effect->id = id;
    effect->slot = slot;
    effect->x = x;
    effect->y = y;
    effect->startX = x;
    effect->startY = y;
    effect->picture = 0;
    effect->drawnPicture = 0;
    effect->timer = 0;
    effect->rounds = rounds;
    effect->roundsDone = 0;
    effect->bg = sBgEffectBgSub[effect->id];
    effect->firstTile = BgEffect_GetTileSub(effect->id, set);
    effect->palette = BgEffect_GetPaletteSub(effect->id);
    memcpy(effect->images, sBgEffectImages[effect->id], sizeof(effect->images));
    memcpy(effect->screens, sBgEffectScreens[effect->id], sizeof(effect->screens));
    effect->info = sBgEffectInfos[effect->id];
    effect->frames = effect->info->frames;
    effect->paletteData = sBgEffectPalettes[effect->id];
    copy.srcX = 0;
    copy.srcY = 0;
    copy.bg = effect->bg;
    copy.firstTile = effect->firstTile;
    copy.palette = effect->palette;
    copy.x = effect->x;
    copy.y = effect->y;
    copy.width = effect->info->width;
    copy.height = effect->info->height;
    copy.src = sBgEffectScreens[id][0] + SCREEN_FILE_DATA;
    copy.srcWidth = 32;
    copy.srcHeight = 32;
    Background_CopyScreenSub(&copy);
    request.src = sBgEffectImages[effect->id][0]->data;
    request.dst = (u8 *)sBgEffectPlaySubAddress[effect->bg]() + effect->firstTile * TILE_BYTES_16;
    request.size = sBgEffectImages[effect->id][0]->size;
    Video_QueueCopy(&request);
}

/* 0x021FBB4C stops an effect at once and wipes its place; background 0 is opaque again */
void BgEffect_StopMain(u32 slot)
{
    BgEffect *effect;

    if (slot >= PLAYING_EFFECTS) {
        return;
    }
    effect = &sBgEffectsMain[slot];
    if (effect->flags & EFFECT_IN_USE) {
        ScreenCopy copy;

        copy.bg = 0;
        copy.firstTile = 0;
        copy.palette = 0;
        copy.x = effect->x + (gBgEffectOffsetOff ? 0 : gBgEffectOffsetX);
        copy.y = effect->y + (gBgEffectOffsetOff ? 0 : gBgEffectOffsetY);
        copy.srcX = 0;
        copy.srcY = 0;
        copy.width = effect->info->width;
        copy.height = effect->info->height;
        copy.src = NULL;
        copy.srcWidth = 32;
        copy.srcHeight = 32;
        Background_CopyScreenMain(&copy);
        memset(effect, 0, sizeof(BgEffect));
    }
    G2x_SetBlendAlpha_(REG_BLDCNT_ADDR, GX_BLEND_PLANEMASK_BG0, BEHIND_BG0, 16, 0);
}

/* 0x021FBC38 */
void BgEffect_StopSub(u32 slot)
{
    BgEffect *effect;
    SubScreenCopy copy;

    if (slot >= PLAYING_EFFECTS) {
        return;
    }
    effect = &sBgEffectsSub[slot];
    if (effect->flags & EFFECT_IN_USE) {
        copy.x = effect->x;
        copy.y = effect->y;
        copy.bg = 0;
        copy.firstTile = 0;
        copy.palette = 0;
        copy.srcX = 0;
        copy.srcY = 0;
        copy.width = effect->info->width;
        copy.height = effect->info->height;
        copy.src = 0;
        copy.srcWidth = 32;
        copy.srcHeight = 32;
        Background_CopyScreenSub(&copy);
        memset(effect, 0, sizeof(BgEffect));
    }
    G2x_SetBlendAlpha_(REG_DB_BLDCNT_ADDR, GX_BLEND_PLANEMASK_BG0, BEHIND_BG0, 16, 0);
}

/* 0x021FBCF4 lets the task stop the effect with the next frame */
void BgEffect_StopLaterMain(u32 slot)
{
    if (slot < PLAYING_EFFECTS) {
        BgEffect *effect = &sBgEffectsMain[slot];

        if (effect->flags & EFFECT_IN_USE) {
            effect->flags |= EFFECT_STOP_LATER;
        }
    }
}

/* 0x021FBD20 */
void BgEffect_StopLaterSub(u32 slot)
{
    if (slot < PLAYING_EFFECTS) {
        BgEffect *effect = &sBgEffectsSub[slot];

        if (effect->flags & EFFECT_IN_USE) {
            effect->flags |= EFFECT_STOP_LATER;
        }
    }
}

/* 0x021FBD4C */
void BgEffect_StopAllMain(void)
{
    s32 i;

    for (i = 0; i < PLAYING_EFFECTS; i++) {
        BgEffect_StopMain(i);
    }
}

/* 0x021FBD6C */
void BgEffect_StopAllSub(void)
{
    s32 i;

    for (i = 0; i < PLAYING_EFFECTS; i++) {
        BgEffect_StopSub(i);
    }
}

/* 0x021FBD8C the loaded files stay: BgEffect_UnloadMain frees them */
void BgEffect_OnTaskEndMain(void)
{
    BgEffect_StopAllMain();
    Module_ClearReady(MODULE_BG_EFFECTS);
}

/* 0x021FBDA0 */
void BgEffect_OnTaskEndSub(void)
{
    BgEffect_StopAllSub();
    Module_ClearReady(MODULE_BG_EFFECTS);
}

/* 0x021FBDB4 the BgEffectFrame for the time of the effect, 0 if the round is over */
void *BgEffect_FindFrame(BgEffect *effect)
{
    u16 i;
    u16 sum;
    BgEffectFrame *frames;
    s32 time;

    time = effect->timer;
    frames = effect->frames;
    for (i = 0, sum = 0;; i++) {
        u32 duration = frames[i].duration;

        if (duration == FRAMES_END) {
            return 0;
        }
        sum += duration;
        if (time <= sum) {
            return &frames[i];
        }
    }
}

/* 0x021FBE10 task: shows the next picture of each effect that plays, with its blending, and stops those whose rounds are over */
void BgEffect_TaskMain(void)
{
    s32 i;
    u8 *tiles;
    BgEffectFrame *frame;
    VramRequest request = { 0 };

    for (i = 0; i < PLAYING_EFFECTS; i++) {
        if (!(sBgEffectsMain[i].flags & EFFECT_IN_USE)) {
            continue;
        }
        if (sBgEffectsMain[i].flags & EFFECT_STOP_LATER) {
            BgEffect_StopMain(sBgEffectsMain[i].slot);
            continue;
        }
        tiles = sBgEffectTaskMainAddress[sBgEffectsMain[i].bg]();
        sBgEffectsMain[i].timer++;
        frame = BgEffect_FindFrame(&sBgEffectsMain[i]);
        if (frame == NULL) {
            sBgEffectsMain[i].roundsDone++;
            sBgEffectsMain[i].timer = 0;
            frame = BgEffect_FindFrame(&sBgEffectsMain[i]);
            if (sBgEffectsMain[i].rounds != ROUNDS_ENDLESS && sBgEffectsMain[i].rounds == sBgEffectsMain[i].roundsDone) {
                BgEffect_StopLaterMain(sBgEffectsMain[i].slot);
                continue;
            }
        }
        sBgEffectsMain[i].picture = frame->picture;
        if (sBgEffectsMain[i].picture != sBgEffectsMain[i].drawnPicture) {
            G2x_SetBlendAlpha_(REG_BLDCNT_ADDR, GX_BLEND_PLANEMASK_BG0, BEHIND_BG0, frame->blendA, frame->blendB);
            switch (sBgEffectsMain[i].info->kind) {
            case EFFECT_BY_SCREENS: {
                ScreenCopy copy;

                copy.bg = 0;
                copy.firstTile = sBgEffectsMain[i].firstTile;
                copy.palette = sBgEffectsMain[i].palette;
                copy.x = sBgEffectsMain[i].x + (gBgEffectOffsetOff ? 0 : gBgEffectOffsetX);
                copy.y = sBgEffectsMain[i].y + (gBgEffectOffsetOff ? 0 : gBgEffectOffsetY);
                copy.srcX = 0;
                copy.srcY = 0;
                copy.width = sBgEffectsMain[i].info->width;
                copy.height = sBgEffectsMain[i].info->height;
                copy.src = sBgEffectsMain[i].screens[sBgEffectsMain[i].picture] + SCREEN_FILE_DATA;
                copy.srcWidth = 32;
                copy.srcHeight = 32;
                Background_CopyScreenMain(&copy);
                break;
            }
            case EFFECT_BY_IMAGES:
                request.src = sBgEffectsMain[i].images[sBgEffectsMain[i].picture]->data;
                request.dst = tiles + sBgEffectsMain[i].firstTile * TILE_BYTES_16;
                request.size = sBgEffectsMain[i].images[sBgEffectsMain[i].picture]->size;
                Video_QueueCopy(&request);
                break;
            }
        }
        sBgEffectsMain[i].drawnPicture = sBgEffectsMain[i].picture;
    }
}

/* 0x021FC024 the same without the offset */
void BgEffect_TaskSub(void)
{
    s32 i;
    BgEffectFrame *frame;
    u8 *tiles;
    BgEffect *effect;
    BgEffectInfo *info;
    CharacterData *image;
    VramRequest request;
    SubScreenCopy copy;

    __builtin__clear(&request, sizeof(request));
    for (i = 0, effect = sBgEffectsSub; i < PLAYING_EFFECTS; i++, effect++) {
        if (!(effect->flags & EFFECT_IN_USE)) {
            continue;
        }
        if (effect->flags & EFFECT_STOP_LATER) {
            BgEffect_StopSub(effect->slot);
            continue;
        }
        tiles = sBgEffectTaskSubAddress[effect->bg]();
        effect->timer++;
        frame = BgEffect_FindFrame(effect);
        if (frame == NULL) {
            effect->roundsDone++;
            effect->timer = 0;
            frame = BgEffect_FindFrame(effect);
            if (effect->rounds != ROUNDS_ENDLESS && effect->rounds == effect->roundsDone) {
                BgEffect_StopLaterSub(effect->slot);
                continue;
            }
        }
        effect->picture = frame->picture;
        if (effect->picture != effect->drawnPicture) {
            G2x_SetBlendAlpha_(REG_DB_BLDCNT_ADDR, GX_BLEND_PLANEMASK_BG0, BEHIND_BG0, frame->blendA, frame->blendB);
            info = effect->info;
            switch (info->kind) {
            case EFFECT_BY_SCREENS:
                copy.firstTile = effect->firstTile;
                copy.palette = effect->palette;
                copy.bg = 0;
                copy.x = effect->x;
                copy.y = effect->y;
                copy.srcX = 0;
                copy.srcY = 0;
                copy.width = info->width;
                copy.height = info->height;
                copy.src = effect->screens[effect->picture] + SCREEN_FILE_DATA;
                copy.srcWidth = 32;
                copy.srcHeight = 32;
                Background_CopyScreenSub(&copy);
                break;
            case EFFECT_BY_IMAGES:
                image = effect->images[effect->picture];
                request.src = image->data;
                request.dst = tiles + effect->firstTile * TILE_BYTES_16;
                request.size = image->size;
                Video_QueueCopy(&request);
                break;
            }
        }
        effect->drawnPicture = effect->picture;
    }
}

/* 0x021FC204 1 if nothing plays in the slot */
u8 BgEffect_IsDoneMain(s32 slot)
{
    if (slot == PLAYING_EFFECTS) {
        return 1;
    }
    return (sBgEffectsMain[slot].flags & EFFECT_IN_USE) == 0;
}

/* 0x021FC238 */
u8 BgEffect_IsDoneSub(s32 slot)
{
    if (slot == PLAYING_EFFECTS) {
        return 1;
    }
    return (sBgEffectsSub[slot].flags & EFFECT_IN_USE) == 0;
}

/* 0x021FC26C moves all effects of the main screen and their sprites, in tiles */
void BgEffect_SetOffset(s16 x, s16 y)
{
    gBgEffectOffsetX = x;
    gBgEffectOffsetY = y;
}

/* 0x021FC280 */
void BgEffect_UseOffset(void)
{
    gBgEffectOffsetOff = 0;
}

/* 0x021FC294 */
void BgEffect_IgnoreOffset(void)
{
    gBgEffectOffsetOff = 1;
}

/* Overlay 2, file 02250650: the background of the battle on the main screen: a back picture on background 3, a front picture on
 * background 2, and tiles of both that move. 16 functions 0x02250650-0x02251714. .data 0x0225551C-0x022555D8, .bss 0x0226003C. The record
 * tables and the file names stand in battle_background_files.c. Needs -str noreuse: the ROM holds the folder name ten times, once for
 * each use. */
#include "types.h"
#include "shared/battle.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"
#include "shared/save.h"

enum {
    BATTLE_BG_COUNT = 76,           /* battle maps */
    BATTLE_BG_ANIMS = 8,            /* animations of tiles for each picture */
    ANIM_FRAME_END = 0xFFFF,        /* time of the entry behind the last frame */
    ANIM_NO_FRAME = 0xFFFF,
    TILE_BYTES = 0x20,
    COLOR_WHITE = 0x7FFF,
    BACK_MAP_BYTES = 0x1000,        /* tile map of a background with 64 x 32 tiles */
    BATTLE_BG_ROWS = 32             /* rows of the pictures that are used */
};

/* A loaded screen: width and height, then the tile map */
enum {
    SCREEN_WIDTH_PLACE = 0,
    SCREEN_HEIGHT_PLACE = 1,
    SCREEN_MAP_PLACE = 6
};

/* Where the stylus moves the picture, on the main screen: outside of these edges */
enum {
    SCROLL_LEFT_EDGE = 120,
    SCROLL_RIGHT_EDGE = 136,
    SCROLL_UPPER_EDGE = 90,
    SCROLL_LOWER_EDGE = 102,
    SCROLL_BY_TOUCH = 2             /* pixels per frame */
};

/* places in a record of gBattleBgBackFiles and gBattleBgFrontFiles */
enum {
    BATTLE_BG_PALETTE = 0,
    BATTLE_BG_CHARS = 1,
    BATTLE_BG_SCREEN = 2
};

/* BattleBgTask.state */
enum {
    BATTLE_BG_START = 0,
    BATTLE_BG_RUN = 1
};

/* Palette or characters of a loaded file */
typedef struct BattleBgGraphic {
    u8 pad0[8];
    u32 size;       /* palette: bytes */
    void *data;
    s32 charsSize;  /* characters: bytes */
} BattleBgGraphic;
/* The state block of this file, one object for all functions. ..File = the loaded file, ..Data = what it unpacks to, and the plain names
   are the same pointers once more, for the functions after BattleBg_LoadFiles. A screen: width and height in tiles, the map from [6] on */
typedef struct BattleBgState {
    u16 animStart;       /* 0x00: half of it = animations that run already; counts up to 0x10 */
    u8 unused2[6];       /* read by nothing; [2] on may belong to a pointer */
    u16 *backScreen;
    u16 *frontScreen;
    BattleBgGraphic *frontPalette;
    BattleBgGraphic *frontChars;
    BattleBgGraphic *backChars;
    BattleBgGraphic *backPalette;
    s32 unusedTask;      /* always 0 */
    void *frontPaletteFile;
    void *frontCharsFile;
    void *frontScreenFile;
    BattleBgGraphic *frontPaletteData;
    void *frontCharsData;
    u16 *frontScreenData;
    void *backPaletteFile;
    void *backCharsFile;
    void *backScreenFile;
    BattleBgGraphic *backPaletteData;
    void *backCharsData;
    u16 *backScreenData;
} BattleBgState;
/* File of an animation: from firstTile on the picture shows the tiles start to end - 1 of the characters file, one frame after the other */
typedef struct TileAnimFile {
    struct {
        u16 x;
        u16 y;
    } columns[5];   /* places of the five columns of the enemies: battle_sprites.c reads them */
    u16 firstTile;
    u8 pad16[2];
    struct {
        u16 time;   /* 0x18: duration, ANIM_FRAME_END ends the list */
        u16 start;  /* 0x1A */
        u16 end;    /* 0x1C */
    } frames[1];
} TileAnimFile;
/* Entry of the two tables at 0218A90C and 0218A98C. A type of its own: battle_sprites.c uses the block differently */
typedef struct TileAnim {
    TileAnimFile *file;
    void *charsFile;
    struct {
        u8 pad0[0x14];
        u8 *data;
    } *chars;
    u16 time;     /* 0xC */
    u16 lastFrame;      /* 0xE */
} TileAnim;
extern TileAnim gBattleBgTileAnims2[8];     /* of the front picture */
extern TileAnim gBattleBgTileAnims1[8];     /* of the back picture */
/* What Video_QueueCopy takes; owner display.c */
typedef struct VramRequest {
    s32 flags;
    u8 *src;
    u8 *dst;
    s32 dstTile;
    s32 rowSize;
    Split32 size;
} VramRequest;
/* The task, once as its maker sees it and once as it sees itself */
typedef struct BattleBgTaskSetup {
    u8 pad0[0x10];
    void (*onEnd)(void);   /* 0x10 */
    u8 pad14[8];
    u16 state;          /* 0x1C */
} BattleBgTaskSetup;
typedef struct BattleBgTask {
    u8 pad0[0x1C];
    u16 state;   /* 0x1C */
} BattleBgTask;

void BattleBg_CreateTask(void);
void BattleBg_LoadFiles(s32 map);
void BattleBg_CopyToVideo(void);
void BattleBg_Free(void);
void BattleBg_Update(void);
void BattleBg_Task(void);
void BattleBg_ScrollByTouch(void);
u16 BattleBg_FindAnimFrame(TileAnimFile *file, u16 time);
void BattleBg_UpdateAnims(void);

/* one entry a battle map, 0 = none; defined in battle_background_files.c */
extern const BattleBgAnimFiles *gBattleBgFrontAnims[BATTLE_BG_COUNT];
extern const BattleBgAnimFiles *gBattleBgBackAnims[BATTLE_BG_COUNT];
extern char *const *gBattleBgFrontFiles[BATTLE_BG_COUNT];
extern char *const *gBattleBgBackFiles[BATTLE_BG_COUNT];

/* 0x02255540 sixteen times white, for the last palette of the backgrounds */
u16 gBattleBgWhitePalette[16] = {
    COLOR_WHITE, COLOR_WHITE, COLOR_WHITE, COLOR_WHITE, COLOR_WHITE, COLOR_WHITE, COLOR_WHITE, COLOR_WHITE,
    COLOR_WHITE, COLOR_WHITE, COLOR_WHITE, COLOR_WHITE, COLOR_WHITE, COLOR_WHITE, COLOR_WHITE, COLOR_WHITE,
};
/* 0x02255534 read by nothing. It is in the ROM right in front of this file's .data; it belongs to this file and not to link_battle_setup.c
 * in front: the .data of that file is sorted by size (-ipa file), so 12 bytes would stand there between the 8 and the 24, not behind the
 * 64. "ATACK!" is the ROM's spelling. */
char *gBattleBgUnusedTexts[3] = {"WAIT..", "ATACK!", "DAMAGE!"};
/* 0x0226003C */
BattleBgState gBattleBg;

/* 0x02250650 back to the upper left corner, pictures without a size, the stylus may move them */
void BattleBg_ResetScroll(void) {
    gBattleBgScroll.backX.w = 0;
    gBattleBgScroll.backY.w = 0;
    gBattleBgScroll.frontX.w = 0;
    gBattleBgScroll.frontY.w = 0;
    gBattleBgScroll.backWidth = 0;
    gBattleBgScroll.backHeight = 0;
    gBattleBgScroll.frontWidth = 0;
    gBattleBgScroll.frontHeight = 0;
    gBattleBgTouchScroll = 1;
}

/* 0x02250690 starts the task; it shows nothing before BattleBg_Show */
void BattleBg_Start(void) {
    BattleBg_ResetScroll();
    BattleBg_CreateTask();
    DebugText_StopAndClear();
    Screen_SetMode(0);
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
}

/* 0x0225072C loads the pictures of a battle map (0 to 75) and shows them with this scroll position, in pixels */
void BattleBg_Show(s32 map, s16 x, s16 y) {
    BattleBg_LoadFiles(map);
    gBattleBgScroll.backX.h.hi = x;
    gBattleBgScroll.backY.h.hi = y;
    gBattleBgScroll.frontY.h.hi = y;
    BattleBg_CopyToVideo();
}

/* 0x02250758 */
void BattleBg_CreateTask(void) {
    BattleBgTaskSetup *task = Task_Create(BattleBg_Task, 0x117);
    gBattleBgScroll.task = Task_GetId(task);
    task->onEnd = BattleBg_Free;
    task->state = BATTLE_BG_START;
}

/* 0x0225079C loads the files of both pictures and of their animations. The size of a screen is turned from pixels into tiles. Oddity of
   the original: the size of the front palette is worked out with the data of the back palette. */
void BattleBg_LoadFiles(s32 map) {
    char *const *backFiles;
    char *const *frontFiles;
    const BattleBgAnimFiles *backAnims;
    const BattleBgAnimFiles *frontAnims;
    s32 i;
    char path[24];

    Task_GetById(gBattleBgScroll.task);
    backFiles = gBattleBgBackFiles[map];
    frontFiles = gBattleBgFrontFiles[map];
    backAnims = gBattleBgBackAnims[map];
    frontAnims = gBattleBgFrontAnims[map];
    gBattleBg.backPaletteData = 0;
    gBattleBg.backCharsData = 0;
    gBattleBg.backScreenData = 0;
    gBattleBg.frontPaletteData = 0;
    gBattleBg.frontCharsData = 0;
    gBattleBg.frontScreenData = 0;
    gBattleBg.backPalette = 0;
    gBattleBg.backChars = 0;
    gBattleBg.backScreen = 0;
    gBattleBg.frontPalette = 0;
    gBattleBg.frontChars = 0;
    gBattleBg.frontScreen = 0;
    gBattleBg.animStart = 0;
    if (backFiles != NULL) {
        if (backFiles[BATTLE_BG_PALETTE] != 0) {
            String_Join(path, "/dat/btmap/", backFiles[BATTLE_BG_PALETTE]);
            File_LoadCompressedTemp(&gBattleBg.backPaletteFile, path);
            NNS_G2dGetUnpackedPaletteData(gBattleBg.backPaletteFile, &gBattleBg.backPaletteData);
            gBattleBg.backPaletteData->size = Palette_GetSize(gBattleBg.backPaletteFile, gBattleBg.backPaletteData);
            gBattleBg.backPalette = gBattleBg.backPaletteData;
        }
        if (backFiles[BATTLE_BG_CHARS] != 0) {
            String_Join(path, "/dat/btmap/", backFiles[BATTLE_BG_CHARS]);
            File_LoadCompressedTemp(&gBattleBg.backCharsFile, path);
            NNS_G2dGetUnpackedBGCharacterData(gBattleBg.backCharsFile, &gBattleBg.backCharsData);
            gBattleBg.backChars = gBattleBg.backCharsData;
        }
        if (backFiles[BATTLE_BG_SCREEN] != 0) {
            String_Join(path, "/dat/btmap/", backFiles[BATTLE_BG_SCREEN]);
            File_LoadCompressed(&gBattleBg.backScreenFile, path);
            NNS_G2dGetUnpackedScreenData(gBattleBg.backScreenFile, &gBattleBg.backScreenData);
            gBattleBg.backScreen = gBattleBg.backScreenData;
            gBattleBg.backScreen[SCREEN_WIDTH_PLACE] = gBattleBg.backScreen[SCREEN_WIDTH_PLACE] / 8u;
            gBattleBg.backScreen[SCREEN_HEIGHT_PLACE] = gBattleBg.backScreen[SCREEN_HEIGHT_PLACE] / 8u;
        }
    }
    if (backAnims != NULL) {
        for (i = 0; i < BATTLE_BG_ANIMS; i++) {
            gBattleBgTileAnims1[i].file = 0;
            gBattleBgTileAnims1[i].charsFile = 0;
            gBattleBgTileAnims1[i].chars = 0;
            gBattleBgTileAnims1[i].time = 0;
            gBattleBgTileAnims1[i].lastFrame = ANIM_NO_FRAME;
            if (backAnims[i].animFile != 0) {
                String_Join(path, "/dat/btmap/", backAnims[i].animFile);
                File_LoadCompressed(&gBattleBgTileAnims1[i].file, path);
            }
            if (backAnims[i].charsFile != 0) {
                String_Join(path, "/dat/btmap/", backAnims[i].charsFile);
                File_LoadCompressed(&gBattleBgTileAnims1[i].charsFile, path);
                NNS_G2dGetUnpackedBGCharacterData(gBattleBgTileAnims1[i].charsFile, &gBattleBgTileAnims1[i].chars);
            }
        }
    }
    if (frontFiles != NULL) {
        if (frontFiles[BATTLE_BG_PALETTE] != 0) {
            String_Join(path, "/dat/btmap/", frontFiles[BATTLE_BG_PALETTE]);
            File_LoadCompressedTemp(&gBattleBg.frontPaletteFile, path);
            NNS_G2dGetUnpackedPaletteData(gBattleBg.frontPaletteFile, &gBattleBg.frontPaletteData);
            gBattleBg.frontPaletteData->size = Palette_GetSize(gBattleBg.frontPaletteFile, gBattleBg.backPaletteData);
            gBattleBg.frontPalette = gBattleBg.frontPaletteData;
        }
        if (frontFiles[BATTLE_BG_CHARS] != 0) {
            String_Join(path, "/dat/btmap/", frontFiles[BATTLE_BG_CHARS]);
            File_LoadCompressedTemp(&gBattleBg.frontCharsFile, path);
            NNS_G2dGetUnpackedBGCharacterData(gBattleBg.frontCharsFile, &gBattleBg.frontCharsData);
            gBattleBg.frontChars = gBattleBg.frontCharsData;
        }
        if (frontFiles[BATTLE_BG_SCREEN] != 0) {
            String_Join(path, "/dat/btmap/", frontFiles[BATTLE_BG_SCREEN]);
            File_LoadCompressed(&gBattleBg.frontScreenFile, path);
            NNS_G2dGetUnpackedScreenData(gBattleBg.frontScreenFile, &gBattleBg.frontScreenData);
            gBattleBg.frontScreen = gBattleBg.frontScreenData;
            gBattleBg.frontScreen[SCREEN_WIDTH_PLACE] = gBattleBg.frontScreen[SCREEN_WIDTH_PLACE] / 8u;
            gBattleBg.frontScreen[SCREEN_HEIGHT_PLACE] = gBattleBg.frontScreen[SCREEN_HEIGHT_PLACE] / 8u;
        }
    }
    if (frontAnims != NULL) {
        for (i = 0; i < BATTLE_BG_ANIMS; i++) {
            gBattleBgTileAnims2[i].file = 0;
            gBattleBgTileAnims2[i].charsFile = 0;
            gBattleBgTileAnims2[i].chars = 0;
            gBattleBgTileAnims2[i].time = 0;
            gBattleBgTileAnims2[i].lastFrame = ANIM_NO_FRAME;
            if (frontAnims[i].animFile != 0) {
                String_Join(path, "/dat/btmap/", frontAnims[i].animFile);
                File_LoadCompressed(&gBattleBgTileAnims2[i].file, path);
            }
            if (frontAnims[i].charsFile != 0) {
                String_Join(path, "/dat/btmap/", frontAnims[i].charsFile);
                File_LoadCompressed(&gBattleBgTileAnims2[i].charsFile, path);
                NNS_G2dGetUnpackedBGCharacterData(gBattleBgTileAnims2[i].charsFile, &gBattleBgTileAnims2[i].chars);
            }
        }
    }
}

/* 0x02250BE0 copies characters, palettes and maps to the video memory and gives back the files that are no longer needed. The x of the
   front picture follows from that of the back picture: both reach their right edge at the same time. */
void BattleBg_CopyToVideo(void) {
    VramRequest request = {0, 0, 0, 0, 0, {0}};
    BattleBgGraphic *graphic;
    u16 *screen;
    s32 progress;           /* of the back picture, 0 to 1000 */

    graphic = gBattleBg.backChars;
    if (graphic != NULL) {
        Background_LoadChars(LAYER_MAIN_BG3, graphic, 0, graphic->charsSize);
        if (gBattleBg.backCharsFile != NULL) {
            Heap_FreeLater(gBattleBg.backCharsFile);
            gBattleBg.backCharsFile = NULL;
        }
    }
    graphic = gBattleBg.frontChars;
    if (graphic != NULL) {
        Background_LoadChars(LAYER_MAIN_BG2, graphic, 0, graphic->charsSize);
        if (gBattleBg.frontCharsFile != NULL) {
            Heap_FreeLater(gBattleBg.frontCharsFile);
            gBattleBg.frontCharsFile = NULL;
        }
    }
    graphic = gBattleBg.backPalette;
    if (graphic != NULL) {
        Palette_LoadMain(COLORS_BG, graphic->size / sizeof(u16), graphic->data);
        Palette_LoadMain(COLORS_BG + 15 * 16, 16, gBattleBgWhitePalette);
        if (gBattleBg.backPaletteFile != NULL) {
            Heap_FreeLater(gBattleBg.backPaletteFile);
            gBattleBg.backPaletteFile = NULL;
        }
    }
    graphic = gBattleBg.frontPalette;
    if (graphic != NULL) {
        Palette_LoadMain(COLORS_BG, graphic->size / sizeof(u16), graphic->data);
        if (gBattleBg.frontPaletteFile != NULL) {
            Heap_FreeLater(gBattleBg.frontPaletteFile);
            gBattleBg.frontPaletteFile = NULL;
        }
    }
    screen = gBattleBg.backScreen;
    if (screen != NULL) {
        gBattleBgScroll.backWidth = screen[SCREEN_WIDTH_PLACE];
        gBattleBgScroll.backHeight = screen[SCREEN_HEIGHT_PLACE];
        ScreenData_JoinBlocks(3, screen, 0, 0, gMapTilesMain[0], 0, 0, gBattleBgScroll.backWidth, gBattleBgScroll.backHeight);
        screen = gBattleBg.backScreen;
        gBattleBgScroll.backWidth = screen[SCREEN_WIDTH_PLACE];
        gBattleBgScroll.backHeight = BATTLE_BG_ROWS;
        Map_CopyVisibleTiles(screen + SCREEN_MAP_PLACE, gMapTilesMain[0], 0, 0, gBattleBgScroll.backWidth, gBattleBgScroll.backHeight);
        request.src = gMapTilesMain[0];
        request.dst = G2_GetBG3ScrPtr();
        request.size.h.lo = BACK_MAP_BYTES;
        Video_QueueCopy(&request);
    }
    screen = gBattleBg.frontScreen;
    if (screen != NULL) {
        gBattleBgScroll.frontWidth = screen[SCREEN_WIDTH_PLACE];
        gBattleBgScroll.frontHeight = screen[SCREEN_HEIGHT_PLACE];
        ScreenData_JoinBlocks(2, screen, 0, 0, gMapTilesMain[1], 0, 0, gBattleBgScroll.frontWidth, gBattleBgScroll.frontHeight);
        screen = gBattleBg.frontScreen;
        gBattleBgScroll.frontWidth = screen[SCREEN_WIDTH_PLACE];
        gBattleBgScroll.frontHeight = BATTLE_BG_ROWS;
        progress = gBattleBgScroll.backX.h.hi * 1000 / (gBattleBgScroll.backWidth * 8 - SCREEN_WIDTH);
        gBattleBgScroll.frontX.h.hi = (u32)(progress * (gBattleBgScroll.frontWidth * 8 - SCREEN_WIDTH)) / 1000;
        Map_CopyVisibleTiles(screen + SCREEN_MAP_PLACE, gMapTilesMain[1], 0, 0, gBattleBgScroll.frontWidth,
                             gBattleBgScroll.frontHeight);
        request.src = gMapTilesMain[1];
        request.dst = G2_GetBG2ScrPtr();
        request.size.h.lo = BACK_MAP_BYTES;
        Video_QueueCopy(&request);
    }
}

/* frees a block and clears its slot. The second test is in the ROM */
#define FREE_SLOT(slot) do { \
    void *block = (slot); \
    if (block != 0) { \
        if (block != 0) { \
            Heap_CountFree(); \
        } \
        NNS_FndFreeToExpHeap(gHeap, block); \
        (slot) = 0; \
    } \
} while (0)

/* 0x02250EDC at the end of the task: frees every file that BattleBg_LoadFiles has loaded */
void BattleBg_Free(void) {
    s32 i;

    Task_GetCurrent();
    FREE_SLOT(gBattleBg.backPaletteFile);
    FREE_SLOT(gBattleBg.backCharsFile);
    FREE_SLOT(gBattleBg.backScreenFile);
    FREE_SLOT(gBattleBg.frontPaletteFile);
    FREE_SLOT(gBattleBg.frontCharsFile);
    FREE_SLOT(gBattleBg.frontScreenFile);
    for (i = 0; i < BATTLE_BG_ANIMS; i++) {
        FREE_SLOT(gBattleBgTileAnims1[i].charsFile);
        FREE_SLOT(gBattleBgTileAnims1[i].file);
        FREE_SLOT(gBattleBgTileAnims2[i].charsFile);
        FREE_SLOT(gBattleBgTileAnims2[i].file);
    }
    BattleBg_ResetScroll();
}

/* 0x02251100 each frame: the animations, then the scroll positions, kept inside the pictures, and the visible part of both maps. The front
   picture has the y of the back one and an x in proportion to it (see BattleBg_CopyToVideo). */
void BattleBg_Update(void) {
    Task_GetById(gBattleBg.unusedTask);
    Task_GetCurrent();
    {
        /* a block of its own: the ROM clears the request only after these two calls */
        VramRequest request = {0, 0, 0, 0, 0, {0}};
        s32 progress;
        s16 *backX;
        s16 *backY;
        s16 *frontX;
        s16 *frontY;
        s16 x;
        s16 y;

        BattleBg_UpdateAnims();
        gBattleBgScroll.frontY.h.hi = gBattleBgScroll.backY.h.hi;
        progress = gBattleBgScroll.backX.h.hi * 1000 / (gBattleBgScroll.backWidth * 8 - SCREEN_WIDTH);
        gBattleBgScroll.frontX.h.hi = (u32)(progress * (gBattleBgScroll.frontWidth * 8 - SCREEN_WIDTH)) / 1000;
        backX = &gBattleBgScroll.backX.h.hi;
        backY = &gBattleBgScroll.backY.h.hi;
        frontX = &gBattleBgScroll.frontX.h.hi;
        frontY = &gBattleBgScroll.frontY.h.hi;
        if (*backX < 0) {
            *backX = 0;
        }
        if (*backY < 0) {
            *backY = 0;
        }
        if (*backX > gBattleBgScroll.backWidth * 8 - SCREEN_WIDTH) {
            *backX = gBattleBgScroll.backWidth * 8 - SCREEN_WIDTH;
        }
        if (*backY > gBattleBgScroll.backHeight * 8 - SCREEN_HEIGHT) {
            *backY = gBattleBgScroll.backHeight * 8 - SCREEN_HEIGHT;
        }
        if (*frontX < 0) {
            *frontX = 0;
        }
        if (*frontY < 0) {
            *frontY = 0;
        }
        if (*frontX > gBattleBgScroll.frontWidth * 8 - SCREEN_WIDTH) {
            *frontX = gBattleBgScroll.frontWidth * 8 - SCREEN_WIDTH;
        }
        if (*frontY > gBattleBgScroll.frontHeight * 8 - SCREEN_HEIGHT) {
            *frontY = gBattleBgScroll.frontHeight * 8 - SCREEN_HEIGHT;
        }
        if (gBattleBg.backScreen != NULL) {
            Map_CopyVisibleTiles(gBattleBg.backScreen + SCREEN_MAP_PLACE, gMapTilesMain[0], gBattleBgScroll.backX.h.hi >> 3,
                                 gBattleBgScroll.backY.h.hi >> 3, gBattleBgScroll.backWidth, gBattleBgScroll.backHeight);
            request.src = gMapTilesMain[0];
            request.dst = G2_GetBG3ScrPtr();
            request.size.h.lo = BACK_MAP_BYTES;
            Video_QueueCopy(&request);
        }
        if (gBattleBg.frontScreen != NULL) {
            Map_CopyVisibleTiles(gBattleBg.frontScreen + SCREEN_MAP_PLACE, gMapTilesMain[1], gBattleBgScroll.frontX.h.hi >> 3,
                                 gBattleBgScroll.frontY.h.hi >> 3, gBattleBgScroll.frontWidth, gBattleBgScroll.frontHeight);
            request.src = gMapTilesMain[1];
            request.dst = G2_GetBG2ScrPtr();
            request.size.h.lo = BACK_MAP_BYTES;
            Video_QueueCopy(&request);
        }
        x = gBattleBgScroll.backX.h.hi;
        y = gBattleBgScroll.backY.h.hi;
        Background_SetScrollMain(3, x & 7, y & 7);
        x = gBattleBgScroll.frontX.h.hi;
        y = gBattleBgScroll.frontY.h.hi;
        Background_SetScrollMain(2, x & 7, y & 7);
    }
}

/* 0x0225136C */
void BattleBg_Task(void) {
    BattleBgTask *task = Task_GetCurrent();
    switch (task->state) {
    case BATTLE_BG_START:
        task->state++;
        break;
    case BATTLE_BG_RUN:
        BattleBg_ScrollByTouch();
        break;
    }
    BattleBg_Update();
}

/* 0x022513A4 while the stylus is down the picture moves two pixels a frame to its side of the middle of the screen */
void BattleBg_ScrollByTouch(void) {
    u32 x;
    u32 y;

    if (gBattleBgTouchScroll == 0 || Touch_IsHeld() == 0) {
        return;
    }
    x = Touch_GetX();
    y = Touch_GetY();
    if (x < SCROLL_LEFT_EDGE) {
        gBattleBgScroll.backX.h.hi -= SCROLL_BY_TOUCH;
    } else if (x > SCROLL_RIGHT_EDGE) {
        gBattleBgScroll.backX.h.hi += SCROLL_BY_TOUCH;
    }
    if (y < SCROLL_UPPER_EDGE) {
        gBattleBgScroll.backY.h.hi -= SCROLL_BY_TOUCH;
    } else if (y > SCROLL_LOWER_EDGE) {
        gBattleBgScroll.backY.h.hi += SCROLL_BY_TOUCH;
    }
}

/* 0x02251444 */
void BattleBg_DisableTouch(void) {
    gBattleBgTouchScroll = 0;
}

/* 0x02251458 */
void BattleBg_EnableTouch(void) {
    gBattleBgTouchScroll = 1;
}

/* 0x0225146C number of the frame that is shown at this time, ANIM_NO_FRAME = the animation is over */
u16 BattleBg_FindAnimFrame(TileAnimFile *file, u16 time)
{
    u16 i;
    u16 sum;

    for (i = 0, sum = 0;; i++) {
        u16 frameTime = file->frames[i].time;

        if (frameTime == ANIM_FRAME_END) {
            return ANIM_NO_FRAME;
        }
        sum += frameTime;
        if (time <= sum) {
            return i;
        }
    }
}

/* 0x022514C4 copies the tiles of each animation that has come to a new frame; they start again at the end. Every second frame one more
   animation of each picture starts, until all eight run. */
void BattleBg_UpdateAnims(void) {
    VramRequest request = {0, 0, 0, 0, 0, {0}};
    s32 i;
    u8 *chars;
    u32 frame;
    TileAnimFile *backFile;
    TileAnimFile *frontFile;

    for (i = 0; i < gBattleBg.animStart >> 1; i++) {
        backFile = gBattleBgTileAnims1[i].file;
        if (backFile != NULL) {
            chars = gBattleBgTileAnims1[i].chars->data;
            frame = BattleBg_FindAnimFrame(backFile, gBattleBgTileAnims1[i].time);
            if (frame == ANIM_NO_FRAME) {
                frame = 0;
                gBattleBgTileAnims1[i].time = 0;
            }
            if (frame != gBattleBgTileAnims1[i].lastFrame) {
                request.src = chars + backFile->frames[frame].start * TILE_BYTES;
                request.dst = (u8 *)G2_GetBG3CharPtr() + backFile->firstTile * TILE_BYTES;
                request.size.h.lo = (backFile->frames[frame].end - backFile->frames[frame].start) * TILE_BYTES;
                Video_QueueCopy(&request);
                gBattleBgTileAnims1[i].lastFrame = frame;
            }
            gBattleBgTileAnims1[i].time++;
        }
    }
    for (i = 0; i < gBattleBg.animStart >> 1; i++) {
        frontFile = gBattleBgTileAnims2[i].file;
        if (frontFile != NULL) {
            chars = gBattleBgTileAnims2[i].chars->data;
            frame = BattleBg_FindAnimFrame(frontFile, gBattleBgTileAnims2[i].time);
            if (frame == ANIM_NO_FRAME) {
                frame = 0;
                gBattleBgTileAnims2[i].time = 0;
            }
            if (frame != gBattleBgTileAnims2[i].lastFrame) {
                request.src = chars + frontFile->frames[frame].start * TILE_BYTES;
                request.dst = (u8 *)G2_GetBG2CharPtr() + frontFile->firstTile * TILE_BYTES;
                request.size.h.lo = (frontFile->frames[frame].end - frontFile->frames[frame].start) * TILE_BYTES;
                Video_QueueCopy(&request);
                gBattleBgTileAnims2[i].lastFrame = frame;
            }
            gBattleBgTileAnims2[i].time++;
        }
    }
    if (gBattleBg.animStart < 2 * BATTLE_BG_ANIMS) {
        gBattleBg.animStart++;
    }
}

/* 0x022516C8 sets the scroll position, in pixels; BattleBg_Update keeps it inside the picture */
void BattleBg_SetScroll(s16 x, s16 y) {
    gBattleBgScroll.backX.h.hi = x;
    gBattleBgScroll.backY.h.hi = y;
}

/* 0x022516DC moves the picture by a distance in 1/65536 pixels. The parameters are structs passed by value (push {r0-r3}). */
void BattleBg_AddScroll(Split32 x, Split32 y) {
    gBattleBgScroll.backX.w += x.w;
    gBattleBgScroll.backY.w += y.w;
}

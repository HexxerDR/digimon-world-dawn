/* ov00 0x02200578-0x02203EE8: the maps of the main and the sub screen: load, scroll, palette animations, free.
 * .data 0x0220EE80, .bss 0x022172D4. Compiler flag: -str noreuse.
 * A map has two background layers from files, called A and B here: A is background 2, B background 3 of the hardware; background 1 is a
 * third one without a file. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/maps.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/sprites.h"

/* ---- constants ---- */

enum {
    NOTHING = 0xffff,                   /* end of gMapSpawns; no encounter table; no step effect; no palette effect */
    BIG_CHARS = 1024,                   /* MapLayer.charCount: the next layer begins 16 KB later */
    FULL_SPEED = 100,                   /* MapLayer.speedX, speedY: percent, the layer moves as fast as the view */
    LEAD_MAX_X = 30,                    /* how far the view runs ahead of the character, pixels */
    LEAD_MAX_Y = 15,
    MAX_COLOR_EFFECTS = 8,
    MAX_MAP_SPAWNS = 16,
    GROUND_KINDS = 16
};

/* The three files of a layer in gMapLayerAFiles and gMapLayerBFiles */
enum {
    LAYER_PALETTE = 0,
    LAYER_CHARS = 1,
    LAYER_SCREEN = 2
};

/* MapPalAnim.type */
enum {
    COLOR_EFFECT_CYCLE = 0,
    COLOR_EFFECT_SWING = 1
};

/* Where the backgrounds have their tile maps and their tiles, for the control registers. BG3 and BG1 have two places, by the size of the
 * layers in front of them */
enum {
    BG2_PLACE = BG_CONTROL_64X32 | (0 << BG_CONTROL_MAP) | (1 << BG_CONTROL_TILES),
    BG3_PLACE = BG_CONTROL_64X32 | (2 << BG_CONTROL_MAP) | (2 << BG_CONTROL_TILES),
    BG3_PLACE_LATER = BG_CONTROL_64X32 | (2 << BG_CONTROL_MAP) | (3 << BG_CONTROL_TILES),
    BG1_PLACE = BG_CONTROL_64X32 | (4 << BG_CONTROL_MAP) | (3 << BG_CONTROL_TILES),
    BG1_PLACE_LATER = BG_CONTROL_64X32 | (4 << BG_CONTROL_MAP) | (4 << BG_CONTROL_TILES),
    BG0_PLACE = BG_CONTROL_64X32 | (6 << BG_CONTROL_MAP) | (5 << BG_CONTROL_TILES)
};

/* The way of a layer with autoScroll in one frame, in 1/65536 pixels; v = MapLayer.speedX, speedY in percent */
#define PERCENT_TO_FX_X(v) ((((v) / 100) << 16) - ((((v) % 100) << 16) / 100))
#define PERCENT_TO_FX_Y(v) ((((v) / 100) << 16) + ((((v) % 100) << 16) / 100))

/* ---- types ---- */

/* A palette or character file: size in bytes, then the data */
typedef struct MapFile {
    u32 size;
    u8 data[1];
} MapFile;

/* A screen file: size in pixels (the loaders divide it by 8 = tiles), then the cells */
typedef struct MapScreen {
    u16 w;
    u16 h;
    u8 cells[1];
} MapScreen;

/* The files of a map's background layer (DWDS struct MapLayerFiles) */
typedef struct MapLayerFiles {
    MapFile *palette;
    MapFile *chars;
    MapScreen *screen;
} MapLayerFiles;

/* Request for Video_QueueCopy */
typedef struct VramRequest {
    s32 flags;
    void *src;              /* 0x04 */
    void *dst;              /* 0x08 */
    s32 dstTile;
    s32 rows;
    u16 size;               /* 0x14 */
    u16 pad16;
} VramRequest;

/* A task, only the field used here */
typedef struct Task {
    u8 pad0[0x10];
    void (*onEnd)(void);    /* 0x10: the task system calls it when the task ends */
} Task;

/* A map character, see characters.c (0x130 bytes): the one that the map follows */
typedef struct MapCharacter {
    Split32 x;
    Split32 y;
    u8 pad8[8];
    s32 velX;               /* 0x10: way of this frame */
    s32 velY;               /* 0x14 */
} MapCharacter;

/* ---- the functions of this file ---- */

void Map_ClearVideoMain(void);
void Map_ClearVideoSub(void);
void Map_ResetScrollMain(void);
void Map_ResetScrollSub(void);
void Map_StartTaskMain(void);
void Map_StartTaskSub(void);
void Map_LoadFilesMain(s32 map);
void Map_LoadFilesSub(s32 map);
void Map_CopyToVideoMain(void);
void Map_CopyToVideoSub(void);
void Map_FreeMain(void);
void Map_FreeSub(void);
void Map_UpdateScrollMain(void);
void Map_UpdateScrollSub(void);

/* ---- tables and variables ---- */

/* The map's file tables by map number; defined in map_files.c */
extern const u16 gMapStepEffects[265][16];      /* sprites of the sub screen's map, NOTHING */
extern char *const *gMapLayerAFiles[265];       /* first layer: palette, characters, screen */
extern char *const *gMapLayerBFiles[265];       /* second layer, the same */
extern char *gMapConfigFiles[265];              /* scroll settings (MapConfig) */

/* .data 0x0220EE80 to 0x0220EF28: the string literals of Map_LoadFilesMain and Map_LoadFilesSub */

/* .bss 0x022172D4. The ROM reaches all of them from the one literal 0x022172D4, sizes ascending: they have a start value. The definition
 * order gives the ROM's order in memory. */
/* 0x022172D4 the backdrop, stays 0: Map_EndMain loads it as colour 0 of the background palette */
u16 sMapBackdropMain = 0;
/* 0x022172DC how far the view runs ahead of the character, x */
s16 sMapLeadXMain = 0;
/* 0x022172DA as sMapBackdropMain */
u16 sMapBackdropSub = 0;
/* 0x022172D6 */
s16 sMapLeadYSub = 0;
/* 0x022172DE */
s16 sMapLeadXSub = 0;
/* 0x022172D8 the same, y; never below the character */
s16 sMapLeadYMain = 0;
/* 0x02217308 */
MapScreen *sMapScreenBSub = 0;
/* 0x0221730C */
MapFile *sMapPaletteBMain = 0;
/* 0x022172FC */
MapFile *sMapCharsBSub = 0;
/* 0x022172F8 */
MapFile *sMapPaletteBSub = 0;
/* 0x022172F4 */
MapScreen *sMapScreenASub = 0;
/* 0x022172E4 */
MapFile *sMapCharsASub = 0;
/* 0x022172EC */
MapFile *sMapPaletteASub = 0;
/* 0x022172F0 */
MapScreen *sMapScreenBMain = 0;
/* 0x02217304 */
MapFile *sMapCharsBMain = 0;
/* 0x02217310 */
void *sMapUnusedMain = 0;           /* no user found; the ROM has these 4 bytes here */
/* 0x022172E0 */
MapScreen *sMapScreenAMain = 0;
/* 0x022172E8 */
MapFile *sMapCharsAMain = 0;
/* 0x02217300 */
MapFile *sMapPaletteAMain = 0;
/* 0x02217320 the files as they were loaded; the pointers above are copies of these */
MapLayerFiles sMapFilesBSub = {0};
/* 0x02217314 */
MapLayerFiles sMapFilesASub = {0};
/* 0x0221732C */
MapLayerFiles sMapFilesBMain = {0};
/* 0x02217338 */
MapLayerFiles sMapFilesAMain = {0};

/* ---- functions ---- */

/* 0x02200578 clears the video memory and gives its banks back */
void Map_ClearVideoMain(void)
{
    MIi_CpuClearFast(0, (void *)HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    reg_G2_BLDCNT = 0;
}

/* 0x022005D0 */
void Map_ClearVideoSub(void)
{
    MIi_CpuClearFast(0, (void *)HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MIi_CpuClearFast(0, (void *)HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    reg_G2S_DB_BLDCNT = 0;
}

/* 0x0220062C there is no map */
void Map_ResetScrollMain(void)
{
    Module_SetReady(MODULE_MAP_MAIN);
    __clear(&gMapScrollMain, sizeof(gMapScrollMain));
    gMapScrollMain.encounterTable = NOTHING;
    gMapScrollMain.task = NO_TASK;
    sMapLeadXMain = 0;
    sMapLeadYMain = 0;
    memset(gMapPaletteEffectsMain, -1, sizeof(gMapPaletteEffectsMain));
}

/* 0x022006A8 */
void Map_ResetScrollSub(void)
{
    Module_SetReady(MODULE_MAP_SUB);
    __clear(&gMapScrollSub, sizeof(gMapScrollSub));
    gMapScrollSub.encounterTable = NOTHING;
    gMapScrollSub.task = NO_TASK;
    sMapLeadXSub = 0;
    sMapLeadYSub = 0;
    memset(gMapPaletteEffectsSub, -1, sizeof(gMapPaletteEffectsSub));
}

/* 0x02200724 the view does not run ahead of the character any more */
void Camera_ResetLeadMain(void)
{
    sMapLeadXMain = 0;
    sMapLeadYMain = 0;
}

/* 0x0220073C */
void Camera_ResetLeadSub(void)
{
    sMapLeadXSub = 0;
    sMapLeadYSub = 0;
}

/* 0x02200754 prepares the screen for maps and starts the task; Map_LoadMain comes after it */
void Map_StartMain(void)
{
    Map_ResetScrollMain();
    Map_StartTaskMain();
    Screen_SetMode(1);
    Background_SetScrollMain(0, 0, 0);
    Background_SetScrollMain(1, 0, 0);
    Background_SetScrollMain(2, 0, 0);
    Background_SetScrollMain(3, 0, 0);
}

/* 0x022007AC the same; the pen can drag this map */
void Map_StartSub(void)
{
    Map_ResetScrollSub();
    Map_StartTaskSub();
    Screen_SetMode(2);
    Background_SetScrollSub(0, 0, 0);
    Background_SetScrollSub(1, 0, 0);
    Background_SetScrollSub(2, 0, 0);
    Background_SetScrollSub(3, 0, 0);
    MapDrag_Start();
}

/* 0x02200808 loads a map with everything that belongs to it and puts the view at a place; its standing characters appear.
 * The size of the map is that of a layer which moves as fast as the view */
void Map_LoadMain(u16 map, s16 x, s16 y)
{
    MapConfig *config;
    MapScreen *screen;
    const MapSpawn *spawn;
    s32 i;

    Map_LoadFilesMain(map);
    Collision_LoadMain(map);
    Areas_LoadMain(map);
    config = gMapConfigMain;
    gMapScrollMain.map = map;
    if (config->layers[0].autoScroll == 0 && config->layers[0].speedX == FULL_SPEED && config->layers[0].speedY == FULL_SPEED
        && sMapScreenAMain != 0) {
        screen = sMapScreenAMain;
        gMapScrollMain.w = screen->w;
        gMapScrollMain.h = screen->h;
    } else if (config->layers[1].autoScroll == 0 && config->layers[1].speedX == FULL_SPEED
               && config->layers[1].speedY == FULL_SPEED && sMapScreenBMain != 0) {
        screen = sMapScreenBMain;
        gMapScrollMain.w = screen->w;
        gMapScrollMain.h = screen->h;
    }
    screen = sMapScreenAMain;
    if (screen != 0) {
        gMapScrollMain.layerW[0] = screen->w;
        gMapScrollMain.layerH[0] = screen->h;
    } else {
        gMapScrollMain.layerW[0] = 0;
        gMapScrollMain.layerH[0] = 0;
    }
    screen = sMapScreenBMain;
    if (screen != 0) {
        gMapScrollMain.layerW[1] = screen->w;
        gMapScrollMain.layerH[1] = screen->h;
    } else {
        gMapScrollMain.layerW[1] = 0;
        gMapScrollMain.layerH[1] = 0;
    }
    gMapScrollMain.x.w = 0;
    gMapScrollMain.y.w = 0;
    gMapScrollMain.x.h.hi = x;
    gMapScrollMain.y.h.hi = y;
    gMapScrollMain.layerX[0].w = 0;
    gMapScrollMain.layerY[0].w = 0;
    gMapScrollMain.layerX[0].h.hi = x;
    gMapScrollMain.layerY[0].h.hi = y;
    gMapScrollMain.layerX[1].w = 0;
    gMapScrollMain.layerY[1].w = 0;
    gMapScrollMain.layerX[1].h.hi = x;
    gMapScrollMain.layerY[1].h.hi = y;
    Map_CopyToVideoMain();
    spawn = gMapSpawns[map];
    for (i = 0; i < MAX_MAP_SPAWNS; i++, spawn++) {
        s32 slot;

        if (spawn->kind == NOTHING) {
            return;
        }
        slot = Character_CreateMain(spawn->kind, spawn->x, spawn->y, spawn->palette);
        Character_StartStandingMain(slot);
        Character_SetPose(Character_GetMain(slot), spawn->pose);
        Character_SetOrderMain(slot, spawn->order);
        Character_SetMapPriorityMain(slot, spawn->mapPriority);
    }
}

/* 0x022009DC the same; here the steps on some kinds of ground have effects */
void Map_LoadSub(u16 map, s16 x, s16 y)
{
    MapConfig *config;
    MapScreen *screen;
    const MapSpawn *spawn;
    s32 i;
    const u16 *effects;

    Map_LoadFilesSub(map);
    Collision_LoadSub(map);
    Areas_LoadSub(map);
    config = gMapConfigSub;
    gMapScrollSub.map = map;
    if (config->layers[0].autoScroll == 0 && config->layers[0].speedX == FULL_SPEED && config->layers[0].speedY == FULL_SPEED
        && sMapScreenASub != 0) {
        screen = sMapScreenASub;
        gMapScrollSub.w = screen->w;
        gMapScrollSub.h = screen->h;
    } else if (config->layers[1].autoScroll == 0 && config->layers[1].speedX == FULL_SPEED
               && config->layers[1].speedY == FULL_SPEED && sMapScreenBSub != 0) {
        screen = sMapScreenBSub;
        gMapScrollSub.w = screen->w;
        gMapScrollSub.h = screen->h;
    }
    screen = sMapScreenASub;
    if (screen != 0) {
        gMapScrollSub.layerW[0] = screen->w;
        gMapScrollSub.layerH[0] = screen->h;
    } else {
        gMapScrollSub.layerW[0] = 0;
        gMapScrollSub.layerH[0] = 0;
    }
    screen = sMapScreenBSub;
    if (screen != 0) {
        gMapScrollSub.layerW[1] = screen->w;
        gMapScrollSub.layerH[1] = screen->h;
    } else {
        gMapScrollSub.layerW[1] = 0;
        gMapScrollSub.layerH[1] = 0;
    }
    gMapScrollSub.x.w = 0;
    gMapScrollSub.y.w = 0;
    gMapScrollSub.x.h.hi = x;
    gMapScrollSub.y.h.hi = y;
    gMapScrollSub.layerX[0].w = 0;
    gMapScrollSub.layerY[0].w = 0;
    gMapScrollSub.layerX[0].h.hi = x;
    gMapScrollSub.layerY[0].h.hi = y;
    gMapScrollSub.layerX[1].w = 0;
    gMapScrollSub.layerY[1].w = 0;
    gMapScrollSub.layerX[1].h.hi = x;
    gMapScrollSub.layerY[1].h.hi = y;
    Map_CopyToVideoSub();
    effects = gMapStepEffects[map];
    for (i = 0; i < GROUND_KINDS; i++) {
        if (effects[i] != NOTHING) {
            Map_SetStepEffectSub(i, effects[i]);
        }
    }
    spawn = gMapSpawns[map];
    for (i = 0; i < MAX_MAP_SPAWNS; i++, spawn++) {
        s32 slot;

        if (spawn->kind == NOTHING) {
            return;
        }
        slot = Character_CreateSub(spawn->kind, spawn->x, spawn->y, spawn->palette);
        Character_StartStandingSub(slot);
        Character_SetPose(Character_GetSub(slot), spawn->pose);
        Character_SetOrderSub(slot, spawn->order);
        Character_SetMapPrioritySub(slot, spawn->mapPriority);
    }
}

/* 0x02200BEC starts the task that scrolls the map; at its end Map_FreeMain frees the map */
void Map_StartTaskMain(void)
{
    Task *task = Task_Create(Map_TaskMain, 279);

    gMapScrollMain.task = Task_GetId(task);
    task->onEnd = Map_FreeMain;
}

/* 0x02200C28 */
void Map_StartTaskSub(void)
{
    Task *task = Task_Create(Map_TaskSub, 279);

    gMapScrollSub.task = Task_GetId(task);
    task->onEnd = Map_FreeSub;
}

/* 0x02200C64 */
void Map_EndTaskMain(void)
{
    if (gMapScrollMain.task != NO_TASK) {
        Task_EndById(gMapScrollMain.task);
        gMapScrollMain.task = NO_TASK;
    }
}

/* 0x02200C94 */
void Map_EndTaskSub(void)
{
    if (gMapScrollSub.task != NO_TASK) {
        MapDrag_End();
        Task_EndById(gMapScrollSub.task);
        gMapScrollSub.task = NO_TASK;
    }
}

/* 0x02200CD0 loads the main screen's map: scroll settings, blending, background control and the two layers' files. */
void Map_LoadFilesMain(s32 map)
{
    char path[64];
    char *const *filesA = gMapLayerAFiles[map];
    char *const *filesB = gMapLayerBFiles[map];
    s32 plane1;
    s32 plane2;

    sMapFilesAMain.palette = 0;
    sMapFilesAMain.chars = 0;
    sMapFilesAMain.screen = 0;
    sMapFilesBMain.palette = 0;
    sMapFilesBMain.chars = 0;
    sMapFilesBMain.screen = 0;
    sMapPaletteAMain = 0;
    sMapCharsAMain = 0;
    sMapScreenAMain = 0;
    sMapPaletteBMain = 0;
    sMapCharsBMain = 0;
    sMapScreenBMain = 0;
    gMapConfigMain = 0;
    String_Join(path, "/dat/map/", gMapConfigFiles[map]);
    File_LoadCompressed(&gMapConfigMain, path);

    if (gMapConfigMain->layers[0].blend != 0 || gMapConfigMain->layers[1].blend != 0 || gMapConfigMain->layers[2].blend != 0) {
        plane2 = GX_BLEND_PLANEMASK_BD;
        if (gMapConfigMain->layers[0].blend == 0) {
            plane1 = 0;
            plane2 |= GX_BLEND_PLANEMASK_BG2;
            if (gMapConfigMain->layers[1].blend == 0) {
                plane2 |= GX_BLEND_PLANEMASK_BG3;
                if (gMapConfigMain->layers[2].blend == 0) {
                    plane2 |= GX_BLEND_PLANEMASK_BG1;
                } else {
                    plane1 = GX_BLEND_PLANEMASK_BG1;
                    if (gMapConfigMain->characterPriority >= 2) {
                        plane2 |= GX_BLEND_PLANEMASK_OBJ;
                    }
                }
            } else {
                plane1 = GX_BLEND_PLANEMASK_BG3;
                if (gMapConfigMain->characterPriority >= 3) {
                    plane2 |= GX_BLEND_PLANEMASK_OBJ;
                }
            }
        } else {
            plane1 = GX_BLEND_PLANEMASK_BG2;
        }
        G2x_SetBlendAlpha_(REG_BLDCNT_ADDR, plane1, plane2, gMapConfigMain->eva, gMapConfigMain->evb);
    } else {
        reg_G2_BLDCNT = 0;
    }

    if (gMapConfigMain->layers[0].charCount == BIG_CHARS) {
        reg_G2_BG2CNT = (reg_G2_BG2CNT & BG_CONTROL_KEEP) | BG2_PLACE;
        reg_G2_BG3CNT = (reg_G2_BG3CNT & BG_CONTROL_KEEP) | BG3_PLACE_LATER;
        reg_G2_BG1CNT = (reg_G2_BG1CNT & BG_CONTROL_KEEP) | BG1_PLACE_LATER;
        reg_G2_BG0CNT = (reg_G2_BG0CNT & BG_CONTROL_KEEP) | BG0_PLACE;
    } else if (gMapConfigMain->layers[1].charCount == BIG_CHARS) {
        reg_G2_BG2CNT = (reg_G2_BG2CNT & BG_CONTROL_KEEP) | BG2_PLACE;
        reg_G2_BG3CNT = (reg_G2_BG3CNT & BG_CONTROL_KEEP) | BG3_PLACE;
        reg_G2_BG1CNT = (reg_G2_BG1CNT & BG_CONTROL_KEEP) | BG1_PLACE_LATER;
        reg_G2_BG0CNT = (reg_G2_BG0CNT & BG_CONTROL_KEEP) | BG0_PLACE;
    } else if (gMapConfigMain->layers[2].charCount == BIG_CHARS) {
        reg_G2_BG2CNT = (reg_G2_BG2CNT & BG_CONTROL_KEEP) | BG2_PLACE;
        reg_G2_BG3CNT = (reg_G2_BG3CNT & BG_CONTROL_KEEP) | BG3_PLACE;
        reg_G2_BG1CNT = (reg_G2_BG1CNT & BG_CONTROL_KEEP) | BG1_PLACE;
        reg_G2_BG0CNT = (reg_G2_BG0CNT & BG_CONTROL_KEEP) | BG0_PLACE;
    }

    if (filesA != 0) {
        if (filesA[LAYER_PALETTE] != 0) {
            String_Join(path, "/dat/map/", filesA[LAYER_PALETTE]);
            File_LoadCompressedTemp(&sMapFilesAMain.palette, path);
            sMapPaletteAMain = sMapFilesAMain.palette;
        }
        if (filesA[LAYER_CHARS] != 0) {
            String_Join(path, "/dat/map/", filesA[LAYER_CHARS]);
            File_LoadCompressedTemp(&sMapFilesAMain.chars, path);
            sMapCharsAMain = sMapFilesAMain.chars;
        }
        if (filesA[LAYER_SCREEN] != 0) {
            String_Join(path, "/dat/map/", filesA[LAYER_SCREEN]);
            File_LoadCompressed(&sMapFilesAMain.screen, path);
            sMapScreenAMain = sMapFilesAMain.screen;
            sMapScreenAMain->w = sMapScreenAMain->w / 8u;
            sMapScreenAMain->h = sMapScreenAMain->h / 8u;
        }
    }
    if (filesB != 0) {
        if (filesB[LAYER_PALETTE] != 0) {
            String_Join(path, "/dat/map/", filesB[LAYER_PALETTE]);
            File_LoadCompressedTemp(&sMapFilesBMain.palette, path);
            sMapPaletteBMain = sMapFilesBMain.palette;
        }
        if (filesB[LAYER_CHARS] != 0) {
            String_Join(path, "/dat/map/", filesB[LAYER_CHARS]);
            File_LoadCompressedTemp(&sMapFilesBMain.chars, path);
            sMapCharsBMain = sMapFilesBMain.chars;
        }
        if (filesB[LAYER_SCREEN] != 0) {
            String_Join(path, "/dat/map/", filesB[LAYER_SCREEN]);
            File_LoadCompressed(&sMapFilesBMain.screen, path);
            sMapScreenBMain = sMapFilesBMain.screen;
            sMapScreenBMain->w = sMapScreenBMain->w / 8u;
            sMapScreenBMain->h = sMapScreenBMain->h / 8u;
        }
    }
}

/* 0x0220112C the same for the sub screen */
void Map_LoadFilesSub(s32 map)
{
    char path[64];
    char *const *filesA = gMapLayerAFiles[map];
    char *const *filesB = gMapLayerBFiles[map];
    s32 plane1;
    s32 plane2;

    sMapFilesASub.palette = 0;
    sMapFilesASub.chars = 0;
    sMapFilesASub.screen = 0;
    sMapFilesBSub.palette = 0;
    sMapFilesBSub.chars = 0;
    sMapFilesBSub.screen = 0;
    sMapPaletteASub = 0;
    sMapCharsASub = 0;
    sMapScreenASub = 0;
    sMapPaletteBSub = 0;
    sMapCharsBSub = 0;
    sMapScreenBSub = 0;
    gMapConfigSub = 0;
    String_Join(path, "/dat/map/", gMapConfigFiles[map]);
    File_LoadCompressed(&gMapConfigSub, path);

    if (gMapConfigSub->layers[0].blend != 0 || gMapConfigSub->layers[1].blend != 0 || gMapConfigSub->layers[2].blend != 0) {
        plane2 = GX_BLEND_PLANEMASK_BD;
        if (gMapConfigSub->layers[0].blend == 0) {
            plane1 = 0;
            plane2 |= GX_BLEND_PLANEMASK_BG2;
            if (gMapConfigSub->layers[1].blend == 0) {
                plane2 |= GX_BLEND_PLANEMASK_BG3;
                if (gMapConfigSub->layers[2].blend == 0) {
                    plane2 |= GX_BLEND_PLANEMASK_BG1;
                } else {
                    plane1 = GX_BLEND_PLANEMASK_BG1;
                    if (gMapConfigSub->characterPriority >= 2) {
                        plane2 |= GX_BLEND_PLANEMASK_OBJ;
                    }
                }
            } else {
                plane1 = GX_BLEND_PLANEMASK_BG3;
                if (gMapConfigSub->characterPriority >= 3) {
                    plane2 |= GX_BLEND_PLANEMASK_OBJ;
                }
            }
        } else {
            plane1 = GX_BLEND_PLANEMASK_BG2;
        }
        G2x_SetBlendAlpha_(REG_DB_BLDCNT_ADDR, plane1, plane2, gMapConfigSub->eva, gMapConfigSub->evb);
    } else {
        reg_G2S_DB_BLDCNT = 0;
    }

    if (gMapConfigSub->layers[0].charCount == BIG_CHARS) {
        reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & BG_CONTROL_KEEP) | BG2_PLACE;
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & BG_CONTROL_KEEP) | BG3_PLACE_LATER;
        reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & BG_CONTROL_KEEP) | BG1_PLACE_LATER;
        reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & BG_CONTROL_KEEP) | BG0_PLACE;
    } else if (gMapConfigSub->layers[1].charCount == BIG_CHARS) {
        reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & BG_CONTROL_KEEP) | BG2_PLACE;
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & BG_CONTROL_KEEP) | BG3_PLACE;
        reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & BG_CONTROL_KEEP) | BG1_PLACE_LATER;
        reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & BG_CONTROL_KEEP) | BG0_PLACE;
    } else if (gMapConfigSub->layers[2].charCount == BIG_CHARS) {
        reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & BG_CONTROL_KEEP) | BG2_PLACE;
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & BG_CONTROL_KEEP) | BG3_PLACE;
        reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & BG_CONTROL_KEEP) | BG1_PLACE;
        reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & BG_CONTROL_KEEP) | BG0_PLACE;
    }

    if (filesA != 0) {
        if (filesA[LAYER_PALETTE] != 0) {
            String_Join(path, "/dat/map/", filesA[LAYER_PALETTE]);
            File_LoadCompressedTemp(&sMapFilesASub.palette, path);
            sMapPaletteASub = sMapFilesASub.palette;
        }
        if (filesA[LAYER_CHARS] != 0) {
            String_Join(path, "/dat/map/", filesA[LAYER_CHARS]);
            File_LoadCompressedTemp(&sMapFilesASub.chars, path);
            sMapCharsASub = sMapFilesASub.chars;
        }
        if (filesA[LAYER_SCREEN] != 0) {
            String_Join(path, "/dat/map/", filesA[LAYER_SCREEN]);
            File_LoadCompressed(&sMapFilesASub.screen, path);
            sMapScreenASub = sMapFilesASub.screen;
            sMapScreenASub->w = sMapScreenASub->w / 8u;
            sMapScreenASub->h = sMapScreenASub->h / 8u;
        }
    }
    if (filesB != 0) {
        if (filesB[LAYER_PALETTE] != 0) {
            String_Join(path, "/dat/map/", filesB[LAYER_PALETTE]);
            File_LoadCompressedTemp(&sMapFilesBSub.palette, path);
            sMapPaletteBSub = sMapFilesBSub.palette;
        }
        if (filesB[LAYER_CHARS] != 0) {
            String_Join(path, "/dat/map/", filesB[LAYER_CHARS]);
            File_LoadCompressedTemp(&sMapFilesBSub.chars, path);
            sMapCharsBSub = sMapFilesBSub.chars;
        }
        if (filesB[LAYER_SCREEN] != 0) {
            String_Join(path, "/dat/map/", filesB[LAYER_SCREEN]);
            File_LoadCompressed(&sMapFilesBSub.screen, path);
            sMapScreenBSub = sMapFilesBSub.screen;
            sMapScreenBSub->w = sMapScreenBSub->w / 8u;
            sMapScreenBSub->h = sMapScreenBSub->h / 8u;
        }
    }
}

/* 0x02201588 copies characters, colours and the first picture of both layers into the video memory; the files of characters and
 * colours are not needed after that */
void Map_CopyToVideoMain(void)
{
    VramRequest request = {0, 0, 0, 0, 0, 0, 0};

    if (sMapCharsAMain != 0) {
        request.src = sMapCharsAMain->data;
        request.dst = G2_GetBG2CharPtr();
        request.size = sMapCharsAMain->size;
        Video_QueueCopy(&request);
    }
    if (sMapCharsBMain != 0) {
        request.src = sMapCharsBMain->data;
        request.dst = G2_GetBG3CharPtr();
        request.size = sMapCharsBMain->size;
        Video_QueueCopy(&request);
    }
    if (sMapPaletteAMain != 0) {
        Palette_LoadMain(0, sMapPaletteAMain->size / 2, sMapPaletteAMain->data);
    }
    if (sMapPaletteBMain != 0) {
        Palette_LoadMain(0, sMapPaletteBMain->size / 2, sMapPaletteBMain->data);
    }
    if (sMapScreenAMain != 0) {
        Map_CopyVisibleTiles(sMapScreenAMain->cells, gMapTilesMain[0], 0, 0, gMapScrollMain.layerW[0], gMapScrollMain.layerH[0]);
        request.src = gMapTilesMain[0];
        request.dst = G2_GetBG2ScrPtr();
        request.size = sizeof(gMapTilesMain[0]);
        Video_QueueCopy(&request);
    }
    if (sMapScreenBMain != 0) {
        Map_CopyVisibleTiles(sMapScreenBMain->cells, gMapTilesMain[1], 0, 0, gMapScrollMain.layerW[1], gMapScrollMain.layerH[1]);
        request.src = gMapTilesMain[1];
        request.dst = G2_GetBG3ScrPtr();
        request.size = sizeof(gMapTilesMain[0]);
        Video_QueueCopy(&request);
    }
    if (sMapFilesAMain.palette != 0) {
        Heap_FreeLater(sMapFilesAMain.palette);
        sMapFilesAMain.palette = 0;
    }
    if (sMapFilesAMain.chars != 0) {
        Heap_FreeLater(sMapFilesAMain.chars);
        sMapFilesAMain.chars = 0;
    }
    if (sMapFilesBMain.palette != 0) {
        Heap_FreeLater(sMapFilesBMain.palette);
        sMapFilesBMain.palette = 0;
    }
    if (sMapFilesBMain.chars != 0) {
        Heap_FreeLater(sMapFilesBMain.chars);
        sMapFilesBMain.chars = 0;
    }
}

/* 0x022017B4 */
void Map_CopyToVideoSub(void)
{
    VramRequest request = {0, 0, 0, 0, 0, 0, 0};

    if (sMapCharsASub != 0) {
        request.src = sMapCharsASub->data;
        request.dst = G2S_GetBG2CharPtr();
        request.size = sMapCharsASub->size;
        Video_QueueCopy(&request);
    }
    if (sMapCharsBSub != 0) {
        request.src = sMapCharsBSub->data;
        request.dst = G2S_GetBG3CharPtr();
        request.size = sMapCharsBSub->size;
        Video_QueueCopy(&request);
    }
    if (sMapPaletteASub != 0) {
        Palette_LoadSub(0, sMapPaletteASub->size / 2, sMapPaletteASub->data);
    }
    if (sMapPaletteBSub != 0) {
        Palette_LoadSub(0, sMapPaletteBSub->size / 2, sMapPaletteBSub->data);
    }
    if (sMapScreenASub != 0) {
        Map_CopyVisibleTiles(sMapScreenASub->cells, gMapTilesSub[0], 0, 0, gMapScrollSub.layerW[0], gMapScrollSub.layerH[0]);
        request.src = gMapTilesSub[0];
        request.dst = G2S_GetBG2ScrPtr();
        request.size = sizeof(gMapTilesMain[0]);
        Video_QueueCopy(&request);
    }
    if (sMapScreenBSub != 0) {
        Map_CopyVisibleTiles(sMapScreenBSub->cells, gMapTilesSub[1], 0, 0, gMapScrollSub.layerW[1], gMapScrollSub.layerH[1]);
        request.src = gMapTilesSub[1];
        request.dst = G2S_GetBG3ScrPtr();
        request.size = sizeof(gMapTilesMain[0]);
        Video_QueueCopy(&request);
    }
    if (sMapFilesASub.palette != 0) {
        Heap_FreeLater(sMapFilesASub.palette);
        sMapFilesASub.palette = 0;
    }
    if (sMapFilesASub.chars != 0) {
        Heap_FreeLater(sMapFilesASub.chars);
        sMapFilesASub.chars = 0;
    }
    if (sMapFilesBSub.palette != 0) {
        Heap_FreeLater(sMapFilesBSub.palette);
        sMapFilesBSub.palette = 0;
    }
    if (sMapFilesBSub.chars != 0) {
        Heap_FreeLater(sMapFilesBSub.chars);
        sMapFilesBSub.chars = 0;
    }
}

/* 0x022019E0 the end of the task: frees the map and all that lives on it */
void Map_FreeMain(void)
{
    Map_StopColorsMain();
    if (sMapFilesAMain.screen != 0) {
        HeapFree(sMapFilesAMain.screen);
        sMapFilesAMain.screen = 0;
    }
    if (sMapFilesBMain.screen != 0) {
        HeapFree(sMapFilesBMain.screen);
        sMapFilesBMain.screen = 0;
    }
    if (gMapConfigMain != 0) {
        HeapFree(gMapConfigMain);
        gMapConfigMain = 0;
    }
    reg_G2_BLDCNT = 0;
    Collision_FreeMain();
    Areas_FreeMain();
    Character_RemoveAllMain();
    MapSprite_DeleteAllMain();
    Sprite_DeleteAllMain();
    Map_ClearVideoMain();
    Map_ResetScrollMain();
}

/* 0x02201AC0 */
void Map_FreeSub(void)
{
    Map_StopColorsSub();
    if (sMapFilesASub.screen != 0) {
        HeapFree(sMapFilesASub.screen);
        sMapFilesASub.screen = 0;
    }
    if (sMapFilesBSub.screen != 0) {
        HeapFree(sMapFilesBSub.screen);
        sMapFilesBSub.screen = 0;
    }
    if (gMapConfigSub != 0) {
        HeapFree(gMapConfigSub);
        gMapConfigSub = 0;
    }
    reg_G2S_DB_BLDCNT = 0;
    Collision_FreeSub();
    Areas_FreeSub();
    Character_RemoveAllSub();
    MapSprite_DeleteAllSub();
    Sprite_DeleteAllSub();
    Map_ClearVideoSub();
    Map_ResetScrollSub();
}

/* 0x02201BA0 moves the view by one frame. With a character that has the camera the view is around it and runs ahead of it when it walks,
 * else it stands at baseX, baseY; remainX, remainY is the rest of a way that Map_ScrollToMain has begun. Layers with autoScroll move by
 * themselves. The arms "no direction: nothing remains" of the sub screen are missing here in the first half: the ROM has none */
void Map_UpdateScrollMain(void)
{
    MapCharacter *character = Character_FindByFlagsMain(CHARACTER_HAS_CAMERA);

    if (character != 0) {
        gMapScrollMain.remainX.w -= gMapScrollMain.stepX;
        gMapScrollMain.remainY.w -= gMapScrollMain.stepY;
        if (gMapScrollMain.dirX < 0) {
            if (gMapScrollMain.remainX.w <= 0) {
                gMapScrollMain.remainX.w = 0;
                gMapScrollMain.stepX = 0;
            }
        } else if (gMapScrollMain.dirX > 0) {
            if (gMapScrollMain.remainX.w >= 0) {
                gMapScrollMain.remainX.w = 0;
                gMapScrollMain.stepX = 0;
            }
        }
        if (gMapScrollMain.dirY < 0) {
            if (gMapScrollMain.remainY.w <= 0) {
                gMapScrollMain.remainY.w = 0;
                gMapScrollMain.stepY = 0;
            }
        } else if (gMapScrollMain.dirY > 0) {
            if (gMapScrollMain.remainY.w >= 0) {
                gMapScrollMain.remainY.w = 0;
                gMapScrollMain.stepY = 0;
            }
        }

        gMapScrollMain.x.h.hi = sMapLeadXMain + (character->x.h.hi - SCREEN_WIDTH / 2 - gMapScrollMain.remainX.h.hi);
        gMapScrollMain.y.h.hi = sMapLeadYMain + (character->y.h.hi - SCREEN_HEIGHT / 2 - gMapScrollMain.remainY.h.hi);
        if (gMapConfigMain->layers[0].autoScroll == 0) {
            gMapScrollMain.layerX[0].h.hi = sMapLeadXMain + (character->x.h.hi - SCREEN_WIDTH / 2 - gMapScrollMain.remainX.h.hi);
            gMapScrollMain.layerY[0].h.hi = sMapLeadYMain + (character->y.h.hi - SCREEN_HEIGHT / 2 - gMapScrollMain.remainY.h.hi);
        } else {
            s32 speedX = gMapConfigMain->layers[0].speedX;
            s32 speedY = gMapConfigMain->layers[0].speedY;

            gMapScrollMain.layerX[0].w += PERCENT_TO_FX_X(speedX);
            gMapScrollMain.layerY[0].w += PERCENT_TO_FX_Y(speedY);
        }
        if (gMapConfigMain->layers[1].autoScroll == 0) {
            gMapScrollMain.layerX[1].h.hi = sMapLeadXMain + (character->x.h.hi - SCREEN_WIDTH / 2 - gMapScrollMain.remainX.h.hi);
            gMapScrollMain.layerY[1].h.hi = sMapLeadYMain + (character->y.h.hi - SCREEN_HEIGHT / 2 - gMapScrollMain.remainY.h.hi);
        } else {
            s32 speedX = gMapConfigMain->layers[1].speedX;
            s32 speedY = gMapConfigMain->layers[1].speedY;

            gMapScrollMain.layerX[1].w += PERCENT_TO_FX_X(speedX);
            gMapScrollMain.layerY[1].w += PERCENT_TO_FX_Y(speedY);
        }
        if (gMapConfigMain->layers[2].autoScroll == 0) {
            gMapScrollMain.layerX[2].h.hi = sMapLeadXMain + (character->x.h.hi - SCREEN_WIDTH / 2 - gMapScrollMain.remainX.h.hi);
            gMapScrollMain.layerY[2].h.hi = sMapLeadYMain + (character->y.h.hi - SCREEN_HEIGHT / 2 - gMapScrollMain.remainY.h.hi);
        } else {
            s32 speedX = gMapConfigMain->layers[2].speedX;
            s32 speedY = gMapConfigMain->layers[2].speedY;

            gMapScrollMain.layerX[2].w += PERCENT_TO_FX_X(speedX);
            gMapScrollMain.layerY[2].w += PERCENT_TO_FX_Y(speedY);
        }

        if (character->velX > 0) {
            sMapLeadXMain++;
        } else if (character->velX < 0) {
            sMapLeadXMain--;
        }
        if (character->velY > 0) {
            sMapLeadYMain++;
        } else if (character->velY < 0) {
            sMapLeadYMain--;
        }
        if (sMapLeadXMain >= LEAD_MAX_X) {
            sMapLeadXMain = LEAD_MAX_X;
        } else if (sMapLeadXMain <= -LEAD_MAX_X) {
            sMapLeadXMain = -LEAD_MAX_X;
        }
        if (sMapLeadYMain >= 0) {
            sMapLeadYMain = 0;
        } else if (sMapLeadYMain <= -LEAD_MAX_Y) {
            sMapLeadYMain = -LEAD_MAX_Y;
        }
        gMapScrollMain.baseX.w = 0;
        gMapScrollMain.baseY.w = 0;
        gMapScrollMain.baseX.h.hi = gMapScrollMain.x.h.hi;
        gMapScrollMain.baseY.h.hi = gMapScrollMain.y.h.hi;
    } else {
        gMapScrollMain.remainX.w -= gMapScrollMain.stepX;
        gMapScrollMain.remainY.w -= gMapScrollMain.stepY;
        if (gMapScrollMain.dirX < 0) {
            if (gMapScrollMain.remainX.w <= 0) {
                gMapScrollMain.remainX.w = 0;
                gMapScrollMain.stepX = 0;
            }
        } else if (gMapScrollMain.dirX > 0) {
            if (gMapScrollMain.remainX.w >= 0) {
                gMapScrollMain.remainX.w = 0;
                gMapScrollMain.stepX = 0;
            }
        } else {
            gMapScrollMain.remainX.w = 0;
            gMapScrollMain.stepX = 0;
        }
        if (gMapScrollMain.dirY < 0) {
            if (gMapScrollMain.remainY.w <= 0) {
                gMapScrollMain.remainY.w = 0;
                gMapScrollMain.stepY = 0;
            }
        } else if (gMapScrollMain.dirY > 0) {
            if (gMapScrollMain.remainY.w >= 0) {
                gMapScrollMain.remainY.w = 0;
                gMapScrollMain.stepY = 0;
            }
        } else {
            gMapScrollMain.remainY.w = 0;
            gMapScrollMain.stepY = 0;
        }

        gMapScrollMain.x.h.hi = gMapScrollMain.baseX.h.hi - gMapScrollMain.remainX.h.hi;
        gMapScrollMain.y.h.hi = gMapScrollMain.baseY.h.hi - gMapScrollMain.remainY.h.hi;
        if (gMapConfigMain->layers[0].autoScroll == 0) {
            gMapScrollMain.layerX[0].h.hi = gMapScrollMain.baseX.h.hi - gMapScrollMain.remainX.h.hi;
            gMapScrollMain.layerY[0].h.hi = gMapScrollMain.baseY.h.hi - gMapScrollMain.remainY.h.hi;
        } else {
            s32 speedX = gMapConfigMain->layers[0].speedX;
            s32 speedY = gMapConfigMain->layers[0].speedY;

            gMapScrollMain.layerX[0].w += PERCENT_TO_FX_X(speedX);
            gMapScrollMain.layerY[0].w += PERCENT_TO_FX_Y(speedY);
        }
        if (gMapConfigMain->layers[1].autoScroll == 0) {
            gMapScrollMain.layerX[1].h.hi = gMapScrollMain.baseX.h.hi - gMapScrollMain.remainX.h.hi;
            gMapScrollMain.layerY[1].h.hi = gMapScrollMain.baseY.h.hi - gMapScrollMain.remainY.h.hi;
        } else {
            s32 speedX = gMapConfigMain->layers[1].speedX;
            s32 speedY = gMapConfigMain->layers[1].speedY;

            gMapScrollMain.layerX[1].w += PERCENT_TO_FX_X(speedX);
            gMapScrollMain.layerY[1].w += PERCENT_TO_FX_Y(speedY);
        }
        if (gMapConfigMain->layers[2].autoScroll == 0) {
            gMapScrollMain.layerX[2].h.hi = gMapScrollMain.baseX.h.hi - gMapScrollMain.remainX.h.hi;
            gMapScrollMain.layerY[2].h.hi = gMapScrollMain.baseY.h.hi - gMapScrollMain.remainY.h.hi;
        } else {
            s32 speedX = gMapConfigMain->layers[2].speedX;
            s32 speedY = gMapConfigMain->layers[2].speedY;

            gMapScrollMain.layerX[2].w += PERCENT_TO_FX_X(speedX);
            gMapScrollMain.layerY[2].w += PERCENT_TO_FX_Y(speedY);
        }
    }
}

/* 0x02202324 */
void Map_UpdateScrollSub(void)
{
    MapCharacter *character = Character_FindByFlagsSub(CHARACTER_HAS_CAMERA);

    if (character != 0) {
        gMapScrollSub.remainX.w -= gMapScrollSub.stepX;
        gMapScrollSub.remainY.w -= gMapScrollSub.stepY;
        if (gMapScrollSub.dirX < 0) {
            if (gMapScrollSub.remainX.w <= 0) {
                gMapScrollSub.remainX.w = 0;
                gMapScrollSub.stepX = 0;
            }
        } else if (gMapScrollSub.dirX > 0) {
            if (gMapScrollSub.remainX.w >= 0) {
                gMapScrollSub.remainX.w = 0;
                gMapScrollSub.stepX = 0;
            }
        } else {
            gMapScrollSub.remainX.w = 0;
            gMapScrollSub.stepX = 0;
        }
        if (gMapScrollSub.dirY < 0) {
            if (gMapScrollSub.remainY.w <= 0) {
                gMapScrollSub.remainY.w = 0;
                gMapScrollSub.stepY = 0;
            }
        } else if (gMapScrollSub.dirY > 0) {
            if (gMapScrollSub.remainY.w >= 0) {
                gMapScrollSub.remainY.w = 0;
                gMapScrollSub.stepY = 0;
            }
        } else {
            gMapScrollSub.remainY.w = 0;
            gMapScrollSub.stepY = 0;
        }

        gMapScrollSub.x.h.hi = sMapLeadXSub + (character->x.h.hi - SCREEN_WIDTH / 2 - gMapScrollSub.remainX.h.hi);
        gMapScrollSub.y.h.hi = sMapLeadYSub + (character->y.h.hi - SCREEN_HEIGHT / 2 - gMapScrollSub.remainY.h.hi);
        if (gMapConfigSub->layers[0].autoScroll == 0) {
            gMapScrollSub.layerX[0].h.hi = sMapLeadXSub + (character->x.h.hi - SCREEN_WIDTH / 2 - gMapScrollSub.remainX.h.hi);
            gMapScrollSub.layerY[0].h.hi = sMapLeadYSub + (character->y.h.hi - SCREEN_HEIGHT / 2 - gMapScrollSub.remainY.h.hi);
        } else {
            s32 speedX = gMapConfigSub->layers[0].speedX;
            s32 speedY = gMapConfigSub->layers[0].speedY;

            gMapScrollSub.layerX[0].w += PERCENT_TO_FX_X(speedX);
            gMapScrollSub.layerY[0].w += PERCENT_TO_FX_Y(speedY);
        }
        if (gMapConfigSub->layers[1].autoScroll == 0) {
            gMapScrollSub.layerX[1].h.hi = sMapLeadXSub + (character->x.h.hi - SCREEN_WIDTH / 2 - gMapScrollSub.remainX.h.hi);
            gMapScrollSub.layerY[1].h.hi = sMapLeadYSub + (character->y.h.hi - SCREEN_HEIGHT / 2 - gMapScrollSub.remainY.h.hi);
        } else {
            s32 speedX = gMapConfigSub->layers[1].speedX;
            s32 speedY = gMapConfigSub->layers[1].speedY;

            gMapScrollSub.layerX[1].w += PERCENT_TO_FX_X(speedX);
            gMapScrollSub.layerY[1].w += PERCENT_TO_FX_Y(speedY);
        }
        if (gMapConfigSub->layers[2].autoScroll == 0) {
            gMapScrollSub.layerX[2].h.hi = sMapLeadXSub + (character->x.h.hi - SCREEN_WIDTH / 2 - gMapScrollSub.remainX.h.hi);
            gMapScrollSub.layerY[2].h.hi = sMapLeadYSub + (character->y.h.hi - SCREEN_HEIGHT / 2 - gMapScrollSub.remainY.h.hi);
        } else {
            s32 speedX = gMapConfigSub->layers[2].speedX;
            s32 speedY = gMapConfigSub->layers[2].speedY;

            gMapScrollSub.layerX[2].w += PERCENT_TO_FX_X(speedX);
            gMapScrollSub.layerY[2].w += PERCENT_TO_FX_Y(speedY);
        }

        if (character->velX > 0) {
            sMapLeadXSub++;
        } else if (character->velX < 0) {
            sMapLeadXSub--;
        }
        if (character->velY > 0) {
            sMapLeadYSub++;
        } else if (character->velY < 0) {
            sMapLeadYSub--;
        }
        if (sMapLeadXSub >= LEAD_MAX_X) {
            sMapLeadXSub = LEAD_MAX_X;
        } else if (sMapLeadXSub <= -LEAD_MAX_X) {
            sMapLeadXSub = -LEAD_MAX_X;
        }
        if (sMapLeadYSub >= 0) {
            sMapLeadYSub = 0;
        } else if (sMapLeadYSub <= -LEAD_MAX_Y) {
            sMapLeadYSub = -LEAD_MAX_Y;
        }
        gMapScrollSub.baseX.w = 0;
        gMapScrollSub.baseY.w = 0;
        gMapScrollSub.baseX.h.hi = gMapScrollSub.x.h.hi;
        gMapScrollSub.baseY.h.hi = gMapScrollSub.y.h.hi;
    } else {
        gMapScrollSub.remainX.w -= gMapScrollSub.stepX;
        gMapScrollSub.remainY.w -= gMapScrollSub.stepY;
        if (gMapScrollSub.dirX < 0) {
            if (gMapScrollSub.remainX.w <= 0) {
                gMapScrollSub.remainX.w = 0;
                gMapScrollSub.stepX = 0;
            }
        } else if (gMapScrollSub.dirX > 0) {
            if (gMapScrollSub.remainX.w >= 0) {
                gMapScrollSub.remainX.w = 0;
                gMapScrollSub.stepX = 0;
            }
        } else {
            gMapScrollSub.remainX.w = 0;
            gMapScrollSub.stepX = 0;
        }
        if (gMapScrollSub.dirY < 0) {
            if (gMapScrollSub.remainY.w <= 0) {
                gMapScrollSub.remainY.w = 0;
                gMapScrollSub.stepY = 0;
            }
        } else if (gMapScrollSub.dirY > 0) {
            if (gMapScrollSub.remainY.w >= 0) {
                gMapScrollSub.remainY.w = 0;
                gMapScrollSub.stepY = 0;
            }
        } else {
            gMapScrollSub.remainY.w = 0;
            gMapScrollSub.stepY = 0;
        }

        gMapScrollSub.x.h.hi = gMapScrollSub.baseX.h.hi - gMapScrollSub.remainX.h.hi;
        gMapScrollSub.y.h.hi = gMapScrollSub.baseY.h.hi - gMapScrollSub.remainY.h.hi;
        if (gMapConfigSub->layers[0].autoScroll == 0) {
            gMapScrollSub.layerX[0].h.hi = gMapScrollSub.baseX.h.hi - gMapScrollSub.remainX.h.hi;
            gMapScrollSub.layerY[0].h.hi = gMapScrollSub.baseY.h.hi - gMapScrollSub.remainY.h.hi;
        } else {
            s32 speedX = gMapConfigSub->layers[0].speedX;
            s32 speedY = gMapConfigSub->layers[0].speedY;

            gMapScrollSub.layerX[0].w += PERCENT_TO_FX_X(speedX);
            gMapScrollSub.layerY[0].w += PERCENT_TO_FX_Y(speedY);
        }
        if (gMapConfigSub->layers[1].autoScroll == 0) {
            gMapScrollSub.layerX[1].h.hi = gMapScrollSub.baseX.h.hi - gMapScrollSub.remainX.h.hi;
            gMapScrollSub.layerY[1].h.hi = gMapScrollSub.baseY.h.hi - gMapScrollSub.remainY.h.hi;
        } else {
            s32 speedX = gMapConfigSub->layers[1].speedX;
            s32 speedY = gMapConfigSub->layers[1].speedY;

            gMapScrollSub.layerX[1].w += PERCENT_TO_FX_X(speedX);
            gMapScrollSub.layerY[1].w += PERCENT_TO_FX_Y(speedY);
        }
        if (gMapConfigSub->layers[2].autoScroll == 0) {
            gMapScrollSub.layerX[2].h.hi = gMapScrollSub.baseX.h.hi - gMapScrollSub.remainX.h.hi;
            gMapScrollSub.layerY[2].h.hi = gMapScrollSub.baseY.h.hi - gMapScrollSub.remainY.h.hi;
        } else {
            s32 speedX = gMapConfigSub->layers[2].speedX;
            s32 speedY = gMapConfigSub->layers[2].speedY;

            gMapScrollSub.layerX[2].w += PERCENT_TO_FX_X(speedX);
            gMapScrollSub.layerY[2].w += PERCENT_TO_FX_Y(speedY);
        }
    }
}

/* 0x02202AD0 the task: moves the view, keeps it inside the map (a layer with autoScroll starts again at the other end) and shows the
 * part of both layers */
void Map_TaskMain(void)
{
    VramRequest request;
    s16 *x0;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    s16 *x2;
    s16 *y2;
    s16 *x;
    s16 *y;

    Task_GetCurrent();
    __clear(&request, sizeof(request));
    if (gMapConfigMain == 0) {
        return;
    }
    Map_UpdateScrollMain();

    x0 = &gMapScrollMain.layerX[0].h.hi;
    y0 = &gMapScrollMain.layerY[0].h.hi;
    x1 = &gMapScrollMain.layerX[1].h.hi;
    y1 = &gMapScrollMain.layerY[1].h.hi;
    x2 = &gMapScrollMain.layerX[2].h.hi;
    y2 = &gMapScrollMain.layerY[2].h.hi;
    x = &gMapScrollMain.x.h.hi;
    y = &gMapScrollMain.y.h.hi;

    if (*x < 0) {
        *x = 0;
    }
    if (*y < 0) {
        *y = 0;
    }
    if (*x > gMapScrollMain.w * 8 - SCREEN_WIDTH) {
        *x = gMapScrollMain.w * 8 - SCREEN_WIDTH;
    }
    if (*y > gMapScrollMain.h * 8 - SCREEN_HEIGHT) {
        *y = gMapScrollMain.h * 8 - SCREEN_HEIGHT;
    }
    if (gMapConfigMain->layers[0].autoScroll != 0) {
        if (*x0 < 0) {
            *x0 = gMapScrollMain.layerW[0] * 8;
        }
        if (*y0 < 0) {
            *y0 = gMapScrollMain.layerH[0] * 8;
        }
        if (*x0 > gMapScrollMain.layerW[0] * 8) {
            *x0 = 0;
        }
        if (*y0 > gMapScrollMain.layerH[0] * 8) {
            *y0 = 0;
        }
    } else {
        if (*x0 < 0) {
            *x0 = 0;
        }
        if (*y0 < 0) {
            *y0 = 0;
        }
        if (*x0 > gMapScrollMain.layerW[0] * 8 - SCREEN_WIDTH) {
            *x0 = gMapScrollMain.layerW[0] * 8 - SCREEN_WIDTH;
        }
        if (*y0 > gMapScrollMain.layerH[0] * 8 - SCREEN_HEIGHT) {
            *y0 = gMapScrollMain.layerH[0] * 8 - SCREEN_HEIGHT;
        }
    }
    if (gMapConfigMain->layers[1].autoScroll != 0) {
        if (*x1 < 0) {
            *x1 = gMapScrollMain.layerW[1] * 8;
        }
        if (*y1 < 0) {
            *y1 = gMapScrollMain.layerH[1] * 8;
        }
        if (*x1 > gMapScrollMain.layerW[1] * 8) {
            *x1 = 0;
        }
        if (*y1 > gMapScrollMain.layerH[1] * 8) {
            *y1 = 0;
        }
    } else {
        if (*x1 < 0) {
            *x1 = 0;
        }
        if (*y1 < 0) {
            *y1 = 0;
        }
        if (*x1 > gMapScrollMain.layerW[1] * 8 - SCREEN_WIDTH) {
            *x1 = gMapScrollMain.layerW[1] * 8 - SCREEN_WIDTH;
        }
        if (*y1 > gMapScrollMain.layerH[1] * 8 - SCREEN_HEIGHT) {
            *y1 = gMapScrollMain.layerH[1] * 8 - SCREEN_HEIGHT;
        }
    }
    if (gMapConfigMain->layers[2].autoScroll != 0) {
        if (*x2 < 0) {
            *x2 = gMapScrollMain.layerW[2] * 8;
        }
        if (*y2 < 0) {
            *y2 = gMapScrollMain.layerH[2] * 8;
        }
        if (*x2 > gMapScrollMain.layerW[2] * 8) {
            *x2 = 0;
        }
        if (*y2 > gMapScrollMain.layerH[2] * 8) {
            *y2 = 0;
        }
    } else {
        if (*x2 < 0) {
            *x2 = 0;
        }
        if (*y2 < 0) {
            *y2 = 0;
        }
        if (*x2 > gMapScrollMain.layerW[2] * 8 - SCREEN_WIDTH) {
            *x2 = gMapScrollMain.layerW[2] * 8 - SCREEN_WIDTH;
        }
        if (*y2 > gMapScrollMain.layerH[2] * 8 - SCREEN_HEIGHT) {
            *y2 = gMapScrollMain.layerH[2] * 8 - SCREEN_HEIGHT;
        }
    }
    if (sMapScreenAMain != 0) {
        Map_CopyVisibleTiles(sMapScreenAMain->cells, gMapTilesMain[0], gMapScrollMain.layerX[0].h.hi >> 3,
                             gMapScrollMain.layerY[0].h.hi >> 3,
                             gMapScrollMain.layerW[0], gMapScrollMain.layerH[0]);
        request.src = gMapTilesMain[0];
        request.dst = G2_GetBG2ScrPtr();
        request.size = sizeof(gMapTilesMain[0]);
        Video_QueueCopy(&request);
        Background_SetScrollMain(2, gMapScrollMain.layerX[0].h.hi & 7, gMapScrollMain.layerY[0].h.hi & 7);
    }
    if (sMapScreenBMain != 0) {
        Map_CopyVisibleTiles(sMapScreenBMain->cells, gMapTilesMain[1], gMapScrollMain.layerX[1].h.hi >> 3,
                             gMapScrollMain.layerY[1].h.hi >> 3,
                             gMapScrollMain.layerW[1], gMapScrollMain.layerH[1]);
        request.src = gMapTilesMain[1];
        request.dst = G2_GetBG3ScrPtr();
        request.size = sizeof(gMapTilesMain[0]);
        Video_QueueCopy(&request);
        Background_SetScrollMain(3, gMapScrollMain.layerX[1].h.hi & 7, gMapScrollMain.layerY[1].h.hi & 7);
    }
}

/* 0x02202F40 */
void Map_TaskSub(void)
{
    VramRequest request;
    s16 *x0;
    s16 *y0;
    s16 *x1;
    s16 *y1;
    s16 *x2;
    s16 *y2;
    s16 *x;
    s16 *y;

    Task_GetCurrent();
    __clear(&request, sizeof(request));
    if (gMapConfigSub == 0) {
        return;
    }
    Map_UpdateScrollSub();

    x0 = &gMapScrollSub.layerX[0].h.hi;
    y0 = &gMapScrollSub.layerY[0].h.hi;
    x1 = &gMapScrollSub.layerX[1].h.hi;
    y1 = &gMapScrollSub.layerY[1].h.hi;
    x2 = &gMapScrollSub.layerX[2].h.hi;
    y2 = &gMapScrollSub.layerY[2].h.hi;
    x = &gMapScrollSub.x.h.hi;
    y = &gMapScrollSub.y.h.hi;

    if (*x < 0) {
        *x = 0;
    }
    if (*y < 0) {
        *y = 0;
    }
    if (*x > gMapScrollSub.w * 8 - SCREEN_WIDTH) {
        *x = gMapScrollSub.w * 8 - SCREEN_WIDTH;
    }
    if (*y > gMapScrollSub.h * 8 - SCREEN_HEIGHT) {
        *y = gMapScrollSub.h * 8 - SCREEN_HEIGHT;
    }
    if (gMapConfigSub->layers[0].autoScroll != 0) {
        if (*x0 < 0) {
            *x0 = gMapScrollSub.layerW[0] * 8;
        }
        if (*y0 < 0) {
            *y0 = gMapScrollSub.layerH[0] * 8;
        }
        if (*x0 > gMapScrollSub.layerW[0] * 8) {
            *x0 = 0;
        }
        if (*y0 > gMapScrollSub.layerH[0] * 8) {
            *y0 = 0;
        }
    } else {
        if (*x0 < 0) {
            *x0 = 0;
        }
        if (*y0 < 0) {
            *y0 = 0;
        }
        if (*x0 > gMapScrollSub.layerW[0] * 8 - SCREEN_WIDTH) {
            *x0 = gMapScrollSub.layerW[0] * 8 - SCREEN_WIDTH;
        }
        if (*y0 > gMapScrollSub.layerH[0] * 8 - SCREEN_HEIGHT) {
            *y0 = gMapScrollSub.layerH[0] * 8 - SCREEN_HEIGHT;
        }
    }
    if (gMapConfigSub->layers[1].autoScroll != 0) {
        if (*x1 < 0) {
            *x1 = gMapScrollSub.layerW[1] * 8;
        }
        if (*y1 < 0) {
            *y1 = gMapScrollSub.layerH[1] * 8;
        }
        if (*x1 > gMapScrollSub.layerW[1] * 8) {
            *x1 = 0;
        }
        if (*y1 > gMapScrollSub.layerH[1] * 8) {
            *y1 = 0;
        }
    } else {
        if (*x1 < 0) {
            *x1 = 0;
        }
        if (*y1 < 0) {
            *y1 = 0;
        }
        if (*x1 > gMapScrollSub.layerW[1] * 8 - SCREEN_WIDTH) {
            *x1 = gMapScrollSub.layerW[1] * 8 - SCREEN_WIDTH;
        }
        if (*y1 > gMapScrollSub.layerH[1] * 8 - SCREEN_HEIGHT) {
            *y1 = gMapScrollSub.layerH[1] * 8 - SCREEN_HEIGHT;
        }
    }
    if (gMapConfigSub->layers[2].autoScroll != 0) {
        if (*x2 < 0) {
            *x2 = gMapScrollSub.layerW[2] * 8;
        }
        if (*y2 < 0) {
            *y2 = gMapScrollSub.layerH[2] * 8;
        }
        if (*x2 > gMapScrollSub.layerW[2] * 8) {
            *x2 = 0;
        }
        if (*y2 > gMapScrollSub.layerH[2] * 8) {
            *y2 = 0;
        }
    } else {
        if (*x2 < 0) {
            *x2 = 0;
        }
        if (*y2 < 0) {
            *y2 = 0;
        }
        if (*x2 > gMapScrollSub.layerW[2] * 8 - SCREEN_WIDTH) {
            *x2 = gMapScrollSub.layerW[2] * 8 - SCREEN_WIDTH;
        }
        if (*y2 > gMapScrollSub.layerH[2] * 8 - SCREEN_HEIGHT) {
            *y2 = gMapScrollSub.layerH[2] * 8 - SCREEN_HEIGHT;
        }
    }
    if (sMapScreenASub != 0) {
        Map_CopyVisibleTiles(sMapScreenASub->cells, gMapTilesSub[0], gMapScrollSub.layerX[0].h.hi >> 3,
                             gMapScrollSub.layerY[0].h.hi >> 3,
                             gMapScrollSub.layerW[0], gMapScrollSub.layerH[0]);
        request.src = gMapTilesSub[0];
        request.dst = G2S_GetBG2ScrPtr();
        request.size = sizeof(gMapTilesMain[0]);
        Video_QueueCopy(&request);
        Background_SetScrollSub(2, gMapScrollSub.layerX[0].h.hi & 7, gMapScrollSub.layerY[0].h.hi & 7);
    }
    if (sMapScreenBSub != 0) {
        Map_CopyVisibleTiles(sMapScreenBSub->cells, gMapTilesSub[1], gMapScrollSub.layerX[1].h.hi >> 3,
                             gMapScrollSub.layerY[1].h.hi >> 3,
                             gMapScrollSub.layerW[1], gMapScrollSub.layerH[1]);
        request.src = gMapTilesSub[1];
        request.dst = G2S_GetBG3ScrPtr();
        request.size = sizeof(gMapTilesMain[0]);
        Video_QueueCopy(&request);
        Background_SetScrollSub(3, gMapScrollSub.layerX[1].h.hi & 7, gMapScrollSub.layerY[1].h.hi & 7);
    }
}

/* 0x022033B0 starts the palette effects of the map that do not run yet, such as moving water. An effect with its last colour below the
 * first runs the other way round */
void Map_StartColorsMain(void)
{
    s32 i;
    s16 none = -1;
    MapPalAnim *effect;

    if (gMapConfigMain == 0) {
        return;
    }
    effect = gMapConfigMain->colorEffects;
    for (i = 0; i < MAX_COLOR_EFFECTS; i++) {
        if (effect->palette != NOTHING) {
            s16 way = effect->lastColor - effect->firstColor;
            s16 rounds = PALETTE_ENDLESS;
            s16 first = effect->firstColor;
            s16 count;

            if (way < 0) {
                way *= -1;
                rounds *= -1;
                first = effect->lastColor;
            }
            count = way + 1;
            switch (effect->type) {
            case COLOR_EFFECT_CYCLE:
                if (gMapPaletteEffectsMain[i] == none) {
                    gMapPaletteEffectsMain[i] = PaletteCycle_StartMain(first + effect->palette * 16, count, effect->interval,
                                                                       effect->places, rounds);
                }
                break;
            case COLOR_EFFECT_SWING:
                if (gMapPaletteEffectsMain[i] == none) {
                    gMapPaletteEffectsMain[i] = PaletteSwing_StartMain(first + effect->palette * 16, count, effect->interval,
                                                                       effect->places, rounds);
                }
                break;
            }
        }
        effect++;
    }
}

/* 0x022034D0 */
void Map_StartColorsSub(void)
{
    s32 i;
    s16 none = -1;
    MapPalAnim *effect;

    if (gMapConfigSub == 0) {
        return;
    }
    effect = gMapConfigSub->colorEffects;
    for (i = 0; i < MAX_COLOR_EFFECTS; i++) {
        if (effect->palette != NOTHING) {
            s16 way = effect->lastColor - effect->firstColor;
            s16 rounds = PALETTE_ENDLESS;
            s16 first = effect->firstColor;
            s16 count;

            if (way < 0) {
                way *= -1;
                rounds *= -1;
                first = effect->lastColor;
            }
            count = way + 1;
            switch (effect->type) {
            case COLOR_EFFECT_CYCLE:
                if (gMapPaletteEffectsSub[i] == none) {
                    gMapPaletteEffectsSub[i] = PaletteCycle_StartSub(first + effect->palette * 16, count, effect->interval,
                                                                       effect->places, rounds);
                }
                break;
            case COLOR_EFFECT_SWING:
                if (gMapPaletteEffectsSub[i] == none) {
                    gMapPaletteEffectsSub[i] = PaletteSwing_StartSub(first + effect->palette * 16, count, effect->interval,
                                                                       effect->places, rounds);
                }
                break;
            }
        }
        effect++;
    }
}

/* 0x022035F0 ends them */
void Map_StopColorsMain(void)
{
    s32 i;

    for (i = 0; i < MAX_COLOR_EFFECTS; i++) {
        if (gMapPaletteEffectsMain[i] != -1) {
            PaletteCycle_StopMain(gMapPaletteEffectsMain[i]);
            gMapPaletteEffectsMain[i] = -1;
        }
    }
}

/* 0x02203628 */
void Map_StopColorsSub(void)
{
    s32 i;

    for (i = 0; i < MAX_COLOR_EFFECTS; i++) {
        if (gMapPaletteEffectsSub[i] != -1) {
            PaletteCycle_StopSub(gMapPaletteEffectsSub[i]);
            gMapPaletteEffectsSub[i] = -1;
        }
    }
}

/* 0x02203660 leaves the map: ends its characters, sprites and task; the backdrop becomes black */
void Map_EndMain(void)
{
    Character_StopMain();
    MapSprite_EndMain();
    Map_EndTaskMain();
    Palette_LoadMain(PALETTE_KEEP_FIRST_COLOR, 1, &sMapBackdropMain);
}

/* 0x02203688 */
void Map_EndSub(void)
{
    Character_StopSub();
    MapSprite_EndSub();
    Map_EndTaskSub();
    Palette_LoadSub(PALETTE_KEEP_FIRST_COLOR, 1, &sMapBackdropSub);
}

/* 0x022036B0 keeps in the save data which map the running script belongs to; place: where the script stands */
void Map_SaveScript(s32 place)
{
    gSaveData.map.map = Script_FindMap(place);
}

/* 0x022036C8 keeps the map of the sub screen and its areas in the save data, before a menu or battle takes the screen */
void Map_Save(void)
{
    /* the field .scroll; written as an offset because the ROM loads the start of gSaveData.map and adds 0x2530 */
    memcpy((void *)((u32)&gSaveData.map + 0x2530), &gMapScrollSub, sizeof(gMapScrollSub));
    Areas_Save();
}

/* 0x022036F4 the map of the sub screen as Map_Save has kept it, with its characters; it stays dark */
void Map_Restore(void)
{
    MapScroll *saved = &gSaveData.map.scroll;
    s32 task;

    reg_GX_POWCNT |= POWCNT_MAIN_ON_TOP;        /* the main screen is the upper one */
    Map_StartSub();
    Character_StartSub();
    MapSprite_StartSub();
    Map_LoadSub(saved->map, saved->x.h.hi, saved->y.h.hi);
    task = gMapScrollSub.task;
    Palette_LoadSub(PALETTE_LOAD_HIDDEN | PALETTE_KEEP_FIRST_COLOR, 1, &saved->backColor);
    Palette_LockSub();
    memcpy(&gMapScrollSub, saved, sizeof(gMapScrollSub));
    gMapScrollSub.task = task;
    Areas_Restore();
    Character_RestoreAll();
    Character_RestoreTrail();
}

/* 0x02203778 the same, and the script begins again with that of the map */
void Map_RestoreScript(void *place)
{
    Map_Restore();
    Script_SetPlace(place, Script_GetMapScript(gSaveData.map.map));
}

/* 0x022037A4 the script commands set maps up again */
void Map_EndRestore(void)
{
    Flag_Clear(FLAG_MAP_RESTORED);
}

/* 0x022037B8 which enemies the player can meet; NOTHING = none */
void Map_SetEncounterTableMain(u16 table)
{
    gMapScrollMain.encounterTable = table;
}

/* 0x022037C8 */
void Map_SetEncounterTableSub(u16 table)
{
    gMapScrollSub.encounterTable = table;
}

/* 0x022037D8 the music of the random battles */
void Map_SetBattleMusic(s32 music)
{
    gMapScrollSub.battleMusic = music;
}

/* 0x022037E8 */
s16 Map_GetBattleMusic(void)
{
    return gMapScrollSub.battleMusic;
}

/* 0x022037F8 the picture behind the random battles */
void Map_SetBattleBackground(s32 background)
{
    gMapScrollSub.battleBackground = background;
}

/* 0x02203808 */
u16 Map_GetBattleBackground(void)
{
    return gMapScrollSub.battleBackground;
}

/* 0x02203818 scrolls to a place with a speed in pixels a frame, or SCROLL_AT_ONCE. The way is measured on the first layer that follows
 * the view; with none, len has no value */
void Map_ScrollToMain(s16 x, s16 y, s32 speed)
{
    Split32 wayX;
    Split32 wayY;
    s16 len;
    s32 dx;
    s32 dy;
    MapConfig *config;

    gMapScrollMain.baseX.w = 0;
    gMapScrollMain.baseY.w = 0;
    gMapScrollMain.baseX.h.hi = x;
    gMapScrollMain.baseY.h.hi = y;
    if (speed != SCROLL_AT_ONCE) {
        config = gMapConfigMain;
        if (config->layers[0].autoScroll == 0) {
            dx = x - gMapScrollMain.layerX[0].h.hi;
            dy = y - gMapScrollMain.layerY[0].h.hi;
            wayX.h.hi = dx;
            wayY.h.hi = dy;
            len = (s16)_fsqrt((float)(dx * dx + dy * dy));
        } else if (config->layers[1].autoScroll == 0) {
            dx = x - gMapScrollMain.layerX[1].h.hi;
            dy = y - gMapScrollMain.layerY[1].h.hi;
            wayX.h.hi = dx;
            wayY.h.hi = dy;
            len = (s16)_fsqrt((float)(dx * dx + dy * dy));
        } else if (config->layers[2].autoScroll == 0) {
            dx = x - gMapScrollMain.layerX[2].h.hi;
            dy = y - gMapScrollMain.layerY[2].h.hi;
            wayX.h.hi = dx;
            wayY.h.hi = dy;
            len = (s16)_fsqrt((float)(dx * dx + dy * dy));
        }
        if (len == 0) {
            len = 1;
        }
        gMapScrollMain.stepX = speed * (wayX.w / len);
        gMapScrollMain.stepY = speed * (wayY.w / len);
        gMapScrollMain.remainX.w = wayX.w;
        gMapScrollMain.remainY.w = wayY.w;
        gMapScrollMain.dirX = 0;
        gMapScrollMain.dirY = 0;
        if (wayX.h.hi > 0) {
            gMapScrollMain.dirX = -1;
        } else if (wayX.h.hi < 0) {
            gMapScrollMain.dirX = 1;
        }
        if (wayY.h.hi > 0) {
            gMapScrollMain.dirY = -1;
        } else if (wayY.h.hi < 0) {
            gMapScrollMain.dirY = 1;
        }
    } else {
        gMapScrollMain.remainX.w = 0;
        gMapScrollMain.remainY.w = 0;
        gMapScrollMain.stepX = 0;
        gMapScrollMain.stepY = 0;
        gMapScrollMain.dirX = 0;
        gMapScrollMain.dirY = 0;
    }
}

/* 0x022039EC */
void Map_ScrollToSub(s16 x, s16 y, s32 speed)
{
    Split32 wayX;
    Split32 wayY;
    s16 len;
    s32 dx;
    s32 dy;
    MapConfig *config;

    gMapScrollSub.baseX.w = 0;
    gMapScrollSub.baseY.w = 0;
    gMapScrollSub.baseX.h.hi = x;
    gMapScrollSub.baseY.h.hi = y;
    if (speed != SCROLL_AT_ONCE) {
        config = gMapConfigSub;
        if (config->layers[0].autoScroll == 0) {
            dx = x - gMapScrollSub.layerX[0].h.hi;
            dy = y - gMapScrollSub.layerY[0].h.hi;
            wayX.h.hi = dx;
            wayY.h.hi = dy;
            len = (s16)_fsqrt((float)(dx * dx + dy * dy));
        } else if (config->layers[1].autoScroll == 0) {
            dx = x - gMapScrollSub.layerX[1].h.hi;
            dy = y - gMapScrollSub.layerY[1].h.hi;
            wayX.h.hi = dx;
            wayY.h.hi = dy;
            len = (s16)_fsqrt((float)(dx * dx + dy * dy));
        } else if (config->layers[2].autoScroll == 0) {
            dx = x - gMapScrollSub.layerX[2].h.hi;
            dy = y - gMapScrollSub.layerY[2].h.hi;
            wayX.h.hi = dx;
            wayY.h.hi = dy;
            len = (s16)_fsqrt((float)(dx * dx + dy * dy));
        }
        if (len == 0) {
            len = 1;
        }
        gMapScrollSub.stepX = speed * (wayX.w / len);
        gMapScrollSub.stepY = speed * (wayY.w / len);
        gMapScrollSub.remainX.w = wayX.w;
        gMapScrollSub.remainY.w = wayY.w;
        gMapScrollSub.dirX = 0;
        gMapScrollSub.dirY = 0;
        if (wayX.h.hi > 0) {
            gMapScrollSub.dirX = -1;
        } else if (wayX.h.hi < 0) {
            gMapScrollSub.dirX = 1;
        }
        if (wayY.h.hi > 0) {
            gMapScrollSub.dirY = -1;
        } else if (wayY.h.hi < 0) {
            gMapScrollSub.dirY = 1;
        }
    } else {
        gMapScrollSub.remainX.w = 0;
        gMapScrollSub.remainY.w = 0;
        gMapScrollSub.stepX = 0;
        gMapScrollSub.stepY = 0;
        gMapScrollSub.dirX = 0;
        gMapScrollSub.dirY = 0;
    }
}

/* 0x02203BC0 the same with a way instead of a place */
void Map_ScrollByMain(s16 x, s16 y, s32 speed)
{
    Split32 wayX;
    Split32 wayY;
    s16 len;

    gMapScrollMain.baseX.w = 0;
    gMapScrollMain.baseY.w = 0;
    gMapScrollMain.baseX.h.hi = gMapScrollMain.layerX[0].h.hi + x;
    gMapScrollMain.baseY.h.hi = gMapScrollMain.layerY[0].h.hi + y;
    if (speed != SCROLL_AT_ONCE) {
        wayX.h.hi = x;
        wayY.h.hi = y;
        len = (s16)_fsqrt((float)(x * x + y * y));
        if (len == 0) {
            len = 1;
        }
        gMapScrollMain.stepX = speed * (wayX.w / len);
        gMapScrollMain.stepY = speed * (wayY.w / len);
        gMapScrollMain.remainX.w = wayX.w;
        gMapScrollMain.remainY.w = wayY.w;
        gMapScrollMain.dirX = 0;
        gMapScrollMain.dirY = 0;
        if (wayX.h.hi > 0) {
            gMapScrollMain.dirX = -1;
        } else if (wayX.h.hi < 0) {
            gMapScrollMain.dirX = 1;
        }
        if (wayY.h.hi > 0) {
            gMapScrollMain.dirY = -1;
        } else if (wayY.h.hi < 0) {
            gMapScrollMain.dirY = 1;
        }
    } else {
        gMapScrollMain.remainX.w = 0;
        gMapScrollMain.remainY.w = 0;
        gMapScrollMain.stepX = 0;
        gMapScrollMain.stepY = 0;
        gMapScrollMain.dirX = 0;
        gMapScrollMain.dirY = 0;
    }
}

/* 0x02203CF0 */
void Map_ScrollBySub(s16 x, s16 y, s32 speed)
{
    Split32 wayX;
    Split32 wayY;
    s16 len;

    gMapScrollSub.baseX.w = 0;
    gMapScrollSub.baseY.w = 0;
    gMapScrollSub.baseX.h.hi = gMapScrollSub.layerX[0].h.hi + x;
    gMapScrollSub.baseY.h.hi = gMapScrollSub.layerY[0].h.hi + y;
    if (speed != SCROLL_AT_ONCE) {
        wayX.h.hi = x;
        wayY.h.hi = y;
        len = (s16)_fsqrt((float)(x * x + y * y));
        if (len == 0) {
            len = 1;
        }
        gMapScrollSub.stepX = speed * (wayX.w / len);
        gMapScrollSub.stepY = speed * (wayY.w / len);
        gMapScrollSub.remainX.w = wayX.w;
        gMapScrollSub.remainY.w = wayY.w;
        gMapScrollSub.dirX = 0;
        gMapScrollSub.dirY = 0;
        if (wayX.h.hi > 0) {
            gMapScrollSub.dirX = -1;
        } else if (wayX.h.hi < 0) {
            gMapScrollSub.dirX = 1;
        }
        if (wayY.h.hi > 0) {
            gMapScrollSub.dirY = -1;
        } else if (wayY.h.hi < 0) {
            gMapScrollSub.dirY = 1;
        }
    } else {
        gMapScrollSub.remainX.w = 0;
        gMapScrollSub.remainY.w = 0;
        gMapScrollSub.stepX = 0;
        gMapScrollSub.stepY = 0;
        gMapScrollSub.dirX = 0;
        gMapScrollSub.dirY = 0;
    }
}

/* 0x02203E20 stops the scrolling where the view is now */
void Map_StopScrollMain(void)
{
    gMapScrollMain.baseX.w = 0;
    gMapScrollMain.baseY.w = 0;
    gMapScrollMain.baseX.h.hi = gMapScrollMain.x.h.hi;
    gMapScrollMain.baseY.h.hi = gMapScrollMain.y.h.hi;
    gMapScrollMain.remainX.w = 0;
    gMapScrollMain.remainY.w = 0;
    gMapScrollMain.stepX = 0;
    gMapScrollMain.stepY = 0;
    gMapScrollMain.dirX = 0;
    gMapScrollMain.dirY = 0;
}

/* 0x02203E60 */
void Map_StopScrollSub(void)
{
    gMapScrollSub.baseX.w = 0;
    gMapScrollSub.baseY.w = 0;
    gMapScrollSub.baseX.h.hi = gMapScrollSub.x.h.hi;
    gMapScrollSub.baseY.h.hi = gMapScrollSub.y.h.hi;
    gMapScrollSub.remainX.w = 0;
    gMapScrollSub.remainY.w = 0;
    gMapScrollSub.stepX = 0;
    gMapScrollSub.stepY = 0;
    gMapScrollSub.dirX = 0;
    gMapScrollSub.dirY = 0;
}

/* 0x02203EA0 1 when no scrolling is left */
s32 Map_IsScrollDoneMain(void)
{
    return gMapScrollMain.remainX.w == 0 && gMapScrollMain.remainY.w == 0;
}

/* 0x02203EC4 */
s32 Map_IsScrollDoneSub(void)
{
    return gMapScrollSub.remainX.w == 0 && gMapScrollSub.remainY.w == 0;
}

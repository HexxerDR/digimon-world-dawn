/* ov00 0x021FEC98-0x02200578: small sprites on the maps of both screens that play their animation twice and are gone, such as the
 * effects of steps. They use the image files of the map characters. .data 0x0220EE40, .bss 0x022141F0.
 * Compiler flag: -str noreuse */
#include "types.h"
#include "shared/characters.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/maps.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"

/* ---- constants ---- */

enum {
    MAX_MAP_SPRITES = 48,
    IMAGE_FILES = 890,
    FIRST_PALETTE = 48,         /* added to the palette number of the callers */
    ROW_COLORS = 16,            /* colours of one palette */
    NOT_LOADED = 0xffff,        /* sMapSpriteTilesMain, sMapSpriteTilesSub */
    NO_FILE = 0xffff,           /* gCharacterMaskIds: no mask */
    NO_ROW = 0xff,              /* gCharacterImageRows */
    NO_ROOM = -1,               /* MapSpriteVideo: there is no first place */
    ANIM_END = 0xffff,          /* MapAnimFrame.picture and .time: end of an animation */
    TILE_BYTES = 128,           /* one place in the sprite memory */
    MAP_SPRITE_TILES = 128,     /* room for the images of one screen, in places */
    ROUNDS_TO_LIVE = 2,
    LAST_PRIORITY = 3,          /* MapSprite.priority without a MapConfig: behind all other backgrounds */
    USUAL_ORDER = 64            /* MapSprite.order */
};

/* MapAnimFrame.flip */
enum {
    FLIP_NONE = 0,
    FLIP_LEFT_RIGHT = 1,
    FLIP_TOP_BOTTOM = 2,
    FLIP_BOTH = 3
};

/* ---- types ---- */

/* NitroSDK nitro/gx/g2_oam.h; mode, effect, shape and color are enums there. */
typedef enum {
    GX_OAM_MODE_NORMAL = 0,
    GX_OAM_MODE_XLU = 1,
    GX_OAM_MODE_OBJWND = 2,
    GX_OAM_MODE_BITMAPOBJ = 3
} GXOamMode;

typedef enum {
    GX_OAM_EFFECT_NONE = 0x00000000,
    GX_OAM_EFFECT_FLIP_H = 0x10000000,
    GX_OAM_EFFECT_FLIP_V = 0x20000000,
    GX_OAM_EFFECT_FLIP_HV = 0x30000000,
    GX_OAM_EFFECT_AFFINE = 0x00000100,
    GX_OAM_EFFECT_NODISPLAY = 0x00000200,
    GX_OAM_EFFECT_AFFINE_DOUBLE = 0x00000300
} GXOamEffect;

typedef enum {
    GX_OAM_SHAPE_8x8 = (0 << 14) | (0 << 30),
    GX_OAM_SHAPE_16x16 = (0 << 14) | (1 << 30),
    GX_OAM_SHAPE_32x32 = (0 << 14) | (2 << 30),
    GX_OAM_SHAPE_64x64 = (0 << 14) | (3 << 30),
    GX_OAM_SHAPE_16x8 = (1 << 14) | (0 << 30),
    GX_OAM_SHAPE_32x8 = (1 << 14) | (1 << 30),
    GX_OAM_SHAPE_32x16 = (1 << 14) | (2 << 30),
    GX_OAM_SHAPE_64x32 = (1 << 14) | (3 << 30),
    GX_OAM_SHAPE_8x16 = (2 << 14) | (0 << 30),
    GX_OAM_SHAPE_8x32 = (2 << 14) | (1 << 30),
    GX_OAM_SHAPE_16x32 = (2 << 14) | (2 << 30),
    GX_OAM_SHAPE_32x64 = (2 << 14) | (3 << 30)
} GXOamShape;

typedef enum {
    GX_OAM_COLORMODE_16 = 0,
    GX_OAM_COLORMODE_256 = 1
} GXOamColorMode;

/* Without the SDK's affine arm: the ROM has no test of effect. The enum parameters are the SDK's; the ROM loads shape before the
 * expression that uses it. */
static inline void G2_SetOBJAttr(GXOamAttr *oam, int x, int y, int priority, GXOamMode mode, BOOL mosaic,
                                 GXOamEffect effect, GXOamShape shape, GXOamColorMode color, int charName, int cParam)
{
    oam->attr01 =
        (u32)((y & 0xff) | (mode << 10) | (mosaic << 12) | (color << 13) | shape | ((x & 0x1ff) << 16) | effect);
    oam->attr2 = (u16)(charName | (priority << 10) | (cParam << 12));
}

/* A task, as far as this file writes it */
typedef struct Task {
    u8 pad0[0x10];
    void (*onEnd)(void);    /* 0x10 */
} Task;

/* A map sprite (DWDS struct MapSprite). Its fields are those of MapCharacter in characters.c, at other places */
typedef struct MapSprite {
    u8 pad0[2];
    s16 x;              /* 0x02: on the map */
    u8 pad4[2];
    s16 y;              /* 0x06 */
    u8 pad8[0x10];
    s32 slot;           /* 0x18: its number */
    u8 pad1C[2];
    u16 kind;           /* 0x1E: row of gCharacterImageIds */
    u32 flags;          /* 0x20: CHARACTER_IN_USE, CHARACTER_HIDDEN */
    u8 pad24[2];
    s16 halfWidth;      /* 0x26 */
    s16 halfHeight;     /* 0x28 */
    s16 frame;          /* 0x2A: number of the picture */
    s16 drawnFrame;     /* 0x2C */
    s16 animTime;       /* 0x2E */
    s16 rounds;         /* 0x30: ROUNDS_TO_LIVE */
    u16 pose;           /* 0x32: number of the animation, POSE_ */
    GXOamShape shape;   /* 0x34 */
    u16 priority;       /* 0x38 */
    u16 order;          /* 0x3A: for Oam_AddMain, Oam_AddSub */
    u16 tilesPerFrame;  /* 0x3C: places of 128 bytes that one picture takes */
    u16 firstTile;      /* 0x3E: the first place of its image */
    u16 firstTileHigh;  /* 0x40: upper half of the same number; nobody reads it */
    u16 palette;        /* 0x42: colour palette; the number for the hardware is a 16th of it */
    u16 unused44;       /* only set to 0 */
    u8 pad46[2];
    void *image;             /* 0x48 */
    MapAnimFile *anim;       /* 0x4C */
    MapAnimFrame *animFrame; /* 0x50 */
    u8 pad54[4];
} MapSprite;

/* The places in the sprite memory of the two screens, TILE_BYTES each, and the tasks */
typedef struct MapSpriteVideo {
    s16 mainBase;  /* 0x00: the first place, NO_ROOM */
    s16 subLimit;  /* 0x02 */
    s16 subUsed;   /* 0x04 */
    s16 mainUsed;  /* 0x06 */
    s16 subBase;   /* 0x08 */
    s16 mainLimit; /* 0x0a */
    s32 unusedC;   /* nobody uses it */
    s32 mainTask;  /* 0x10: NO_TASK */
    s32 unused14;  /* nobody uses it */
    s32 subTask;   /* 0x18 */
} MapSpriteVideo;

/* Request for Video_QueueCopy */
typedef struct VramRequest {
    s32 flags;
    void *src;
    s32 dst;
    s32 dstTile;
    s32 rows;
    s16 size;
    s16 pad16;
} VramRequest;

/* ---- the functions of this file ---- */

void MapSprite_DeleteMain(u32 slot);
void MapSprite_DeleteLaterMain(u32 slot);
void MapSprite_DeleteSub(u32 slot);
void MapSprite_DeleteLaterSub(u32 slot);
s32 MapSprite_LoadImageMain(s32 kind, u16 palette);
s32 MapSprite_LoadImageSub(s32 kind, u16 palette);
void MapSprite_LoadAnim(s32 kind);
void MapSprite_LoadPaletteSub(s32 kind, u16 palette);
void MapSprite_ReleaseFiles(s32 kind);
s32 MapSprite_FindFrame(MapAnimFrame **frame, u16 pose, s16 *time);
void MapSprite_SortMain(void);
void MapSprite_SortSub(void);
s32 MapSprite_AllocTilesMain(s16 count);
void MapSprite_FreeTilesMain(s16 first);
s32 MapSprite_AllocTilesSub(s16 count);
void MapSprite_FreeTilesSub(s16 first);

/* ---- variables ---- */

/* .data 0x0220EE40-0x0220EE80 is the eight string literals of the four functions MapSprite_Load..., in that order: the ROM holds
 * "/dat/mchr/" four times, so the file is built with -str noreuse. */

/* .bss 0x022141F0, in reverse order of definition */
/* 0x022172A4 sub screen: 1 = the task deletes the sprite after drawing */
u8 sMapSpriteDeleteLaterSub[MAX_MAP_SPRITES];
/* 0x02217274 main screen */
u8 sMapSpriteDeleteLaterMain[MAX_MAP_SPRITES];
/* 0x022161F4 main screen */
MapSprite sMapSpritesMain[MAX_MAP_SPRITES];
/* 0x02215174 sub screen */
MapSprite sMapSpritesSub[MAX_MAP_SPRITES];
/* 0x02214A80 main screen: first place of each image file, NOT_LOADED */
u16 sMapSpriteTilesMain[IMAGE_FILES];
/* 0x0221438C sub screen */
u16 sMapSpriteTilesSub[IMAGE_FILES];
/* 0x022142CC main screen: the sprites in drawing order */
MapSprite *sMapSpriteOrderMain[MAX_MAP_SPRITES];
/* 0x0221420C sub screen */
MapSprite *sMapSpriteOrderSub[MAX_MAP_SPRITES];
/* 0x022141F0 */
MapSpriteVideo sMapSpriteVideo;

/* ---- functions ---- */

/* 0x021FEC98 there are no sprites, images and tasks */
void MapSprite_Init(void)
{
    s32 i;
    MapSprite *sprite;

    __clear(sMapSpritesMain, sizeof(sMapSpritesMain));
    sprite = sMapSpritesMain;
    for (i = 0; i < MAX_MAP_SPRITES; i++) {
        sMapSpriteOrderMain[i] = sprite;
        sprite++;
    }
    memset(sMapSpriteDeleteLaterMain, 0, sizeof(sMapSpriteDeleteLaterMain));
    __clear(sMapSpritesSub, sizeof(sMapSpritesSub));
    sprite = sMapSpritesSub;
    for (i = 0; i < MAX_MAP_SPRITES; i++) {
        sMapSpriteOrderSub[i] = sprite;
        sprite++;
    }
    memset(sMapSpriteDeleteLaterSub, 0, sizeof(sMapSpriteDeleteLaterSub));
    memset(sMapSpriteTilesMain, 0xff, sizeof(sMapSpriteTilesMain));
    memset(sMapSpriteTilesSub, 0xff, sizeof(sMapSpriteTilesSub));
    sMapSpriteVideo.mainTask = NO_TASK;
    sMapSpriteVideo.subTask = NO_TASK;
    sMapSpriteVideo.mainUsed = 0;
    sMapSpriteVideo.subUsed = 0;
    sMapSpriteVideo.mainBase = NO_ROOM;
    sMapSpriteVideo.subBase = NO_ROOM;
    sMapSpriteVideo.mainLimit = MAP_SPRITE_TILES;
    sMapSpriteVideo.subLimit = MAP_SPRITE_TILES;
}

/* 0x021FEDC8 starts the task that draws them and takes the room in the sprite memory */
void MapSprite_StartMain(void)
{
    Task *task = Task_Create(MapSprite_TaskMain, 289);

    sMapSpriteVideo.mainTask = Task_GetId(task);
    task->onEnd = 0;
    sMapSpriteVideo.mainBase = Video_AllocTilesMain(BG_SPRITES, sMapSpriteVideo.mainLimit);
}

/* 0x021FEE14 */
void MapSprite_StartSub(void)
{
    Task *task = Task_Create(MapSprite_TaskSub, 289);

    sMapSpriteVideo.subTask = Task_GetId(task);
    task->onEnd = 0;
    sMapSpriteVideo.subBase = Video_AllocTilesSub(BG_SPRITES, sMapSpriteVideo.subLimit);
}

/* 0x021FEE60 ends the task and gives the room back */
void MapSprite_EndMain(void)
{
    if (sMapSpriteVideo.mainTask != NO_TASK) {
        Task_EndById(sMapSpriteVideo.mainTask);
        sMapSpriteVideo.mainTask = NO_TASK;
        Video_FreeTilesMain(BG_SPRITES, sMapSpriteVideo.mainBase);
    }
}

/* 0x021FEE9C */
void MapSprite_EndSub(void)
{
    if (sMapSpriteVideo.subTask != NO_TASK) {
        Task_EndById(sMapSpriteVideo.subTask);
        sMapSpriteVideo.subTask = NO_TASK;
        Video_FreeTilesSub(BG_SPRITES, sMapSpriteVideo.subBase);
    }
}

/* 0x021FEED8 loads the files of a kind before the first sprite needs them. The main screen has no such function */
void MapSprite_PreloadSub(u16 kind, s32 palette)
{
    s32 row = palette + FIRST_PALETTE;

    MapSprite_LoadImageSub(kind, row);
    MapSprite_LoadAnim(kind);
    MapSprite_LoadPaletteSub(kind, row);
}

/* 0x021FEF0C takes back one MapSprite_PreloadSub */
void MapSprite_UnloadMain(u16 kind)
{
    u32 file;

    MapSprite_ReleaseFiles(kind);
    file = gCharacterImageIds[kind].file;
    if (gCharacterImageUsers[file] != 0 || sMapSpriteTilesMain[file] == NOT_LOADED) {
        return;
    }
    MapSprite_FreeTilesMain(sMapSpriteTilesMain[file]);
    sMapSpriteTilesMain[file] = NOT_LOADED;
}

/* 0x021FEF7C */
void MapSprite_UnloadSub(u16 kind)
{
    u32 file;

    MapSprite_ReleaseFiles(kind);
    file = gCharacterImageIds[kind].file;
    if (gCharacterImageUsers[file] != 0 || sMapSpriteTilesSub[file] == NOT_LOADED) {
        return;
    }
    MapSprite_FreeTilesSub(sMapSpriteTilesSub[file]);
    sMapSpriteTilesSub[file] = NOT_LOADED;
}

/* 0x021FEFEC makes a sprite at a place of the map and answers its number. An error of the original: with all slots in use the test for
 * it (i == MAX_MAP_SPRITES) never holds, because i is -1 */
s32 MapSprite_CreateMain(u16 kind, s32 x, s32 y, s32 palette)
{
    s32 i;
    s32 slot;
    MapSprite *sprite;
    u32 tile;
    MapConfig *config;
    s32 row;

    for (i = MAX_MAP_SPRITES - 1; i >= 0; i--) {
        if ((sMapSpritesMain[i].flags & CHARACTER_IN_USE) == 0) {
            slot = i;
            break;
        }
    }
    if (i == MAX_MAP_SPRITES) {
        return -1;
    }
    sprite = &sMapSpritesMain[i];
    sprite->x = x;
    sprite->y = y;
    sprite->slot = i;
    sprite->kind = kind;
    sprite->pose = POSE_WALK;
    sprite->animTime = 0;
    sprite->rounds = 0;
    row = palette + FIRST_PALETTE;
    sprite->flags |= CHARACTER_IN_USE;
    tile = MapSprite_LoadImageMain(kind, row);
    sprite->firstTileHigh = (tile & 0xffff0000) >> 16;
    sprite->firstTile = tile;
    sprite->unused44 = 0;
    MapSprite_LoadAnim(kind);
    sprite->image = gCharacterImages[gCharacterImageIds[sprite->kind].file];
    sprite->anim = gCharacterAnims[gCharacterAnimIds[sprite->kind].file];
    sprite->animFrame = sprite->anim->frames;
    sprite->halfWidth = sprite->animFrame->width >> 1;
    sprite->halfHeight = sprite->animFrame->height >> 1;
    switch (sprite->anim->shape) {
    case 0:
        sprite->shape = GX_OAM_SHAPE_8x8;
        sprite->tilesPerFrame = 1;
        break;
    case 1:
        sprite->shape = GX_OAM_SHAPE_16x16;
        sprite->tilesPerFrame = 2;
        break;
    case 2:
        sprite->shape = GX_OAM_SHAPE_32x32;
        sprite->tilesPerFrame = 8;
        break;
    case 3:
        sprite->shape = GX_OAM_SHAPE_64x64;
        sprite->tilesPerFrame = 32;
        break;
    case 4:
        sprite->shape = GX_OAM_SHAPE_16x8;
        sprite->tilesPerFrame = 1;
        break;
    case 5:
        sprite->shape = GX_OAM_SHAPE_32x8;
        sprite->tilesPerFrame = 2;
        break;
    case 6:
        sprite->shape = GX_OAM_SHAPE_32x16;
        sprite->tilesPerFrame = 4;
        break;
    case 7:
        sprite->shape = GX_OAM_SHAPE_64x32;
        sprite->tilesPerFrame = 16;
        break;
    case 8:
        sprite->shape = GX_OAM_SHAPE_8x16;
        sprite->tilesPerFrame = 1;
        break;
    case 9:
        sprite->shape = GX_OAM_SHAPE_8x32;
        sprite->tilesPerFrame = 2;
        break;
    case 10:
        sprite->shape = GX_OAM_SHAPE_16x32;
        sprite->tilesPerFrame = 4;
        break;
    case 11:
        sprite->shape = GX_OAM_SHAPE_32x64;
        sprite->tilesPerFrame = 16;
        break;
    default:
        sprite->shape = GX_OAM_SHAPE_8x8;
        sprite->tilesPerFrame = 1;
        break;
    }
    sprite->frame = MapSprite_FindFrame(&sprite->animFrame, sprite->pose, &sprite->animTime);
    sprite->drawnFrame = -1;
    config = gMapConfigMain;
    sprite->palette = row;
    if (config != 0) {
        sprite->priority = config->characterPriority;
    } else {
        sprite->priority = LAST_PRIORITY;
    }
    sprite->order = USUAL_ORDER;
    return slot;
}

/* 0x021FF2B8 */
s32 MapSprite_CreateSub(u16 kind, s32 x, s32 y, s32 palette)
{
    s32 i;
    s32 slot;
    MapSprite *sprite;
    u32 tile;
    MapConfig *config;
    s32 row;

    for (i = MAX_MAP_SPRITES - 1; i >= 0; i--) {
        if ((sMapSpritesSub[i].flags & CHARACTER_IN_USE) == 0) {
            slot = i;
            break;
        }
    }
    if (i == MAX_MAP_SPRITES) {
        return -1;
    }
    sprite = &sMapSpritesSub[i];
    sprite->x = x;
    sprite->y = y;
    sprite->slot = i;
    sprite->kind = kind;
    sprite->pose = POSE_WALK;
    sprite->animTime = 0;
    sprite->rounds = 0;
    row = palette + FIRST_PALETTE;
    sprite->flags |= CHARACTER_IN_USE;
    sprite->unused44 = 0;
    tile = MapSprite_LoadImageSub(kind, row);
    sprite->firstTileHigh = (tile & 0xffff0000) >> 16;
    sprite->firstTile = tile;
    sprite->image = gCharacterImages[gCharacterImageIds[sprite->kind].file];
    MapSprite_LoadAnim(kind);
    sprite->anim = gCharacterAnims[gCharacterAnimIds[sprite->kind].file];
    sprite->animFrame = sprite->anim->frames;
    sprite->halfWidth = sprite->animFrame->width >> 1;
    sprite->halfHeight = sprite->animFrame->height >> 1;
    switch (sprite->anim->shape) {
    case 0:
        sprite->shape = GX_OAM_SHAPE_8x8;
        sprite->tilesPerFrame = 1;
        break;
    case 1:
        sprite->shape = GX_OAM_SHAPE_16x16;
        sprite->tilesPerFrame = 2;
        break;
    case 2:
        sprite->shape = GX_OAM_SHAPE_32x32;
        sprite->tilesPerFrame = 8;
        break;
    case 3:
        sprite->shape = GX_OAM_SHAPE_64x64;
        sprite->tilesPerFrame = 32;
        break;
    case 4:
        sprite->shape = GX_OAM_SHAPE_16x8;
        sprite->tilesPerFrame = 1;
        break;
    case 5:
        sprite->shape = GX_OAM_SHAPE_32x8;
        sprite->tilesPerFrame = 2;
        break;
    case 6:
        sprite->shape = GX_OAM_SHAPE_32x16;
        sprite->tilesPerFrame = 4;
        break;
    case 7:
        sprite->shape = GX_OAM_SHAPE_64x32;
        sprite->tilesPerFrame = 16;
        break;
    case 8:
        sprite->shape = GX_OAM_SHAPE_8x16;
        sprite->tilesPerFrame = 1;
        break;
    case 9:
        sprite->shape = GX_OAM_SHAPE_8x32;
        sprite->tilesPerFrame = 2;
        break;
    case 10:
        sprite->shape = GX_OAM_SHAPE_16x32;
        sprite->tilesPerFrame = 4;
        break;
    case 11:
        sprite->shape = GX_OAM_SHAPE_32x64;
        sprite->tilesPerFrame = 16;
        break;
    default:
        sprite->shape = GX_OAM_SHAPE_8x8;
        sprite->tilesPerFrame = 1;
        break;
    }
    sprite->frame = MapSprite_FindFrame(&sprite->animFrame, sprite->pose, &sprite->animTime);
    sprite->drawnFrame = -1;
    sprite->palette = row;
    config = gMapConfigSub;
    if (config != 0) {
        sprite->priority = config->characterPriority;
    } else {
        sprite->priority = LAST_PRIORITY;
    }
    sprite->order = USUAL_ORDER;
    return slot;
}

/* 0x021FF580 */
void MapSprite_DeleteAllMain(void)
{
    s32 i;

    for (i = 0; i < MAX_MAP_SPRITES; i++) {
        MapSprite_DeleteMain(i);
    }
}

/* 0x021FF5A0 */
void MapSprite_DeleteAllSub(void)
{
    s32 i;

    for (i = 0; i < MAX_MAP_SPRITES; i++) {
        MapSprite_DeleteSub(i);
    }
}

/* 0x021FF5C0 deletes a sprite and releases its files */
void MapSprite_DeleteMain(u32 slot)
{
    MapSprite *sprite;
    u32 file;

    if (slot >= MAX_MAP_SPRITES) {
        return;
    }
    sprite = &sMapSpritesMain[slot];
    if ((sprite->flags & CHARACTER_IN_USE) == 0) {
        return;
    }
    MapSprite_ReleaseFiles(sprite->kind);
    file = gCharacterImageIds[sprite->kind].file;
    if (gCharacterImageUsers[file] == 0) {
        if (sMapSpriteTilesMain[file] != NOT_LOADED) {
            MapSprite_FreeTilesMain(sMapSpriteTilesMain[file]);
            sMapSpriteTilesMain[gCharacterImageIds[sprite->kind].file] = NOT_LOADED;
        }
    }
    memset(sprite, 0, sizeof(MapSprite));
}

/* 0x021FF678 the task deletes the sprite after it has drawn all */
void MapSprite_DeleteLaterMain(u32 slot)
{
    MapSprite *sprite;

    if (slot >= MAX_MAP_SPRITES) {
        return;
    }
    sprite = &sMapSpritesMain[slot];
    if (sprite->flags & CHARACTER_IN_USE) {
        sMapSpriteDeleteLaterMain[slot] = 1;
    }
}

/* 0x021FF6AC */
void MapSprite_DeleteSub(u32 slot)
{
    MapSprite *sprite;
    u32 file;

    if (slot >= MAX_MAP_SPRITES) {
        return;
    }
    sprite = &sMapSpritesSub[slot];
    if ((sprite->flags & CHARACTER_IN_USE) == 0) {
        return;
    }
    MapSprite_ReleaseFiles(sprite->kind);
    file = gCharacterImageIds[sprite->kind].file;
    if (gCharacterImageUsers[file] == 0) {
        if (sMapSpriteTilesSub[file] != NOT_LOADED) {
            MapSprite_FreeTilesSub(sMapSpriteTilesSub[file]);
            sMapSpriteTilesSub[gCharacterImageIds[sprite->kind].file] = NOT_LOADED;
        }
    }
    memset(sprite, 0, sizeof(MapSprite));
}

/* 0x021FF764 */
void MapSprite_DeleteLaterSub(u32 slot)
{
    MapSprite *sprite;

    if (slot >= MAX_MAP_SPRITES) {
        return;
    }
    sprite = &sMapSpritesSub[slot];
    if (sprite->flags & CHARACTER_IN_USE) {
        sMapSpriteDeleteLaterSub[slot] = 1;
    }
}

/* 0x021FF798 loads the image of a kind, or counts one more user of it, and answers its first place in the sprite memory. An error of
 * the original: it takes the room for one picture only, but copies all pictures. No colours are loaded for the main screen */
s32 MapSprite_LoadImageMain(s32 kind, u16 palette)
{
    u32 file = gCharacterImageIds[kind].file;
    char path[24];
    VramRequest request = {0, 0, 0, 0, 0, 0, 0};
    char name[8];

    if (gCharacterImages[file] == 0) {
        gCharacterImageRows[file] = palette;
        OS_SPrintf(name, "%xc", file);
        String_Join(path, "/dat/mchr/", name);
        File_LoadCompressedTemp(&gCharacterImages[file], path);
    }
    if (sMapSpriteTilesMain[file] == NOT_LOADED) {
        s16 size = gCharacterImages[file]->frameSize * 2;
        MapImage *image;

        sMapSpriteTilesMain[file] = MapSprite_AllocTilesMain(size / TILE_BYTES + (s16)(size % TILE_BYTES != 0));
        image = gCharacterImages[file];
        request.src = image->pixels;
        request.dst = (sMapSpriteVideo.mainBase + sMapSpriteTilesMain[file]) * TILE_BYTES + HW_OBJ_VRAM;
        request.size = image->frameSize * image->frames;
        Video_QueueCopy(&request);
    }
    gCharacterImageUsers[file]++;
    return (s16)sMapSpriteTilesMain[file];
}

/* 0x021FF908 the same; the pictures of 16 colours become pictures of 256 with the colours of the palette */
s32 MapSprite_LoadImageSub(s32 kind, u16 palette)
{
    char path[24];
    VramRequest request = {0, 0, 0, 0, 0, 0, 0};
    char name[8];
    u32 file = gCharacterImageIds[kind].file;
    void *pixels;

    if (gCharacterImages[file] == 0) {
        gCharacterImageRows[file] = palette;
        OS_SPrintf(name, "%xc", file);
        String_Join(path, "/dat/mchr/", name);
        File_LoadCompressed(&gCharacterImages[file], path);
    }
    if (sMapSpriteTilesSub[file] == NOT_LOADED) {
        s32 dst = HW_DB_OBJ_VRAM;
        s16 size = gCharacterImages[file]->frameSize * gCharacterImages[file]->frames * 2;

        sMapSpriteTilesSub[file] = MapSprite_AllocTilesSub(size / TILE_BYTES + (s16)(size % TILE_BYTES != 0));
        pixels = Video_AllocForFrame(gCharacterImages[file]->frameSize * gCharacterImages[file]->frames * 2);
        Pixels_Expand4To8(gCharacterImages[file]->pixels, pixels, palette * ROW_COLORS,
                          gCharacterImages[file]->frameSize * gCharacterImages[file]->frames);
        request.src = pixels;
        dst += sMapSpriteTilesSub[file] * TILE_BYTES;
        request.dst = dst;
        request.size = gCharacterImages[file]->frameSize * gCharacterImages[file]->frames * 2;
        Video_QueueCopy(&request);
    }
    gCharacterImageUsers[file]++;
    return (s16)sMapSpriteTilesSub[file];
}

/* 0x021FFAC0 loads the animations of a kind or counts one more user of them */
void MapSprite_LoadAnim(s32 kind)
{
    char name[6];
    char path[26];
    u32 file = gCharacterAnimIds[kind].file;

    if (gCharacterAnims[file] == 0 && gCharacterAnimUsers[file] == 0) {
        OS_SPrintf(name, "%xa", file);
        String_Join(path, "/dat/mchr/", name);
        File_LoadCompressed(&gCharacterAnims[file], path);
    }
    gCharacterAnimUsers[file]++;
}

/* 0x021FFB4C the same for the colours, and gives them to the hardware */
void MapSprite_LoadPaletteSub(s32 kind, u16 palette)
{
    char name[6];
    char path[26];
    u32 file = gCharacterPaletteIds[kind].file;

    if (gCharacterPalettes[file].data == 0 && gCharacterPaletteUsers[file] == 0) {
        OS_SPrintf(name, "%xp", file);
        String_Join(path, "/dat/mchr/", name);
        gCharacterPalettes[file].size = File_LoadCompressed(&gCharacterPalettes[file].data, path);
    }
    Palette_LoadSub(palette * ROW_COLORS + COLORS_OBJ_EXT, ROW_COLORS, gCharacterPalettes[file].data);
    gCharacterPaletteUsers[file]++;
}

/* 0x021FFC08 one user less for the files of a kind; those without users are freed, the mask in any case */
void MapSprite_ReleaseFiles(s32 kind)
{
    void *data;
    u32 image;
    u32 anim;
    u32 palette;
    u32 mask;

    image = gCharacterImageIds[kind].file;
    anim = gCharacterAnimIds[kind].file;
    palette = gCharacterPaletteIds[kind].file;
    mask = gCharacterMaskIds[kind].file;
    gCharacterImageUsers[image]--;
    if (gCharacterImageUsers[image] <= 0) {
        gCharacterImageUsers[image] = 0;
        data = gCharacterImages[image];
        if (data != 0) {
            HeapFree(data);
            gCharacterImages[image] = 0;
            gCharacterImageRows[image] = NO_ROW;
        }
    }
    gCharacterAnimUsers[anim]--;
    if (gCharacterAnimUsers[anim] <= 0) {
        gCharacterAnimUsers[anim] = 0;
        data = gCharacterAnims[anim];
        if (data != 0) {
            HeapFree(data);
            gCharacterAnims[anim] = 0;
        }
    }
    gCharacterPaletteUsers[palette]--;
    if (gCharacterPaletteUsers[palette] <= 0) {
        gCharacterPaletteUsers[palette] = 0;
        data = gCharacterPalettes[palette].data;
        if (data != 0) {
            HeapFree(data);
            gCharacterPalettes[palette].data = 0;
            gCharacterPalettes[palette].size = 0;
        }
    }
    if (mask != NO_FILE && (data = gCharacterMasks[mask]) != 0) {
        HeapFree(data);
        gCharacterMasks[mask] = 0;
    }
}

/* 0x021FFDCC the record of a sprite, 0 with a wrong number */
void *MapSprite_GetMain(u32 slot)
{
    if (slot >= MAX_MAP_SPRITES) {
        return NULL;
    }
    return &sMapSpritesMain[slot];
}

/* 0x021FFDE8 */
void *MapSprite_GetSub(u32 slot)
{
    if (slot >= MAX_MAP_SPRITES) {
        return NULL;
    }
    return &sMapSpritesSub[slot];
}

/* 0x021FFE04 finds the frame of an animation for a time and answers its picture. *frame is the first frame of the file and becomes the
 * one that was found. Behind the last one the time starts again at 0. An animation ends with a frame of -1 */
s32 MapSprite_FindFrame(MapAnimFrame **frame, u16 pose, s16 *time)
{
    u16 k;
    u32 sum = 0;
    s32 now;
    MapAnimFrame *frames;
    u16 i = 0;

    while (1) {
        if (i == pose) {
            break;
        }
        if ((*frame)->picture == ANIM_END && (*frame)->time == ANIM_END) {
            i++;
        }
        *frame = *frame + 1;
    }
    now = *time;
    frames = *frame;
    k = 0;
    do {
        sum = (u16)(sum + frames[k].time);
        if (now < (s32)sum) {
            *frame = *frame + k;
            return (s16)(*frame)->picture;
        }
        k++;
    } while (!(frames[k].x == -1 && frames[k].y == -1 && frames[k].picture == ANIM_END && frames[k].time == ANIM_END));
    *time = 0;
    return (s16)(*frame)->picture;
}

/* 0x021FFEF0 the task of the main screen: draws the sprites and moves their animations on (DWDS tickMainMapSprites). */
void MapSprite_TaskMain(void)
{
    s32 i;
    GXOamEffect effect = GX_OAM_EFFECT_NONE;
    MapSprite *sprite;
    u16 kind;
    MapAnimFrame *frame;
    s16 x;
    s16 y;
    GXOamAttr attr;

    MapSprite_SortMain();
    for (i = 0; i < MAX_MAP_SPRITES; i++) {
        sprite = sMapSpriteOrderMain[i];
        if (!(sprite->flags & CHARACTER_IN_USE)) {
            break;
        }
        if (sprite->flags & CHARACTER_HIDDEN) {
            continue;
        }
        kind = sprite->kind;
        sprite->image = gCharacterImages[gCharacterImageIds[kind].file];
        sprite->anim = gCharacterAnims[gCharacterImageIds[kind].animFile];
        sprite->animFrame = sprite->anim->frames;
        sprite->frame = MapSprite_FindFrame(&sprite->animFrame, sprite->pose, &sprite->animTime);
        if (sprite->animTime == 0) {
            sprite->rounds++;
            if (sprite->rounds >= ROUNDS_TO_LIVE) {
                sprite->rounds = 0;
                MapSprite_DeleteLaterMain(sprite->slot);
            }
        }
        sprite->halfWidth = sprite->animFrame->width >> 1;
        sprite->halfHeight = sprite->animFrame->height >> 1;
        sprite->animTime++;
        frame = sprite->animFrame;
        x = sprite->x - gMapScrollMain.x.h.hi - frame->x;
        y = sprite->y - gMapScrollMain.y.h.hi - frame->y;
        if (x < -64 || x > SCREEN_WIDTH || y < -64 || y > SCREEN_HEIGHT) {
            continue;
        }
        switch (frame->flip) {
        case FLIP_NONE:
            effect = GX_OAM_EFFECT_NONE;
            break;
        case FLIP_LEFT_RIGHT:
            effect = GX_OAM_EFFECT_FLIP_H;
            break;
        case FLIP_TOP_BOTTOM:
            effect = GX_OAM_EFFECT_FLIP_V;
            break;
        case FLIP_BOTH:
            effect = GX_OAM_EFFECT_FLIP_HV;
            break;
        }
        G2_SetOBJAttr(&attr, x, y, sprite->priority, GX_OAM_MODE_NORMAL, FALSE, effect, sprite->shape,
                      GX_OAM_COLORMODE_256,
                      sprite->frame * sprite->tilesPerFrame + sprite->firstTile + sMapSpriteVideo.mainBase, sprite->palette >> 4);
        Oam_AddMain(&attr, sprite->order);
        sprite->drawnFrame = sprite->frame;
    }
    for (i = 0; i < MAX_MAP_SPRITES; i++) {
        if (sMapSpriteDeleteLaterMain[i] != 0) {
            sMapSpriteDeleteLaterMain[i] = 0;
            MapSprite_DeleteMain(i);
        }
    }
}

/* 0x02200138 the task of the sub screen (DWDS tickSubMapSprites). */
void MapSprite_TaskSub(void)
{
    s32 i;
    GXOamEffect effect = GX_OAM_EFFECT_NONE;
    MapSprite *sprite;
    u16 kind;
    MapAnimFrame *frame;
    s16 x;
    s16 y;
    GXOamAttr attr;

    MapSprite_SortSub();
    for (i = 0; i < MAX_MAP_SPRITES; i++) {
        sprite = sMapSpriteOrderSub[i];
        if (!(sprite->flags & CHARACTER_IN_USE) || (sprite->flags & CHARACTER_HIDDEN)) {
            continue;
        }
        kind = sprite->kind;
        sprite->image = gCharacterImages[gCharacterImageIds[kind].file];
        sprite->anim = gCharacterAnims[gCharacterImageIds[kind].animFile];
        sprite->animFrame = sprite->anim->frames;
        sprite->frame = MapSprite_FindFrame(&sprite->animFrame, sprite->pose, &sprite->animTime);
        if (sprite->animTime == 0) {
            sprite->rounds++;
            if (sprite->rounds >= ROUNDS_TO_LIVE) {
                sprite->rounds = 0;
                MapSprite_DeleteLaterSub(sprite->slot);
            }
        }
        sprite->halfWidth = sprite->animFrame->width >> 1;
        sprite->halfHeight = sprite->animFrame->height >> 1;
        sprite->animTime++;
        frame = sprite->animFrame;
        x = sprite->x - gMapScrollSub.x.h.hi - frame->x;
        y = sprite->y - gMapScrollSub.y.h.hi - frame->y;
        if (x < -64 || x > SCREEN_WIDTH || y < -64 || y > SCREEN_HEIGHT) {
            continue;
        }
        switch (frame->flip) {
        case FLIP_NONE:
            effect = GX_OAM_EFFECT_NONE;
            break;
        case FLIP_LEFT_RIGHT:
            effect = GX_OAM_EFFECT_FLIP_H;
            break;
        case FLIP_TOP_BOTTOM:
            effect = GX_OAM_EFFECT_FLIP_V;
            break;
        case FLIP_BOTH:
            effect = GX_OAM_EFFECT_FLIP_HV;
            break;
        }
        G2_SetOBJAttr(&attr, x, y, sprite->priority, GX_OAM_MODE_NORMAL, FALSE, effect, sprite->shape,
                      GX_OAM_COLORMODE_256,
                      sprite->frame * sprite->tilesPerFrame + sprite->firstTile + sMapSpriteVideo.subBase, sprite->palette >> 4);
        Oam_AddSub(&attr, sprite->order);
        sprite->drawnFrame = sprite->frame;
    }
    for (i = 0; i < MAX_MAP_SPRITES; i++) {
        if (sMapSpriteDeleteLaterSub[i] != 0) {
            sMapSpriteDeleteLaterSub[i] = 0;
            MapSprite_DeleteSub(i);
        }
    }
}

/* 0x02200380 sorts the sprites by y, free slots last */
void MapSprite_SortMain(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < MAX_MAP_SPRITES - 1; i++) {
        for (j = MAX_MAP_SPRITES - 1; i < j; j--) {
            s32 swap = 0;
            MapSprite *before = sMapSpriteOrderMain[j - 1];
            if ((before->flags & CHARACTER_IN_USE) == 0) {
                swap = 1;
            } else {
                MapSprite *sprite = sMapSpriteOrderMain[j];
                if ((sprite->flags & CHARACTER_IN_USE) != 0 && sprite->y < before->y) {
                    swap = 1;
                }
            }
            if (swap) {
                MapSprite *moved = sMapSpriteOrderMain[j];
                sMapSpriteOrderMain[j] = before;
                sMapSpriteOrderMain[j - 1] = moved;
            }
        }
    }
}

/* 0x0220042C */
void MapSprite_SortSub(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < MAX_MAP_SPRITES - 1; i++) {
        for (j = MAX_MAP_SPRITES - 1; i < j; j--) {
            s32 swap = 0;
            MapSprite *before = sMapSpriteOrderSub[j - 1];
            if ((before->flags & CHARACTER_IN_USE) == 0) {
                swap = 1;
            } else {
                MapSprite *sprite = sMapSpriteOrderSub[j];
                if ((sprite->flags & CHARACTER_IN_USE) != 0 && sprite->y < before->y) {
                    swap = 1;
                }
            }
            if (swap) {
                MapSprite *moved = sMapSpriteOrderSub[j];
                sMapSpriteOrderSub[j] = before;
                sMapSpriteOrderSub[j - 1] = moved;
            }
        }
    }
}

/* 0x022004D8 takes places in the sprite memory and answers the first, -1 if there is no room */
s32 MapSprite_AllocTilesMain(s16 count)
{
    s16 first = sMapSpriteVideo.mainUsed;

    sMapSpriteVideo.mainUsed = first + count;
    if (sMapSpriteVideo.mainUsed > sMapSpriteVideo.mainLimit) {
        sMapSpriteVideo.mainUsed -= count;
        return -1;
    }
    return first;
}

/* 0x02200510 gives the places from the first one on back, also those that were taken after them */
void MapSprite_FreeTilesMain(s16 first)
{
    if (sMapSpriteVideo.mainUsed > first) {
        sMapSpriteVideo.mainUsed = first;
    }
}

/* 0x02200528 */
s32 MapSprite_AllocTilesSub(s16 count)
{
    s16 first = sMapSpriteVideo.subUsed;

    sMapSpriteVideo.subUsed = first + count;
    if (sMapSpriteVideo.subUsed > sMapSpriteVideo.subLimit) {
        sMapSpriteVideo.subUsed -= count;
        return -1;
    }
    return first;
}

/* 0x02200560 */
void MapSprite_FreeTilesSub(s16 first)
{
    if (sMapSpriteVideo.subUsed > first) {
        sMapSpriteVideo.subUsed = first;
    }
}

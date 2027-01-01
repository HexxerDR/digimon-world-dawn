/* arm9 0x0206018C-0x0206700C: the characters on the maps: 48 records for the main screen and 48 for the sub screen, their graphics,
 * the tasks that draw them, and what they do by themselves (follow the player, wander, walk to a place, run a list of commands).
 * Menus use them too, to show Digimon.
 *   .rodata 0x021191DC  .data 0x02125100-0x02125178  .bss 0x02170F38-0x0217EA10
 * Compiler flag: -ipa file. The ROM reaches the variables in front from the address of the start of the .bss.
 *   Character_...       one character; "slot" is its number in the list of its screen, "kind" the number of its graphics
 *   CharacterWalk_...   a walk to a place (action 5, and inside a path)
 *   CharacterPath_...   write the list of commands of action 6
 *   CharacterTiles_...  the sprite memory of the characters
 *   Camera_...          the map follows a character
 * Main and Sub in a name: the screen. A role (the flags CHARACTER_ROLE) says what a character is, an action (ACTION_...) what it
 * does right now. The words are those of the script commands. A name that is not proven has "guess" in its comment. */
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
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/script.h"

/* ---- constants ---- */

/* MapCharacter.action: index into sCharacterActions */
enum {
    ACTION_NONE = -1,
    ACTION_IDLE = 0,
    ACTION_PLAYER = 1,
    ACTION_FOLLOWER = 2,
    ACTION_STANDING = 3,
    ACTION_WANDER = 4,
    ACTION_WALK = 5,
    ACTION_PATH = 6
};

/* answer of CharacterWalk_Step */
enum {
    REACHED_Y = 1,
    REACHED_X = 2,
    REACHED_GOAL = 3
};

/* commands of a path, with their operands */
enum {
    PATH_END = -1,
    PATH_WALK = 0,              /* mode, x, y, speed */
    PATH_WALK_BY = 1,           /* the same; the place was worked out when the command was written */
    PATH_WAIT_WALK = 2,
    PATH_WAIT = 3,              /* frames */
    PATH_SIDES = 4,             /* SIDE_... */
    PATH_TURN_ON = 5,
    PATH_TURN_OFF = 6,
    PATH_POSE = 7,              /* pose */
    PATH_ANIM_ON = 8,
    PATH_ANIM_OFF = 9,
    PATH_FRAME = 10,            /* frame */
    PATH_TIMED_WALK = 11,       /* mode, x, y, frames */

    PATH_FOR_EVER = -1          /* CharacterPath.loops */
};

enum {
    TRAIL_STEPS = 80,
    FOLLOWERS = 3,

    TILE_UNIT_BYTES = 128,
    TILE_UNITS = 0x300,         /* sprite memory for the characters, in units of 128 bytes */
    ROW_COLORS = 16,            /* colours of a palette row */
    DEFAULT_ORDER = 64,         /* MapCharacter.order */

    ONE_PIXEL = 0x10000,        /* velX, velY: one pixel in a frame */

    NO_CHARACTER = 0xffff,      /* sPathCharacterMain, sPathCharacterSub, SavedCharacter.kind */
    NO_SHADOW = 0xffff,         /* MapAnimFile.shadow, MapCharacter.shadowKind */
    NO_MASK = 0xffff,
    NO_ROW = 0xff,              /* gCharacterImageRows */

    FIRST_SHADOW_KIND = 0x382,
    SHADOW_PALETTE = 0x2f,

    MAX_CALLBACKS = 3,

    ANIM_END = 0xffff,          /* MapAnimFrame.picture and .time: end of an animation */
    ANIM_FILE_END = 0xfffe      /* end of the file */
};

/* ---- types ---- */

typedef struct MapCharacter MapCharacter;

/* The last 80 steps of the player, read by the three characters that follow. */
typedef struct CharacterTrail {
    s32 x[TRAIL_STEPS];     /* 0x000 */
    s32 y[TRAIL_STEPS];     /* 0x140 */
    u16 pose[TRAIL_STEPS];  /* 0x280 */
    u16 lag[FOLLOWERS];     /* 0x320: how many steps each one is behind */
    u16 spacing;            /* 0x326: distance between two of them, 10 to 20; lag moves there one step at a time */
    u32 steps;              /* 0x328 */
} CharacterTrail;

/* Palette of one character while it blinks (buffer of an entry in MapCharacter.callbacks). */
typedef struct CharacterBlink {
    MapCharacter *owner;    /* 0x00 */
    u16 saved[ROW_COLORS];  /* 0x04: the colours as they were */
    u16 colors[ROW_COLORS]; /* 0x24: as they are shown */
    u16 blinkColor;         /* 0x44: added sixteen times and taken away again */
    u16 addedColor;         /* 0x46: what is added to all colours in this frame */
    s16 level;              /* 0x48 */
    s16 step;               /* 0x4a: 1 or -1 */
} CharacterBlink;

/* CallbackEntry of background_loading.c */
typedef struct BlinkCallback {
    void (*update)(s32, CharacterBlink *);
    s32 destroy;
    CharacterBlink *buffer; /* 0x08 */
    s32 flags;
} BlinkCallback;

/* What a character does by itself. All of them start with the character and stand in the same place (MapCharacter + 0xf0). */
typedef struct CharacterFollow {
    MapCharacter *owner;    /* 0x00 */
    CharacterTrail *trail;  /* 0x04 */
} CharacterFollow;

typedef struct CharacterWander {
    MapCharacter *owner;    /* 0x00 */
    s32 timer;              /* 0x04 */
    s16 left;               /* 0x08 */
    s16 top;                /* 0x0a */
    s16 right;              /* 0x0c */
    s16 bottom;             /* 0x0e */
    u16 stopped;            /* 0x10 */
} CharacterWander;

typedef struct CharacterWalk {
    MapCharacter *owner;    /* 0x00 */
    CharacterTrail *trail;  /* 0x04 */
    s16 startX;             /* 0x08 */
    s16 startY;             /* 0x0a */
    s16 goalX;              /* 0x0c */
    s16 goalY;              /* 0x0e */
    s32 stepX;              /* 0x10: WALK_STRAIGHT only: way of one frame at speed 1 */
    s32 stepY;              /* 0x14 */
    s16 signX;              /* 0x18: 1 = to the right, -1 = to the left, 0 = neither */
    s16 signY;              /* 0x1a */
    s32 resumeAction;       /* 0x1c: action that goes on behind the walk, ACTION_PLAYER or ACTION_FOLLOWER, else ACTION_NONE */
    u8 mode;                /* 0x20: WALK_EIGHT_WAYS, WALK_STRAIGHT */
    s8 speed;               /* 0x21 */
} CharacterWalk;

typedef struct CharacterPath {
    MapCharacter *owner;    /* 0x00 */
    CharacterWalk walk;     /* 0x04 */
    s16 loops;              /* 0x28: PATH_FOR_EVER; any other number from 1 on = once */
    s16 loopsDone;          /* 0x2a */
    s16 position;           /* 0x2c: the next command */
    s16 end;                /* 0x2e: where the next command is written */
    s16 wait;               /* 0x30: frames waited */
    u8 list;                /* 0x32: list in sPaths */
} CharacterPath;

/* One character on the map, 0x130 bytes. */
struct MapCharacter {
    Split32 x;              /* 0x00: middle of the feet, on the map */
    Split32 y;              /* 0x04 */
    Split32 lastX;          /* 0x08 */
    Split32 lastY;          /* 0x0c */
    s32 velX;               /* 0x10: way of this frame */
    s32 velY;               /* 0x14 */
    s16 markedX;            /* 0x18: the place that is marked in the collision map */
    s16 markedY;            /* 0x1a */
    s16 speed;              /* 0x1c: pixels in a frame */
    u16 kind;               /* 0x1e: number of its graphics, row of gCharacterImageIds */
    s32 slot;               /* 0x20 */
    u32 flags;              /* 0x24: CHARACTER_... */
    u8 unmark;              /* 0x28: 1 = the next move takes the marked place away although the character is not solid any more */
    u8 layer;               /* 0x29: number of the collision map that stops it; nothing in this file sets it */
    s16 halfWidth;          /* 0x2a: half the size of the frame that is shown; also the box for collisions */
    s16 halfHeight;         /* 0x2c */
    s16 firstHalfWidth;     /* 0x2e: half the size of the first frame; nothing in this file reads it */
    s16 firstHalfHeight;    /* 0x30: the same */
    u8 pad32[2];
    BlinkCallback callbacks[MAX_CALLBACKS + 1];     /* 0x34: three and the end mark */
    s16 frame;              /* 0x74: number of the picture */
    s16 drawnFrame;         /* 0x76: the one in the sprite memory */
    s16 animTime;           /* 0x78 */
    s16 pose;               /* 0x7a: number of the animation, POSE_... */
    s32 shape;              /* 0x7c: OAM_SIZE_... */
    s32 drawMode;           /* 0x80: 0 = normal, 1 = half transparent */
    u16 priority;           /* 0x84: against the backgrounds */
    u16 order;              /* 0x86: among the sprites */
    u16 firstTile;          /* 0x88: place in the sprite memory, units of 128 bytes */
    u16 unused8A;           /* 0x8a: only set to 0 */
    u16 palette;            /* 0x8c: palette row */
    u16 stepTime;           /* 0x8e: Character_UpdateAreasMain counts the frames of a walk for the step effect */
    MapImage *image;        /* 0x90 */
    MapAnimFile *anim;      /* 0x94 */
    MapAnimFrame *animFrame;        /* 0x98: the frame that is shown */
    SizedFile *paletteFile; /* 0x9c */
    u8 sides;               /* 0xa0: SIDE_..., where it looks */
    u8 padA1[5];
    s16 shadowX;            /* 0xa6: the shadow, a second picture in front of which the character stands */
    u8 padA8[2];
    s16 shadowY;            /* 0xaa */
    u8 padAC[0x12];
    u16 shadowKind;         /* 0xbe: NO_SHADOW = none */
    s16 shadowFrame;        /* 0xc0 */
    s16 shadowDrawnFrame;   /* 0xc2 */
    s16 shadowTime;         /* 0xc4 */
    u16 shadowPose;         /* 0xc6 */
    s32 shadowShape;        /* 0xc8 */
    u16 shadowPriority;     /* 0xcc */
    u16 shadowOrder;        /* 0xce */
    u16 shadowTile;         /* 0xd0 */
    u16 unusedD2;           /* 0xd2: only set to 0 */
    u16 shadowPalette;      /* 0xd4 */
    u8 padD6[2];
    MapImage *shadowImage;  /* 0xd8 */
    MapAnimFile *shadowAnim;        /* 0xdc */
    MapAnimFrame *shadowAnimFrame;  /* 0xe0 */
    SizedFile *shadowPaletteFile;   /* 0xe4 */
    u8 padE8[4];
    union {
        s32 action;         /* 0xec: ACTION_... */
        struct {
            s32 number;     /* the same as action */
            union {         /* 0xf0: what belongs to the action */
                CharacterFollow follow;     /* player, follower; of a standing character only the owner */
                CharacterWander wander;
                CharacterWalk walk;
                CharacterPath path;
            } as;
        } act;
        SavedCharacterAct saved;    /* the same as one block: Character_SaveAll saves it, Character_RestoreAll reads it back */
    };
};

/* What Video_QueueCopy puts into the queue of copies to video memory. */
typedef struct VramRequest {
    u16 flags;
    u16 flagsHigh;          /* the upper half of the flags, which are 32 bits in sprites.c */
    void *src;              /* 0x04 */
    u32 dst;                /* 0x08 */
    s32 dstTile;
    s32 rows;
    u16 size;               /* 0x14 */
    u16 pad;
} VramRequest;

/* A task, as far as this file writes it. */
typedef struct Task {
    u8 pad0[0x10];
    void (*onEnd)(void);    /* 0x10 */
} Task;

/* NitroSDK nitro/gx/g2_oam.h */
#define GX_OAM_MODE_BITMAPOBJ 3
#define GX_OAM_EFFECT_NONE 0x00000000
#define GX_OAM_EFFECT_FLIP_H 0x10000000
#define GX_OAM_EFFECT_FLIP_V 0x20000000
#define GX_OAM_EFFECT_FLIP_HV 0x30000000
#define GX_OAM_EFFECT_AFFINE 0x00000100
#define GX_OAM_EFFECT_AFFINE_DOUBLE 0x00000300
#define GX_OAM_COLORMODE_256 1

static inline void G2_SetOBJAttr(GXOamAttr *oam, int x, int y, int priority, int mode, BOOL mosaic, int effect,
                                 int shape, int color, int charName, int cParam, int rsParam)
{
#define G2_SET_OBJ_ATTR_AFMODE_AFFINE_() (rsParam << 25) |
#define G2_SET_OBJ_ATTR_AFMODE_NORMAL_()
#define G2_SET_OBJ_ATTR_CLMODE_CHARACTOR_() (color << 13) |
#define G2_SET_OBJ_ATTR_CLMODE_BITMAP_()
#define G2_SET_OBJ_ATTR_(af_t, bm_t) \
    oam->attr01 = (u32)(G2_SET_OBJ_ATTR_AFMODE_##af_t##_() \
                        G2_SET_OBJ_ATTR_CLMODE_##bm_t##_() \
                        ((y & 0xff) << 0) | \
                        (mode << 10) | \
                        (mosaic << 12) | \
                        shape | \
                        ((x & 0x1ff) << 16) | \
                        effect);

    if (GX_OAM_EFFECT_AFFINE == effect || GX_OAM_EFFECT_AFFINE_DOUBLE == effect) {
        if (GX_OAM_MODE_BITMAPOBJ == mode) {
            G2_SET_OBJ_ATTR_(AFFINE, BITMAP);
        } else {
            G2_SET_OBJ_ATTR_(AFFINE, CHARACTOR);
        }
    } else {
        if (GX_OAM_MODE_BITMAPOBJ == mode) {
            G2_SET_OBJ_ATTR_(NORMAL, BITMAP);
        } else {
            G2_SET_OBJ_ATTR_(NORMAL, CHARACTOR);
        }
    }
    oam->attr2 = (u16)((charName << 0) | (priority << 10) | (cParam << 12));
}

/* ---- the functions of this file (the others stand in the shared headers) ---- */

void Character_ClearFlagsMain(u32 slot, u32 mask);
s16 Character_LoadImageMain(s32 kind, s32 palette);
s16 Character_LoadImageSub(s32 kind, s32 palette);
void Character_LoadAnim(u16 kind);
void Character_LoadPaletteMain(u16 kind, s32 palette);
void Character_LoadPaletteSub(u16 kind, s32 palette);
void Character_LoadMask(u16 kind);
void Character_ReleaseFiles(s32 kind);
MapAnimFrame *CharacterAnim_GetFrame(MapAnimFile *file, u16 anim, s16 *time);
void Character_MoveMain(MapCharacter *character);
void Character_ClearCollisionMain(MapCharacter *character);
void Character_ClearCollisionSub(MapCharacter *character);
void Character_MoveSub(MapCharacter *character);
s32 Character_SteerByKeys(MapCharacter *character);
void Character_SteerPlayer(MapCharacter *character);
void Character_UpdateSides(MapCharacter *character);
void Character_UpdatePose(MapCharacter *character);
void Character_TaskMain(void);
void Character_TaskSub(void);
void Character_SortMain(void);
void Character_SortSub(void);
void Character_ActIdle(MapCharacter *character);
void Character_StartPlayer(MapCharacter *character);
void Character_ActPlayer(MapCharacter *player);
void Character_StartFollower(MapCharacter *character);
void Character_ActFollower(MapCharacter *character);
void Character_ActStanding(MapCharacter *character);
void Character_ActWander(MapCharacter *character);
void CharacterWalk_Start(CharacterWalk *walk, MapCharacter *character, u8 mode, s16 x, s16 y, s8 speed);
void CharacterWalk_StartTimed(CharacterWalk *walk, MapCharacter *character, u8 mode, s16 x, s16 y, s8 frames);
u8 CharacterWalk_Step(CharacterWalk *walk);
void Character_ActWalk(MapCharacter *character);
void Character_ResumeRole(MapCharacter *character);
void Character_ActPath(MapCharacter *character);
void Character_BlinkCallbackMain(s32 unused, CharacterBlink *blink);
void Character_BlinkCallbackSub(s32 unused, CharacterBlink *blink);
s16 CharacterTiles_AllocMain(s16 count);
void CharacterTiles_FreeMain(s16 tile);
s16 CharacterTiles_AllocSub(s16 count);
void CharacterTiles_FreeSub(s16 tile);

/* ---- tables and variables ---- */

/* The compiler sorts all variables of the file by size (-ipa file); the order inside one size follows from the order here. */
char sImagePakMain[0x14] = "/dat/MCHR_CHR.PAK";     /* 0x02125100 */
char sAnimPak[0x14] = "/dat/MCHR_ANM.PAK";          /* 0x02125128 */
char sPalettePakMain[0x14] = "/dat/MCHR_PAL.PAK";   /* 0x0212513C */
char sPalettePakSub[0x14] = "/dat/MCHR_PAL.PAK";    /* 0x02125150 */
char sImagePakSub[0x14] = "/dat/MCHR_CHR.PAK";      /* 0x02125114 */
char sMaskPak[0x14] = "/dat/MCHR_HIT.PAK";          /* 0x02125164 */

/* 0x021191DC by MapCharacter.action */
void (*const sCharacterActions[7])(MapCharacter *) = {
    Character_ActIdle, Character_ActPlayer, Character_ActFollower, Character_ActStanding,
    Character_ActWander, Character_ActWalk, Character_ActPath,
};

s16 sTilesEndSub;                       /* 0x02170F38: sub screen: size of the characters' sprite memory (units of 128 bytes) */
s16 sTilesUsedMain;                     /* 0x02170F3C: main screen: units that are given out */
u16 sTouchedCharacter;                  /* 0x02170F42: slot of the character that was spoken to; nothing reads it */
u16 sPathCharacterSub;                  /* 0x02170F3E: sub screen: slot whose path is being written, NO_CHARACTER = none */
s16 sTilesUsedSub;                      /* 0x02170F40: sub screen: units that are given out */
s16 sTilesEndMain;                      /* 0x02170F48: main screen: size */
s16 sFirstTileSub;                      /* 0x02170F46: sub screen: where that memory begins */
u16 sPathCharacterMain;                 /* 0x02170F44: main screen: slot whose path is being written */
s16 sFirstTileMain;                     /* 0x02170F4A: main screen: where the memory begins */
s16 sPaths[8][0x100];                   /* 0x02173DC0: lists of commands, PATH_... */
SizedFile gCharacterPalettes[906];      /* 0x02174DC0 */
MapCharacter sCharactersMain[0x30];     /* 0x0217A310 */
MapCharacter gCharactersSub[0x30];      /* 0x02176A10 */
u8 gCharacterImageRows[890];            /* 0x0217DF8C: palette row the picture was loaded for, NO_ROW = none */
s8 gCharacterAnimUsers[890];            /* 0x0217DC10 */
s8 gCharacterPaletteUsers[906];         /* 0x0217E684 */
s8 gCharacterImageUsers[890];           /* 0x0217E308 */
CharacterTrail sPlayerTrail;            /* 0x021710DC */
MapImage *gCharacterImages[890];        /* 0x02172FD8 */
MapAnimFile *gCharacterAnims[890];      /* 0x021721F0 */
MapMask *gCharacterMasks[890];          /* 0x02171408 */
MapCharacter *sDrawListMain[0x30];      /* 0x0217101C: main screen, in the order of drawing */
MapCharacter *sDrawListSub[0x30];       /* 0x02170F5C: sub screen, in the order of drawing */
s32 sTaskSub;                           /* 0x02170F58: task of the sub screen, NO_TASK = none */
s32 sTaskMain;                          /* 0x02170F54: task of the main screen, NO_TASK = none */

/* ---- functions ---- */

/* 0x0206018C Empties both lists of characters, the loaded files and the paths */
void Character_InitAll(void)
{
    /* The ROM has these three among the variables of the file, but no function reads or writes them. A variable that nobody
       uses keeps its place there only when it is a static of a function. UNDECIDABLE: which function; nothing refers to them.
       The names are guesses. */
    static s16 sUnusedHalfword;         /* 0x02170F3A */
    static s32 sUnusedWord1;            /* 0x02170F4C */
    static s32 sUnusedWord2;            /* 0x02170F50 */
    s32 i;

    memset(sPaths, PATH_END, sizeof(sPaths));
    __clear(sCharactersMain, sizeof(sCharactersMain));
    for (i = 0; i < MAX_CHARACTERS; i++) {
        sDrawListMain[i] = &sCharactersMain[i];
    }
    __clear(gCharactersSub, sizeof(gCharactersSub));
    for (i = 0; i < MAX_CHARACTERS; i++) {
        sDrawListSub[i] = &gCharactersSub[i];
    }
    __clear(gCharacterImages, sizeof(gCharacterImages));
    memset(gCharacterImageUsers, 0, sizeof(gCharacterImageUsers));
    memset(gCharacterImageRows, NO_ROW, sizeof(gCharacterImageRows));
    __clear(gCharacterAnims, sizeof(gCharacterAnims));
    memset(gCharacterAnimUsers, 0, sizeof(gCharacterAnimUsers));
    __clear(gCharacterPalettes, sizeof(gCharacterPalettes));
    memset(gCharacterPaletteUsers, 0, sizeof(gCharacterPaletteUsers));
    __clear(gCharacterMasks, sizeof(gCharacterMasks));
    sTaskMain = NO_TASK;
    sTaskSub = NO_TASK;
    sPathCharacterMain = NO_CHARACTER;
    sPathCharacterSub = NO_CHARACTER;
    sTilesUsedMain = 0;
    sTilesUsedSub = 0;
    sFirstTileMain = -1;
    sFirstTileSub = -1;
    sTilesEndMain = TILE_UNITS;
    sTilesEndSub = TILE_UNITS;
}

/* 0x020603A0 Starts the task of the main screen and takes the sprite memory */
void Character_StartMain(void)
{
    Task *task = Task_Create(Character_TaskMain, 0x121);
    s32 id = Task_GetId(task);
    sTaskMain = id;
    task->onEnd = 0;
    sTilesEndMain = TILE_UNITS;
    sFirstTileMain = Video_AllocTilesMain(BG_SPRITES, TILE_UNITS);
}

/* 0x020603F0 the same for the sub screen */
void Character_StartSub(void)
{
    Task *task = Task_Create(Character_TaskSub, 0x121);
    s32 id = Task_GetId(task);
    sTaskSub = id;
    task->onEnd = 0;
    sTilesEndSub = TILE_UNITS;
    sFirstTileSub = Video_AllocTilesSub(BG_SPRITES, TILE_UNITS);
}

/* 0x02060440 Character_StartMain with another size of sprite memory, in units of 128 bytes */
void Character_StartSizedMain(s32 tiles)
{
    Task *task = Task_Create(Character_TaskMain, 0x121);
    sTaskMain = Task_GetId(task);
    task->onEnd = 0;
    sTilesEndMain = tiles;
    sFirstTileMain = Video_AllocTilesMain(BG_SPRITES, tiles);
}

/* 0x02060494 the same for the sub screen */
void Character_StartSizedSub(s32 tiles)
{
    Task *task = Task_Create(Character_TaskSub, 0x121);
    sTaskSub = Task_GetId(task);
    task->onEnd = 0;
    sTilesEndSub = tiles;
    sFirstTileSub = Video_AllocTilesSub(BG_SPRITES, tiles);
}

/* 0x020604E8 Ends the task and gives the sprite memory back; the characters stay in their list */
void Character_StopMain(void)
{
    s32 id = sTaskMain;

    if (id == NO_TASK) {
        return;
    }
    Task_EndById(id);
    sTaskMain = NO_TASK;
    Video_FreeTilesMain(BG_SPRITES, sFirstTileMain);
}

/* 0x02060524 the same for the sub screen */
void Character_StopSub(void)
{
    s32 id = sTaskSub;

    if (id == NO_TASK) {
        return;
    }
    Task_EndById(id);
    sTaskSub = NO_TASK;
    Video_FreeTilesSub(BG_SPRITES, sFirstTileSub);
}

/* 0x02060560 New character on the main screen, in the last free slot; returns the slot. Without a free slot the result is not set
 * (i ends at -1, the test asks for 0x30). */
s32 Character_CreateMain(u16 kind, s16 x, s16 y, u16 palette)
{
    s32 i;
    MapCharacter *place;
    s32 slot;
    MapCharacter *character;
    u32 tile;
    MapConfig *config;

    kind = Player_GetCharacter(kind);
    place = &sCharactersMain[MAX_CHARACTERS - 1];
    i = MAX_CHARACTERS - 1;
    for (;;) {
        if ((place->flags & CHARACTER_IN_USE) == 0) {
            slot = i;
            break;
        }
        place--;
        i--;
        if (i < 0) {
            break;
        }
    }
    if (i == MAX_CHARACTERS) {
        return -1;
    }

    character = sCharactersMain + slot;
    character->x.h.hi = x;
    character->y.h.hi = y;
    character->kind = kind;
    character->slot = slot;
    character->pose = POSE_DOWN;
    character->animTime = 0;
    character->flags |= CHARACTER_IN_USE;
    tile = Character_LoadImageMain(kind, palette);
    character->unused8A = 0;
    character->firstTile = tile;
    character->stepTime = 0;
    character->drawMode = 0;
    character->action = ACTION_IDLE;
    Character_LoadAnim(kind);
    Character_LoadPaletteMain(kind, palette);
    Character_LoadMask(kind);

    character->image = gCharacterImages[gCharacterImageIds[character->kind].file];
    character->anim = gCharacterAnims[gCharacterAnimIds[character->kind].file];
    character->animFrame = character->anim->frames;
    character->paletteFile = &gCharacterPalettes[gCharacterPaletteIds[character->kind].file];

    character->firstHalfWidth = character->animFrame->width >> 1;
    character->firstHalfHeight = character->animFrame->height >> 1;
    character->halfWidth = character->animFrame->width >> 1;
    character->halfHeight = character->animFrame->height >> 1;

    switch (character->anim->shape) {
    case 0:
        character->shape = OAM_SIZE_8X8;
        break;
    case 1:
        character->shape = OAM_SIZE_16X16;
        break;
    case 2:
        character->shape = OAM_SIZE_32X32;
        break;
    case 3:
        character->shape = OAM_SIZE_64X64;
        break;
    case 4:
        character->shape = OAM_SIZE_16X8;
        break;
    case 5:
        character->shape = OAM_SIZE_32X8;
        break;
    case 6:
        character->shape = OAM_SIZE_32X16;
        break;
    case 7:
        character->shape = OAM_SIZE_64X32;
        break;
    case 8:
        character->shape = OAM_SIZE_8X16;
        break;
    case 9:
        character->shape = OAM_SIZE_8X32;
        break;
    case 10:
        character->shape = OAM_SIZE_16X32;
        break;
    case 11:
        character->shape = OAM_SIZE_32X64;
        break;
    default:
        character->shape = OAM_SIZE_8X8;
        break;
    }

    character->animFrame = CharacterAnim_GetFrame(character->anim, character->pose, &character->animTime);
    character->frame = character->animFrame->picture;
    character->drawnFrame = -1;
    config = gMapConfigMain;
    character->palette = palette;
    character->priority = config != 0 ? config->characterPriority : 3;
    character->order = DEFAULT_ORDER;
    CallbackList_Init(character->callbacks, MAX_CALLBACKS);
    character->shadowKind = NO_SHADOW;

    if (character->anim->shadow != NO_SHADOW) {
        character->shadowX = x;
        character->shadowY = y + character->halfHeight;
        character->shadowKind = character->anim->shadow + FIRST_SHADOW_KIND;
        character->shadowPose = 0;
        character->shadowTime = 0;
        tile = Character_LoadImageMain(character->shadowKind, SHADOW_PALETTE);
        character->unusedD2 = 0;
        character->shadowTile = tile;
        Character_LoadAnim((u16)(character->anim->shadow + FIRST_SHADOW_KIND));
        Character_LoadPaletteMain((u16)(character->anim->shadow + FIRST_SHADOW_KIND), SHADOW_PALETTE);
        Character_LoadMask((u16)(character->anim->shadow + FIRST_SHADOW_KIND));

        character->shadowImage = gCharacterImages[gCharacterImageIds[character->shadowKind].file];
        character->shadowAnim = gCharacterAnims[gCharacterAnimIds[character->shadowKind].file];
        character->shadowAnimFrame = character->shadowAnim->frames;
        character->shadowPaletteFile = &gCharacterPalettes[gCharacterPaletteIds[character->shadowKind].file];

        switch (character->shadowAnim->shape) {
        case 0:
            character->shadowShape = OAM_SIZE_8X8;
            break;
        case 1:
            character->shadowShape = OAM_SIZE_16X16;
            break;
        case 2:
            character->shadowShape = OAM_SIZE_32X32;
            break;
        case 3:
            character->shadowShape = OAM_SIZE_64X64;
            break;
        case 4:
            character->shadowShape = OAM_SIZE_16X8;
            break;
        case 5:
            character->shadowShape = OAM_SIZE_32X8;
            break;
        case 6:
            character->shadowShape = OAM_SIZE_32X16;
            break;
        case 7:
            character->shadowShape = OAM_SIZE_64X32;
            break;
        case 8:
            character->shadowShape = OAM_SIZE_8X16;
            break;
        case 9:
            character->shadowShape = OAM_SIZE_8X32;
            break;
        case 10:
            character->shadowShape = OAM_SIZE_16X32;
            break;
        case 11:
            character->shadowShape = OAM_SIZE_32X64;
            break;
        default:
            character->shadowShape = OAM_SIZE_8X8;
            break;
        }

        character->shadowAnimFrame = CharacterAnim_GetFrame(character->shadowAnim, character->shadowPose, &character->shadowTime);
        character->shadowFrame = character->shadowAnimFrame->picture;
        character->shadowDrawnFrame = -1;
        character->shadowPalette = SHADOW_PALETTE;
        config = gMapConfigMain;
        character->shadowPriority = config != 0 ? config->characterPriority : 3;
        character->shadowOrder = character->order + 1;
    }
    return slot;
}

/* 0x02060A74 The same for the sub screen. The colours of the shadow go to the main screen, though. */
s32 Character_CreateSub(u16 kind, s16 x, s16 y, u16 palette)
{
    s32 slot;
    MapCharacter *character;
    s32 i;
    MapCharacter *place;
    u32 tile;
    MapConfig *config;

    kind = Player_GetCharacter(kind);

    i = MAX_CHARACTERS - 1;
    place = &gCharactersSub[MAX_CHARACTERS - 1];
    for (;;) {
        if (!(place->flags & CHARACTER_IN_USE)) {
            slot = i;
            break;
        }
        place--;
        i--;
        if (i < 0) {
            break;
        }
    }
    if (i == MAX_CHARACTERS) {
        return -1;
    }

    character = gCharactersSub + slot;
    character->x.h.hi = x;
    character->y.h.hi = y;
    character->kind = kind;
    character->slot = slot;
    character->pose = POSE_DOWN;
    character->animTime = 0;
    character->flags |= CHARACTER_IN_USE;
    character->stepTime = 0;
    character->drawMode = 0;
    tile = Character_LoadImageSub(kind, palette);
    character->unused8A = 0;
    character->firstTile = tile;

    character->image = gCharacterImages[gCharacterImageIds[character->kind].file];
    Character_LoadAnim(kind);

    character->anim = gCharacterAnims[gCharacterAnimIds[character->kind].file];
    character->animFrame = character->anim->frames;
    character->firstHalfWidth = character->animFrame->width >> 1;
    character->firstHalfHeight = character->animFrame->height >> 1;
    character->halfWidth = character->animFrame->width >> 1;
    character->halfHeight = character->animFrame->height >> 1;

    Character_LoadPaletteSub(kind, palette);

    character->paletteFile = &gCharacterPalettes[gCharacterPaletteIds[character->kind].file];
    Character_LoadMask(kind);

    switch (character->anim->shape) {
    case 0:
        character->shape = OAM_SIZE_8X8;
        break;
    case 1:
        character->shape = OAM_SIZE_16X16;
        break;
    case 2:
        character->shape = OAM_SIZE_32X32;
        break;
    case 3:
        character->shape = OAM_SIZE_64X64;
        break;
    case 4:
        character->shape = OAM_SIZE_16X8;
        break;
    case 5:
        character->shape = OAM_SIZE_32X8;
        break;
    case 6:
        character->shape = OAM_SIZE_32X16;
        break;
    case 7:
        character->shape = OAM_SIZE_64X32;
        break;
    case 8:
        character->shape = OAM_SIZE_8X16;
        break;
    case 9:
        character->shape = OAM_SIZE_8X32;
        break;
    case 10:
        character->shape = OAM_SIZE_16X32;
        break;
    case 11:
        character->shape = OAM_SIZE_32X64;
        break;
    default:
        character->shape = OAM_SIZE_8X8;
        break;
    }

    character->animFrame = CharacterAnim_GetFrame(character->anim, character->pose, &character->animTime);
    character->frame = character->animFrame->picture;
    character->drawnFrame = -1;
    character->palette = palette;

    config = gMapConfigSub;
    character->priority = (config != 0) ? config->characterPriority : 3;
    character->order = DEFAULT_ORDER;
    character->action = ACTION_IDLE;
    CallbackList_Init(character->callbacks, MAX_CALLBACKS);

    character->shadowKind = NO_SHADOW;
    if (character->anim->shadow != NO_SHADOW) {
        character->shadowX = x;
        character->shadowY = y + character->halfHeight;
        character->shadowKind = character->anim->shadow + 0x82 + 0x300;     /* FIRST_SHADOW_KIND in two parts, as in the ROM */
        character->shadowPose = 0;
        character->shadowTime = 0;

        tile = Character_LoadImageSub(character->shadowKind, SHADOW_PALETTE);
        character->unusedD2 = 0;
        character->shadowTile = tile;

        Character_LoadAnim((u16)(character->anim->shadow + 0x82 + 0x300));
        Character_LoadPaletteMain((u16)(character->anim->shadow + 0x82 + 0x300), SHADOW_PALETTE);
        Character_LoadMask((u16)(character->anim->shadow + 0x82 + 0x300));

        character->shadowImage = gCharacterImages[gCharacterImageIds[character->shadowKind].file];
        character->shadowAnim = gCharacterAnims[gCharacterAnimIds[character->shadowKind].file];
        character->shadowAnimFrame = character->shadowAnim->frames;
        character->shadowPaletteFile = &gCharacterPalettes[gCharacterPaletteIds[character->shadowKind].file];

        switch (character->shadowAnim->shape) {
        case 0:
            character->shadowShape = OAM_SIZE_8X8;
            break;
        case 1:
            character->shadowShape = OAM_SIZE_16X16;
            break;
        case 2:
            character->shadowShape = OAM_SIZE_32X32;
            break;
        case 3:
            character->shadowShape = OAM_SIZE_64X64;
            break;
        case 4:
            character->shadowShape = OAM_SIZE_16X8;
            break;
        case 5:
            character->shadowShape = OAM_SIZE_32X8;
            break;
        case 6:
            character->shadowShape = OAM_SIZE_32X16;
            break;
        case 7:
            character->shadowShape = OAM_SIZE_64X32;
            break;
        case 8:
            character->shadowShape = OAM_SIZE_8X16;
            break;
        case 9:
            character->shadowShape = OAM_SIZE_8X32;
            break;
        case 10:
            character->shadowShape = OAM_SIZE_16X32;
            break;
        case 11:
            character->shadowShape = OAM_SIZE_32X64;
            break;
        default:
            character->shadowShape = OAM_SIZE_8X8;
            break;
        }

        character->shadowAnimFrame = CharacterAnim_GetFrame(character->shadowAnim, character->shadowPose, &character->shadowTime);
        character->shadowFrame = character->shadowAnimFrame->picture;
        character->shadowDrawnFrame = -1;
        character->shadowPalette = SHADOW_PALETTE;

        config = gMapConfigSub;
        character->shadowPriority = (config != 0) ? config->characterPriority : 3;
        character->shadowOrder = character->order + 1;
    }
    return slot;
}

/* 0x02060F88 New character on the main screen, in the slot given by the caller; a character that stands there goes away before */
void Character_CreateAtMain(u16 kind, s32 x, s32 y, u16 palette, u32 slot)
{
    MapCharacter *character;
    u32 tile;
    MapConfig *config;

    if (slot >= MAX_CHARACTERS) {
        return;
    }
    kind = Player_GetCharacter(kind);
    Character_RemoveMain(slot);

    character = sCharactersMain + slot;
    character->x.h.hi = x;
    character->y.h.hi = y;
    character->kind = kind;
    character->slot = slot;
    character->pose = POSE_DOWN;
    character->animTime = 0;
    character->flags |= CHARACTER_IN_USE;
    character->stepTime = 0;
    character->drawMode = 0;
    tile = Character_LoadImageMain(kind, palette);
    character->unused8A = 0;
    character->firstTile = tile;

    character->image = gCharacterImages[gCharacterImageIds[character->kind].file];
    Character_LoadAnim(kind);

    character->anim = gCharacterAnims[gCharacterAnimIds[character->kind].file];
    character->animFrame = character->anim->frames;
    character->firstHalfWidth = character->animFrame->width >> 1;
    character->firstHalfHeight = character->animFrame->height >> 1;
    character->halfWidth = character->animFrame->width >> 1;
    character->halfHeight = character->animFrame->height >> 1;

    Character_LoadPaletteMain(kind, palette);

    character->paletteFile = &gCharacterPalettes[gCharacterPaletteIds[character->kind].file];
    Character_LoadMask(kind);

    switch (character->anim->shape) {
    case 0:
        character->shape = OAM_SIZE_8X8;
        break;
    case 1:
        character->shape = OAM_SIZE_16X16;
        break;
    case 2:
        character->shape = OAM_SIZE_32X32;
        break;
    case 3:
        character->shape = OAM_SIZE_64X64;
        break;
    case 4:
        character->shape = OAM_SIZE_16X8;
        break;
    case 5:
        character->shape = OAM_SIZE_32X8;
        break;
    case 6:
        character->shape = OAM_SIZE_32X16;
        break;
    case 7:
        character->shape = OAM_SIZE_64X32;
        break;
    case 8:
        character->shape = OAM_SIZE_8X16;
        break;
    case 9:
        character->shape = OAM_SIZE_8X32;
        break;
    case 10:
        character->shape = OAM_SIZE_16X32;
        break;
    case 11:
        character->shape = OAM_SIZE_32X64;
        break;
    default:
        character->shape = OAM_SIZE_8X8;
        break;
    }

    character->animFrame = CharacterAnim_GetFrame(character->anim, character->pose, &character->animTime);
    character->frame = character->animFrame->picture;
    character->drawnFrame = -1;
    character->palette = palette;

    config = gMapConfigMain;
    character->priority = (config != 0) ? config->characterPriority : 3;
    character->order = DEFAULT_ORDER;
    character->action = ACTION_IDLE;
    CallbackList_Init(character->callbacks, MAX_CALLBACKS);

    character->shadowKind = NO_SHADOW;
    if (character->anim->shadow != NO_SHADOW) {
        character->shadowX = x;
        character->shadowY = y + character->halfHeight;
        character->shadowKind = character->anim->shadow + 0x82 + 0x300;     /* FIRST_SHADOW_KIND in two parts, as in the ROM */
        character->shadowPose = 0;
        character->shadowTime = 0;

        tile = Character_LoadImageMain(character->shadowKind, SHADOW_PALETTE);
        character->unusedD2 = 0;
        character->shadowTile = tile;

        Character_LoadAnim(character->shadowKind);
        Character_LoadPaletteMain(character->shadowKind, SHADOW_PALETTE);
        Character_LoadMask(character->shadowKind);

        character->shadowImage = gCharacterImages[gCharacterImageIds[character->shadowKind].file];
        character->shadowAnim = gCharacterAnims[gCharacterAnimIds[character->shadowKind].file];
        character->shadowAnimFrame = character->shadowAnim->frames;
        character->shadowPaletteFile = &gCharacterPalettes[gCharacterPaletteIds[character->shadowKind].file];

        switch (character->shadowAnim->shape) {
        case 0:
            character->shadowShape = OAM_SIZE_8X8;
            break;
        case 1:
            character->shadowShape = OAM_SIZE_16X16;
            break;
        case 2:
            character->shadowShape = OAM_SIZE_32X32;
            break;
        case 3:
            character->shadowShape = OAM_SIZE_64X64;
            break;
        case 4:
            character->shadowShape = OAM_SIZE_16X8;
            break;
        case 5:
            character->shadowShape = OAM_SIZE_32X8;
            break;
        case 6:
            character->shadowShape = OAM_SIZE_32X16;
            break;
        case 7:
            character->shadowShape = OAM_SIZE_64X32;
            break;
        case 8:
            character->shadowShape = OAM_SIZE_8X16;
            break;
        case 9:
            character->shadowShape = OAM_SIZE_8X32;
            break;
        case 10:
            character->shadowShape = OAM_SIZE_16X32;
            break;
        case 11:
            character->shadowShape = OAM_SIZE_32X64;
            break;
        default:
            character->shadowShape = OAM_SIZE_8X8;
            break;
        }

        character->shadowAnimFrame = CharacterAnim_GetFrame(character->shadowAnim, character->shadowPose, &character->shadowTime);
        character->shadowFrame = character->shadowAnimFrame->picture;
        character->shadowDrawnFrame = -1;
        character->shadowPalette = SHADOW_PALETTE;

        config = gMapConfigMain;
        character->shadowPriority = (config != 0) ? config->characterPriority : 3;
        character->shadowOrder = character->order + 1;
    }
}

/* 0x0206143C The same for the sub screen */
void Character_CreateAtSub(u16 kind, s32 x, s32 y, u16 palette, u32 slot)
{
    MapCharacter *character;
    u32 tile;
    MapConfig *config;

    if (slot >= MAX_CHARACTERS) {
        return;
    }
    kind = Player_GetCharacter(kind);
    Character_RemoveSub(slot);

    character = gCharactersSub + slot;
    character->x.h.hi = x;
    character->y.h.hi = y;
    character->kind = kind;
    character->slot = slot;
    character->pose = POSE_DOWN;
    character->animTime = 0;
    character->flags |= CHARACTER_IN_USE;
    character->stepTime = 0;
    character->drawMode = 0;
    tile = Character_LoadImageSub(kind, palette);
    character->unused8A = 0;
    character->firstTile = tile;

    character->image = gCharacterImages[gCharacterImageIds[character->kind].file];
    Character_LoadAnim(kind);

    character->anim = gCharacterAnims[gCharacterAnimIds[character->kind].file];
    character->animFrame = character->anim->frames;
    character->firstHalfWidth = character->animFrame->width >> 1;
    character->firstHalfHeight = character->animFrame->height >> 1;
    character->halfWidth = character->animFrame->width >> 1;
    character->halfHeight = character->animFrame->height >> 1;

    Character_LoadPaletteSub(kind, palette);

    character->paletteFile = &gCharacterPalettes[gCharacterPaletteIds[character->kind].file];
    Character_LoadMask(kind);

    switch (character->anim->shape) {
    case 0:
        character->shape = OAM_SIZE_8X8;
        break;
    case 1:
        character->shape = OAM_SIZE_16X16;
        break;
    case 2:
        character->shape = OAM_SIZE_32X32;
        break;
    case 3:
        character->shape = OAM_SIZE_64X64;
        break;
    case 4:
        character->shape = OAM_SIZE_16X8;
        break;
    case 5:
        character->shape = OAM_SIZE_32X8;
        break;
    case 6:
        character->shape = OAM_SIZE_32X16;
        break;
    case 7:
        character->shape = OAM_SIZE_64X32;
        break;
    case 8:
        character->shape = OAM_SIZE_8X16;
        break;
    case 9:
        character->shape = OAM_SIZE_8X32;
        break;
    case 10:
        character->shape = OAM_SIZE_16X32;
        break;
    case 11:
        character->shape = OAM_SIZE_32X64;
        break;
    default:
        character->shape = OAM_SIZE_8X8;
        break;
    }

    character->animFrame = CharacterAnim_GetFrame(character->anim, character->pose, &character->animTime);
    character->frame = character->animFrame->picture;
    character->drawnFrame = -1;
    character->palette = palette;

    config = gMapConfigSub;
    character->priority = (config != 0) ? config->characterPriority : 3;
    character->order = DEFAULT_ORDER;
    character->action = ACTION_IDLE;
    CallbackList_Init(character->callbacks, MAX_CALLBACKS);

    character->shadowKind = NO_SHADOW;
    if (character->anim->shadow != NO_SHADOW) {
        character->shadowX = x;
        character->shadowY = y + character->halfHeight;
        character->shadowKind = character->anim->shadow + 0x82 + 0x300;     /* FIRST_SHADOW_KIND in two parts, as in the ROM */
        character->shadowPose = 0;
        character->shadowTime = 0;

        tile = Character_LoadImageSub(character->shadowKind, SHADOW_PALETTE);
        character->unusedD2 = 0;
        character->shadowTile = tile;

        Character_LoadAnim(character->shadowKind);
        Character_LoadPaletteSub(character->shadowKind, SHADOW_PALETTE);
        Character_LoadMask(character->shadowKind);

        character->shadowImage = gCharacterImages[gCharacterImageIds[character->shadowKind].file];
        character->shadowAnim = gCharacterAnims[gCharacterAnimIds[character->shadowKind].file];
        character->shadowAnimFrame = character->shadowAnim->frames;
        character->shadowPaletteFile = &gCharacterPalettes[gCharacterPaletteIds[character->shadowKind].file];

        switch (character->shadowAnim->shape) {
        case 0:
            character->shadowShape = OAM_SIZE_8X8;
            break;
        case 1:
            character->shadowShape = OAM_SIZE_16X16;
            break;
        case 2:
            character->shadowShape = OAM_SIZE_32X32;
            break;
        case 3:
            character->shadowShape = OAM_SIZE_64X64;
            break;
        case 4:
            character->shadowShape = OAM_SIZE_16X8;
            break;
        case 5:
            character->shadowShape = OAM_SIZE_32X8;
            break;
        case 6:
            character->shadowShape = OAM_SIZE_32X16;
            break;
        case 7:
            character->shadowShape = OAM_SIZE_64X32;
            break;
        case 8:
            character->shadowShape = OAM_SIZE_8X16;
            break;
        case 9:
            character->shadowShape = OAM_SIZE_8X32;
            break;
        case 10:
            character->shadowShape = OAM_SIZE_16X32;
            break;
        case 11:
            character->shadowShape = OAM_SIZE_32X64;
            break;
        default:
            character->shadowShape = OAM_SIZE_8X8;
            break;
        }

        character->shadowAnimFrame = CharacterAnim_GetFrame(character->shadowAnim, character->shadowPose, &character->shadowTime);
        character->shadowFrame = character->shadowAnimFrame->picture;
        character->shadowDrawnFrame = -1;
        character->shadowPalette = SHADOW_PALETTE;

        config = gMapConfigSub;
        character->shadowPriority = (config != 0) ? config->characterPriority : 3;
        character->shadowOrder = character->order + 1;
    }
}

/* 0x020618F0 Mode of the hardware sprite: 0 = normal, 1 = half transparent */
void Character_SetDrawModeMain(u32 slot, u32 mode)
{
    if (slot >= MAX_CHARACTERS || (sCharactersMain[slot].flags & CHARACTER_IN_USE) == 0) {
        return;
    }
    sCharactersMain[slot].drawMode = mode;
}

/* 0x02061924 The same for the sub screen */
void Character_SetDrawModeSub(u32 slot, u32 mode)
{
    if (slot >= MAX_CHARACTERS || (gCharactersSub[slot].flags & CHARACTER_IN_USE) == 0) {
        return;
    }
    gCharactersSub[slot].drawMode = mode;
}

/* 0x02061958 Replaces all flags and starts the role that stands in the new ones. Nobody starts CHARACTER_WANDERING here:
 * Character_WanderMain does it, for it needs the size of the box. */
void Character_SetFlagsMain(u32 slot, u32 flags)
{
    MapCharacter *character;
    u32 role;

    if (slot >= MAX_CHARACTERS) {
        return;
    }
    character = &sCharactersMain[slot];
    if ((character->flags & CHARACTER_IN_USE) == 0) {
        return;
    }
    role = flags & CHARACTER_ROLE;
    if (role != 0) {
        character->flags &= ~CHARACTER_ROLE;
    }
    character->flags = flags | CHARACTER_IN_USE;
    switch (role) {
    case CHARACTER_PLAYER:
        Character_StartPlayer(character);
        break;
    case CHARACTER_FOLLOWER_1:
    case CHARACTER_FOLLOWER_2:
    case CHARACTER_FOLLOWER_3:
        character->flags |= CHARACTER_IGNORES_OTHERS;
        Character_StartFollower(character);
        break;
    case CHARACTER_STANDING:
        Character_StartStandingMain(character->slot);
        break;
    }
}

/* 0x02061A00 The same for the sub screen */
void Character_SetFlagsSub(u32 slot, u32 flags)
{
    MapCharacter *character;
    u32 role;

    if (slot >= MAX_CHARACTERS) {
        return;
    }
    character = &gCharactersSub[slot];
    if ((character->flags & CHARACTER_IN_USE) == 0) {
        return;
    }
    role = flags & CHARACTER_ROLE;
    if (role != 0) {
        character->flags &= ~CHARACTER_ROLE;
    }
    character->flags = flags | CHARACTER_IN_USE;
    switch (role) {
    case CHARACTER_PLAYER:
        Character_StartPlayer(character);
        break;
    case CHARACTER_FOLLOWER_1:
    case CHARACTER_FOLLOWER_2:
    case CHARACTER_FOLLOWER_3:
        character->flags |= CHARACTER_IGNORES_OTHERS;
        Character_StartFollower(character);
        break;
    case CHARACTER_STANDING:
        Character_StartStandingSub(character->slot);
        break;
    }
}

/* 0x02061AA8 Sets flags in addition to the old ones; a new role takes the place of the old one and starts */
void Character_AddFlagsMain(u32 slot, u32 flags)
{
    MapCharacter *character;
    u32 role;

    if (slot >= MAX_CHARACTERS) {
        return;
    }
    character = &sCharactersMain[slot];
    if ((character->flags & CHARACTER_IN_USE) == 0) {
        return;
    }
    role = flags & CHARACTER_ROLE;
    if (role != 0) {
        character->flags &= ~CHARACTER_ROLE;
    }
    character->flags |= flags;
    switch (role) {
    case CHARACTER_PLAYER:
        Character_StartPlayer(character);
        break;
    case CHARACTER_FOLLOWER_1:
    case CHARACTER_FOLLOWER_2:
    case CHARACTER_FOLLOWER_3:
        character->flags |= CHARACTER_IGNORES_OTHERS;
        Character_StartFollower(character);
        break;
    case CHARACTER_STANDING:
        Character_StartStandingMain(character->slot);
        break;
    }
}

/* 0x02061B58 The same for the sub screen */
void Character_AddFlagsSub(u32 slot, u32 flags)
{
    MapCharacter *character;
    u32 role;

    if (slot >= MAX_CHARACTERS) {
        return;
    }
    character = &gCharactersSub[slot];
    if ((character->flags & CHARACTER_IN_USE) == 0) {
        return;
    }
    role = flags & CHARACTER_ROLE;
    if (role != 0) {
        character->flags &= ~CHARACTER_ROLE;
    }
    character->flags |= flags;
    switch (role) {
    case CHARACTER_PLAYER:
        Character_StartPlayer(character);
        break;
    case CHARACTER_FOLLOWER_1:
    case CHARACTER_FOLLOWER_2:
    case CHARACTER_FOLLOWER_3:
        character->flags |= CHARACTER_IGNORES_OTHERS;
        Character_StartFollower(character);
        break;
    case CHARACTER_STANDING:
        Character_StartStandingSub(character->slot);
        break;
    }
}

/* 0x02061C08 Clears the flags of a mask; what the character does goes on */
void Character_ClearFlagsMain(u32 slot, u32 mask)
{
    MapCharacter *character;
    u32 flags;

    if (slot < MAX_CHARACTERS) {
        character = &sCharactersMain[slot];
        flags = character->flags;
        if ((flags & CHARACTER_IN_USE) != 0) {
            character->flags = flags & ~mask;
        }
    }
}

/* 0x02061C38 The same for the sub screen */
void Character_ClearFlagsSub(u32 slot, u32 mask)
{
    MapCharacter *character;
    u32 flags;

    if (slot < MAX_CHARACTERS) {
        character = &gCharactersSub[slot];
        flags = character->flags;
        if ((flags & CHARACTER_IN_USE) != 0) {
            character->flags = flags & ~mask;
        }
    }
}

/* 0x02061C68 Takes all characters of the main screen away */
void Character_RemoveAllMain(void)
{
    s32 slot;

    for (slot = 0; slot < MAX_CHARACTERS; slot++) {
        Character_RemoveMain(slot);
    }
}

/* 0x02061C88 The same for the sub screen */
void Character_RemoveAllSub(void)
{
    s32 slot;

    for (slot = 0; slot < MAX_CHARACTERS; slot++) {
        Character_RemoveSub(slot);
    }
}

/* 0x02061CA8 Takes a character away: its place in the collision map, its callbacks, files and sprite memory, then the record.
 * The sprite memory behind it goes too, see CharacterTiles_FreeMain. */
void Character_RemoveMain(u32 slot)
{
    MapCharacter *character;

    if (slot >= MAX_CHARACTERS) {
        return;
    }
    character = &sCharactersMain[slot];
    if ((character->flags & CHARACTER_IN_USE) == 0) {
        return;
    }
    Character_ClearCollisionMain(character);
    Character_StopBlinkMain(slot);
    CallbackList_RemoveAll(character->callbacks);
    Character_ReleaseFiles(character->kind);
    CharacterTiles_FreeMain(character->firstTile - sFirstTileMain);
    if (character->shadowKind != NO_SHADOW) {
        Character_ReleaseFiles(character->shadowKind);
        CharacterTiles_FreeMain(character->shadowTile - sFirstTileMain);
    }
    MI_CpuFill8(character, 0, sizeof(MapCharacter));
}

/* 0x02061D5C The same for the sub screen */
void Character_RemoveSub(u32 slot)
{
    MapCharacter *character;

    if (slot >= MAX_CHARACTERS) {
        return;
    }
    character = &gCharactersSub[slot];
    if ((character->flags & CHARACTER_IN_USE) == 0) {
        return;
    }
    Character_ClearCollisionSub(character);
    Character_StopBlinkSub(slot);
    CallbackList_RemoveAll(character->callbacks);
    Character_ReleaseFiles(character->kind);
    CharacterTiles_FreeSub(character->firstTile - sFirstTileSub);
    if (character->shadowKind != NO_SHADOW) {
        Character_ReleaseFiles(character->shadowKind);
        CharacterTiles_FreeSub(character->shadowTile - sFirstTileSub);
    }
    MI_CpuFill8(character, 0, sizeof(MapCharacter));
}

/* 0x02061E10 Loads the pictures of a kind when nobody has them yet, and takes sprite memory for one picture of 256 colours.
 * Returns its first unit of 128 bytes. */
s16 Character_LoadImageMain(s32 kind, s32 palette)
{
    u32 file = gCharacterImageIds[kind].file;
    s32 bytes;
    s16 tile;
    s16 rest;

    if (gCharacterImages[file] == 0) {
        gCharacterImageRows[file] = palette;
        Pak_LoadCompressed(&gCharacterImages[file], sImagePakMain, file);
    }
    bytes = (gCharacterImages[file]->frameSize << 17) >> 16;       /* twice the size: a pixel has 4 bits in the file, 8 here */
    rest = (bytes % TILE_UNIT_BYTES != 0);
    tile = CharacterTiles_AllocMain(bytes / TILE_UNIT_BYTES + rest);
    tile += sFirstTileMain;
    gCharacterImageUsers[file]++;
    return tile;
}

/* 0x02061ED0 The same for the sub screen */
s16 Character_LoadImageSub(s32 kind, s32 palette)
{
    u32 file = gCharacterImageIds[kind].file;
    s32 bytes;
    s16 tile;
    s16 rest;

    if (gCharacterImages[file] == 0) {
        gCharacterImageRows[file] = palette;
        Pak_LoadCompressed(&gCharacterImages[file], sImagePakSub, file);
    }
    bytes = (gCharacterImages[file]->frameSize << 17) >> 16;
    rest = (bytes % TILE_UNIT_BYTES != 0);
    tile = CharacterTiles_AllocSub(bytes / TILE_UNIT_BYTES + rest);
    tile += sFirstTileSub;
    gCharacterImageUsers[file]++;
    return tile;
}

/* 0x02061F90 Loads the animations of a kind when nobody has them yet */
void Character_LoadAnim(u16 kind)
{
    u32 file = gCharacterAnimIds[kind].file;

    if (gCharacterAnims[file] == 0 && gCharacterAnimUsers[file] == 0) {
        Pak_LoadCompressed(&gCharacterAnims[file], sAnimPak, file);
    }
    gCharacterAnimUsers[file]++;
}

/* 0x02061FF0 Loads the colours of a kind when nobody has them yet, and copies them into a palette row */
void Character_LoadPaletteMain(u16 kind, s32 palette)
{
    s32 file = gCharacterPaletteIds[kind].file;

    if (gCharacterPalettes[file].data == 0 && gCharacterPaletteUsers[file] == 0) {
        gCharacterPalettes[file].size = Pak_LoadCompressed(&gCharacterPalettes[file].data, sPalettePakMain, file);
    }
    Palette_LoadMain((u16)(palette * ROW_COLORS + COLORS_OBJ_EXT), ROW_COLORS, gCharacterPalettes[file].data);
    gCharacterPaletteUsers[file]++;
}

/* 0x0206208C The same for the sub screen */
void Character_LoadPaletteSub(u16 kind, s32 palette)
{
    s32 file = gCharacterPaletteIds[kind].file;

    if (gCharacterPalettes[file].data == 0 && gCharacterPaletteUsers[file] == 0) {
        gCharacterPalettes[file].size = Pak_LoadCompressed(&gCharacterPalettes[file].data, sPalettePakSub, file);
    }
    Palette_LoadSub((u16)(palette * ROW_COLORS + COLORS_OBJ_EXT), ROW_COLORS, gCharacterPalettes[file].data);
    gCharacterPaletteUsers[file]++;
}

/* 0x02062128 Loads the collision mask of a kind, if it has one. Nobody counts the users of a mask. */
void Character_LoadMask(u16 kind)
{
    u16 file = gCharacterMaskIds[kind].file;

    if (file == NO_MASK) {
        return;
    }
    if (gCharacterMasks[file] != 0) {
        return;
    }
    Pak_LoadCompressed(&gCharacterMasks[file], sMaskPak, file);
}

/* 0x02062174 One user less for the files of a kind; those without a user are freed. The mask is freed always, also when another
 * character of the kind is still there. */
void Character_ReleaseFiles(s32 kind)
{
    void *data;
    u32 imageFile = gCharacterImageIds[kind].file;
    u32 animFile = gCharacterAnimIds[kind].file;
    u32 paletteFile = gCharacterPaletteIds[kind].file;
    u32 maskFile = gCharacterMaskIds[kind].file;

    gCharacterImageUsers[imageFile]--;
    if (gCharacterImageUsers[imageFile] <= 0) {
        gCharacterImageUsers[imageFile] = 0;
        data = gCharacterImages[imageFile];
        if (data != 0) {
            HeapFree(data);
            gCharacterImages[imageFile] = 0;
            gCharacterImageRows[imageFile] = NO_ROW;
        }
    }
    gCharacterAnimUsers[animFile]--;
    if (gCharacterAnimUsers[animFile] <= 0) {
        gCharacterAnimUsers[animFile] = 0;
        data = gCharacterAnims[animFile];
        if (data != 0) {
            HeapFree(data);
            gCharacterAnims[animFile] = 0;
        }
    }
    gCharacterPaletteUsers[paletteFile]--;
    if (gCharacterPaletteUsers[paletteFile] <= 0) {
        gCharacterPaletteUsers[paletteFile] = 0;
        data = gCharacterPalettes[paletteFile].data;
        if (data != 0) {
            HeapFree(data);
            gCharacterPalettes[paletteFile].data = 0;
            gCharacterPalettes[paletteFile].size = 0;
        }
    }
    if (maskFile != NO_MASK && (data = gCharacterMasks[maskFile]) != 0) {
        HeapFree(data);
        gCharacterMasks[maskFile] = 0;
    }
}

/* 0x02062338 The character in a slot, 0 = the slot is empty */
void *Character_GetMain(u32 slot)
{
    if (slot >= MAX_CHARACTERS) {
        return 0;
    }
    if ((sCharactersMain[slot].flags & CHARACTER_IN_USE) != 0) {
        return &sCharactersMain[slot];
    }
    return 0;
}

/* 0x02062370 The same for the sub screen */
void *Character_GetSub(u32 slot)
{
    if (slot >= MAX_CHARACTERS) {
        return 0;
    }
    if ((gCharactersSub[slot].flags & CHARACTER_IN_USE) != 0) {
        return &gCharactersSub[slot];
    }
    return 0;
}

/* 0x020623A8 The first character that has all flags of a mask, 0 = none */
void *Character_FindByFlagsMain(u32 mask)
{
    s32 i;
    MapCharacter *character = sCharactersMain;

    for (i = 0; i < MAX_CHARACTERS; i++, character++) {
        if ((character->flags & CHARACTER_IN_USE) && mask == (mask & character->flags)) {
            return &sCharactersMain[i];
        }
    }
    return 0;
}

/* 0x020623F4 The same for the sub screen */
void *Character_FindByFlagsSub(u32 mask)
{
    s32 i;
    MapCharacter *character = gCharactersSub;

    for (i = 0; i < MAX_CHARACTERS; i++, character++) {
        if ((character->flags & CHARACTER_IN_USE) && mask == (mask & character->flags)) {
            return &gCharactersSub[i];
        }
    }
    return 0;
}

/* 0x02062440 The frame that animation number anim shows at a time. Behind the last frame the time goes back to 0. An animation that
 * the file does not have or that has no frame gives the first frame of the file. */
MapAnimFrame *CharacterAnim_GetFrame(MapAnimFile *file, u16 anim, s16 *time)
{
    u32 frameEnd = 0;
    u32 i = 0;
    MapAnimFrame *first = file->frames;
    u32 picture;
    u32 k;
    MapAnimFrame *frame;
    MapAnimFrame *next;

    for (;;) {
        picture = first->picture;
        if (picture == ANIM_FILE_END && first->time == ANIM_FILE_END) {
            return file->frames;
        }
        if (anim == i) {
            if (picture == ANIM_END && first->time == ANIM_END) {
                return file->frames;
            }
            break;
        }
        if (picture == ANIM_END && first->time == ANIM_END) {
            i = (u16)(i + 1);
        }
        first++;
    }

    k = 0;
    do {
        frame = first + k;
        frameEnd = (u16)(frameEnd + frame->time);
        if (*time < (s32)frameEnd) {
            return frame;
        }
        k = (u16)(k + 1);
        next = first + k;
    } while (!(next->x == -1 && next->y == -1 && next->picture == ANIM_END && next->time == ANIM_END));
    *time = 0;
    return first;
}

/* 0x02062540 Moves a character by its speed. One that collides is held back by the map and the others, and marks its new place in
 * the collision map. A box is { x, y, half width, half height } with the middle of the character. */
void Character_MoveMain(MapCharacter *character)
{
    s32 box[4];
    s32 lastPlace[4];
    u32 wasPlaced;

    wasPlaced = 1;
    if (character->lastX.w == 0 && character->lastY.w == 0) {
        wasPlaced = 0;
    }
    character->lastX.w = character->x.w;
    character->lastY.w = character->y.w;
    character->x.w += character->velX;
    character->y.w += character->velY;
    if (wasPlaced != 0) {
        if (character->x.w == character->lastX.w && character->y.w == character->lastY.w) {
            return;
        }
    }
    if ((character->flags & CHARACTER_COLLIDES) == 0) {
        return;
    }
    box[0] = character->markedX;
    box[1] = character->markedY - character->halfHeight;
    box[2] = character->halfWidth;
    box[3] = character->halfHeight;
    if ((character->flags & CHARACTER_NOT_SOLID) == 0 || character->unmark != 0) {
        if ((character->flags & CHARACTER_IGNORES_OTHERS) == 0) {
            Collision_UnmarkMain(box);
        }
        character->unmark = 0;
    }
    lastPlace[0] = character->lastX.h.hi;
    lastPlace[1] = character->lastY.h.hi - character->halfHeight;
    box[0] = character->x.h.hi;
    box[1] = character->y.h.hi - character->halfHeight;
    box[2] = character->halfWidth;
    box[3] = character->halfHeight;
    if ((character->flags & CHARACTER_NOT_SOLID) != 0) {
        return;
    }
    Collision_StopMain(box, lastPlace, character);
    if ((character->flags & CHARACTER_IGNORES_OTHERS) == 0) {
        Collision_MarkMain(box);
    }
    character->x.h.hi = box[0];
    character->y.h.hi = box[1] + character->halfHeight;
    character->markedX = box[0];
    character->markedY = box[1] + character->halfHeight;
}

/* 0x020626D0 Takes the place of a character out of the collision map, before the character goes away */
void Character_ClearCollisionMain(MapCharacter *character)
{
    s32 box[4];
    u32 flags;

    box[0] = character->lastX.h.hi;
    box[1] = character->lastY.h.hi - character->halfHeight;
    box[2] = character->halfWidth;
    box[3] = character->halfHeight;
    flags = character->flags;
    if ((flags & CHARACTER_COLLIDES) == 0) {
        return;
    }
    if ((flags & CHARACTER_ROLE) == CHARACTER_STANDING) {
        Collision_UnmarkCharacterMain(character->slot);
        return;
    }
    if ((flags & CHARACTER_IGNORES_OTHERS) == 0) {
        Collision_UnmarkMain(box);
    }
}

/* 0x02062748 The same for the sub screen, but with the place where the character is now, not the last one */
void Character_ClearCollisionSub(MapCharacter *character)
{
    s32 box[4];
    u32 flags;

    box[0] = character->x.h.hi;
    box[1] = character->y.h.hi - character->halfHeight;
    box[2] = character->halfWidth;
    box[3] = character->halfHeight;
    flags = character->flags;
    if ((flags & CHARACTER_COLLIDES) == 0) {
        return;
    }
    if ((flags & CHARACTER_ROLE) == CHARACTER_STANDING) {
        Collision_UnmarkCharacterSub(character->slot);
        return;
    }
    if ((flags & CHARACTER_IGNORES_OTHERS) == 0) {
        Collision_UnmarkSub(box);
    }
}

/* 0x020627C0 Character_MoveMain for the sub screen */
void Character_MoveSub(MapCharacter *character)
{
    s32 box[4];
    s32 lastPlace[4];
    u32 wasPlaced;

    wasPlaced = 1;
    if (character->lastX.w == 0 && character->lastY.w == 0) {
        wasPlaced = 0;
    }
    character->lastX.w = character->x.w;
    character->lastY.w = character->y.w;
    character->x.w += character->velX;
    character->y.w += character->velY;
    if (wasPlaced != 0) {
        if (character->x.w == character->lastX.w && character->y.w == character->lastY.w) {
            return;
        }
    }
    if ((character->flags & CHARACTER_COLLIDES) == 0) {
        return;
    }
    box[0] = character->markedX;
    box[1] = character->markedY - character->halfHeight;
    box[2] = character->halfWidth;
    box[3] = character->halfHeight;
    if ((character->flags & CHARACTER_NOT_SOLID) == 0 || character->unmark != 0) {
        if ((character->flags & CHARACTER_IGNORES_OTHERS) == 0) {
            Collision_UnmarkSub(box);
        }
        character->unmark = 0;
    }
    lastPlace[0] = character->lastX.h.hi;
    lastPlace[1] = character->lastY.h.hi - character->halfHeight;
    box[0] = character->x.h.hi;
    box[1] = character->y.h.hi - character->halfHeight;
    box[2] = character->halfWidth;
    box[3] = character->halfHeight;
    if ((character->flags & CHARACTER_NOT_SOLID) != 0) {
        return;
    }
    Collision_StopSub(box, lastPlace, character);
    if ((character->flags & CHARACTER_IGNORES_OTHERS) == 0) {
        Collision_MarkSub(box);
    }
    character->x.h.hi = box[0];
    character->y.h.hi = box[1] + character->halfHeight;
    character->markedX = box[0];
    character->markedY = box[1] + character->halfHeight;
}

/* 0x02062950 Adds a way in the direction of the held keys; slanting it is half as much in y. Returns 1 when one is held. */
s32 Character_SteerByKeys(MapCharacter *character)
{
    s32 speed = character->speed;

    if ((Keys_Held() & KEYS_ALL_DIRECTIONS) != 0) {
        if ((Keys_Held() & KEY_RIGHT) != 0) {
            character->velX += speed << 16;
            if ((Keys_Held() & KEY_UP) != 0) {
                character->velY -= speed << 15;
            } else if ((Keys_Held() & KEY_DOWN) != 0) {
                character->velY += speed << 15;
            }
            return 1;
        }
        if ((Keys_Held() & KEY_LEFT) != 0) {
            character->velX -= speed << 16;
            if ((Keys_Held() & KEY_UP) != 0) {
                character->velY -= speed << 15;
            } else if ((Keys_Held() & KEY_DOWN) != 0) {
                character->velY += speed << 15;
            }
            return 1;
        }
        if ((Keys_Held() & KEY_UP) != 0) {
            character->velY -= speed << 16;
        }
        if ((Keys_Held() & KEY_DOWN) != 0) {
            character->velY += speed << 16;
        }
        return 1;
    }
    return 0;
}

/* 0x02062A40 Lets the keys move the player, at speed 2 */
void Character_SteerPlayer(MapCharacter *character)
{
    if ((character->flags & CHARACTER_ROLE) != CHARACTER_PLAYER) {
        return;
    }
    character->speed = 2;
    Character_SteerByKeys(character);
}

/* 0x02062A64 Turns a character to a side (SIDE_..., two of them = slanting) */
void Character_SetSides(MapCharacter *character, u8 sides)
{
    u32 bits;
    if ((character->flags & CHARACTER_IN_USE) == 0) {
        return;
    }
    bits = sides & 0xff;
    character->sides = sides;
    if (bits & SIDE_DOWN) {
        if (bits & SIDE_RIGHT) {
            character->pose = POSE_WALK + POSE_DOWN_RIGHT;
        } else if (bits & SIDE_LEFT) {
            character->pose = POSE_WALK + POSE_DOWN_LEFT;
        } else {
            character->pose = POSE_WALK + POSE_DOWN;
        }
    } else if (bits & SIDE_UP) {
        if (bits & SIDE_RIGHT) {
            character->pose = POSE_WALK + POSE_UP_RIGHT;
        } else if (bits & SIDE_LEFT) {
            character->pose = POSE_WALK + POSE_UP_LEFT;
        } else {
            character->pose = POSE_WALK + POSE_UP;
        }
    } else {
        if (bits & SIDE_RIGHT) {
            character->pose = POSE_WALK + POSE_RIGHT;
        } else if (bits & SIDE_LEFT) {
            character->pose = POSE_WALK + POSE_LEFT;
        }
    }
    if (character->velX != 0 && character->velY != 0) {
        return;
    }
    if (character->pose >= POSE_WALK) {
        character->pose -= POSE_WALK;
    }
}

/* 0x02062B1C Sets the sides by the direction the character moves in; one that does not move keeps them */
void Character_UpdateSides(MapCharacter *character)
{
    if (character->velX == 0 && character->velY == 0) {
        return;
    }
    character->sides = 0;
    if (character->velY > 0) {
        character->sides |= SIDE_DOWN;
    } else if (character->velY < 0) {
        character->sides |= SIDE_UP;
    }
    if (character->velX > 0) {
        character->sides |= SIDE_RIGHT;
    } else if (character->velX < 0) {
        character->sides |= SIDE_LEFT;
    }
}

/* 0x02062B8C Shows one picture; it stays only while the animation is off */
void Character_SetFrame(MapCharacter *character, s32 frame)
{
    if (character->flags & CHARACTER_IN_USE) {
        character->frame = frame;
    }
}

/* 0x02062B9C Starts an animation: POSE_..., the graphics of some kinds have more of them */
void Character_SetPose(void *character, s32 pose)
{
    MapCharacter *mapCharacter = character;
    if (mapCharacter->flags & CHARACTER_IN_USE) {
        mapCharacter->pose = pose;
        mapCharacter->animTime = 0;
    }
}

/* 0x02062BB4 Pose by the direction the character moves in; one that stands gets the standing pose */
void Character_UpdatePose(MapCharacter *character)
{
    Character_UpdateSides(character);
    if (character->velX != 0 || character->velY != 0) {
        if (character->sides & SIDE_DOWN) {
            if (character->sides & SIDE_RIGHT) {
                character->pose = POSE_WALK + POSE_DOWN_RIGHT;
            } else if (character->sides & SIDE_LEFT) {
                character->pose = POSE_WALK + POSE_DOWN_LEFT;
            } else {
                character->pose = POSE_WALK + POSE_DOWN;
            }
        } else if (character->sides & SIDE_UP) {
            if (character->sides & SIDE_RIGHT) {
                character->pose = POSE_WALK + POSE_UP_RIGHT;
            } else if (character->sides & SIDE_LEFT) {
                character->pose = POSE_WALK + POSE_UP_LEFT;
            } else {
                character->pose = POSE_WALK + POSE_UP;
            }
        } else {
            if (character->sides & SIDE_RIGHT) {
                character->pose = POSE_WALK + POSE_RIGHT;
            } else if (character->sides & SIDE_LEFT) {
                character->pose = POSE_WALK + POSE_LEFT;
            }
        }
        return;
    }
    if (character->pose >= POSE_WALK) {
        character->pose -= POSE_WALK;
    }
}

/* 0x02062C6C Task of the main screen: lets each character act, moves it, copies its picture into the video memory when it is a new
 * one, and draws it with its shadow. Characters that stand or wander do nothing while they are outside the screen; a picture has
 * at most 64 x 64 pixels. */
void Character_TaskMain(void)
{
    VramRequest request = { 0 };
    GXOamAttr oam;
    int effect = GX_OAM_EFFECT_NONE;
    s32 i;
    s16 x;
    s16 y;
    void *pixels;

    Character_SortMain();
    for (i = 0; i < MAX_CHARACTERS; i++) {
        MapCharacter *character = sDrawListMain[i];
        u32 kind;

        if (!(character->flags & CHARACTER_IN_USE)) {
            return;
        }
        kind = character->kind;
        character->image = gCharacterImages[gCharacterImageIds[kind].file];
        character->anim = gCharacterAnims[gCharacterImageIds[kind].animFile];
        character->animFrame = character->anim->frames;

        if ((character->flags & CHARACTER_ROLE) == CHARACTER_WANDERING ||
            ((character->flags & CHARACTER_ROLE) == CHARACTER_STANDING && !(character->flags & CHARACTER_ACTIVE_OFFSCREEN))) {
            x = character->x.h.hi - gMapScrollMain.x.h.hi - character->animFrame->x;
            y = character->y.h.hi - gMapScrollMain.y.h.hi - character->animFrame->y;
            if (x < -64 || x > SCREEN_WIDTH || y < -64 || y > SCREEN_HEIGHT) {
                continue;
            }
        }
        CallbackList_Run(character->callbacks);
        if (!(character->flags & CHARACTER_ACTION_OFF)) {
            if (character->action != ACTION_NONE) {
                sCharacterActions[character->action](character);
            }
        } else {
            Character_ActIdle(character);
        }
        if ((character->flags & CHARACTER_STEP_EFFECTS) || (character->flags & CHARACTER_ROLE) == CHARACTER_PLAYER) {
            Character_UpdateAreasMain(character);
        }
        Character_MoveMain(character);
        if (!(character->flags & CHARACTER_ANIM_OFF)) {
            character->animTime++;
        }

        x = character->x.h.hi - gMapScrollMain.x.h.hi - character->animFrame->x;
        y = character->y.h.hi - gMapScrollMain.y.h.hi - character->animFrame->y;
        if (x < -64 || x > SCREEN_WIDTH || y < -64 || y > SCREEN_HEIGHT) {
            continue;
        }
        if (character->frame != character->drawnFrame) {
            u32 dst = HW_OBJ_VRAM;

            pixels = Video_AllocForFrame(character->image->frameSize * 2);
            Pixels_Expand4To8(character->image->pixels + character->image->frameSize * character->frame, pixels,
                              character->palette << 4, character->image->frameSize);
            request.src = pixels;
            dst += character->firstTile * TILE_UNIT_BYTES;
            request.dst = dst;
            request.size = character->image->frameSize * 2;
            Video_QueueCopy(&request);
        }
        if (character->flags & CHARACTER_HIDDEN) {
            continue;
        }
        switch (character->animFrame->flip) {
        case 0:
            effect = GX_OAM_EFFECT_NONE;
            break;
        case 1:
            effect = GX_OAM_EFFECT_FLIP_H;
            break;
        case 2:
            effect = GX_OAM_EFFECT_FLIP_V;
            break;
        case 3:
            effect = GX_OAM_EFFECT_FLIP_HV;
            break;
        }
        G2_SetOBJAttr(&oam, x, y, character->priority, character->drawMode, FALSE, effect, character->shape,
                      GX_OAM_COLORMODE_256, character->firstTile, character->palette >> 4, 0);
        Oam_AddMain(&oam, character->order);
        character->drawnFrame = character->frame;

        if (character->flags & CHARACTER_NO_SHADOW) {
            continue;
        }
        if (character->shadowKind == NO_SHADOW) {
            continue;
        }
        character->shadowTime++;
        character->shadowX = character->x.h.hi;
        character->shadowY = character->y.h.hi;
        x = character->shadowX - gMapScrollMain.x.h.hi - character->shadowAnimFrame->x;
        y = character->shadowY - gMapScrollMain.y.h.hi - character->shadowAnimFrame->y;
        if (x < -64 || x > SCREEN_WIDTH || y < -64 || y > SCREEN_HEIGHT) {
            continue;
        }
        if (character->shadowFrame != character->shadowDrawnFrame) {
            u32 dst = HW_OBJ_VRAM;

            pixels = Video_AllocForFrame(character->shadowImage->frameSize * 2);
            Pixels_Expand4To8(character->shadowImage->pixels + character->shadowImage->frameSize * character->shadowFrame, pixels,
                              character->shadowPalette << 4, character->shadowImage->frameSize);
            request.src = pixels;
            dst += character->shadowTile * TILE_UNIT_BYTES;
            request.dst = dst;
            request.size = character->shadowImage->frameSize * 2;
            Video_QueueCopy(&request);
        }
        switch (character->shadowAnimFrame->flip) {
        case 0:
            effect = GX_OAM_EFFECT_NONE;
            break;
        case 1:
            effect = GX_OAM_EFFECT_FLIP_H;
            break;
        case 2:
            effect = GX_OAM_EFFECT_FLIP_V;
            break;
        case 3:
            effect = GX_OAM_EFFECT_FLIP_HV;
            break;
        }
        G2_SetOBJAttr(&oam, x, y, character->shadowPriority, character->drawMode, FALSE, effect, character->shadowShape,
                      GX_OAM_COLORMODE_256, character->shadowTile, character->shadowPalette >> 4, 0);
        Oam_AddMain(&oam, character->shadowOrder);
        character->shadowDrawnFrame = character->shadowFrame;
    }
}

/* 0x02063268 Task of the sub screen, the same */
void Character_TaskSub(void)
{
    VramRequest request = { 0 };
    GXOamAttr oam;
    int effect = GX_OAM_EFFECT_NONE;
    s32 i;
    s16 x;
    s16 y;
    void *pixels;

    Character_SortSub();
    for (i = 0; i < MAX_CHARACTERS; i++) {
        MapCharacter *character = sDrawListSub[i];
        u32 kind;

        if (!(character->flags & CHARACTER_IN_USE)) {
            return;
        }
        kind = character->kind;
        character->image = gCharacterImages[gCharacterImageIds[kind].file];
        character->anim = gCharacterAnims[gCharacterImageIds[kind].animFile];
        character->animFrame = character->anim->frames;

        if ((character->flags & CHARACTER_ROLE) == CHARACTER_WANDERING ||
            ((character->flags & CHARACTER_ROLE) == CHARACTER_STANDING && !(character->flags & CHARACTER_ACTIVE_OFFSCREEN))) {
            x = character->x.h.hi - gMapScrollSub.x.h.hi - character->animFrame->x;
            y = character->y.h.hi - gMapScrollSub.y.h.hi - character->animFrame->y;
            if (x < -64 || x > SCREEN_WIDTH || y < -64 || y > SCREEN_HEIGHT) {
                continue;
            }
        }
        CallbackList_Run(character->callbacks);
        if (!(character->flags & CHARACTER_ACTION_OFF)) {
            if (character->action != ACTION_NONE) {
                sCharacterActions[character->action](character);
            }
        } else {
            Character_ActIdle(character);
        }
        if ((character->flags & CHARACTER_STEP_EFFECTS) || (character->flags & CHARACTER_ROLE) == CHARACTER_PLAYER) {
            Character_UpdateAreasSub(character);
        }
        Character_MoveSub(character);
        if (!(character->flags & CHARACTER_ANIM_OFF)) {
            character->animTime++;
        }

        x = character->x.h.hi - gMapScrollSub.x.h.hi - character->animFrame->x;
        y = character->y.h.hi - gMapScrollSub.y.h.hi - character->animFrame->y;
        if (x < -64 || x > SCREEN_WIDTH || y < -64 || y > SCREEN_HEIGHT) {
            continue;
        }
        if (character->frame != character->drawnFrame) {
            u32 dst = HW_DB_OBJ_VRAM;

            pixels = Video_AllocForFrame(character->image->frameSize * 2);
            Pixels_Expand4To8(character->image->pixels + character->image->frameSize * character->frame, pixels,
                              character->palette << 4, character->image->frameSize);
            request.src = pixels;
            dst += character->firstTile * TILE_UNIT_BYTES;
            request.dst = dst;
            request.size = character->image->frameSize * 2;
            Video_QueueCopy(&request);
        }
        if (character->flags & CHARACTER_HIDDEN) {
            continue;
        }
        switch (character->animFrame->flip) {
        case 0:
            effect = GX_OAM_EFFECT_NONE;
            break;
        case 1:
            effect = GX_OAM_EFFECT_FLIP_H;
            break;
        case 2:
            effect = GX_OAM_EFFECT_FLIP_V;
            break;
        case 3:
            effect = GX_OAM_EFFECT_FLIP_HV;
            break;
        }
        G2_SetOBJAttr(&oam, x, y, character->priority, character->drawMode, FALSE, effect, character->shape,
                      GX_OAM_COLORMODE_256, character->firstTile, character->palette >> 4, 0);
        Oam_AddSub(&oam, character->order);
        character->drawnFrame = character->frame;

        if (character->flags & CHARACTER_NO_SHADOW) {
            continue;
        }
        if (character->shadowKind == NO_SHADOW) {
            continue;
        }
        character->shadowTime++;
        character->shadowX = character->x.h.hi;
        character->shadowY = character->y.h.hi;
        x = character->shadowX - gMapScrollSub.x.h.hi - character->shadowAnimFrame->x;
        y = character->shadowY - gMapScrollSub.y.h.hi - character->shadowAnimFrame->y;
        if (x < -64 || x > SCREEN_WIDTH || y < -64 || y > SCREEN_HEIGHT) {
            continue;
        }
        if (character->shadowFrame != character->shadowDrawnFrame) {
            u32 dst = HW_DB_OBJ_VRAM;

            pixels = Video_AllocForFrame(character->shadowImage->frameSize * 2);
            Pixels_Expand4To8(character->shadowImage->pixels + character->shadowImage->frameSize * character->shadowFrame, pixels,
                              character->shadowPalette << 4, character->shadowImage->frameSize);
            request.src = pixels;
            dst += character->shadowTile * TILE_UNIT_BYTES;
            request.dst = dst;
            request.size = character->shadowImage->frameSize * 2;
            Video_QueueCopy(&request);
        }
        switch (character->shadowAnimFrame->flip) {
        case 0:
            effect = GX_OAM_EFFECT_NONE;
            break;
        case 1:
            effect = GX_OAM_EFFECT_FLIP_H;
            break;
        case 2:
            effect = GX_OAM_EFFECT_FLIP_V;
            break;
        case 3:
            effect = GX_OAM_EFFECT_FLIP_HV;
            break;
        }
        G2_SetOBJAttr(&oam, x, y, character->shadowPriority, character->drawMode, FALSE, effect, character->shadowShape,
                      GX_OAM_COLORMODE_256, character->shadowTile, character->shadowPalette >> 4, 0);
        Oam_AddSub(&oam, character->shadowOrder);
        character->shadowDrawnFrame = character->shadowFrame;
    }
}

/* 0x02063864 Sorts the drawing list by y, empty slots to the end: the task stops at the first empty one */
void Character_SortMain(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < MAX_CHARACTERS - 1; i++) {
        for (j = MAX_CHARACTERS - 1; i < j; j--) {
            u32 swap = 0;
            MapCharacter *behind = sDrawListMain[j];
            MapCharacter *front = sDrawListMain[j - 1];
            if ((front->flags & CHARACTER_IN_USE) == 0) {
                swap = 1;
            } else if ((behind->flags & CHARACTER_IN_USE) != 0) {
                if (behind->y.h.hi < front->y.h.hi) {
                    swap = 1;
                }
            }
            if (swap != 0) {
                sDrawListMain[j] = front;
                sDrawListMain[j - 1] = behind;
            }
        }
    }
}

/* 0x02063908 The same for the sub screen */
void Character_SortSub(void)
{
    s16 i;
    s16 j;
    MapCharacter *front;
    MapCharacter *behind;
    s32 swap;

    for (i = 0; i < MAX_CHARACTERS - 1; i++) {
        for (j = MAX_CHARACTERS - 1; i < j; j--) {
            swap = 0;
            front = sDrawListSub[j - 1];
            if ((front->flags & CHARACTER_IN_USE) == 0) {
                swap = 1;
            } else if ((sDrawListSub[j]->flags & CHARACTER_IN_USE) != 0) {
                if (sDrawListSub[j]->y.h.hi < front->y.h.hi) {
                    swap = 1;
                }
            }
            if (swap != 0) {
                behind = sDrawListSub[j];
                sDrawListSub[j] = front;
                sDrawListSub[j - 1] = behind;
            }
        }
    }
}

/* 0x020639B4 Action 0: stands. Also runs in place of any other action while CHARACTER_ACTION_OFF is set. */
void Character_ActIdle(MapCharacter *character)
{
    character->velX = 0;
    character->velY = 0;
    if ((character->flags & CHARACTER_KEEP_POSE) == 0) {
        Character_UpdatePose(character);
    }
    if ((character->flags & CHARACTER_ANIM_OFF) == 0) {
        character->animFrame = CharacterAnim_GetFrame(character->anim, character->pose, &character->animTime);
        character->frame = character->animFrame->picture;
    }
    character->halfWidth = character->animFrame->width >> 1;
    character->halfHeight = character->animFrame->height >> 1;
}

/* 0x02063A24 Role CHARACTER_PLAYER: all 80 steps of the trail begin where the player stands */
void Character_StartPlayer(MapCharacter *character)
{
    CharacterTrail *steps = &sPlayerTrail;
    s32 i;
    CharacterTrail *trail;

    for (i = 0; i < TRAIL_STEPS; i++) {
        steps->x[i] = character->x.w;
        steps->y[i] = character->y.w;
        steps->pose[i] = character->pose;
    }
    trail = &sPlayerTrail;
    for (i = 0; i < FOLLOWERS; i++) {
        trail->lag[i] = (i + 1) * 8;
    }
    sPlayerTrail.spacing = 8;
    sPlayerTrail.steps = 0;
    character->action = ACTION_PLAYER;
    character->act.as.follow.owner = character;
    character->act.as.follow.trail = trail;
}

/* 0x02063AC0 Action 1: the keys move the player, each step goes into the trail, and key A speaks to a character in front of the
 * player. Only the characters of the sub screen can be spoken to. */
void Character_ActPlayer(MapCharacter *player)
{
    Split32 wayX;
    Split32 wayY;
    s32 speedX;
    s32 speedY;
    s32 i;
    s16 x;
    s16 y;
    s16 otherY;
    s16 otherX;
    s16 width;
    s16 height;
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
    u8 sidesToPlayer;
    MapCharacter *other;
    u8 sidesToOther;

    player->act.as.follow.trail = &sPlayerTrail;
    player->velX = 0;
    player->velY = 0;
    if (Flag_Test(FLAG_PLAYER_STOPPED) == 0 && Flag_Test(FLAG_AREAS_OFF) == 0) {
        Character_SteerPlayer(player);
    }
    if ((player->flags & CHARACTER_KEEP_POSE) == 0) {
        Character_UpdatePose(player);
    }
    if ((player->flags & CHARACTER_ANIM_OFF) == 0) {
        player->animFrame = CharacterAnim_GetFrame(player->anim, player->pose, &player->animTime);
        player->frame = player->animFrame->picture;
    }
    player->halfWidth = player->animFrame->width >> 1;
    player->halfHeight = player->animFrame->height >> 1;

    /* the followers keep the same distance on the map at both speeds */
    if (player->speed == 1) {
        if (player->act.as.follow.trail->spacing < 20) {
            player->act.as.follow.trail->spacing++;
        } else {
            player->act.as.follow.trail->spacing = 20;
        }
    } else if (player->speed == 2) {
        if (player->act.as.follow.trail->spacing < 10) {
            player->act.as.follow.trail->spacing++;
        } else {
            player->act.as.follow.trail->spacing = 10;
        }
    }

    wayX.w = player->x.w - player->act.as.follow.trail->x[0];
    if (wayX.w < 0) {
        wayX.w *= -1;
    }
    wayY.w = player->y.w - player->act.as.follow.trail->y[0];
    if (wayY.w < 0) {
        wayY.w *= -1;
    }
    speedX = player->velX;
    if (speedX < 0) {
        speedX *= -1;
    }
    speedY = player->velY;
    if (speedY < 0) {
        speedY *= -1;
    }
    if ((wayX.h.hi != 0 || wayY.h.hi != 0) && (speedX != 0 || speedY != 0)) {
        player->act.as.follow.trail->steps++;
        if (player->act.as.follow.trail->spacing > player->act.as.follow.trail->lag[0]) {
            player->act.as.follow.trail->lag[0]++;
        } else if (player->act.as.follow.trail->spacing < player->act.as.follow.trail->lag[0]) {
            player->act.as.follow.trail->lag[0]--;
        }
        if (player->act.as.follow.trail->spacing * 2 > player->act.as.follow.trail->lag[1]) {
            player->act.as.follow.trail->lag[1]++;
        } else if (player->act.as.follow.trail->spacing * 2 < player->act.as.follow.trail->lag[1]) {
            player->act.as.follow.trail->lag[1]--;
        }
        if (player->act.as.follow.trail->spacing * 3 > player->act.as.follow.trail->lag[2]) {
            player->act.as.follow.trail->lag[2]++;
        } else if (player->act.as.follow.trail->spacing * 3 < player->act.as.follow.trail->lag[2]) {
            player->act.as.follow.trail->lag[2]--;
        }
        for (i = TRAIL_STEPS - 1; i > 0; i--) {
            player->act.as.follow.trail->x[i] = player->act.as.follow.trail->x[i - 1];
            player->act.as.follow.trail->y[i] = player->act.as.follow.trail->y[i - 1];
            player->act.as.follow.trail->pose[i] = player->act.as.follow.trail->pose[i - 1];
        }
        player->act.as.follow.trail->x[0] = player->x.w;
        player->act.as.follow.trail->y[0] = player->y.w;
        player->act.as.follow.trail->pose[0] = player->pose;
    }

    if (gAreasOnSub == 0) {      /* the areas of the sub screen are off */
        return;
    }
    if ((Keys_Pressed() & KEY_A) == 0) {
        return;
    }
    if (Flag_Test(FLAG_PLAYER_STOPPED) != 0) {
        return;
    }

    x = player->x.h.hi;
    y = player->y.h.hi;
    sidesToPlayer = 0;
    other = gCharactersSub;
    for (i = 0; i < MAX_CHARACTERS; i++, other++) {
        if ((other->flags & CHARACTER_IN_USE) != 0 && (other->flags & CHARACTER_ROLE) != CHARACTER_PLAYER &&
            (other->flags & CHARACTER_ROLE) != CHARACTER_FOLLOWER_1 && (other->flags & CHARACTER_ROLE) != CHARACTER_FOLLOWER_2 &&
            (other->flags & CHARACTER_ROLE) != CHARACTER_FOLLOWER_3) {
            otherX = other->x.h.hi;
            otherY = other->y.h.hi;
            width = other->animFrame->width * 2 + 16;
            height = other->animFrame->height * 2 + 10;
            left = otherX - width / 2;
            top = otherY - height / 2;
            right = width + left;
            bottom = height + top;
            if (x >= left && x <= right && y >= top && y <= bottom) {
                sidesToOther = 0;
                if (y > otherY) {
                    sidesToOther |= SIDE_UP;
                    sidesToPlayer |= SIDE_DOWN;
                } else {
                    sidesToOther |= SIDE_DOWN;
                    sidesToPlayer |= SIDE_UP;
                }
                if (x > otherX) {
                    sidesToOther |= SIDE_LEFT;
                    sidesToPlayer |= SIDE_RIGHT;
                } else {
                    sidesToOther |= SIDE_RIGHT;
                    sidesToPlayer |= SIDE_LEFT;
                }
                if ((player->sides & sidesToOther) == 0) {
                    return;
                }
                Script_SetVar(SCRIPT_VAR_TOUCHED, i + 100);
                sTouchedCharacter = i;
                if ((other->flags & CHARACTER_ROLE) == CHARACTER_STANDING) {
                    return;
                }
                Character_SetSides(other, sidesToPlayer);
                return;
            }
        }
    }
}

/* 0x02063EE8 Roles CHARACTER_FOLLOWER_1 to _3: goes behind the player */
void Character_StartFollower(MapCharacter *character)
{
    character->action = ACTION_FOLLOWER;
    character->act.as.follow.owner = character;
    character->act.as.follow.trail = &sPlayerTrail;
}

/* 0x02063F04 Action 2: takes the place and the pose that the player had some steps before. The step is not set for any other role
 * (the ROM reads it all the same). */
void Character_ActFollower(MapCharacter *character)
{
    s32 step;

    character->act.as.follow.trail = &sPlayerTrail;
    if (Flag_Test(FLAG_FOLLOWERS_STOPPED) == 0) {
        u32 role = character->flags & CHARACTER_ROLE;
        if (role == CHARACTER_FOLLOWER_1) {
            step = character->act.as.follow.trail->lag[0] - 1;
        } else if (role == CHARACTER_FOLLOWER_2) {
            step = character->act.as.follow.trail->lag[1] - 1;
        } else if (role == CHARACTER_FOLLOWER_3) {
            step = character->act.as.follow.trail->lag[2] - 1;
        }
        character->velX = character->act.as.follow.trail->x[step] - character->x.w;
        character->velY = character->act.as.follow.trail->y[step] - character->y.w;
        character->pose = character->act.as.follow.trail->pose[step];
        if ((character->flags & CHARACTER_KEEP_POSE) == 0) {
            if (character->x.w == character->lastX.w && character->y.w == character->lastY.w) {
                character->pose -= POSE_WALK;
            }
            if (character->pose < 0) {
                character->pose += POSE_WALK;
            }
        }
    }
    if ((character->flags & CHARACTER_ANIM_OFF) == 0) {
        character->animFrame = CharacterAnim_GetFrame(character->anim, character->pose, &character->animTime);
        character->frame = character->animFrame->picture;
    }
    character->halfWidth = character->animFrame->width >> 1;
    character->halfHeight = character->animFrame->height >> 1;
}

/* 0x02064050 Role CHARACTER_STANDING: marks its place in the collision map once and stays there */
void Character_StartStandingMain(s32 slot)
{
    MapCharacter *character = Character_GetMain(slot);

    character->flags = (character->flags & ~CHARACTER_ROLE) | CHARACTER_STANDING;
    character->image = gCharacterImages[gCharacterImageIds[character->kind].file];
    character->anim = gCharacterAnims[gCharacterAnimIds[character->kind].file];
    character->animFrame = character->anim->frames;
    Collision_MarkCharacterMain(slot);
    character->action = ACTION_STANDING;
    character->act.as.follow.owner = character;
}

/* 0x020640D8 The same for the sub screen */
void Character_StartStandingSub(s32 slot)
{
    MapCharacter *character = Character_GetSub(slot);

    character->flags = (character->flags & ~CHARACTER_ROLE) | CHARACTER_STANDING;
    character->image = gCharacterImages[gCharacterImageIds[character->kind].file];
    character->anim = gCharacterAnims[gCharacterAnimIds[character->kind].file];
    character->animFrame = character->anim->frames;
    Collision_MarkCharacterSub(slot);
    character->action = ACTION_STANDING;
    character->act.as.follow.owner = character;
}

/* 0x02064160 Action 3: only the animation goes on */
void Character_ActStanding(MapCharacter *character)
{
    if ((character->flags & CHARACTER_ANIM_OFF) == 0) {
        character->animFrame = CharacterAnim_GetFrame(character->anim, character->pose, &character->animTime);
        character->frame = character->animFrame->picture;
    }
    character->halfWidth = character->animFrame->width >> 1;
    character->halfHeight = character->animFrame->height >> 1;
}

/* 0x020641B4 Role CHARACTER_WANDERING: walks about in a box whose middle is the place where it stands now */
void Character_WanderMain(s32 slot, s32 width, s32 height)
{
    MapCharacter *character = Character_GetMain(slot);
    CharacterWander *wander;

    character->flags = (character->flags & ~CHARACTER_ROLE) | CHARACTER_WANDERING;
    character->action = ACTION_WANDER;
    wander = &character->act.as.wander;
    wander->owner = character;
    wander->timer = 0;
    wander->left = character->x.h.hi - (width >> 1);
    wander->top = character->y.h.hi - (height >> 1);
    wander->right = wander->left + width;
    wander->bottom = wander->top + height;
    wander->stopped = 0;
}

/* 0x02064224 The same for the sub screen */
void Character_WanderSub(s32 slot, s32 width, s32 height)
{
    MapCharacter *character = Character_GetSub(slot);
    CharacterWander *wander;

    character->flags = (character->flags & ~CHARACTER_ROLE) | CHARACTER_WANDERING;
    character->action = ACTION_WANDER;
    wander = &character->act.as.wander;
    wander->owner = character;
    wander->timer = 0;
    wander->left = character->x.h.hi - (width >> 1);
    wander->top = character->y.h.hi - (height >> 1);
    wander->right = wander->left + width;
    wander->bottom = wander->top + height;
    wander->stopped = 0;
}

/* 0x02064294 A wandering character stands until Character_ResumeWanderMain */
void Character_StopWanderMain(s32 slot)
{
    MapCharacter *character = Character_GetMain(slot);

    if (character != 0) {
        character->act.as.wander.stopped = 1;
    }
}

/* 0x020642B0 The same for the sub screen */
void Character_StopWanderSub(s32 slot)
{
    MapCharacter *character = Character_GetSub(slot);

    if (character != 0) {
        character->act.as.wander.stopped = 1;
    }
}

/* 0x020642CC It wanders again */
void Character_ResumeWanderMain(s32 slot)
{
    MapCharacter *character = Character_GetMain(slot);

    if (character != 0) {
        character->act.as.wander.stopped = 0;
    }
}

/* 0x020642E8 The same for the sub screen */
void Character_ResumeWanderSub(s32 slot)
{
    MapCharacter *character = Character_GetSub(slot);

    if (character != 0) {
        character->act.as.wander.stopped = 0;
    }
}

/* 0x02064304 Ends the wandering for good; any other action too, nobody asks which one runs */
void Character_EndWanderMain(s32 slot)
{
    MapCharacter *character = Character_GetMain(slot);

    if (character != 0) {
        character->action = ACTION_IDLE;
    }
}

/* 0x0206431C The same for the sub screen */
void Character_EndWanderSub(s32 slot)
{
    MapCharacter *character = Character_GetSub(slot);

    if (character != 0) {
        character->action = ACTION_IDLE;
    }
}

/* 0x02064334 Action 4: every 16 frames it stops, and one time in eight it goes on in a new direction inside its box */
void Character_ActWander(MapCharacter *character)
{
    CharacterWander *wander = &character->act.as.wander;
    s32 random;
    s32 direction;
    s32 x;
    s32 y;
    MapAnimFrame *frame;

    if (wander->stopped != 0) {
        character->velX = 0;
        character->velY = 0;
    } else {
        wander->timer++;
        if (wander->timer >= 16) {
            x = character->x.h.hi;
            y = character->y.h.hi;
            wander->timer = 0;
            random = Random_Below(0xffff);
            character->velX = 0;
            character->velY = 0;
            if (random % 8 == 0) {
                random = Random_Below(0xffff);
                direction = random % 3;     /* 0 = right, 1 = left, else only up or down */
                if (direction == 0 && x < wander->right) {
                    character->velX += ONE_PIXEL;
                    if (random < 0xffff / 3 && y > wander->top) {
                        character->velY -= ONE_PIXEL / 2;
                    } else if (random < 0xffff / 3 * 2 && y < wander->bottom) {
                        character->velY += ONE_PIXEL / 2;
                    }
                } else if (direction == 1 && x > wander->left) {
                    character->velX -= ONE_PIXEL;
                    if (random < 0xffff / 3 && y > wander->top) {
                        character->velY -= ONE_PIXEL / 2;
                    } else if (random < 0xffff / 3 * 2 && y < wander->bottom) {
                        character->velY += ONE_PIXEL / 2;
                    }
                } else {
                    if (random < 0xffff / 3 && y > wander->top) {
                        character->velY -= ONE_PIXEL;
                    } else if (random < 0xffff / 3 * 2 && y < wander->bottom) {
                        character->velY += ONE_PIXEL;
                    }
                }
            }
        }
        if ((character->flags & CHARACTER_KEEP_POSE) == 0) {
            Character_UpdatePose(character);
        }
    }
    if ((character->flags & CHARACTER_ANIM_OFF) == 0) {
        frame = CharacterAnim_GetFrame(character->anim, character->pose, &character->animTime);
        character->animFrame = frame;
        character->frame = frame->picture;
    }
    character->halfWidth = character->animFrame->width >> 1;
    character->halfHeight = character->animFrame->height >> 1;
}

/* 0x02064548 Prepares a walk from the place of a character to x, y; speed in pixels a frame or WALK_AT_ONCE */
void CharacterWalk_Start(CharacterWalk *walk, MapCharacter *character, u8 mode, s16 x, s16 y, s8 speed)
{
    Split32 wayX;
    Split32 wayY;
    Split32 distance;

    wayX.w = 0;
    wayY.w = 0;
    distance.w = 0;
    walk->owner = character;
    walk->mode = mode;
    walk->startX = character->x.h.hi;
    walk->startY = character->y.h.hi;
    walk->goalX = x;
    walk->goalY = y;
    walk->speed = speed;
    if (walk->mode == WALK_STRAIGHT) {
        s16 startY;
        s16 goalY;
        s16 startX;
        s16 goalX;
        goalX = walk->goalX;
        startX = walk->startX;
        startY = walk->startY;
        goalY = walk->goalY;

        wayX.h.hi = goalX - startX;
        wayY.h.hi = goalY - startY;
        distance.h.hi = (s16)_fsqrt(((float)goalX - (float)startX) * ((float)goalX - (float)startX) +
                                 ((float)goalY - (float)startY) * ((float)goalY - (float)startY));
        if (distance.h.hi == 0) {
            distance.h.hi = 1;
        }
        walk->stepX = wayX.w / distance.h.hi;
        walk->stepY = wayY.w / distance.h.hi;
    }
    walk->signX = 0;
    walk->signY = 0;
    if (walk->goalX < walk->startX) {
        walk->signX = -1;
    } else if (walk->goalX > walk->startX) {
        walk->signX = 1;
    }
    if (walk->goalY < walk->startY) {
        walk->signY = -1;
    } else if (walk->goalY > walk->startY) {
        walk->signY = 1;
    }
    walk->trail = &sPlayerTrail;
}

/* 0x0206470C The same with the number of frames in place of the speed. With WALK_EIGHT_WAYS the number has no effect, the speed
 * is 1. */
void CharacterWalk_StartTimed(CharacterWalk *walk, MapCharacter *character, u8 mode, s16 x, s16 y, s8 frames)
{
    Split32 wayX;
    Split32 wayY;

    wayX.w = 0;
    wayY.w = 0;
    walk->owner = character;
    walk->mode = mode;
    walk->startX = character->x.h.hi;
    walk->startY = character->y.h.hi;
    walk->goalX = x;
    walk->goalY = y;
    walk->speed = 1;
    if (walk->mode == WALK_STRAIGHT) {
        wayX.h.hi = walk->goalX - walk->startX;
        wayY.h.hi = walk->goalY - walk->startY;
        walk->stepX = wayX.w / frames;
        walk->stepY = wayY.w / frames;
    }
    walk->signX = 0;
    walk->signY = 0;
    if (walk->goalX < walk->startX) {
        walk->signX = -1;
    } else if (walk->goalX > walk->startX) {
        walk->signX = 1;
    }
    if (walk->goalY < walk->startY) {
        walk->signY = -1;
    } else if (walk->goalY > walk->startY) {
        walk->signY = 1;
    }
    walk->trail = &sPlayerTrail;
}

/* 0x02064800 Action 5: walks to a place on the map. Nothing happens while the character is still on another walk. */
void Character_WalkToMain(s32 slot, u8 mode, s16 x, s16 y, s8 speed)
{
    MapCharacter *character = Character_GetMain(slot);

    if (character != 0 && character->action != ACTION_WALK) {
        character->act.as.walk.resumeAction = ACTION_NONE;
        if (character->action == ACTION_PLAYER || character->action == ACTION_FOLLOWER) {
            character->act.as.walk.resumeAction = character->action;
        }
        character->action = ACTION_WALK;
        CharacterWalk_Start(&character->act.as.walk, character, mode, x, y, speed);
    }
}

/* 0x0206486C The same for the sub screen */
void Character_WalkToSub(s32 slot, u8 mode, s16 x, s16 y, s8 speed)
{
    MapCharacter *character = Character_GetSub(slot);

    if (character != 0 && character->action != ACTION_WALK) {
        character->act.as.walk.resumeAction = ACTION_NONE;
        if (character->action == ACTION_PLAYER || character->action == ACTION_FOLLOWER) {
            character->act.as.walk.resumeAction = character->action;
        }
        character->action = ACTION_WALK;
        CharacterWalk_Start(&character->act.as.walk, character, mode, x, y, speed);
    }
}

/* 0x020648D8 The same with a distance from where the character stands */
void Character_WalkByMain(s32 slot, u8 mode, s32 dx, s32 dy, s8 speed)
{
    MapCharacter *character = Character_GetMain(slot);

    if (character == 0 || character->action == ACTION_WALK) {
        return;
    }
    character->act.as.walk.resumeAction = ACTION_NONE;
    if (character->action == ACTION_PLAYER || character->action == ACTION_FOLLOWER) {
        character->act.as.walk.resumeAction = character->action;
    }
    character->action = ACTION_WALK;
    CharacterWalk_Start(&character->act.as.walk, character, mode, (s16)(character->x.h.hi + dx), (s16)(character->y.h.hi + dy),
                        speed);
}

/* 0x02064960 The same for the sub screen */
void Character_WalkBySub(s32 slot, u8 mode, s32 dx, s32 dy, s8 speed)
{
    MapCharacter *character = Character_GetSub(slot);

    if (character == 0 || character->action == ACTION_WALK) {
        return;
    }
    character->act.as.walk.resumeAction = ACTION_NONE;
    if (character->action == ACTION_PLAYER || character->action == ACTION_FOLLOWER) {
        character->act.as.walk.resumeAction = character->action;
    }
    character->action = ACTION_WALK;
    CharacterWalk_Start(&character->act.as.walk, character, mode, (s16)(character->x.h.hi + dx), (s16)(character->y.h.hi + dy),
                        speed);
}

/* 0x020649E8 One frame of a walk: sets the way of this frame and holds the character at the goal. Returns REACHED_... bits. When
 * the player walks, the steps go into the trail as in Character_ActPlayer. */
u8 CharacterWalk_Step(CharacterWalk *walk)
{
    u8 reached = 0;
    MapCharacter *character = walk->owner;
    Split32 wayX;
    Split32 wayY;
    s32 speedX;
    s32 speedY;
    s32 i;

    character->speed = walk->speed;
    switch (walk->mode) {
    case WALK_EIGHT_WAYS:
        character->velX = 0;
        character->velY = 0;
        if (walk->goalY < character->y.h.hi) {
            if (walk->goalX < character->x.h.hi) {
                character->velX -= walk->speed << 16;
                character->velY -= walk->speed << 15;
            } else if (walk->goalX > character->x.h.hi) {
                character->velX += walk->speed << 16;
                character->velY -= walk->speed << 15;
            } else {
                character->velX = 0;
                character->velY -= walk->speed << 16;
            }
        } else if (walk->goalY > character->y.h.hi) {
            if (walk->goalX < character->x.h.hi) {
                character->velX -= walk->speed << 16;
                character->velY += walk->speed << 15;
            } else if (walk->goalX > character->x.h.hi) {
                character->velX += character->speed << 16;
                character->velY += walk->speed << 15;
            } else {
                character->velX = 0;
                character->velY += walk->speed << 16;
            }
        } else {
            if (walk->goalX < character->x.h.hi) {
                character->velX -= walk->speed << 16;
                character->velY = 0;
            } else if (walk->goalX > character->x.h.hi) {
                character->velX += walk->speed << 16;
                character->velY = 0;
            } else {
                character->velX = 0;
                character->velY = 0;
            }
        }
        break;
    case WALK_STRAIGHT:
        character->velX = walk->stepX * walk->speed;
        character->velY = walk->stepY * walk->speed;
        break;
    }

    if (walk->speed == WALK_AT_ONCE) {
        character->x.h.hi = walk->goalX;
        character->y.h.hi = walk->goalY;
    }

    if (walk->signY == -1) {
        if (walk->signX == -1) {
            if (character->y.h.hi <= walk->goalY) {
                character->y.h.hi = walk->goalY;
                reached |= REACHED_Y;
            }
            if (character->x.h.hi <= walk->goalX) {
                character->x.h.hi = walk->goalX;
                reached |= REACHED_X;
            }
        } else if (walk->signX == 1) {
            if (character->y.h.hi <= walk->goalY) {
                character->y.h.hi = walk->goalY;
                reached |= REACHED_Y;
            }
            if (character->x.h.hi >= walk->goalX) {
                character->x.h.hi = walk->goalX;
                reached |= REACHED_X;
            }
        } else if (character->y.h.hi <= walk->goalY) {
            character->y.h.hi = walk->goalY;
            character->x.h.hi = walk->goalX;
            reached |= REACHED_GOAL;
        }
    } else if (walk->signY == 1) {
        if (walk->signX == -1) {
            if (character->y.h.hi >= walk->goalY) {
                character->y.h.hi = walk->goalY;
                reached |= REACHED_Y;
            }
            if (character->x.h.hi <= walk->goalX) {
                character->x.h.hi = walk->goalX;
                reached |= REACHED_X;
            }
        } else if (walk->signX == 1) {
            if (character->y.h.hi >= walk->goalY) {
                character->y.h.hi = walk->goalY;
                reached |= REACHED_Y;
            }
            if (character->x.h.hi >= walk->goalX) {
                character->x.h.hi = walk->goalX;
                reached |= REACHED_X;
            }
        } else if (character->y.h.hi >= walk->goalY) {
            character->y.h.hi = walk->goalY;
            character->x.h.hi = walk->goalX;
            reached |= REACHED_GOAL;
        }
    } else {
        if (walk->signX == -1) {
            if (character->x.h.hi <= walk->goalX) {
                character->y.h.hi = walk->goalY;
                character->x.h.hi = walk->goalX;
                reached |= REACHED_GOAL;
            }
        } else if (walk->signX == 1) {
            if (character->x.h.hi >= walk->goalX) {
                character->y.h.hi = walk->goalY;
                character->x.h.hi = walk->goalX;
                reached |= REACHED_GOAL;
            }
        } else {
            character->y.h.hi = walk->goalY;
            character->x.h.hi = walk->goalX;
            reached |= REACHED_GOAL;
        }
    }

    if (reached == REACHED_GOAL) {
        character->velX = 0;
        character->velY = 0;
    }

    if ((character->flags & CHARACTER_ROLE) != CHARACTER_PLAYER) {
        return reached;
    }
    if (character->speed == 1) {
        if (walk->trail->spacing < 20) {
            walk->trail->spacing++;
        } else {
            walk->trail->spacing = 20;
        }
    } else if (character->speed == 2) {
        if (walk->trail->spacing < 10) {
            walk->trail->spacing++;
        } else {
            walk->trail->spacing = 10;
        }
    }

    wayX.w = character->x.w - walk->trail->x[0];
    if (wayX.w < 0) {
        wayX.w *= -1;
    }
    wayY.w = character->y.w - walk->trail->y[0];
    if (wayY.w < 0) {
        wayY.w *= -1;
    }
    speedX = character->velX;
    if (speedX < 0) {
        speedX *= -1;
    }
    speedY = character->velY;
    if (speedY < 0) {
        speedY *= -1;
    }

    if ((wayX.h.hi != 0 || wayY.h.hi != 0) && (speedX != 0 || speedY != 0)) {
        walk->trail->steps++;
        if (walk->trail->spacing > walk->trail->lag[0]) {
            walk->trail->lag[0]++;
        } else if (walk->trail->spacing < walk->trail->lag[0]) {
            walk->trail->lag[0]--;
        }
        if (walk->trail->lag[1] < walk->trail->spacing * 2) {
            walk->trail->lag[1]++;
        } else if (walk->trail->spacing * 2 < walk->trail->lag[1]) {
            walk->trail->lag[1]--;
        }
        if (walk->trail->spacing * 3 > walk->trail->lag[2]) {
            walk->trail->lag[2]++;
        } else if (walk->trail->spacing * 3 < walk->trail->lag[2]) {
            walk->trail->lag[2]--;
        }
        for (i = TRAIL_STEPS - 1; i > 0; i--) {
            walk->trail->x[i] = walk->trail->x[i - 1];
            walk->trail->y[i] = walk->trail->y[i - 1];
            walk->trail->pose[i] = walk->trail->pose[i - 1];
        }
        walk->trail->x[0] = character->x.w;
        walk->trail->y[0] = character->y.w;
        walk->trail->pose[0] = character->pose;
    }

    return reached;
}

/* 0x02064F90 Action 5: walks to its goal, then the player and the followers go on with what they did before */
void Character_ActWalk(MapCharacter *character)
{
    s32 reached = CharacterWalk_Step(&character->act.as.walk);
    if (!(character->flags & CHARACTER_KEEP_POSE)) {
        Character_UpdatePose(character);
    }
    if (!(character->flags & CHARACTER_ANIM_OFF)) {
        MapAnimFrame *frame = CharacterAnim_GetFrame(character->anim, character->pose, &character->animTime);
        character->animFrame = frame;
        character->frame = frame->picture;
    }
    character->halfWidth = character->animFrame->width >> 1;
    character->halfHeight = character->animFrame->height >> 1;
    if (reached == REACHED_GOAL) {
        character->action = ACTION_IDLE;
        Character_ResumeRole(character);
    }
}

/* 0x0206501C 1 = the character is not on a walk; also when there is no character */
u8 Character_IsWalkDoneMain(s32 slot)
{
    MapCharacter *character = Character_GetMain(slot);

    if (character == 0) {
        return 1;
    }
    return character->action != ACTION_WALK;
}

/* 0x02065048 The same for the sub screen */
u8 Character_IsWalkDoneSub(s32 slot)
{
    MapCharacter *character = Character_GetSub(slot);

    if (character == 0) {
        return 1;
    }
    return character->action != ACTION_WALK;
}

/* 0x02065074 After a walk: the character is the player or a follower again */
void Character_ResumeRole(MapCharacter *character)
{
    if (character->act.as.walk.resumeAction == ACTION_PLAYER) {
        Character_StartPlayer(character);
    }
    if (character->act.as.walk.resumeAction != ACTION_FOLLOWER) {
        return;
    }
    Character_StartFollower(character);
}

/* 0x020650A4 Ends a walk where the character is now. The main screen has no such function. */
void Character_StopWalkSub(s32 slot)
{
    MapCharacter *character = Character_GetSub(slot);

    if (character == 0) {
        return;
    }
    if (character->action != ACTION_WALK) {
        return;
    }
    character->action = ACTION_IDLE;
    Character_ResumeRole(character);
}

/* 0x020650D0 Action 6: the character runs a list of commands (0 to 7). The list is empty now: the CharacterPath_Add... functions write
 * the commands, CharacterPath_EndMain closes it. loops: PATH_FOR_EVER, or once. */
void Character_BeginPathMain(u16 slot, s16 loops, u8 list)
{
    MapCharacter *character = Character_GetMain(slot);
    CharacterPath *path;

    if (character == 0 || character->action == ACTION_PATH) {
        return;
    }
    character->act.as.path.owner = character;
    path = &character->act.as.path;
    path->loops = loops;
    path->loopsDone = 0;
    path->position = 0;
    path->end = 0;
    path->list = list;
    path->wait = 0;
    character->action = ACTION_PATH;
    sPathCharacterMain = slot;
}

/* 0x02065130 The same for the sub screen */
void Character_BeginPathSub(u16 slot, s16 loops, u8 list)
{
    MapCharacter *character = Character_GetSub(slot);
    CharacterPath *path;

    if (character == 0 || character->action == ACTION_PATH) {
        return;
    }
    character->act.as.path.owner = character;
    path = &character->act.as.path;
    path->loops = loops;
    path->loopsDone = 0;
    path->position = 0;
    path->end = 0;
    path->list = list;
    path->wait = 0;
    character->action = ACTION_PATH;
    sPathCharacterSub = slot;
}

/* 0x02065190 Action 6: carries out one command of the path in each frame. At the end mark: PATH_FOR_EVER begins again; any number of
 * loops from 1 on ends the path after the first round, and 0 never leaves the end mark (probably a slip of the original). */
void Character_ActPath(MapCharacter *character)
{
    CharacterPath *path;
    s32 position;
    s16 *commands;

    path = &character->act.as.path;
    commands = sPaths[path->list];
    position = path->position;
    switch (commands[position]) {
    case PATH_WALK:
        CharacterWalk_Start(&path->walk, character, commands[position + 1], commands[position + 2], commands[position + 3],
                            commands[position + 4]);
        path->position += 5;
        break;
    case PATH_TIMED_WALK:
        CharacterWalk_StartTimed(&path->walk, character, commands[position + 1], commands[position + 2], commands[position + 3],
                                 commands[position + 4]);
        path->position += 5;
        break;
    case PATH_WALK_BY:
        CharacterWalk_Start(&path->walk, character, commands[position + 1], commands[position + 2], commands[position + 3],
                            commands[position + 4]);
        path->position += 5;
        break;
    case PATH_WAIT_WALK:
        if (CharacterWalk_Step(&path->walk) == REACHED_GOAL) {
            path->position++;
        }
        break;
    case PATH_WAIT:
        path->wait++;
        if (path->wait >= commands[path->position + 1]) {
            path->wait = 0;
            path->position += 2;
        }
        break;
    case PATH_SIDES:
        Character_SetSides(character, commands[position + 1]);
        path->position += 2;
        break;
    case PATH_TURN_ON:
        if (character->flags & CHARACTER_IN_USE) {
            character->flags &= ~CHARACTER_KEEP_POSE;
        }
        path->position++;
        break;
    case PATH_TURN_OFF:
        if (character->flags & CHARACTER_IN_USE) {
            character->flags |= CHARACTER_KEEP_POSE;
        }
        path->position++;
        break;
    case PATH_POSE:
        Character_SetPose(character, commands[position + 1]);
        path->position += 2;
        break;
    case PATH_ANIM_ON:
        if (character->flags & CHARACTER_IN_USE) {
            character->flags &= ~CHARACTER_ANIM_OFF;
        }
        path->position++;
        break;
    case PATH_ANIM_OFF:
        if (character->flags & CHARACTER_IN_USE) {
            character->flags |= CHARACTER_ANIM_OFF;
        }
        path->position++;
        break;
    case PATH_FRAME:
        Character_SetFrame(character, commands[position + 1]);
        path->position += 2;
        break;
    case PATH_END:
        path->loopsDone++;
        if (path->loops != PATH_FOR_EVER) {
            if (path->loops >= path->loopsDone) {
                character->action = ACTION_IDLE;
                return;
            }
        } else {
            path->position = 0;
            path->loopsDone = 0;
        }
        break;
    }
    if ((character->flags & CHARACTER_KEEP_POSE) == 0) {
        Character_UpdatePose(character);
    }
    if ((character->flags & CHARACTER_ANIM_OFF) == 0) {
        character->animFrame = CharacterAnim_GetFrame(character->anim, character->pose, &character->animTime);
        character->frame = character->animFrame->picture;
    }
    character->halfWidth = character->animFrame->width >> 1;
    character->halfHeight = character->animFrame->height >> 1;
}

/* 0x0206550C 1 = the character runs no path; also when there is no character */
u8 Character_IsPathDoneMain(s32 slot)
{
    MapCharacter *character = Character_GetMain(slot);

    if (character == 0) {
        return 1;
    }
    return character->action != ACTION_PATH;
}

/* 0x02065538 The same for the sub screen */
u8 Character_IsPathDoneSub(s32 slot)
{
    MapCharacter *character = Character_GetSub(slot);

    if (character == 0) {
        return 1;
    }
    return character->action != ACTION_PATH;
}

/* 0x02065564 Closes the list that Character_BeginPathMain began. The functions behind this one, down to CharacterPath_AddFrameSub,
 * write its commands: each adds one at the end of the list, for the character of the last ..._BeginPath... */
void CharacterPath_EndMain(void)
{
    MapCharacter *character = Character_GetMain(sPathCharacterMain);
    CharacterPath *path;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    sPaths[path->list][path->end] = PATH_END;
    path->end++;
    sPathCharacterMain = NO_CHARACTER;
}

/* 0x020655C0 The same for the sub screen */
void CharacterPath_EndSub(void)
{
    MapCharacter *character = Character_GetSub(sPathCharacterSub);
    CharacterPath *path;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    sPaths[path->list][path->end] = PATH_END;
    path->end++;
    sPathCharacterSub = NO_CHARACTER;
}

/* 0x0206561C Walk to a place and wait until it is reached */
void CharacterPath_AddWalkMain(u8 mode, s16 x, s16 y, s8 speed)
{
    MapCharacter *character = Character_GetMain(sPathCharacterMain);
    CharacterPath *path;
    s16 *commands;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    commands = sPaths[path->list];
    commands[path->end] = PATH_WALK;
    commands[path->end + 1] = mode;
    commands[path->end + 2] = x;
    commands[path->end + 3] = y;
    commands[path->end + 4] = speed;
    commands[path->end + 5] = PATH_WAIT_WALK;
    path->end += 6;
}

/* 0x020656D0 The same for the sub screen */
void CharacterPath_AddWalkSub(u8 mode, s16 x, s16 y, s8 speed)
{
    MapCharacter *character = Character_GetSub(sPathCharacterSub);
    CharacterPath *path;
    s16 *commands;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    commands = sPaths[path->list];
    commands[path->end] = PATH_WALK;
    commands[path->end + 1] = mode;
    commands[path->end + 2] = x;
    commands[path->end + 3] = y;
    commands[path->end + 4] = speed;
    commands[path->end + 5] = PATH_WAIT_WALK;
    path->end += 6;
}

/* 0x02065784 Walk to a place in a number of frames (at least one) and wait until it is reached */
void CharacterPath_AddTimedWalkMain(u8 mode, s16 x, s16 y, s8 frames)
{
    MapCharacter *character;
    CharacterPath *path;
    s16 *commands;

    if (frames < 1) {
        frames = 1;
    }
    character = Character_GetMain(sPathCharacterMain);
    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    commands = sPaths[path->list];
    commands[path->end] = PATH_TIMED_WALK;
    commands[path->end + 1] = mode;
    commands[path->end + 2] = x;
    commands[path->end + 3] = y;
    commands[path->end + 4] = frames;
    commands[path->end + 5] = PATH_WAIT_WALK;
    path->end += 6;
}

/* 0x02065840 The same for the sub screen, but the ROM takes the slot number of the main screen here, with the characters of the sub
 * screen (a slip of the original) */
void CharacterPath_AddTimedWalkSub(u8 mode, s16 x, s16 y, s8 frames)
{
    MapCharacter *character;
    CharacterPath *path;
    s16 *commands;

    if (frames < 1) {
        frames = 1;
    }
    character = Character_GetSub(sPathCharacterMain);
    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    commands = sPaths[path->list];
    commands[path->end] = PATH_TIMED_WALK;
    commands[path->end + 1] = mode;
    commands[path->end + 2] = x;
    commands[path->end + 3] = y;
    commands[path->end + 4] = frames;
    commands[path->end + 5] = PATH_WAIT_WALK;
    path->end += 6;
}

/* 0x020658FC Walk a distance, counted from where the character stands while the list is written, and wait for the end */
void CharacterPath_AddWalkByMain(u8 mode, s16 dx, s16 dy, s8 speed)
{
    MapCharacter *character = Character_GetMain(sPathCharacterMain);
    CharacterPath *path;
    s16 *commands;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    commands = sPaths[path->list];
    commands[path->end] = PATH_WALK_BY;
    commands[path->end + 1] = mode;
    commands[path->end + 2] = character->x.h.hi + dx;
    commands[path->end + 3] = character->y.h.hi + dy;
    commands[path->end + 4] = speed;
    commands[path->end + 5] = PATH_WAIT_WALK;
    path->end += 6;
}

/* 0x020659C0 The same for the sub screen */
void CharacterPath_AddWalkBySub(u8 mode, s16 dx, s16 dy, s8 speed)
{
    MapCharacter *character = Character_GetSub(sPathCharacterSub);
    CharacterPath *path;
    s16 *commands;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    commands = sPaths[path->list];
    commands[path->end] = PATH_WALK_BY;
    commands[path->end + 1] = mode;
    commands[path->end + 2] = character->x.h.hi + dx;
    commands[path->end + 3] = character->y.h.hi + dy;
    commands[path->end + 4] = speed;
    commands[path->end + 5] = PATH_WAIT_WALK;
    path->end += 6;
}

/* 0x02065A84 Wait until the walk is done */
void CharacterPath_AddWaitWalkMain(void)
{
    MapCharacter *character = Character_GetMain(sPathCharacterMain);
    CharacterPath *path;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    sPaths[path->list][path->end] = PATH_WAIT_WALK;
    path->end++;
}

/* 0x02065AD4 The same for the sub screen */
void CharacterPath_AddWaitWalkSub(void)
{
    MapCharacter *character = Character_GetSub(sPathCharacterSub);
    CharacterPath *path;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    sPaths[path->list][path->end] = PATH_WAIT_WALK;
    path->end++;
}

/* 0x02065B24 Wait a number of frames */
void CharacterPath_AddWaitMain(s16 frames)
{
    MapCharacter *character = Character_GetMain(sPathCharacterMain);
    CharacterPath *path;
    s16 *commands;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    commands = sPaths[path->list];
    commands[path->end] = PATH_WAIT;
    commands[path->end + 1] = frames;
    path->end += 2;
}

/* 0x02065B88 The same for the sub screen */
void CharacterPath_AddWaitSub(s16 frames)
{
    MapCharacter *character = Character_GetSub(sPathCharacterSub);
    CharacterPath *path;
    s16 *commands;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    commands = sPaths[path->list];
    commands[path->end] = PATH_WAIT;
    commands[path->end + 1] = frames;
    path->end += 2;
}

/* 0x02065BEC Turn to a side (SIDE_...) */
void CharacterPath_AddSidesMain(u8 sides)
{
    MapCharacter *character = Character_GetMain(sPathCharacterMain);
    CharacterPath *path;
    s16 *commands;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    commands = sPaths[path->list];
    commands[path->end] = PATH_SIDES;
    commands[path->end + 1] = sides;
    path->end += 2;
}

/* 0x02065C50 The same for the sub screen */
void CharacterPath_AddSidesSub(u8 sides)
{
    MapCharacter *character = Character_GetSub(sPathCharacterSub);
    CharacterPath *path;
    s16 *commands;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    commands = sPaths[path->list];
    commands[path->end] = PATH_SIDES;
    commands[path->end + 1] = sides;
    path->end += 2;
}

/* 0x02065CB4 From here on the pose follows the walk */
void CharacterPath_AddTurnOnMain(void)
{
    MapCharacter *character = Character_GetMain(sPathCharacterMain);
    CharacterPath *path;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    sPaths[path->list][path->end] = PATH_TURN_ON;
    path->end++;
}

/* 0x02065D04 The same for the sub screen */
void CharacterPath_AddTurnOnSub(void)
{
    MapCharacter *character = Character_GetSub(sPathCharacterSub);
    CharacterPath *path;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    sPaths[path->list][path->end] = PATH_TURN_ON;
    path->end++;
}

/* 0x02065D54 From here on the pose stays, whatever the direction */
void CharacterPath_AddTurnOffMain(void)
{
    MapCharacter *character = Character_GetMain(sPathCharacterMain);
    CharacterPath *path;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    sPaths[path->list][path->end] = PATH_TURN_OFF;
    path->end++;
}

/* 0x02065DA4 The same for the sub screen */
void CharacterPath_AddTurnOffSub(void)
{
    MapCharacter *character = Character_GetSub(sPathCharacterSub);
    CharacterPath *path;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    sPaths[path->list][path->end] = PATH_TURN_OFF;
    path->end++;
}

/* 0x02065DF4 Take a pose (Character_SetPose) */
void CharacterPath_AddPoseMain(s16 pose)
{
    MapCharacter *character = Character_GetMain(sPathCharacterMain);
    CharacterPath *path;
    s16 *commands;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    commands = sPaths[path->list];
    commands[path->end] = PATH_POSE;
    commands[path->end + 1] = pose;
    path->end += 2;
}

/* 0x02065E58 The same for the sub screen */
void CharacterPath_AddPoseSub(s16 pose)
{
    MapCharacter *character = Character_GetSub(sPathCharacterSub);
    CharacterPath *path;
    s16 *commands;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    commands = sPaths[path->list];
    commands[path->end] = PATH_POSE;
    commands[path->end + 1] = pose;
    path->end += 2;
}

/* 0x02065EBC The animation goes on */
void CharacterPath_AddAnimOnMain(void)
{
    MapCharacter *character = Character_GetMain(sPathCharacterMain);
    CharacterPath *path;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    sPaths[path->list][path->end] = PATH_ANIM_ON;
    path->end++;
}

/* 0x02065F0C The same for the sub screen */
void CharacterPath_AddAnimOnSub(void)
{
    MapCharacter *character = Character_GetSub(sPathCharacterSub);
    CharacterPath *path;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    sPaths[path->list][path->end] = PATH_ANIM_ON;
    path->end++;
}

/* 0x02065F5C The animation stops at its picture */
void CharacterPath_AddAnimOffMain(void)
{
    MapCharacter *character = Character_GetMain(sPathCharacterMain);
    CharacterPath *path;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    sPaths[path->list][path->end] = PATH_ANIM_OFF;
    path->end++;
}

/* 0x02065FAC The same for the sub screen */
void CharacterPath_AddAnimOffSub(void)
{
    MapCharacter *character = Character_GetSub(sPathCharacterSub);
    CharacterPath *path;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    sPaths[path->list][path->end] = PATH_ANIM_OFF;
    path->end++;
}

/* 0x02065FFC Show one picture (Character_SetFrame) */
void CharacterPath_AddFrameMain(s16 frame)
{
    MapCharacter *character = Character_GetMain(sPathCharacterMain);
    CharacterPath *path;
    s16 *commands;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    commands = sPaths[path->list];
    commands[path->end] = PATH_FRAME;
    commands[path->end + 1] = frame;
    path->end += 2;
}

/* 0x02066060 The same for the sub screen */
void CharacterPath_AddFrameSub(s16 frame)
{
    MapCharacter *character = Character_GetSub(sPathCharacterSub);
    CharacterPath *path;
    s16 *commands;

    if (character == 0) {
        return;
    }
    path = &character->act.as.path;
    commands = sPaths[path->list];
    commands[path->end] = PATH_FRAME;
    commands[path->end + 1] = frame;
    path->end += 2;
}

/* 0x020660C4 Ends the path of a character at once. The slot must not be empty. */
void Character_StopPathMain(s32 slot)
{
    MapCharacter *character = Character_GetMain(slot);

    if (character->action == ACTION_PATH) {
        character->action = ACTION_IDLE;
    }
}

/* 0x020660E0 The same for the sub screen */
void Character_StopPathSub(s32 slot)
{
    MapCharacter *character = Character_GetSub(slot);

    if (character->action == ACTION_PATH) {
        character->action = ACTION_IDLE;
    }
}

/* 0x020660FC The colours of a character go up and down, 16 steps each way, in steps of the given colour */
void Character_BlinkMain(s32 slot, u16 color)
{
    BlinkCallback *callback;
    CharacterBlink *blink;
    MapCharacter *character;

    Character_StopBlinkMain(slot);
    character = Character_GetMain(slot);
    CallbackList_Add(character->callbacks, Character_BlinkCallbackMain, &callback, &blink, sizeof(CharacterBlink), 0);
    blink->owner = character;
    memcpy(blink->saved, character->paletteFile->data, sizeof(blink->saved));
    blink->blinkColor = color;
    blink->addedColor = color;
    blink->level = 0;
    blink->step = 1;
}

/* 0x02066194 The same for the sub screen */
void Character_BlinkSub(s32 slot, u16 color)
{
    BlinkCallback *callback;
    CharacterBlink *blink;
    MapCharacter *character;

    Character_StopBlinkSub(slot);
    character = Character_GetSub(slot);
    CallbackList_Add(character->callbacks, Character_BlinkCallbackSub, &callback, &blink, sizeof(CharacterBlink), 0);
    blink->owner = character;
    memcpy(blink->saved, character->paletteFile->data, sizeof(blink->saved));
    blink->blinkColor = color;
    blink->addedColor = color;
    blink->level = 0;
    blink->step = 1;
}

/* 0x0206622C Ends the blinking and puts the colours back */
void Character_StopBlinkMain(s32 slot)
{
    MapCharacter *character = Character_GetMain(slot);
    s32 i;

    if (character == 0) {
        return;
    }
    for (i = 0; i < MAX_CALLBACKS; i++) {
        if (character->callbacks[i].update == Character_BlinkCallbackMain) {
            break;
        }
    }
    if (i == MAX_CALLBACKS) {
        return;
    }
    Palette_LoadMain((u16)(character->palette * ROW_COLORS + COLORS_OBJ_EXT), ROW_COLORS, character->callbacks[i].buffer->saved);
    CallbackList_Remove(&character->callbacks[i]);
}

/* 0x020662A4 The same for the sub screen */
void Character_StopBlinkSub(s32 slot)
{
    MapCharacter *character = Character_GetSub(slot);
    s32 i;

    if (character == 0) {
        return;
    }
    for (i = 0; i < MAX_CALLBACKS; i++) {
        if (character->callbacks[i].update == Character_BlinkCallbackSub) {
            break;
        }
    }
    if (i == MAX_CALLBACKS) {
        return;
    }
    Palette_LoadSub((u16)(character->palette * ROW_COLORS + COLORS_OBJ_EXT), ROW_COLORS, character->callbacks[i].buffer->saved);
    CallbackList_Remove(&character->callbacks[i]);
}

/* 0x0206631C Callback of Character_BlinkMain, once a frame: adds more or less of the colour to the saved ones */
void Character_BlinkCallbackMain(s32 unused, CharacterBlink *blink)
{
    MapCharacter *character = blink->owner;

    memcpy(blink->colors, blink->saved, sizeof(blink->colors));
    if (blink->step > 0) {
        Palette_AddColor(&blink->addedColor, 0, 0, blink->blinkColor);
        Palette_AddColor(blink->colors, 0, ROW_COLORS - 1, blink->addedColor);
    } else {
        Palette_SubtractColor(&blink->addedColor, 0, 0, blink->blinkColor);
        Palette_AddColor(blink->colors, 0, ROW_COLORS - 1, blink->addedColor);
    }
    Palette_LoadMain((u16)(character->palette * ROW_COLORS + COLORS_OBJ_EXT), ROW_COLORS, blink->colors);
    blink->level += blink->step;
    if (blink->level >= 16 || blink->level <= 0) {
        blink->step *= -1;
    }
}

/* 0x020663E4 The same for the sub screen */
void Character_BlinkCallbackSub(s32 unused, CharacterBlink *blink)
{
    MapCharacter *character = blink->owner;

    memcpy(blink->colors, blink->saved, sizeof(blink->colors));
    if (blink->step > 0) {
        Palette_AddColor(&blink->addedColor, 0, 0, blink->blinkColor);
        Palette_AddColor(blink->colors, 0, ROW_COLORS - 1, blink->addedColor);
    } else {
        Palette_SubtractColor(&blink->addedColor, 0, 0, blink->blinkColor);
        Palette_AddColor(blink->colors, 0, ROW_COLORS - 1, blink->addedColor);
    }
    Palette_LoadSub((u16)(character->palette * ROW_COLORS + COLORS_OBJ_EXT), ROW_COLORS, blink->colors);
    blink->level += blink->step;
    if (blink->level >= 16 || blink->level <= 0) {
        blink->step *= -1;
    }
}

/* 0x020664AC Puts the characters of the sub screen, the trail and the paths into the save data; an empty slot is filled with -1. Their
 * block stands 4 bytes behind the start of gSaveData.map, from which overlay 0 reaches the parts that follow. */
void Character_SaveAll(void)
{
    s32 i;
    SavedCharacters *save = &gSaveData.map.characters;
    MapCharacter *character = gCharactersSub;
    SavedCharacter *saved = save->characters;

    for (i = 0; i < MAX_CHARACTERS; i++, character++, saved++) {
        if ((character->flags & CHARACTER_IN_USE) == 0) {
            memset(saved, -1, sizeof(SavedCharacter));
        } else {
            saved->x = character->x.h.hi;
            saved->y = character->y.h.hi;
            saved->kind = character->kind;
            saved->slot = character->slot;
            saved->flags = character->flags;
            saved->layer = character->layer;
            saved->pose = character->pose;
            saved->priority = character->priority;
            saved->order = character->order;
            saved->palette = character->palette;
            saved->act = character->saved;
        }
    }
    memcpy(save->trail, &sPlayerTrail, sizeof(sPlayerTrail));
    memcpy(save->paths, sPaths, sizeof(sPaths));
}

/* 0x0206659C Builds the characters of the sub screen again out of the save data. Slots 1 to 3 are the party as it is now: a follower
 * that was not there takes the saved place of the first one. The pointers in the saved action are old and are set again. */
void Character_RestoreAll(void)
{
    s32 i;
    SavedCharacter *characters = gSaveData.map.characters.characters;
    SavedCharacter *saved;
    MapCharacter *character;
    SavedCharacter *entry;
    s32 digimon;
    u16 kind;

    for (i = 0, entry = characters; i < MAX_CHARACTERS; i++, entry++) {
        saved = entry;
        if (i >= 1 && i <= FOLLOWERS) {
            if (characters[1].kind == NO_CHARACTER) {
                continue;
            }
            digimon = Party_GetActive((s16)(i - 1));
            if (digimon == 0) {
                continue;
            }
            if (entry->kind == NO_CHARACTER) {
                saved = &characters[1];
                saved->flags &= ~(CHARACTER_FOLLOWER_1 | CHARACTER_FOLLOWER_2 | CHARACTER_FOLLOWER_3);
                saved->slot = i;
                if (i == 3) {
                    saved->flags |= CHARACTER_FOLLOWER_3;
                } else if (i == 2) {
                    saved->flags |= CHARACTER_FOLLOWER_2;
                } else {
                    saved->flags |= CHARACTER_FOLLOWER_1;
                }
            }
            kind = Species_GetCharacter(((DigimonData *)Digimon_Find(digimon))->species);
            saved->kind = kind;
            Character_CreateAtSub(kind, saved->x, saved->y, i, i);
        } else {
            if (entry->kind == NO_CHARACTER) {
                continue;
            }
            if (Character_GetSub(entry->slot) != 0) {
                continue;
            }
            Character_CreateAtSub(entry->kind, entry->x, entry->y, entry->palette, entry->slot);
        }
        character = Character_GetSub(saved->slot);
        character->flags = saved->flags;
        character->pose = saved->pose;
        character->priority = saved->priority;
        character->order = saved->order;
        if ((saved->flags & CHARACTER_ROLE) == CHARACTER_STANDING) {
            Collision_MarkCharacterSub(saved->slot);
        }
        character->saved = saved->act;
        if (saved->act.action == ACTION_IDLE) {
            character->action = ACTION_IDLE;
            character->act.as.follow.owner = character;
        } else if (saved->act.action == ACTION_FOLLOWER) {
            character->act.as.follow.owner = character;
            character->act.as.follow.trail = &sPlayerTrail;
        } else if (saved->act.action == ACTION_PLAYER) {
            character->act.as.follow.owner = character;
            character->act.as.follow.trail = &sPlayerTrail;
        } else if (saved->act.action == ACTION_STANDING) {
            character->act.as.follow.owner = character;
        } else if (saved->act.action == ACTION_WANDER) {
            character->act.as.wander.owner = character;
        } else if (saved->act.action == ACTION_WALK) {
            character->act.as.walk.owner = character;
            character->act.as.walk.trail = &sPlayerTrail;
        }
        if (saved->act.action == ACTION_PATH) {
            character->act.as.path.owner = character;
        }
    }
}

/* 0x020667A8 Copies the trail and the paths back out of the save data */
void Character_RestoreTrail(void)
{
    SavedCharacters *save = &gSaveData.map.characters;

    memcpy(&sPlayerTrail, save->trail, sizeof(sPlayerTrail));
    memcpy(sPaths, save->paths, sizeof(sPaths));
}

/* 0x020667E4 The map of the main screen follows a character. It moves there at a speed; -1 = it is there at once. The
 * fields remainX and remainY of the scroll state are the way that is left. */
void Camera_FollowCharacterMain(s32 slot, s32 speed)
{
    s16 mapY;
    s16 y;
    Split32 wayX;
    Split32 wayY;
    MapCharacter *character;
    s16 mapX;
    s16 x;
    s16 distance;

    character = Character_GetMain(slot);
    if (speed != -1) {
        x = character->x.h.hi;
        mapX = gMapScrollMain.layerX[0].h.hi;
        y = character->y.h.hi;
        mapY = gMapScrollMain.layerY[0].h.hi;
        wayX.h.hi = x - mapX - SCREEN_WIDTH / 2;
        wayY.h.hi = y - mapY - SCREEN_HEIGHT / 2;
        distance = (s16)_fsqrt(((float)x - (float)mapX) * ((float)x - (float)mapX) +
                              ((float)y - (float)mapY) * ((float)y - (float)mapY));
        if (distance == 0) {
            distance = 1;
        }
        gMapScrollMain.stepX = speed * (wayX.w / distance);
        gMapScrollMain.stepY = speed * (wayY.w / distance);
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
    Character_AddFlagsMain(slot, CHARACTER_HAS_CAMERA);
}

/* 0x020669C4 The same for the sub screen */
void Camera_FollowCharacterSub(s32 slot, s32 speed)
{
    s16 mapY;
    s16 y;
    Split32 wayX;
    Split32 wayY;
    MapCharacter *character;
    s16 mapX;
    s16 x;
    s16 distance;

    character = Character_GetSub(slot);
    if (speed != -1) {
        x = character->x.h.hi;
        mapX = gMapScrollSub.layerX[0].h.hi;
        y = character->y.h.hi;
        mapY = gMapScrollSub.layerY[0].h.hi;
        wayX.h.hi = x - mapX - SCREEN_WIDTH / 2;
        wayY.h.hi = y - mapY - SCREEN_HEIGHT / 2;
        distance = (s16)_fsqrt(((float)x - (float)mapX) * ((float)x - (float)mapX) +
                              ((float)y - (float)mapY) * ((float)y - (float)mapY));
        if (distance == 0) {
            distance = 1;
        }
        gMapScrollSub.stepX = speed * (wayX.w / distance);
        gMapScrollSub.stepY = speed * (wayY.w / distance);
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
    Character_AddFlagsSub(slot, CHARACTER_HAS_CAMERA);
}

/* 0x02066BA4 The map of the main screen does not follow the character any more and stays where it is */
void Camera_LeaveCharacterMain(s32 slot)
{
    Character_ClearFlagsMain(slot, CHARACTER_HAS_CAMERA);
    gMapScrollMain.remainX.w = 0;
    gMapScrollMain.remainY.w = 0;
    gMapScrollMain.stepX = 0;
    gMapScrollMain.stepY = 0;
    gMapScrollMain.dirX = 0;
    gMapScrollMain.dirY = 0;
    Camera_ResetLeadMain();
}

/* 0x02066BDC The same for the sub screen */
void Camera_LeaveCharacterSub(s32 slot)
{
    Character_ClearFlagsSub(slot, CHARACTER_HAS_CAMERA);
    gMapScrollSub.remainX.w = 0;
    gMapScrollSub.remainY.w = 0;
    gMapScrollSub.stepX = 0;
    gMapScrollSub.stepY = 0;
    gMapScrollSub.dirX = 0;
    gMapScrollSub.dirY = 0;
    Camera_ResetLeadSub();
}

/* 0x02066C14 The pose follows the walk (the normal state) */
void Character_TurnOnMain(s32 slot)
{
    Character_ClearFlagsMain(slot, CHARACTER_KEEP_POSE);
}

/* 0x02066C24 The same for the sub screen */
void Character_TurnOnSub(s32 slot)
{
    Character_ClearFlagsSub(slot, CHARACTER_KEEP_POSE);
}

/* 0x02066C34 The pose stays, whatever the direction of the walk */
void Character_TurnOffMain(s32 slot)
{
    Character_AddFlagsMain(slot, CHARACTER_KEEP_POSE);
}

/* 0x02066C44 The same for the sub screen */
void Character_TurnOffSub(s32 slot)
{
    Character_AddFlagsSub(slot, CHARACTER_KEEP_POSE);
}

/* 0x02066C54 The animation goes on (the normal state) */
void Character_AnimOnMain(s32 slot)
{
    Character_ClearFlagsMain(slot, CHARACTER_ANIM_OFF);
}

/* 0x02066C64 The same for the sub screen */
void Character_AnimOnSub(s32 slot)
{
    Character_ClearFlagsSub(slot, CHARACTER_ANIM_OFF);
}

/* 0x02066C74 The animation stops at the picture that is shown */
void Character_AnimOffMain(s32 slot)
{
    Character_AddFlagsMain(slot, CHARACTER_ANIM_OFF);
}

/* 0x02066C84 The same for the sub screen */
void Character_AnimOffSub(s32 slot)
{
    Character_AddFlagsSub(slot, CHARACTER_ANIM_OFF);
}

/* 0x02066C94 The character goes on with its action (the normal state) */
void Character_ActionOnMain(s32 slot)
{
    Character_ClearFlagsMain(slot, CHARACTER_ACTION_OFF);
}

/* 0x02066CA4 The same for the sub screen */
void Character_ActionOnSub(s32 slot)
{
    Character_ClearFlagsSub(slot, CHARACTER_ACTION_OFF);
}

/* 0x02066CB4 The character stands; its action waits */
void Character_ActionOffMain(s32 slot)
{
    Character_AddFlagsMain(slot, CHARACTER_ACTION_OFF);
}

/* 0x02066CC4 The same for the sub screen */
void Character_ActionOffSub(s32 slot)
{
    Character_AddFlagsSub(slot, CHARACTER_ACTION_OFF);
}

/* 0x02066CD4 The character is drawn again */
void Character_ShowMain(s32 slot)
{
    Character_ClearFlagsMain(slot, CHARACTER_HIDDEN);
}

/* 0x02066CE4 The same for the sub screen */
void Character_ShowSub(s32 slot)
{
    Character_ClearFlagsSub(slot, CHARACTER_HIDDEN);
}

/* 0x02066CF4 The character is not drawn, nor its shadow; it still moves and is in the way */
void Character_HideMain(s32 slot)
{
    Character_AddFlagsMain(slot, CHARACTER_HIDDEN);
}

/* 0x02066D04 The same for the sub screen */
void Character_HideSub(s32 slot)
{
    Character_AddFlagsSub(slot, CHARACTER_HIDDEN);
}

/* 0x02066D14 The map and other characters stop it (the normal state of one with CHARACTER_COLLIDES) */
void Character_SolidOnMain(s32 slot)
{
    Character_ClearFlagsMain(slot, CHARACTER_NOT_SOLID);
}

/* 0x02066D24 The same for the sub screen */
void Character_SolidOnSub(s32 slot)
{
    Character_ClearFlagsSub(slot, CHARACTER_NOT_SOLID);
}

/* 0x02066D34 Nothing stops it, and its next move takes its place out of the collision map */
void Character_SolidOffMain(s32 slot)
{
    MapCharacter *character = Character_GetMain(slot);

    if (character == 0) {
        return;
    }
    character->unmark = 1;
    Character_AddFlagsMain(slot, CHARACTER_NOT_SOLID);
}

/* 0x02066D60 The same for the sub screen */
void Character_SolidOffSub(s32 slot)
{
    MapCharacter *character = Character_GetSub(slot);

    if (character == 0) {
        return;
    }
    character->unmark = 1;
    Character_AddFlagsSub(slot, CHARACTER_NOT_SOLID);
}

/* 0x02066D8C The shadow is drawn (the normal state) */
void Character_ShadowOnMain(s32 slot)
{
    Character_ClearFlagsMain(slot, CHARACTER_NO_SHADOW);
}

/* 0x02066D9C The same for the sub screen */
void Character_ShadowOnSub(s32 slot)
{
    Character_ClearFlagsSub(slot, CHARACTER_NO_SHADOW);
}

/* 0x02066DAC The shadow is not drawn */
void Character_ShadowOffMain(s32 slot)
{
    Character_AddFlagsMain(slot, CHARACTER_NO_SHADOW);
}

/* 0x02066DBC The same for the sub screen */
void Character_ShadowOffSub(s32 slot)
{
    Character_AddFlagsSub(slot, CHARACTER_NO_SHADOW);
}

/* 0x02066DCC Priority against the backgrounds, counted from the one that the map gives its characters: place 3 = that one, 4 = one
 * further back, 2 = one further in front. Without a map the place is the priority itself. */
void Character_SetMapPriorityMain(s32 slot, u16 place)
{
    MapCharacter *character = Character_GetMain(slot);

    if (character == 0) {
        return;
    }
    if (gMapConfigMain != 0) {
        switch (place) {
        case 4:
            character->priority = gMapConfigMain->characterPriority + 1;
            character->shadowPriority = gMapConfigMain->characterPriority + 1;
            break;
        case 3:
            character->priority = gMapConfigMain->characterPriority;
            character->shadowPriority = gMapConfigMain->characterPriority;
            break;
        case 2:
            character->priority = gMapConfigMain->characterPriority - 1;
            character->shadowPriority = gMapConfigMain->characterPriority - 1;
            break;
        }
    } else {
        character->priority = place;
        character->shadowPriority = place;
    }
    if (character->priority > 3) {
        character->priority = 3;
        character->shadowPriority = 3;
    }
}

/* 0x02066E84 The same for the sub screen */
void Character_SetMapPrioritySub(s32 slot, u16 place)
{
    MapCharacter *character = Character_GetSub(slot);

    if (character == 0) {
        return;
    }
    if (gMapConfigSub != 0) {
        switch (place) {
        case 4:
            character->priority = gMapConfigSub->characterPriority + 1;
            character->shadowPriority = gMapConfigSub->characterPriority + 1;
            break;
        case 3:
            character->priority = gMapConfigSub->characterPriority;
            character->shadowPriority = gMapConfigSub->characterPriority;
            break;
        case 2:
            character->priority = gMapConfigSub->characterPriority - 1;
            character->shadowPriority = gMapConfigSub->characterPriority - 1;
            break;
        }
    } else {
        character->priority = place;
        character->shadowPriority = place;
    }
    if (character->priority > 3) {
        character->priority = 3;
        character->shadowPriority = 3;
    }
}

/* 0x02066F3C Order among the sprites; the shadow keeps its own */
void Character_SetOrderMain(s32 slot, u16 order)
{
    MapCharacter *character = Character_GetMain(slot);

    if (character != 0) {
        character->order = order;
    }
}

/* 0x02066F54 The same for the sub screen */
void Character_SetOrderSub(s32 slot, u16 order)
{
    MapCharacter *character = Character_GetSub(slot);

    if (character != 0) {
        character->order = order;
    }
}

/* 0x02066F6C Gives out units of 128 bytes of the characters' sprite memory, one behind the other. Returns the first one, counted from
 * the start of that memory, or -1 = full. */
s16 CharacterTiles_AllocMain(s16 count)
{
    s16 first = sTilesUsedMain;

    sTilesUsedMain = first + count;
    if (sTilesUsedMain > sTilesEndMain) {
        sTilesUsedMain -= count;
        return -1;
    }
    return first;
}

/* 0x02066FA4 Gives a unit and all behind it back, also those of characters that came later */
void CharacterTiles_FreeMain(s16 tile)
{
    if (sTilesUsedMain > tile) {
        sTilesUsedMain = tile;
    }
}

/* 0x02066FBC CharacterTiles_AllocMain for the sub screen */
s16 CharacterTiles_AllocSub(s16 count)
{
    s16 first = sTilesUsedSub;

    sTilesUsedSub = first + count;
    if (sTilesUsedSub > sTilesEndSub) {
        sTilesUsedSub -= count;
        return -1;
    }
    return first;
}

/* 0x02066FF4 CharacterTiles_FreeMain for the sub screen */
void CharacterTiles_FreeSub(s16 tile)
{
    if (sTilesUsedSub > tile) {
        sTilesUsedSub = tile;
    }
}

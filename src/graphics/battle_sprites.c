/* Overlay 1, second file, 41 functions 0x021FC2A8-0x021FEFCC: the big moving pictures of the Digimon, as the battle shows the enemies.
 * The status screen, the digivolution, the DigiLab PC, the ranking screens and the choice of a pack use them too. Five slots on each
 * screen; a picture has five files in /dat/BTCHR.PAK, which are loaded once and freed with the last user. */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"
#include "shared/runtime.h"
#include "shared/sprites.h"

enum {
    MAX_BATTLE_SPRITES = 5,     /* on each screen; as many as the battle has columns (BATTLE_COLUMNS) */
    BATTLE_PICTURES = 415,      /* rows of sBattleSpriteFiles */
    NO_SHADOW = 0xffff,
    SHADOW_SPRITE = 0x7f,       /* number of the shadow's sprite: this minus the slot */
    ALL_TILES = 0x300,          /* BattleSprite_Start with 0 */
    NO_FIRST_TILE = 0xffff,     /* BattleSprite.firstTile: there was no room */
    FEET_BELOW = 0x60,          /* the feet and the shadow are that many pixels below BattleSprite.y */
    PICTURE_END = 0xffff,       /* duration of the entry behind the last frame of an animation */
    TILE_UNIT = 128,            /* bytes: all numbers of tiles in this file count such units, two tiles of 256 colours */
    TASK_PRIORITY = 0x122       /* of the two tasks that draw */
};

/* the five files of a picture in BTCHR.PAK, in this order */
enum {
    PAK_ANIM = 0,
    PAK_IMAGE = 1,
    PAK_PALETTE = 2,
    PAK_CELLS = 3,
    PAK_CELL_ANIMS = 4,
    PAK_FILES = 5
};

/* step of the task of BattleSprite_CreateLater */
enum {
    LATER_START = 0xffff,
    LATER_WAIT = 0,
    LATER_CREATE = 1,
    LATER_END = 2
};

/* The numbers of a picture in the five tables of loaded files. In the ROM all five are the number of the picture itself */
typedef struct BattleSpriteFiles {
    u16 image;
    u16 cells;
    u16 cellAnims;
    u16 colors;
    u16 anim;
} BattleSpriteFiles;

/* task of BattleSprite_CreateLater: when to create the picture, and the parameters of BattleSprite_Create */
typedef struct LaterTask {
    u8 pad0[0x10];
    void (*onEnd)(void);    /* 0x10 */
    u8 pad14[8];
    u32 slot;               /* 0x1c */
    s32 delay;              /* 0x20: in frames */
    u16 step;               /* 0x24: LATER_... */
    s16 time;               /* 0x26 */
    u16 kind;               /* 0x28 */
    s16 x;
    s16 y;
    u16 palette;
    u16 column;             /* 0x30 */
    u8 inStep;
    u8 withShadow;
    u8 show;                /* 0x34: sub screen: 1 = also shows the picture */
} LaterTask;

/* NNSG2dCharacterData */
typedef struct CharacterData {
    u8 pad0[8];
    s32 mapping;            /* 0x08: how the hardware counts characters: 0x10, 0x100010, 0x200010, 0x300010 */
    u8 pad0c[8];
    u8 *data;               /* 0x14 */
} CharacterData;

/* The cells: a picture is put together from several hardware sprites */
typedef struct CellOam {
    u16 attr0;
    u16 attr1;
    u16 attr2;
} CellOam;

typedef struct Cell {
    u16 numOams;
    u16 attr;
    CellOam *oams;
} Cell;

typedef struct CellBank {
    u16 numCells;
    u16 attr;
    Cell *cells;            /* 0x04 */
} CellBank;

typedef struct CellAnimation {
    u8 pad0[0x2C];
    Cell *cell;             /* 0x2C */
    u8 pad30[0x24];
} CellAnimation;

typedef struct AnimBank {
    u16 numSequences;
    u16 pad2;
    const void *sequences;  /* 0x04 */
} AnimBank;

typedef struct AnimFrame {
    s16 picture;
    u16 duration;           /* in frames, PICTURE_END */
} AnimFrame;

/* File 0 of a picture: its animations, one behind the other, each a list of frames { number of the picture, duration } that ends
 * with the duration PICTURE_END. The four offsets are for the effects of the battle, see BattleSprite_GetAttackPoint */
typedef struct BattleSpriteAnim {
    u16 tileBytes;          /* size of one picture of the image, in units of 64 bytes */
    u16 shadowImage;        /* image (Sprite_CreateAtMain) of the shadow */
    s16 hitX;               /* from the place of the column to the point where a move hits it */
    s16 hitY;
    s16 attackX;            /* the same to the point the view moves to when it is this Digimon's turn */
    s16 attackY;
    AnimFrame frames[1];    /* 0x0C */
} BattleSpriteAnim;

/* NNSG2dPaletteData */
typedef struct PaletteData {
    u8 pad0[0xc];
    const void *data;       /* 0x0C */
} PaletteData;

/* The picture of a Digimon on the screen, 0x64 bytes. Its fields are those of Sprite (sprites.c) and MapSprite (ov00), at other places */
typedef struct BattleSprite {
    u16 fractionX;          /* only cleared; in front of x as in Sprite */
    s16 x;                  /* 0x02: on the main screen the scroll of the battle background is taken off */
    u16 fractionY;          /* the same with y */
    s16 y;                  /* 0x06: FEET_BELOW above the feet */
    u8 pad8[0x10];
    s16 hitX;               /* 0x18: these four are copies out of BattleSpriteAnim */
    s16 hitY;
    s16 attackX;
    s16 attackY;
    u16 kind;               /* 0x20: row of sBattleSpriteFiles; Species_GetBattleSprite has the number for a species */
    u16 slot;               /* 0x22 */
    u16 column;             /* 0x24: column of the battle where it stands */
    u16 pad26;
    u32 flags;              /* 0x28: SPRITE_IN_USE, SPRITE_HIDDEN, SPRITE_TRANSLUCENT */
    s16 picture;            /* 0x2C: the picture of the image that is shown */
    s16 drawnPicture;       /* 0x2E: the one in the sprite memory */
    s16 animTime;           /* 0x30 */
    u16 anim;               /* 0x32: number of the animation */
    u16 frame;              /* 0x34: which frame of the animation */
    u16 firstTile;          /* 0x36: in units of 128 bytes, counted from sBattleSpriteFirstTile */
    u16 palette;            /* 0x38: number of the extended palette */
    u16 priority;           /* 0x3A: against the backgrounds */
    s16 rounds;             /* 0x3C: rounds of the animation, ANIM_FOREVER */
    s16 roundsDone;         /* 0x3E */
    s16 charUnit;           /* 0x40: bytes per character number of the cells */
    u16 shadow;             /* 0x42: number of the shadow's sprite, NO_SHADOW */
    CharacterData *image;   /* 0x44 */
    CellBank *cells;        /* 0x48 */
    CellAnimation *cellAnim;    /* 0x4C */
    AnimBank *animBank;     /* 0x50 */
    BattleSpriteAnim *animFile; /* 0x54 */
    AnimFrame *frames;      /* 0x58 */
    PaletteData *paletteData;   /* 0x5C */
    u8 finished;            /* 0x60: 1 = the last round is over, the first frame stays */
    u8 pad61[3];
} BattleSprite;

/* Sprite of sprites.c */
typedef struct Sprite {
    u8 pad0[0x1c];
    u8 priority;
    u8 order;
} Sprite;

/* Where a column of the battle stands on the background picture */
typedef struct ColumnPlace {
    u16 x;
    u16 y;
} ColumnPlace;

/* GXOamAttr */
typedef union OamAttr {
    struct {
        u16 attr0;
        u16 attr1;
        u16 attr2;
        u16 attr3;
    } h;
    struct {
        u32 attr01;
        u32 attr23;
    } w;
    struct {
        u32 y : 8;
        u32 rsMode : 2;
        u32 objMode : 2;
        u32 mosaic : 1;
        u32 colorMode : 1;
        u32 shape : 2;
        u32 x : 9;
        u32 rsParam : 5;
        u32 size : 2;
        u32 charNo : 10;
        u32 priority : 2;
        u32 cParam : 4;
        u32 pad : 16;
    } f;
} OamAttr;

/* Request for Video_QueueCopy */
typedef struct VramRequest {
    u16 flags;
    u16 pad2;
    u8 *src;                /* 0x04 */
    u32 dst;                /* 0x08 */
    s32 dstTile;
    s32 rows;
    u16 size;               /* 0x14 */
    u16 pad16;
} VramRequest;

/* Two tables of battle_background.c with the moving tiles of the battle background: back picture and front picture. Only their first
 * word is used here: the file of the first animation, which begins with the places of the five columns; 0 = the background has none */
extern ColumnPlace *gBattleBgTileAnims1;
extern ColumnPlace *gBattleBgTileAnims2;

void BattleSprite_CreateLaterStep(s32 screen);
void BattleSprite_CreateLaterTaskMain(void);
void BattleSprite_CreateLaterTaskSub(void);
void BattleSprite_MoveTiles(u32 freedTile, s32 screen);
void BattleSprite_LoadImage(s32 kind);
void BattleSprite_LoadAnim(s32 kind);
void BattleSprite_LoadCells(s32 kind);
void BattleSprite_LoadPalette(s32 kind, s32 palette, s32 screen);
void BattleSprite_ReleaseFiles(u32 kind);
void BattleSprite_SkipAnims(AnimFrame **frames, u32 count);
s32 BattleSprite_FindFrame(BattleSprite *sprite);
void BattleSprite_TaskMain(void);
void BattleSprite_TaskSub(void);
void BattleSprite_SortMain(void);
void BattleSprite_SortSub(void);
s32 BattleSprite_AllocTilesMain(s32 count);
void BattleSprite_FreeTilesMain(s32 first);
s32 BattleSprite_AllocTilesSub(s32 count);
void BattleSprite_FreeTilesSub(s32 first);
void BattleSprite_OpenPak(const void *path, s32 firstEntry);
void BattleSprite_ClosePak(void);
void *BattleSprite_ReadPakEntry(s32 entry);
u32 BattleSprite_LoadPakEntry(void **out, const void *path, u32 entry);

/* .rodata 0x02200ACC */
const BattleSpriteFiles sBattleSpriteFiles[BATTLE_PICTURES] = {
    { 0, 0, 0, 0, 0 },
    { 1, 1, 1, 1, 1 },
    { 2, 2, 2, 2, 2 },
    { 3, 3, 3, 3, 3 },
    { 4, 4, 4, 4, 4 },
    { 5, 5, 5, 5, 5 },
    { 6, 6, 6, 6, 6 },
    { 7, 7, 7, 7, 7 },
    { 8, 8, 8, 8, 8 },
    { 9, 9, 9, 9, 9 },
    { 10, 10, 10, 10, 10 },
    { 11, 11, 11, 11, 11 },
    { 12, 12, 12, 12, 12 },
    { 13, 13, 13, 13, 13 },
    { 14, 14, 14, 14, 14 },
    { 15, 15, 15, 15, 15 },
    { 16, 16, 16, 16, 16 },
    { 17, 17, 17, 17, 17 },
    { 18, 18, 18, 18, 18 },
    { 19, 19, 19, 19, 19 },
    { 20, 20, 20, 20, 20 },
    { 21, 21, 21, 21, 21 },
    { 22, 22, 22, 22, 22 },
    { 23, 23, 23, 23, 23 },
    { 24, 24, 24, 24, 24 },
    { 25, 25, 25, 25, 25 },
    { 26, 26, 26, 26, 26 },
    { 27, 27, 27, 27, 27 },
    { 28, 28, 28, 28, 28 },
    { 29, 29, 29, 29, 29 },
    { 30, 30, 30, 30, 30 },
    { 31, 31, 31, 31, 31 },
    { 32, 32, 32, 32, 32 },
    { 33, 33, 33, 33, 33 },
    { 34, 34, 34, 34, 34 },
    { 35, 35, 35, 35, 35 },
    { 36, 36, 36, 36, 36 },
    { 37, 37, 37, 37, 37 },
    { 38, 38, 38, 38, 38 },
    { 39, 39, 39, 39, 39 },
    { 40, 40, 40, 40, 40 },
    { 41, 41, 41, 41, 41 },
    { 42, 42, 42, 42, 42 },
    { 43, 43, 43, 43, 43 },
    { 44, 44, 44, 44, 44 },
    { 45, 45, 45, 45, 45 },
    { 46, 46, 46, 46, 46 },
    { 47, 47, 47, 47, 47 },
    { 48, 48, 48, 48, 48 },
    { 49, 49, 49, 49, 49 },
    { 50, 50, 50, 50, 50 },
    { 51, 51, 51, 51, 51 },
    { 52, 52, 52, 52, 52 },
    { 53, 53, 53, 53, 53 },
    { 54, 54, 54, 54, 54 },
    { 55, 55, 55, 55, 55 },
    { 56, 56, 56, 56, 56 },
    { 57, 57, 57, 57, 57 },
    { 58, 58, 58, 58, 58 },
    { 59, 59, 59, 59, 59 },
    { 60, 60, 60, 60, 60 },
    { 61, 61, 61, 61, 61 },
    { 62, 62, 62, 62, 62 },
    { 63, 63, 63, 63, 63 },
    { 64, 64, 64, 64, 64 },
    { 65, 65, 65, 65, 65 },
    { 66, 66, 66, 66, 66 },
    { 67, 67, 67, 67, 67 },
    { 68, 68, 68, 68, 68 },
    { 69, 69, 69, 69, 69 },
    { 70, 70, 70, 70, 70 },
    { 71, 71, 71, 71, 71 },
    { 72, 72, 72, 72, 72 },
    { 73, 73, 73, 73, 73 },
    { 74, 74, 74, 74, 74 },
    { 75, 75, 75, 75, 75 },
    { 76, 76, 76, 76, 76 },
    { 77, 77, 77, 77, 77 },
    { 78, 78, 78, 78, 78 },
    { 79, 79, 79, 79, 79 },
    { 80, 80, 80, 80, 80 },
    { 81, 81, 81, 81, 81 },
    { 82, 82, 82, 82, 82 },
    { 83, 83, 83, 83, 83 },
    { 84, 84, 84, 84, 84 },
    { 85, 85, 85, 85, 85 },
    { 86, 86, 86, 86, 86 },
    { 87, 87, 87, 87, 87 },
    { 88, 88, 88, 88, 88 },
    { 89, 89, 89, 89, 89 },
    { 90, 90, 90, 90, 90 },
    { 91, 91, 91, 91, 91 },
    { 92, 92, 92, 92, 92 },
    { 93, 93, 93, 93, 93 },
    { 94, 94, 94, 94, 94 },
    { 95, 95, 95, 95, 95 },
    { 96, 96, 96, 96, 96 },
    { 97, 97, 97, 97, 97 },
    { 98, 98, 98, 98, 98 },
    { 99, 99, 99, 99, 99 },
    { 100, 100, 100, 100, 100 },
    { 101, 101, 101, 101, 101 },
    { 102, 102, 102, 102, 102 },
    { 103, 103, 103, 103, 103 },
    { 104, 104, 104, 104, 104 },
    { 105, 105, 105, 105, 105 },
    { 106, 106, 106, 106, 106 },
    { 107, 107, 107, 107, 107 },
    { 108, 108, 108, 108, 108 },
    { 109, 109, 109, 109, 109 },
    { 110, 110, 110, 110, 110 },
    { 111, 111, 111, 111, 111 },
    { 112, 112, 112, 112, 112 },
    { 113, 113, 113, 113, 113 },
    { 114, 114, 114, 114, 114 },
    { 115, 115, 115, 115, 115 },
    { 116, 116, 116, 116, 116 },
    { 117, 117, 117, 117, 117 },
    { 118, 118, 118, 118, 118 },
    { 119, 119, 119, 119, 119 },
    { 120, 120, 120, 120, 120 },
    { 121, 121, 121, 121, 121 },
    { 122, 122, 122, 122, 122 },
    { 123, 123, 123, 123, 123 },
    { 124, 124, 124, 124, 124 },
    { 125, 125, 125, 125, 125 },
    { 126, 126, 126, 126, 126 },
    { 127, 127, 127, 127, 127 },
    { 128, 128, 128, 128, 128 },
    { 129, 129, 129, 129, 129 },
    { 130, 130, 130, 130, 130 },
    { 131, 131, 131, 131, 131 },
    { 132, 132, 132, 132, 132 },
    { 133, 133, 133, 133, 133 },
    { 134, 134, 134, 134, 134 },
    { 135, 135, 135, 135, 135 },
    { 136, 136, 136, 136, 136 },
    { 137, 137, 137, 137, 137 },
    { 138, 138, 138, 138, 138 },
    { 139, 139, 139, 139, 139 },
    { 140, 140, 140, 140, 140 },
    { 141, 141, 141, 141, 141 },
    { 142, 142, 142, 142, 142 },
    { 143, 143, 143, 143, 143 },
    { 144, 144, 144, 144, 144 },
    { 145, 145, 145, 145, 145 },
    { 146, 146, 146, 146, 146 },
    { 147, 147, 147, 147, 147 },
    { 148, 148, 148, 148, 148 },
    { 149, 149, 149, 149, 149 },
    { 150, 150, 150, 150, 150 },
    { 151, 151, 151, 151, 151 },
    { 152, 152, 152, 152, 152 },
    { 153, 153, 153, 153, 153 },
    { 154, 154, 154, 154, 154 },
    { 155, 155, 155, 155, 155 },
    { 156, 156, 156, 156, 156 },
    { 157, 157, 157, 157, 157 },
    { 158, 158, 158, 158, 158 },
    { 159, 159, 159, 159, 159 },
    { 160, 160, 160, 160, 160 },
    { 161, 161, 161, 161, 161 },
    { 162, 162, 162, 162, 162 },
    { 163, 163, 163, 163, 163 },
    { 164, 164, 164, 164, 164 },
    { 165, 165, 165, 165, 165 },
    { 166, 166, 166, 166, 166 },
    { 167, 167, 167, 167, 167 },
    { 168, 168, 168, 168, 168 },
    { 169, 169, 169, 169, 169 },
    { 170, 170, 170, 170, 170 },
    { 171, 171, 171, 171, 171 },
    { 172, 172, 172, 172, 172 },
    { 173, 173, 173, 173, 173 },
    { 174, 174, 174, 174, 174 },
    { 175, 175, 175, 175, 175 },
    { 176, 176, 176, 176, 176 },
    { 177, 177, 177, 177, 177 },
    { 178, 178, 178, 178, 178 },
    { 179, 179, 179, 179, 179 },
    { 180, 180, 180, 180, 180 },
    { 181, 181, 181, 181, 181 },
    { 182, 182, 182, 182, 182 },
    { 183, 183, 183, 183, 183 },
    { 184, 184, 184, 184, 184 },
    { 185, 185, 185, 185, 185 },
    { 186, 186, 186, 186, 186 },
    { 187, 187, 187, 187, 187 },
    { 188, 188, 188, 188, 188 },
    { 189, 189, 189, 189, 189 },
    { 190, 190, 190, 190, 190 },
    { 191, 191, 191, 191, 191 },
    { 192, 192, 192, 192, 192 },
    { 193, 193, 193, 193, 193 },
    { 194, 194, 194, 194, 194 },
    { 195, 195, 195, 195, 195 },
    { 196, 196, 196, 196, 196 },
    { 197, 197, 197, 197, 197 },
    { 198, 198, 198, 198, 198 },
    { 199, 199, 199, 199, 199 },
    { 200, 200, 200, 200, 200 },
    { 201, 201, 201, 201, 201 },
    { 202, 202, 202, 202, 202 },
    { 203, 203, 203, 203, 203 },
    { 204, 204, 204, 204, 204 },
    { 205, 205, 205, 205, 205 },
    { 206, 206, 206, 206, 206 },
    { 207, 207, 207, 207, 207 },
    { 208, 208, 208, 208, 208 },
    { 209, 209, 209, 209, 209 },
    { 210, 210, 210, 210, 210 },
    { 211, 211, 211, 211, 211 },
    { 212, 212, 212, 212, 212 },
    { 213, 213, 213, 213, 213 },
    { 214, 214, 214, 214, 214 },
    { 215, 215, 215, 215, 215 },
    { 216, 216, 216, 216, 216 },
    { 217, 217, 217, 217, 217 },
    { 218, 218, 218, 218, 218 },
    { 219, 219, 219, 219, 219 },
    { 220, 220, 220, 220, 220 },
    { 221, 221, 221, 221, 221 },
    { 222, 222, 222, 222, 222 },
    { 223, 223, 223, 223, 223 },
    { 224, 224, 224, 224, 224 },
    { 225, 225, 225, 225, 225 },
    { 226, 226, 226, 226, 226 },
    { 227, 227, 227, 227, 227 },
    { 228, 228, 228, 228, 228 },
    { 229, 229, 229, 229, 229 },
    { 230, 230, 230, 230, 230 },
    { 231, 231, 231, 231, 231 },
    { 232, 232, 232, 232, 232 },
    { 233, 233, 233, 233, 233 },
    { 234, 234, 234, 234, 234 },
    { 235, 235, 235, 235, 235 },
    { 236, 236, 236, 236, 236 },
    { 237, 237, 237, 237, 237 },
    { 238, 238, 238, 238, 238 },
    { 239, 239, 239, 239, 239 },
    { 240, 240, 240, 240, 240 },
    { 241, 241, 241, 241, 241 },
    { 242, 242, 242, 242, 242 },
    { 243, 243, 243, 243, 243 },
    { 244, 244, 244, 244, 244 },
    { 245, 245, 245, 245, 245 },
    { 246, 246, 246, 246, 246 },
    { 247, 247, 247, 247, 247 },
    { 248, 248, 248, 248, 248 },
    { 249, 249, 249, 249, 249 },
    { 250, 250, 250, 250, 250 },
    { 251, 251, 251, 251, 251 },
    { 252, 252, 252, 252, 252 },
    { 253, 253, 253, 253, 253 },
    { 254, 254, 254, 254, 254 },
    { 255, 255, 255, 255, 255 },
    { 256, 256, 256, 256, 256 },
    { 257, 257, 257, 257, 257 },
    { 258, 258, 258, 258, 258 },
    { 259, 259, 259, 259, 259 },
    { 260, 260, 260, 260, 260 },
    { 261, 261, 261, 261, 261 },
    { 262, 262, 262, 262, 262 },
    { 263, 263, 263, 263, 263 },
    { 264, 264, 264, 264, 264 },
    { 265, 265, 265, 265, 265 },
    { 266, 266, 266, 266, 266 },
    { 267, 267, 267, 267, 267 },
    { 268, 268, 268, 268, 268 },
    { 269, 269, 269, 269, 269 },
    { 270, 270, 270, 270, 270 },
    { 271, 271, 271, 271, 271 },
    { 272, 272, 272, 272, 272 },
    { 273, 273, 273, 273, 273 },
    { 274, 274, 274, 274, 274 },
    { 275, 275, 275, 275, 275 },
    { 276, 276, 276, 276, 276 },
    { 277, 277, 277, 277, 277 },
    { 278, 278, 278, 278, 278 },
    { 279, 279, 279, 279, 279 },
    { 280, 280, 280, 280, 280 },
    { 281, 281, 281, 281, 281 },
    { 282, 282, 282, 282, 282 },
    { 283, 283, 283, 283, 283 },
    { 284, 284, 284, 284, 284 },
    { 285, 285, 285, 285, 285 },
    { 286, 286, 286, 286, 286 },
    { 287, 287, 287, 287, 287 },
    { 288, 288, 288, 288, 288 },
    { 289, 289, 289, 289, 289 },
    { 290, 290, 290, 290, 290 },
    { 291, 291, 291, 291, 291 },
    { 292, 292, 292, 292, 292 },
    { 293, 293, 293, 293, 293 },
    { 294, 294, 294, 294, 294 },
    { 295, 295, 295, 295, 295 },
    { 296, 296, 296, 296, 296 },
    { 297, 297, 297, 297, 297 },
    { 298, 298, 298, 298, 298 },
    { 299, 299, 299, 299, 299 },
    { 300, 300, 300, 300, 300 },
    { 301, 301, 301, 301, 301 },
    { 302, 302, 302, 302, 302 },
    { 303, 303, 303, 303, 303 },
    { 304, 304, 304, 304, 304 },
    { 305, 305, 305, 305, 305 },
    { 306, 306, 306, 306, 306 },
    { 307, 307, 307, 307, 307 },
    { 308, 308, 308, 308, 308 },
    { 309, 309, 309, 309, 309 },
    { 310, 310, 310, 310, 310 },
    { 311, 311, 311, 311, 311 },
    { 312, 312, 312, 312, 312 },
    { 313, 313, 313, 313, 313 },
    { 314, 314, 314, 314, 314 },
    { 315, 315, 315, 315, 315 },
    { 316, 316, 316, 316, 316 },
    { 317, 317, 317, 317, 317 },
    { 318, 318, 318, 318, 318 },
    { 319, 319, 319, 319, 319 },
    { 320, 320, 320, 320, 320 },
    { 321, 321, 321, 321, 321 },
    { 322, 322, 322, 322, 322 },
    { 323, 323, 323, 323, 323 },
    { 324, 324, 324, 324, 324 },
    { 325, 325, 325, 325, 325 },
    { 326, 326, 326, 326, 326 },
    { 327, 327, 327, 327, 327 },
    { 328, 328, 328, 328, 328 },
    { 329, 329, 329, 329, 329 },
    { 330, 330, 330, 330, 330 },
    { 331, 331, 331, 331, 331 },
    { 332, 332, 332, 332, 332 },
    { 333, 333, 333, 333, 333 },
    { 334, 334, 334, 334, 334 },
    { 335, 335, 335, 335, 335 },
    { 336, 336, 336, 336, 336 },
    { 337, 337, 337, 337, 337 },
    { 338, 338, 338, 338, 338 },
    { 339, 339, 339, 339, 339 },
    { 340, 340, 340, 340, 340 },
    { 341, 341, 341, 341, 341 },
    { 342, 342, 342, 342, 342 },
    { 343, 343, 343, 343, 343 },
    { 344, 344, 344, 344, 344 },
    { 345, 345, 345, 345, 345 },
    { 346, 346, 346, 346, 346 },
    { 347, 347, 347, 347, 347 },
    { 348, 348, 348, 348, 348 },
    { 349, 349, 349, 349, 349 },
    { 350, 350, 350, 350, 350 },
    { 351, 351, 351, 351, 351 },
    { 352, 352, 352, 352, 352 },
    { 353, 353, 353, 353, 353 },
    { 354, 354, 354, 354, 354 },
    { 355, 355, 355, 355, 355 },
    { 356, 356, 356, 356, 356 },
    { 357, 357, 357, 357, 357 },
    { 358, 358, 358, 358, 358 },
    { 359, 359, 359, 359, 359 },
    { 360, 360, 360, 360, 360 },
    { 361, 361, 361, 361, 361 },
    { 362, 362, 362, 362, 362 },
    { 363, 363, 363, 363, 363 },
    { 364, 364, 364, 364, 364 },
    { 365, 365, 365, 365, 365 },
    { 366, 366, 366, 366, 366 },
    { 367, 367, 367, 367, 367 },
    { 368, 368, 368, 368, 368 },
    { 369, 369, 369, 369, 369 },
    { 370, 370, 370, 370, 370 },
    { 371, 371, 371, 371, 371 },
    { 372, 372, 372, 372, 372 },
    { 373, 373, 373, 373, 373 },
    { 374, 374, 374, 374, 374 },
    { 375, 375, 375, 375, 375 },
    { 376, 376, 376, 376, 376 },
    { 377, 377, 377, 377, 377 },
    { 378, 378, 378, 378, 378 },
    { 379, 379, 379, 379, 379 },
    { 380, 380, 380, 380, 380 },
    { 381, 381, 381, 381, 381 },
    { 382, 382, 382, 382, 382 },
    { 383, 383, 383, 383, 383 },
    { 384, 384, 384, 384, 384 },
    { 385, 385, 385, 385, 385 },
    { 386, 386, 386, 386, 386 },
    { 387, 387, 387, 387, 387 },
    { 388, 388, 388, 388, 388 },
    { 389, 389, 389, 389, 389 },
    { 390, 390, 390, 390, 390 },
    { 391, 391, 391, 391, 391 },
    { 392, 392, 392, 392, 392 },
    { 393, 393, 393, 393, 393 },
    { 394, 394, 394, 394, 394 },
    { 395, 395, 395, 395, 395 },
    { 396, 396, 396, 396, 396 },
    { 397, 397, 397, 397, 397 },
    { 398, 398, 398, 398, 398 },
    { 399, 399, 399, 399, 399 },
    { 400, 400, 400, 400, 400 },
    { 401, 401, 401, 401, 401 },
    { 402, 402, 402, 402, 402 },
    { 403, 403, 403, 403, 403 },
    { 404, 404, 404, 404, 404 },
    { 405, 405, 405, 405, 405 },
    { 406, 406, 406, 406, 406 },
    { 407, 407, 407, 407, 407 },
    { 408, 408, 408, 408, 408 },
    { 409, 409, 409, 409, 409 },
    { 410, 410, 410, 410, 410 },
    { 411, 411, 411, 411, 411 },
    { 412, 412, 412, 412, 412 },
    { 413, 413, 413, 413, 413 },
    { 414, 414, 414, 414, 414 },
};

/* .data, defined at the end */
extern s16 sBattleSpriteFirstTile[];
extern char sBattleSpritePathCreate[];
extern char sBattleSpritePathImage[];
extern char sBattleSpritePathAnim[];
extern char sBattleSpritePathCells[];
extern char sBattleSpritePathCellAnims[];
extern char sBattleSpritePathPalette[];

/* .bss 0x0221A950. The variables up to 0x0221A9B4 have a start value: they stand first, sorted by size, and the ROM reaches
 * them through the start of the section (021FED78: 0x0221A9B4 as 0x0221A950 + 0x64). Their order inside one size fits the
 * ROM, it is not proven to be the original's. The arrays behind have no value, last defined = first in memory */
u8 sBattleSpritesRun = 0;        /* 1 = the animations go on; nothing ever stops them */
/* 0x0221A956 */
s16 sBattleSpriteTilesUsedMain = 0;     /* all tiles here: units of 128 bytes */
/* 0x0221A958 */
s16 sBattleSpriteTilesUsedSub = 0;
/* 0x0221A954 */
s16 sBattleSpriteTileLimitSub = 0;      /* how many there are */
/* 0x0221A952 */
s16 sBattleSpriteTileLimitMain = 0;
/* 0x0221A95C */
s32 sBattleSpriteUnused[2] = { 0 };     /* 8 bytes that nothing in the ROM reads: only the gap shows them, their type can not be known */
/* 0x0221A978 the slots in the order in which they are drawn */
BattleSprite *sBattleSpriteOrderSub[MAX_BATTLE_SPRITES] = { 0 };
/* 0x0221A98C tasks of BattleSprite_CreateLater, one a slot */
void *sBattleSpriteLaterTasksMain[MAX_BATTLE_SPRITES] = { 0 };
/* 0x0221A964 */
BattleSprite *sBattleSpriteOrderMain[MAX_BATTLE_SPRITES] = { 0 };
/* 0x0221A9A0 */
void *sBattleSpriteLaterTasksSub[MAX_BATTLE_SPRITES] = { 0 };
/* 0x0221A9B4 */
u32 sBattleSpritePakEntries[10] = { 0 }; /* PAK_FILES pairs: offset in the file, size */
/* From here on one entry for each picture. ..Users: how many slots use the file. ..TilesMoved: only the first five are used, by slot:
 * 1 = the tiles have to be copied again */
/* 0x02227A54 */
s8 sBattleSpriteAnimUsers[0x1a0];
/* 0x022278B4 */
s8 sBattleSpriteCellUsers[0x1a0];
/* 0x02227714 */
s8 sBattleSpriteImageUsers[0x1a0];
/* 0x02227574 */
s8 sBattleSpriteCellAnimUsers[0x1a0];
/* 0x022273D4 */
u8 sBattleSpriteTilesMovedMain[0x1a0];
/* 0x02227234 */
u8 sBattleSpriteTilesMovedSub[0x1a0];
/* 0x02227094 */
s8 sBattleSpritePaletteUsers[0x1a0];
/* 0x0221E868 */
CellAnimation sBattleSpriteCellAnims[BATTLE_PICTURES];
/* 0x0221E1EC */
CharacterData *sBattleSpriteImages[BATTLE_PICTURES];
/* 0x0221DB70 */
CellBank *sBattleSpriteCellBanks[BATTLE_PICTURES];
/* 0x0221D4F4 */
void *sBattleSpriteCellAnimFiles[BATTLE_PICTURES];
/* 0x0221CE78 */
AnimBank *sBattleSpriteCellAnimBanks[BATTLE_PICTURES];
/* 0x0221C7FC */
BattleSpriteAnim *sBattleSpriteAnims[BATTLE_PICTURES];
/* 0x0221C180 */
void *sBattleSpritePaletteFiles[BATTLE_PICTURES];
/* 0x0221BB04 */
PaletteData *sBattleSpritePalettes[BATTLE_PICTURES];
/* 0x0221B488 */
void *sBattleSpriteImageFiles[BATTLE_PICTURES];
/* 0x0221AE0C */
void *sBattleSpriteCellFiles[BATTLE_PICTURES];
/* 0x0221AC18 */
BattleSprite sBattleSpritesSub[MAX_BATTLE_SPRITES];
/* 0x0221AA24 */
BattleSprite sBattleSpritesMain[MAX_BATTLE_SPRITES];
/* 0x0221A9DC */
u32 sBattleSpritePak[0x12]; /* FSFile */

/* 0x021FC2A8 there are no pictures, no files and no tasks */
void BattleSprite_Init(void)
{
    s32 i;
    BattleSprite *spriteMain;
    BattleSprite *spriteSub;

    __builtin__clear(sBattleSpritesMain, sizeof(sBattleSpritesMain));
    __builtin__clear(sBattleSpritesSub, sizeof(sBattleSpritesSub));
    spriteMain = sBattleSpritesMain;
    spriteSub = sBattleSpritesSub;
    for (i = 0; i < MAX_BATTLE_SPRITES; i++) {
        sBattleSpriteOrderMain[i] = spriteMain;
        sBattleSpriteOrderSub[i] = spriteSub;
        spriteMain++;
        spriteSub++;
    }
    __builtin__clear(sBattleSpriteImageFiles, sizeof(sBattleSpriteImageFiles));
    __builtin__clear(sBattleSpritePaletteFiles, sizeof(sBattleSpritePaletteFiles));
    __builtin__clear(sBattleSpriteCellFiles, sizeof(sBattleSpriteCellFiles));
    __builtin__clear(sBattleSpriteCellAnimFiles, sizeof(sBattleSpriteCellAnimFiles));
    __builtin__clear(sBattleSpriteImages, sizeof(sBattleSpriteImages));
    __builtin__clear(sBattleSpritePalettes, sizeof(sBattleSpritePalettes));
    __builtin__clear(sBattleSpriteCellBanks, sizeof(sBattleSpriteCellBanks));
    __builtin__clear(sBattleSpriteCellAnimBanks, sizeof(sBattleSpriteCellAnimBanks));
    __builtin__clear(sBattleSpriteCellAnims, sizeof(sBattleSpriteCellAnims));
    memset(sBattleSpriteTilesMovedMain, 0, BATTLE_PICTURES);
    memset(sBattleSpriteTilesMovedSub, 0, BATTLE_PICTURES);
    memset(sBattleSpriteImageUsers, 0, BATTLE_PICTURES);
    memset(sBattleSpritePaletteUsers, 0, BATTLE_PICTURES);
    memset(sBattleSpriteCellUsers, 0, BATTLE_PICTURES);
    memset(sBattleSpriteCellAnimUsers, 0, BATTLE_PICTURES);
    __builtin__clear(sBattleSpriteAnims, sizeof(sBattleSpriteAnims));
    memset(sBattleSpriteAnimUsers, 0, BATTLE_PICTURES);
    __builtin__clear(sBattleSpriteLaterTasksMain, sizeof(sBattleSpriteLaterTasksMain));
    __builtin__clear(sBattleSpriteLaterTasksSub, sizeof(sBattleSpriteLaterTasksSub));
    sBattleSpritesRun = 1;
    sBattleSpriteTilesUsedMain = 0;
    sBattleSpriteTilesUsedSub = 0;
}

/* 0x021FC63C starts the task of each screen that gets a number of tiles (units of 128 bytes): 0 = ALL_TILES, -1 = not this screen.
 * The three images of the shadows get a sprite outside of the screen, so that they stay loaded */
void BattleSprite_Start(s32 tilesMain, s32 tilesSub)
{
    LaterTask *task;

    BattleSprite_Init();
    if (tilesMain != -1) {
        task = Task_Create(BattleSprite_TaskMain, TASK_PRIORITY);
        task->onEnd = 0;
        sBattleSpriteTileLimitMain = tilesMain;
        if (tilesMain == 0) {
            sBattleSpriteTileLimitMain = ALL_TILES;
        }
        sBattleSpriteFirstTile[0] = Video_AllocTilesMain(BG_SPRITES, sBattleSpriteTileLimitMain);
        Sprite_CreateAtMain(0, 0x130, 0xc0, 0xf, 0, FREE_SPRITES);
        Sprite_CreateAtMain(2, 0x130, 0xc0, 0xf, 0, FREE_SPRITES + 1);
        Sprite_CreateAtMain(4, 0x130, 0xc0, 0xf, 0, FREE_SPRITES + 2);
    }
    if (tilesSub != -1) {
        task = Task_Create(BattleSprite_TaskSub, TASK_PRIORITY);
        task->onEnd = 0;
        sBattleSpriteTileLimitSub = tilesSub;
        if (tilesSub == 0) {
            sBattleSpriteTileLimitSub = ALL_TILES;
        }
        sBattleSpriteFirstTile[1] = Video_AllocTilesSub(BG_SPRITES, sBattleSpriteTileLimitSub);
        Sprite_CreateAtSub(0, 0x130, 0xc0, 0xf, 0, FREE_SPRITES);
        Sprite_CreateAtSub(2, 0x130, 0xc0, 0xf, 0, FREE_SPRITES + 1);
        Sprite_CreateAtSub(4, 0x130, 0xc0, 0xf, 0, FREE_SPRITES + 2);
    }
}

/* 0x021FC7D0 puts a picture into a slot, hidden: BattleSprite_ClearFlags shows it. x, y: its feet, -1 = the place of the column on the
 * battle background; palette: extended palette; inStep: 0 = the animations of the slots do not start at the same frame; screen:
 * BATTLE_SPRITE_MAIN, BATTLE_SPRITE_SUB. With x = -1 alone y is taken without FEET_BELOW */
void BattleSprite_Create(u16 kind, s32 x, s32 y, u16 palette, u32 slot, s32 column, u8 inStep, u8 withShadow, s32 screen)
{
    BattleSprite *sprite;
    Sprite *shadow;

    if (slot >= MAX_BATTLE_SPRITES) {
        return;
    }
    if (screen != BATTLE_SPRITE_MAIN) {
        sprite = &sBattleSpritesSub[slot];
    } else {
        sprite = &sBattleSpritesMain[slot];
    }

    if (!(sprite->flags & SPRITE_IN_USE) || sprite->kind != kind) {
        if (screen == BATTLE_SPRITE_MAIN) {
            BattleSprite_Delete(slot, BATTLE_SPRITE_MAIN);
        } else {
            BattleSprite_Delete(slot, BATTLE_SPRITE_SUB);
        }
        sprite->kind = kind;
        sprite->anim = 0;
        sprite->flags |= SPRITE_IN_USE | SPRITE_HIDDEN;
        BattleSprite_OpenPak(sBattleSpritePathCreate, kind * PAK_FILES);
        BattleSprite_LoadImage(kind);
        BattleSprite_LoadAnim(kind);
        BattleSprite_LoadCells(kind);
        if (screen == BATTLE_SPRITE_MAIN) {
            BattleSprite_LoadPalette(kind, palette, BATTLE_SPRITE_MAIN);
            BattleSprite_ClosePak();
            sprite->firstTile =
                BattleSprite_AllocTilesMain((sBattleSpriteAnims[sBattleSpriteFiles[sprite->kind].anim]->tileBytes << 15) >> 16);
            if (sprite->firstTile == NO_FIRST_TILE) {
                BattleSprite_Delete(slot, BATTLE_SPRITE_MAIN);
                return;
            }
        } else {
            BattleSprite_LoadPalette(kind, palette, BATTLE_SPRITE_SUB);
            BattleSprite_ClosePak();
            sprite->firstTile =
                BattleSprite_AllocTilesSub((sBattleSpriteAnims[sBattleSpriteFiles[sprite->kind].anim]->tileBytes << 15) >> 16);
            if (sprite->firstTile == NO_FIRST_TILE) {
                BattleSprite_Delete(slot, BATTLE_SPRITE_SUB);
                return;
            }
        }
    }

    sprite->slot = slot;
    sprite->priority = 2;
    if (x == -1 && y == -1) {
        if (gBattleBgTileAnims1 != 0) {
            sprite->x = gBattleBgTileAnims1[column].x;
            sprite->y = gBattleBgTileAnims1[column].y - FEET_BELOW;
        } else if (gBattleBgTileAnims2 != 0) {
            sprite->x = gBattleBgTileAnims2[column].x;
            sprite->y = gBattleBgTileAnims2[column].y - FEET_BELOW;
        } else {
            sprite->x = 0;
            sprite->y = 0;
        }
    } else if (y == -1) {
        if (gBattleBgTileAnims1 != 0) {
            sprite->x = x;
            sprite->y = gBattleBgTileAnims1[column].y - FEET_BELOW;
        } else if (gBattleBgTileAnims2 != 0) {
            sprite->x = x;
            sprite->y = gBattleBgTileAnims2[column].y - FEET_BELOW;
        } else {
            sprite->x = x;
            sprite->y = 0;
        }
    } else if (x == -1) {
        if (gBattleBgTileAnims1 != 0) {
            sprite->x = gBattleBgTileAnims1[column].x;
            sprite->y = y;
        } else if (gBattleBgTileAnims2 != 0) {
            sprite->x = gBattleBgTileAnims2[column].x;
            sprite->y = y;
        } else {
            sprite->x = 0;
            sprite->y = y;
        }
    } else {
        sprite->x = x;
        sprite->y = y - FEET_BELOW;
    }

    if (inStep != 0) {
        sprite->animTime = 0;
    } else {
        sprite->animTime = slot * 3;
    }
    sprite->roundsDone = 0;
    sprite->rounds = ANIM_FOREVER;
    sprite->finished = 0;
    sprite->image = sBattleSpriteImages[sBattleSpriteFiles[sprite->kind].image];
    sprite->animFile = sBattleSpriteAnims[sBattleSpriteFiles[sprite->kind].anim];
    sprite->frames = sprite->animFile->frames;
    sprite->hitX = sprite->animFile->hitX;
    sprite->hitY = sprite->animFile->hitY;
    sprite->attackX = sprite->animFile->attackX;
    sprite->attackY = sprite->animFile->attackY;
    sprite->column = column;
    sprite->cells = sBattleSpriteCellBanks[sBattleSpriteFiles[sprite->kind].cells];
    sprite->paletteData = sBattleSpritePalettes[sBattleSpriteFiles[sprite->kind].colors];
    sprite->cellAnim = &sBattleSpriteCellAnims[sBattleSpriteFiles[sprite->kind].cellAnims];
    sprite->animBank = sBattleSpriteCellAnimBanks[sBattleSpriteFiles[sprite->kind].cellAnims];

    switch (sprite->image->mapping) {
    case 0x10:
        sprite->charUnit = 0x20;
        break;
    case 0x100010:
        sprite->charUnit = 0x40;
        break;
    case 0x200010:
        sprite->charUnit = 0x80;
        break;
    case 0x300010:
        sprite->charUnit = 0x100;
        break;
    }

    sprite->shadow = NO_SHADOW;
    if (withShadow != 0) {
        sprite->shadow = SHADOW_SPRITE - slot;
        if (screen == BATTLE_SPRITE_MAIN) {
            Sprite_CreateAtMain(sprite->animFile->shadowImage, 0, 0, 0xf, 0, sprite->shadow);
            shadow = Sprite_GetMain(sprite->shadow);
        } else {
            Sprite_CreateAtSub(sprite->animFile->shadowImage, 0, 0, 0xf, 0, sprite->shadow);
            shadow = Sprite_GetSub(sprite->shadow);
        }
        shadow->priority = 2;
        shadow->order = 9;
    }
    sprite->picture = BattleSprite_FindFrame(sprite);
    sprite->drawnPicture = -1;
    sprite->frame = 0;
    sprite->palette = palette;
}

/* 0x021FCD24 the same after delay frames, by a task of the given priority, which also shows the picture; on the sub screen it does so only
 * with show = 1. Another picture in the slot goes away at once. screen: 0 = main screen, any other number = sub screen */
void BattleSprite_CreateLater(u16 kind, s32 x, s32 y, s16 palette, u32 slot, u16 column, u8 inStep, u8 withShadow, u32 delay,
    u16 taskPriority, u8 show, u8 screen)
{
    LaterTask *task;
    BattleSprite *sprite;

    if (slot >= MAX_BATTLE_SPRITES) {
        return;
    }
    if (screen == BATTLE_SPRITE_MAIN) {
        if (sBattleSpriteLaterTasksMain[slot] != 0) {
            Task_End(sBattleSpriteLaterTasksMain[slot]);
            sBattleSpriteLaterTasksMain[slot] = 0;
        }
        sprite = sBattleSpritesMain + slot;
        if ((sprite->flags & SPRITE_IN_USE) == 0 || sprite->kind != kind) {
            BattleSprite_Delete(slot, BATTLE_SPRITE_MAIN);
        }
        task = Task_Create(BattleSprite_CreateLaterTaskMain, taskPriority);
        task->onEnd = 0;
        sBattleSpriteLaterTasksMain[slot] = task;
    } else {
        if (sBattleSpriteLaterTasksSub[slot] != 0) {
            Task_End(sBattleSpriteLaterTasksSub[slot]);
            sBattleSpriteLaterTasksSub[slot] = 0;
        }
        sprite = sBattleSpritesSub + slot;
        if ((sprite->flags & SPRITE_IN_USE) == 0 || sprite->kind != kind) {
            BattleSprite_Delete(slot, BATTLE_SPRITE_SUB);
        }
        task = Task_Create(BattleSprite_CreateLaterTaskSub, taskPriority);
        task->onEnd = 0;
        sBattleSpriteLaterTasksSub[slot] = task;
    }
    task->step = LATER_START;
    task->time = 0;
    task->kind = kind;
    task->x = x;
    task->y = y;
    task->palette = palette;
    task->slot = slot;
    task->column = column;
    task->inStep = inStep;
    task->withShadow = withShadow;
    task->delay = delay;
    if (screen != BATTLE_SPRITE_MAIN) {
        task->show = show;
    }
}

/* 0x021FCEA0 one frame of that task: waits, creates the picture, ends */
void BattleSprite_CreateLaterStep(s32 screen)
{
    LaterTask *task;

    task = Task_GetCurrent();
    switch (task->step) {
    case LATER_START:
        task->step = LATER_WAIT;
        return;
    case LATER_WAIT:
        task->time++;
        if (task->delay > task->time) {
            return;
        }
        task->time = 0;
        task->step++;
        return;
    case LATER_CREATE:
        if (screen == BATTLE_SPRITE_MAIN) {
            BattleSprite_Create(task->kind, task->x, task->y, task->palette, task->slot, task->column, task->inStep, task->withShadow,
                BATTLE_SPRITE_MAIN);
            BattleSprite_ClearFlags(task->slot, SPRITE_HIDDEN, BATTLE_SPRITE_MAIN);
        } else {
            BattleSprite_Create(task->kind, task->x, task->y, task->palette, task->slot, task->column, task->inStep, task->withShadow,
                BATTLE_SPRITE_SUB);
            if (task->show != 0) {
                BattleSprite_ClearFlags(task->slot, SPRITE_HIDDEN, BATTLE_SPRITE_SUB);
            }
        }
        task->step++;
        return;
    case LATER_END:
        if (screen == BATTLE_SPRITE_MAIN) {
            Task_End(sBattleSpriteLaterTasksMain[task->slot]);
            sBattleSpriteLaterTasksMain[task->slot] = 0;
        } else {
            Task_End(sBattleSpriteLaterTasksSub[task->slot]);
            sBattleSpriteLaterTasksSub[task->slot] = 0;
        }
        return;
    }
}

/* 0x021FD050 */
void BattleSprite_CreateLaterTaskMain(void)
{
    BattleSprite_CreateLaterStep(BATTLE_SPRITE_MAIN);
}

/* 0x021FD060 */
void BattleSprite_CreateLaterTaskSub(void)
{
    BattleSprite_CreateLaterStep(BATTLE_SPRITE_SUB);
}

/* 0x021FD070 empties all slots of a screen */
void BattleSprite_DeleteAll(s32 screen)
{
    s32 i;

    if (screen == BATTLE_SPRITE_MAIN) {
        for (i = 0; i < MAX_BATTLE_SPRITES; i++) {
            BattleSprite_Delete(i, BATTLE_SPRITE_MAIN);
        }
        return;
    }
    for (i = 0; i < MAX_BATTLE_SPRITES; i++) {
        BattleSprite_Delete(i, BATTLE_SPRITE_SUB);
    }
}

/* 0x021FD0C0 gives new tiles to all pictures that stood behind the freed ones: BattleSprite_FreeTilesMain and its Sub partner give back
 * everything from there on */
void BattleSprite_MoveTiles(u32 freedTile, s32 screen)
{
    s32 i;

    if (screen == BATTLE_SPRITE_MAIN) {
        for (i = 0; i < MAX_BATTLE_SPRITES; i++) {
            if ((sBattleSpritesMain[i].flags & SPRITE_IN_USE) && sBattleSpritesMain[i].firstTile > freedTile) {
                sBattleSpritesMain[i].firstTile =
                    BattleSprite_AllocTilesMain((sBattleSpritesMain[i].animFile->tileBytes << 15) >> 16);
                sBattleSpriteTilesMovedMain[i] = 1;
            }
        }
        return;
    }
    for (i = 0; i < MAX_BATTLE_SPRITES; i++) {
        if ((sBattleSpritesSub[i].flags & SPRITE_IN_USE) && sBattleSpritesSub[i].firstTile > freedTile) {
            sBattleSpritesSub[i].firstTile = BattleSprite_AllocTilesSub((sBattleSpritesSub[i].animFile->tileBytes << 15) >> 16);
            sBattleSpriteTilesMovedSub[i] = 1;
        }
    }
}

/* 0x021FD194 the pair of BattleSprite_Start. The files of the pictures stay: BattleSprite_DeleteAll has to come first */
void BattleSprite_End(void)
{
    Task_EndByPriority(TASK_PRIORITY);
    if (sBattleSpriteFirstTile[0] >= 0) {
        Video_FreeTilesMain(BG_SPRITES, (u16)sBattleSpriteFirstTile[0]);
        sBattleSpriteFirstTile[0] = -1;
    }
    sBattleSpriteTilesUsedMain = 0;
    sBattleSpriteTileLimitMain = 0;
    if (sBattleSpriteFirstTile[1] >= 0) {
        Video_FreeTilesSub(BG_SPRITES, (u16)sBattleSpriteFirstTile[1]);
        sBattleSpriteFirstTile[1] = -1;
    }
    sBattleSpriteTilesUsedSub = 0;
    sBattleSpriteTileLimitSub = 0;
    Sprite_DeleteSub(FREE_SPRITES);
    Sprite_DeleteSub(FREE_SPRITES + 1);
    Sprite_DeleteSub(FREE_SPRITES + 2);
    Sprite_DeleteMain(FREE_SPRITES);
    Sprite_DeleteMain(FREE_SPRITES + 1);
    Sprite_DeleteMain(FREE_SPRITES + 2);
}

/* 0x021FD258 empties a slot: tiles, files, shadow, and the task that was to fill it */
void BattleSprite_Delete(u32 slot, s32 screen)
{
    BattleSprite *sprite;

    if (screen == BATTLE_SPRITE_MAIN) {
        if (slot >= MAX_BATTLE_SPRITES) {
            return;
        }
        sprite = sBattleSpritesMain + slot;
        if ((sprite->flags & SPRITE_IN_USE) != 0) {
            if (sprite->firstTile != NO_FIRST_TILE) {
                BattleSprite_FreeTilesMain((s16)sprite->firstTile);
            }
            BattleSprite_MoveTiles(sprite->firstTile, BATTLE_SPRITE_MAIN);
            BattleSprite_ReleaseFiles(sprite->kind);
            Sprite_DeleteMain(sprite->shadow);
            memset(sprite, 0, sizeof(BattleSprite));
        }
        if (sBattleSpriteLaterTasksMain[slot] == 0) {
            return;
        }
        Task_End(sBattleSpriteLaterTasksMain[slot]);
        sBattleSpriteLaterTasksMain[slot] = 0;
        return;
    }
    if (slot >= MAX_BATTLE_SPRITES) {
        return;
    }
    sprite = sBattleSpritesSub + slot;
    if ((sprite->flags & SPRITE_IN_USE) != 0) {
        if (sprite->firstTile != NO_FIRST_TILE) {
            BattleSprite_FreeTilesSub((s16)sprite->firstTile);
        }
        BattleSprite_MoveTiles(sprite->firstTile, BATTLE_SPRITE_SUB);
        BattleSprite_ReleaseFiles(sprite->kind);
        Sprite_DeleteSub(sprite->shadow);
        memset(sprite, 0, sizeof(BattleSprite));
    }
    if (sBattleSpriteLaterTasksSub[slot] == 0) {
        return;
    }
    Task_End(sBattleSpriteLaterTasksSub[slot]);
    sBattleSpriteLaterTasksSub[slot] = 0;
}

/* 0x021FD394 The four Load functions take a file from the open BTCHR.PAK unless another slot has it already, and count the users */
void BattleSprite_LoadImage(s32 kind)
{
    u32 file;

    file = sBattleSpriteFiles[kind].image;
    if (sBattleSpriteImages[file] == 0 && sBattleSpriteImageUsers[file] == 0) {
        BattleSprite_LoadPakEntry(&sBattleSpriteImageFiles[file], sBattleSpritePathImage, PAK_IMAGE);
        NNS_G2dGetUnpackedCharacterData(sBattleSpriteImageFiles[file], &sBattleSpriteImages[file]);
    }
    sBattleSpriteImageUsers[file]++;
}

/* 0x021FD414 */
void BattleSprite_LoadAnim(s32 kind)
{
    u32 file;

    file = sBattleSpriteFiles[kind].anim;
    if (sBattleSpriteAnims[file] == 0 && sBattleSpriteAnimUsers[file] == 0) {
        BattleSprite_LoadPakEntry((void **)&sBattleSpriteAnims[file], sBattleSpritePathAnim, PAK_ANIM);
    }
    sBattleSpriteAnimUsers[file]++;
}

/* 0x021FD478 the cells and their animations */
void BattleSprite_LoadCells(s32 kind)
{
    u32 cellFile;
    u32 animFile;

    cellFile = sBattleSpriteFiles[kind].cells;
    animFile = sBattleSpriteFiles[kind].cellAnims;
    if (sBattleSpriteCellBanks[cellFile] == 0 && sBattleSpriteCellUsers[cellFile] == 0) {
        BattleSprite_LoadPakEntry(&sBattleSpriteCellFiles[cellFile], sBattleSpritePathCells, PAK_CELLS);
        NNS_G2dGetUnpackedCellBank(sBattleSpriteCellFiles[cellFile], &sBattleSpriteCellBanks[cellFile]);
    }
    sBattleSpriteCellUsers[cellFile]++;
    if (sBattleSpriteCellAnimBanks[animFile] == 0 && sBattleSpriteCellAnimUsers[animFile] == 0) {
        BattleSprite_LoadPakEntry(&sBattleSpriteCellAnimFiles[animFile], sBattleSpritePathCellAnims, PAK_CELL_ANIMS);
        NNS_G2dGetUnpackedAnimBank(sBattleSpriteCellAnimFiles[animFile], &sBattleSpriteCellAnimBanks[animFile]);
        NNS_G2dInitCellAnimation(&sBattleSpriteCellAnims[animFile], sBattleSpriteCellAnimBanks[animFile]->sequences,
            sBattleSpriteCellBanks[cellFile]);
    }
    sBattleSpriteCellAnimUsers[animFile]++;
}

/* 0x021FD590 256 colours, always copied into the extended palette with the given number */
void BattleSprite_LoadPalette(s32 kind, s32 palette, s32 screen)
{
    u32 file;

    file = sBattleSpriteFiles[kind].colors;
    if (sBattleSpritePalettes[file] == 0 && sBattleSpritePaletteUsers[file] == 0) {
        BattleSprite_LoadPakEntry(&sBattleSpritePaletteFiles[file], sBattleSpritePathPalette, PAK_PALETTE);
        NNS_G2dGetUnpackedPaletteData(sBattleSpritePaletteFiles[file], &sBattleSpritePalettes[file]);
    }
    if (screen == BATTLE_SPRITE_MAIN) {
        Palette_LoadMain(palette * PALETTE_COLORS + COLORS_OBJ_EXT, PALETTE_COLORS, sBattleSpritePalettes[file]->data);
    } else {
        Palette_LoadSub(palette * PALETTE_COLORS + COLORS_OBJ_EXT, PALETTE_COLORS, sBattleSpritePalettes[file]->data);
    }
    sBattleSpritePaletteUsers[file]++;
}

/* 0x021FD65C counts one user of the five files less and frees those that nobody uses any more */
void BattleSprite_ReleaseFiles(u32 kind)
{
    u32 image;
    u32 cells;
    u32 cellAnims;
    u32 colors;
    u32 anim;
    void *file;

    image = sBattleSpriteFiles[kind].image;
    cells = sBattleSpriteFiles[kind].cells;
    cellAnims = sBattleSpriteFiles[kind].cellAnims;
    anim = sBattleSpriteFiles[kind].anim;
    colors = sBattleSpriteFiles[kind].colors;

    sBattleSpriteImageUsers[image]--;
    if (sBattleSpriteImageUsers[image] <= 0) {
        sBattleSpriteImageUsers[image] = 0;
        file = sBattleSpriteImageFiles[image];
        if (file != 0) {
            HeapFree(file);
            sBattleSpriteImageFiles[image] = 0;
            sBattleSpriteImages[image] = 0;
        }
    }

    sBattleSpriteCellUsers[cells]--;
    if (sBattleSpriteCellUsers[cells] <= 0) {
        sBattleSpriteCellUsers[cells] = 0;
        file = sBattleSpriteCellFiles[cells];
        if (file != 0) {
            HeapFree(file);
            sBattleSpriteCellFiles[cells] = 0;
            sBattleSpriteCellBanks[cells] = 0;
        }
    }

    sBattleSpriteCellAnimUsers[cellAnims]--;
    if (sBattleSpriteCellAnimUsers[cellAnims] <= 0) {
        sBattleSpriteCellAnimUsers[cellAnims] = 0;
        file = sBattleSpriteCellAnimFiles[cellAnims];
        if (file != 0) {
            HeapFree(file);
            sBattleSpriteCellAnimFiles[cellAnims] = 0;
            sBattleSpriteCellAnimBanks[cellAnims] = 0;
        }
    }

    sBattleSpriteAnimUsers[anim]--;
    if (sBattleSpriteAnimUsers[anim] <= 0) {
        sBattleSpriteAnimUsers[anim] = 0;
        file = sBattleSpriteAnims[anim];
        if (file != 0) {
            HeapFree(file);
            sBattleSpriteAnims[anim] = 0;
        }
    }

    sBattleSpritePaletteUsers[colors]--;
    if (sBattleSpritePaletteUsers[colors] <= 0) {
        sBattleSpritePaletteUsers[colors] = 0;
        file = sBattleSpritePaletteFiles[colors];
        if (file != 0) {
            HeapFree(file);
            sBattleSpritePaletteFiles[colors] = 0;
            sBattleSpritePalettes[colors] = 0;
        }
    }
}

/* 0x021FD8BC flags: SPRITE_HIDDEN, SPRITE_TRANSLUCENT */
void BattleSprite_AddFlags(u32 slot, u32 flags, s32 screen)
{
    BattleSprite *sprites;
    BattleSprite *sprite;
    u32 old;

    if (slot >= MAX_BATTLE_SPRITES) {
        return;
    }
    if (screen != BATTLE_SPRITE_MAIN) {
        sprites = sBattleSpritesSub;
    } else {
        sprites = sBattleSpritesMain;
    }
    sprite = sprites + slot;
    old = sprite->flags;
    if (old & SPRITE_IN_USE) {
        sprite->flags = old | flags;
    }
}

/* 0x021FD8F4 */
void BattleSprite_ClearFlags(u32 slot, u32 flags, s32 screen)
{
    BattleSprite *sprite;
    u32 old;

    if (slot >= MAX_BATTLE_SPRITES) {
        return;
    }
    sprite = (screen != BATTLE_SPRITE_MAIN) ? sBattleSpritesSub : sBattleSpritesMain;
    sprite = sprite + slot;
    old = sprite->flags;
    if ((old & SPRITE_IN_USE) != 0) {
        sprite->flags = old & ~flags;
    }
}

/* 0x021FD930 the BattleSprite in a slot, 0 if it is empty */
void *BattleSprite_Get(u32 slot, s32 screen)
{
    if (slot >= MAX_BATTLE_SPRITES) {
        return 0;
    }
    if (screen == BATTLE_SPRITE_MAIN) {
        if (sBattleSpritesMain[slot].flags & SPRITE_IN_USE) {
            return sBattleSpritesMain + slot;
        }
        return 0;
    }
    if (sBattleSpritesSub[slot].flags & SPRITE_IN_USE) {
        return sBattleSpritesSub + slot;
    }
    return 0;
}

/* 0x021FD994 starts an animation; rounds: ANIM_FOREVER or how often. BattleSprite_IsAnimDone tells when it is over */
void BattleSprite_SetAnim(u32 slot, u16 anim, s16 rounds, s32 screen)
{
    BattleSprite *sprites;
    BattleSprite *sprite;

    if (slot >= MAX_BATTLE_SPRITES) {
        return;
    }
    if (screen != BATTLE_SPRITE_MAIN) {
        sprites = sBattleSpritesSub;
    } else {
        sprites = sBattleSpritesMain;
    }
    sprite = sprites + slot;
    sprite->anim = anim;
    sprite->animTime = 0;
    sprite->rounds = rounds;
    sprite->roundsDone = 0;
    sprite->finished = 0;
}

/* 0x021FD9D4 moves the pointer to the first frame behind count animations */
void BattleSprite_SkipAnims(AnimFrame **frames, u32 count)
{
    u32 i;

    if (count == 0) {
        return;
    }
    i = 0;
    for (;;) {
        if (i == count) {
            return;
        }
        if ((*frames)->duration == PICTURE_END) {
            i = (u16)(i + 1);
        }
        (*frames)++;
    }
}

/* 0x021FDA1C the picture for the time of the sprite's animation, -1 if the time lies behind the last frame. Sets frame */
s32 BattleSprite_FindFrame(BattleSprite *sprite)
{
    AnimFrame *frames;
    s16 time;
    u32 duration;
    u16 i;
    u16 sum;

    frames = sprite->frames;
    time = sprite->animTime;
    BattleSprite_SkipAnims(&frames, sprite->anim);
    for (i = 0, sum = 0;; i++) {
        duration = frames[i].duration;
        if (duration == PICTURE_END) {
            return -1;
        }
        sum += duration;
        if (time <= sum) {
            sprite->frame = i;
            return frames[i].picture;
        }
    }
}

/* 0x021FDAA0 */
void BattleSprite_SetTranslucent(u32 slot, s32 on, s32 screen)
{
    if (screen == BATTLE_SPRITE_MAIN) {
        if (on != 0) {
            sBattleSpritesMain[slot].flags |= SPRITE_TRANSLUCENT;
        } else {
            sBattleSpritesMain[slot].flags &= ~SPRITE_TRANSLUCENT;
        }
    } else {
        if (on != 0) {
            sBattleSpritesSub[slot].flags |= SPRITE_TRANSLUCENT;
        } else {
            sBattleSpritesSub[slot].flags &= ~SPRITE_TRANSLUCENT;
        }
    }
}

/* 0x021FDB20 task: lets the animations go on, moves the shadows along, copies the pictures that changed and gives the parts of each
 * picture to the hardware. In front of the battle background: its scroll is taken off. An error of the original: the shadow is made
 * translucent on the sub screen */
void BattleSprite_TaskMain(void)
{
    VramRequest request = { 0 };
    OamAttr oam;
    OamAttr place;
    s32 i;
    s32 j;

    BattleSprite_SortMain();
    for (i = 0; i < MAX_BATTLE_SPRITES; i++) {
        BattleSprite *sprite = sBattleSpriteOrderMain[i];
        Cell *cell;
        const void *sequence;
        u8 *data;
        s16 x;
        s16 y;

        if (!(sprite->flags & SPRITE_IN_USE)) {
            continue;
        }
        if (sBattleSpritesRun != 0) {
            sprite->animTime++;
        }
        sprite->finished = 0;
        x = sprite->x - gBattleBgScroll.backX.h.hi;
        y = sprite->y - gBattleBgScroll.backY.h.hi;
        if (sprite->shadow != NO_SHADOW) {
            Sprite_SetPosMain(sprite->shadow, x, y + FEET_BELOW);
            if (sprite->flags & SPRITE_HIDDEN) {
                Sprite_AddFlagsMain(sprite->shadow, SPRITE_HIDDEN);
            } else {
                Sprite_ClearFlagsMain(sprite->shadow, SPRITE_HIDDEN);
            }
            if (sprite->flags & SPRITE_TRANSLUCENT) {
                Sprite_SetTranslucentSub(sprite->shadow);
            } else {
                Sprite_ClearTranslucentSub(sprite->shadow);
            }
        }
        if (sprite->flags & SPRITE_HIDDEN) {
            continue;
        }

        data = sprite->image->data;
        sprite->picture = BattleSprite_FindFrame(sprite);
        if (sprite->picture == -1) {     /* the round is over */
            sprite->roundsDone++;
            if (sprite->rounds == ANIM_FOREVER) {
                sprite->roundsDone = 0;
                sprite->animTime = 0;
                sprite->frame = 0;
                sprite->picture = BattleSprite_FindFrame(sprite);
            } else if (sprite->roundsDone >= sprite->rounds) {
                sprite->animTime--;
                sprite->frame = 0;
                sprite->picture = BattleSprite_FindFrame(sprite);
                sprite->finished = 1;
            } else {
                sprite->animTime = 0;
                sprite->frame = 0;
                sprite->picture = BattleSprite_FindFrame(sprite);
            }
        }

        cell = sprite->cells->cells;
        if (sprite->picture != sprite->drawnPicture || sBattleSpriteTilesMovedMain[sprite->slot] != 0) {
            request.src = data + sprite->picture * sprite->animFile->tileBytes * TILE_BYTES_256;
            request.dst = (sprite->firstTile + sBattleSpriteFirstTile[0]) * TILE_UNIT + HW_OBJ_VRAM;
            request.size = sprite->animFile->tileBytes * TILE_BYTES_256;
            Video_QueueCopy(&request);
            sBattleSpriteTilesMovedMain[sprite->slot] = 0;
        }
        sequence = NNS_G2dGetAnimSequenceByIdx(sprite->animBank, sprite->anim);
        if (sequence == 0) {
            sequence = NNS_G2dGetAnimSequenceByIdx(sprite->animBank, 0);
        }
        NNS_G2dSetCellAnimationSequence(sprite->cellAnim, sequence);
        NNS_G2dSetCellAnimationCurrentFrame(sprite->cellAnim, sprite->frame);

        for (j = cell->numOams - 1; j >= 0; j--) {
            s32 width;
            s32 height;
            s16 partX;
            s16 partY;
            s32 left;
            s32 top;
            CellOam *part;

            place.h.attr0 = sprite->cellAnim->cell->oams[(u16)j].attr0;
            place.h.attr1 = sprite->cellAnim->cell->oams[(u16)j].attr1;
            place.h.attr2 = sprite->cellAnim->cell->oams[(u16)j].attr2;
            part = &cell->oams[(u16)j];
            oam.h.attr0 = part->attr0;
            oam.h.attr1 = part->attr1;
            oam.h.attr2 = part->attr2;

            partX = oam.f.x - (oam.f.x >= 0x100 ? 0x200 : 0);
            partY = oam.f.y - (oam.f.y >= 0x80 ? 0x100 : 0);
            switch (oam.w.attr01 & OAM_SIZE_MASK) {
            case OAM_SIZE_8X8:
                width = 8;
                height = 8;
                break;
            case OAM_SIZE_16X16:
                width = 16;
                height = 16;
                break;
            case OAM_SIZE_32X32:
                width = 32;
                height = 32;
                break;
            case OAM_SIZE_64X64:
                width = 64;
                height = 64;
                break;
            case OAM_SIZE_16X8:
                width = 16;
                height = 8;
                break;
            case OAM_SIZE_32X8:
                width = 32;
                height = 8;
                break;
            case OAM_SIZE_32X16:
                width = 32;
                height = 16;
                break;
            case OAM_SIZE_64X32:
                width = 64;
                height = 32;
                break;
            case OAM_SIZE_8X16:
                width = 8;
                height = 16;
                break;
            case OAM_SIZE_8X32:
                width = 8;
                height = 32;
                break;
            case OAM_SIZE_16X32:
                width = 16;
                height = 32;
                break;
            case OAM_SIZE_32X64:
                width = 32;
                height = 64;
                break;
            }

            left = x + partX;
            if (left >= SCREEN_WIDTH || width + left <= 0) {
                continue;
            }
            top = y + partY;
            if (top >= SCREEN_HEIGHT || height + top <= 0) {
                continue;
            }

            oam.f.x = x + place.f.x;
            oam.f.y = y + place.f.y;
            oam.f.charNo = (oam.f.charNo * sprite->charUnit) >> 7;
            oam.f.charNo = sprite->firstTile + sBattleSpriteFirstTile[0] + oam.f.charNo;
            oam.f.cParam = sprite->palette;
            oam.f.priority = sprite->priority;
            if (sprite->flags & SPRITE_TRANSLUCENT) {
                oam.f.objMode = 1;
            } else {
                oam.f.objMode = 0;
            }
            Oam_AddMain(&oam, 8);
        }
        sprite->drawnPicture = sprite->picture;
    }
}

/* 0x021FE0DC the same without scroll */
void BattleSprite_TaskSub(void)
{
    VramRequest request = { 0 };
    OamAttr oam;
    OamAttr place;
    s32 i;
    s32 j;

    BattleSprite_SortSub();
    for (i = 0; i < MAX_BATTLE_SPRITES; i++) {
        BattleSprite *sprite = sBattleSpriteOrderSub[i];
        Cell *cell;
        const void *sequence;
        u8 *data;
        s16 x;
        s16 y;

        if (!(sprite->flags & SPRITE_IN_USE)) {
            continue;
        }
        if (sBattleSpritesRun != 0) {
            sprite->animTime++;
        }
        sprite->finished = 0;
        x = sprite->x;
        y = sprite->y;
        if (sprite->shadow != NO_SHADOW) {
            Sprite_SetPosSub(sprite->shadow, x, y + FEET_BELOW);
            if (sprite->flags & SPRITE_HIDDEN) {
                Sprite_AddFlagsSub(sprite->shadow, SPRITE_HIDDEN);
            } else {
                Sprite_ClearFlagsSub(sprite->shadow, SPRITE_HIDDEN);
            }
            if (sprite->flags & SPRITE_TRANSLUCENT) {
                Sprite_SetTranslucentSub(sprite->shadow);
            } else {
                Sprite_ClearTranslucentSub(sprite->shadow);
            }
        }
        if (sprite->flags & SPRITE_HIDDEN) {
            continue;
        }

        data = sprite->image->data;
        sprite->picture = BattleSprite_FindFrame(sprite);
        if (sprite->picture == -1) {     /* the round is over */
            sprite->roundsDone++;
            if (sprite->rounds == ANIM_FOREVER) {
                sprite->roundsDone = 0;
                sprite->animTime = 0;
                sprite->frame = 0;
                sprite->picture = BattleSprite_FindFrame(sprite);
            } else if (sprite->roundsDone >= sprite->rounds) {
                sprite->animTime--;
                sprite->frame = 0;
                sprite->picture = BattleSprite_FindFrame(sprite);
                sprite->finished = 1;
            } else {
                sprite->animTime = 0;
                sprite->frame = 0;
                sprite->picture = BattleSprite_FindFrame(sprite);
            }
        }

        cell = sprite->cells->cells;
        if (sprite->picture != sprite->drawnPicture || sBattleSpriteTilesMovedSub[sprite->slot] != 0) {
            request.src = data + sprite->picture * sprite->animFile->tileBytes * TILE_BYTES_256;
            request.dst = (sprite->firstTile + sBattleSpriteFirstTile[1]) * TILE_UNIT + HW_DB_OBJ_VRAM;
            request.size = sprite->animFile->tileBytes * TILE_BYTES_256;
            Video_QueueCopy(&request);
            sBattleSpriteTilesMovedSub[sprite->slot] = 0;
        }
        sequence = NNS_G2dGetAnimSequenceByIdx(sprite->animBank, sprite->anim);
        if (sequence == 0) {
            sequence = NNS_G2dGetAnimSequenceByIdx(sprite->animBank, 0);
        }
        NNS_G2dSetCellAnimationSequence(sprite->cellAnim, sequence);
        NNS_G2dSetCellAnimationCurrentFrame(sprite->cellAnim, sprite->frame);

        for (j = cell->numOams - 1; j >= 0; j--) {
            s32 width;
            s32 height;
            s16 partX;
            s16 partY;
            s32 left;
            s32 top;
            CellOam *part;

            place.h.attr0 = sprite->cellAnim->cell->oams[(u16)j].attr0;
            place.h.attr1 = sprite->cellAnim->cell->oams[(u16)j].attr1;
            place.h.attr2 = sprite->cellAnim->cell->oams[(u16)j].attr2;
            part = &cell->oams[(u16)j];
            oam.h.attr0 = part->attr0;
            oam.h.attr1 = part->attr1;
            oam.h.attr2 = part->attr2;

            partX = oam.f.x - (oam.f.x >= 0x100 ? 0x200 : 0);
            partY = oam.f.y - (oam.f.y >= 0x80 ? 0x100 : 0);
            switch (oam.w.attr01 & OAM_SIZE_MASK) {
            case OAM_SIZE_8X8:
                width = 8;
                height = 8;
                break;
            case OAM_SIZE_16X16:
                width = 16;
                height = 16;
                break;
            case OAM_SIZE_32X32:
                width = 32;
                height = 32;
                break;
            case OAM_SIZE_64X64:
                width = 64;
                height = 64;
                break;
            case OAM_SIZE_16X8:
                width = 16;
                height = 8;
                break;
            case OAM_SIZE_32X8:
                width = 32;
                height = 8;
                break;
            case OAM_SIZE_32X16:
                width = 32;
                height = 16;
                break;
            case OAM_SIZE_64X32:
                width = 64;
                height = 32;
                break;
            case OAM_SIZE_8X16:
                width = 8;
                height = 16;
                break;
            case OAM_SIZE_8X32:
                width = 8;
                height = 32;
                break;
            case OAM_SIZE_16X32:
                width = 16;
                height = 32;
                break;
            case OAM_SIZE_32X64:
                width = 32;
                height = 64;
                break;
            }

            left = x + partX;
            if (left >= SCREEN_WIDTH || width + left <= 0) {
                continue;
            }
            top = y + partY;
            if (top >= SCREEN_HEIGHT || height + top <= 0) {
                continue;
            }

            oam.f.x = x + place.f.x;
            oam.f.y = y + place.f.y;
            oam.f.charNo = (oam.f.charNo * sprite->charUnit) >> 7;
            oam.f.charNo = sprite->firstTile + sBattleSpriteFirstTile[1] + oam.f.charNo;
            oam.f.cParam = sprite->palette;
            oam.f.priority = sprite->priority;
            if (sprite->flags & SPRITE_TRANSLUCENT) {
                oam.f.objMode = 1;
            } else {
                oam.f.objMode = 0;
            }
            Oam_AddSub(&oam, 8);
        }
        sprite->drawnPicture = sprite->picture;
    }
}

/* 0x021FE670 sorts the slots by y, empty ones last */
void BattleSprite_SortMain(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < MAX_BATTLE_SPRITES - 1; i++) {
        for (j = MAX_BATTLE_SPRITES - 1; j > i; j--) {
            s32 swap = 0;
            BattleSprite *before = sBattleSpriteOrderMain[j - 1];

            if ((before->flags & SPRITE_IN_USE) == 0) {
                swap = 1;
            } else {
                BattleSprite *sprite = sBattleSpriteOrderMain[j];

                if ((sprite->flags & SPRITE_IN_USE) != 0 && sprite->y < before->y) {
                    swap = 1;
                }
            }
            if (swap) {
                BattleSprite *moved = sBattleSpriteOrderMain[j];

                sBattleSpriteOrderMain[j] = before;
                sBattleSpriteOrderMain[j - 1] = moved;
            }
        }
    }
}

/* 0x021FE71C */
void BattleSprite_SortSub(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < MAX_BATTLE_SPRITES - 1; i++) {
        for (j = MAX_BATTLE_SPRITES - 1; j > i; j--) {
            s32 swap = 0;
            BattleSprite *before = sBattleSpriteOrderSub[j - 1];

            if ((before->flags & SPRITE_IN_USE) == 0) {
                swap = 1;
            } else {
                BattleSprite *sprite = sBattleSpriteOrderSub[j];

                if ((sprite->flags & SPRITE_IN_USE) != 0 && sprite->y < before->y) {
                    swap = 1;
                }
            }
            if (swap) {
                BattleSprite *moved = sBattleSpriteOrderSub[j];

                sBattleSpriteOrderSub[j] = before;
                sBattleSpriteOrderSub[j - 1] = moved;
            }
        }
    }
}

/* 0x021FE7C8 takes tiles (units of 128 bytes) and answers the first, -1 if there is no room */
s32 BattleSprite_AllocTilesMain(s32 count)
{
    s32 first = sBattleSpriteTilesUsedMain;
    if (first + count > sBattleSpriteTileLimitMain) {
        return -1;
    }
    sBattleSpriteTilesUsedMain = first + count;
    return first;
}

/* 0x021FE7F0 gives the tiles from the first one on back, also those that were taken after them */
void BattleSprite_FreeTilesMain(s32 first)
{
    if (sBattleSpriteTilesUsedMain > first) {
        sBattleSpriteTilesUsedMain = first;
    }
}

/* 0x021FE808 */
s32 BattleSprite_AllocTilesSub(s32 count)
{
    s32 first = sBattleSpriteTilesUsedSub;
    if (first + count > sBattleSpriteTileLimitSub) {
        return -1;
    }
    sBattleSpriteTilesUsedSub = first + count;
    return first;
}

/* 0x021FE830 */
void BattleSprite_FreeTilesSub(s32 first)
{
    if (sBattleSpriteTilesUsedSub > first) {
        sBattleSpriteTilesUsedSub = first;
    }
}

/* 0x021FE848 a point of the picture in a column of the battle, on the background picture; without a picture there the place of the column.
 * The battle (Battle_PlayOpening, BattleScript_Write, BattleScript_Run) asks for it for the enemy whose turn it is and moves the
 * view there */
void BattleSprite_GetAttackPoint(u16 column, s16 *x, s16 *y)
{
    BattleSprite *sprite;
    s32 i;

    for (i = 0; i < MAX_BATTLE_SPRITES; i++) {
        sprite = &sBattleSpritesMain[i];
        if ((sprite->flags & SPRITE_IN_USE) && sprite->column == column) {
            break;
        }
    }
    if (i != MAX_BATTLE_SPRITES) {
        if (gBattleBgTileAnims1 != 0) {
            *x = sprite->attackX + gBattleBgTileAnims1[column].x;
            *y = sprite->attackY + gBattleBgTileAnims1[column].y;
            return;
        }
        if (gBattleBgTileAnims2 != 0) {
            *x = sprite->attackX + gBattleBgTileAnims2[column].x;
            *y = sprite->attackY + gBattleBgTileAnims2[column].y;
            return;
        }
        *x = 0;
        *y = 0;
        return;
    }
    if (gBattleBgTileAnims1 != 0) {
        *x = gBattleBgTileAnims1[column].x;
        *y = gBattleBgTileAnims1[column].y;
        return;
    }
    if (gBattleBgTileAnims2 != 0) {
        *x = gBattleBgTileAnims2[column].x;
        *y = gBattleBgTileAnims2[column].y;
    } else {
        *x = 0;
        *y = 0;
    }
}

/* 0x021FE990 the same with the other point: the battle asks for it for each target of a move */
void BattleSprite_GetHitPoint(u16 column, s16 *x, s16 *y)
{
    BattleSprite *sprite;
    s32 i;

    for (i = 0; i < MAX_BATTLE_SPRITES; i++) {
        sprite = &sBattleSpritesMain[i];
        if ((sprite->flags & SPRITE_IN_USE) && sprite->column == column) {
            break;
        }
    }
    if (i != MAX_BATTLE_SPRITES) {
        if (gBattleBgTileAnims1 != 0) {
            *x = sprite->hitX + gBattleBgTileAnims1[column].x;
            *y = sprite->hitY + gBattleBgTileAnims1[column].y;
            return;
        }
        if (gBattleBgTileAnims2 != 0) {
            *x = sprite->hitX + gBattleBgTileAnims2[column].x;
            *y = sprite->hitY + gBattleBgTileAnims2[column].y;
            return;
        }
        *x = 0;
        *y = 0;
        return;
    }
    if (gBattleBgTileAnims1 != 0) {
        *x = gBattleBgTileAnims1[column].x;
        *y = gBattleBgTileAnims1[column].y;
        return;
    }
    if (gBattleBgTileAnims2 != 0) {
        *x = gBattleBgTileAnims2[column].x;
        *y = gBattleBgTileAnims2[column].y;
    } else {
        *x = 0;
        *y = 0;
    }
}

/* 0x021FEAD8 x of the column and y of the same point; answers 1 if a visible picture stands there */
s32 BattleSprite_FindHitPoint(u16 column, s16 *x, s16 *y)
{
    BattleSprite *sprite;
    s32 i;

    for (i = 0; i < MAX_BATTLE_SPRITES; i++) {
        sprite = &sBattleSpritesMain[i];
        if ((sprite->flags & SPRITE_IN_USE) && !(sprite->flags & SPRITE_HIDDEN) && sprite->column == column) {
            break;
        }
    }
    if (i != MAX_BATTLE_SPRITES) {
        if (gBattleBgTileAnims1 != 0) {
            *x = gBattleBgTileAnims1[column].x;
            *y = sprite->hitY + gBattleBgTileAnims1[column].y;
        } else if (gBattleBgTileAnims2 != 0) {
            *x = gBattleBgTileAnims2[column].x;
            *y = sprite->hitY + gBattleBgTileAnims2[column].y;
        } else {
            *x = 0;
            *y = 0;
        }
        return 1;
    }
    if (gBattleBgTileAnims1 != 0) {
        *x = gBattleBgTileAnims1[column].x;
        *y = gBattleBgTileAnims1[column].y;
    } else if (gBattleBgTileAnims2 != 0) {
        *x = gBattleBgTileAnims2[column].x;
        *y = gBattleBgTileAnims2[column].y;
    } else {
        *x = 0;
        *y = 0;
    }
    return 0;
}

/* 0x021FEC18 priority of the picture and its shadow against the backgrounds, 0 = in front */
void BattleSprite_SetPriority(u32 slot, u16 priority, s32 screen)
{
    if (slot >= MAX_BATTLE_SPRITES) {
        return;
    }
    if (screen == BATTLE_SPRITE_MAIN) {
        if ((sBattleSpritesMain[slot].flags & SPRITE_IN_USE) == 0) {
            return;
        }
        sBattleSpritesMain[slot].priority = priority;
        if (sBattleSpritesMain[slot].shadow == NO_SHADOW) {
            return;
        }
        Sprite_SetPriorityMain(sBattleSpritesMain[slot].shadow, priority);
        return;
    }
    if ((sBattleSpritesSub[slot].flags & SPRITE_IN_USE) == 0) {
        return;
    }
    sBattleSpritesSub[slot].priority = priority;
    if (sBattleSpritesSub[slot].shadow == NO_SHADOW) {
        return;
    }
    Sprite_SetPrioritySub(sBattleSpritesSub[slot].shadow, priority);
}

/* 0x021FECB8 */
void BattleSprite_SetAllPriorities(u16 priority, s32 screen)
{
    s32 i;

    if (screen == BATTLE_SPRITE_MAIN) {
        for (i = 0; i < MAX_BATTLE_SPRITES; i++) {
            BattleSprite_SetPriority(i, priority, BATTLE_SPRITE_MAIN);
        }
        return;
    }
    for (i = 0; i < MAX_BATTLE_SPRITES; i++) {
        BattleSprite_SetPriority(i, priority, BATTLE_SPRITE_SUB);
    }
}

/* 0x021FED14 1 when all rounds of the animation are over; also for an empty slot */
s32 BattleSprite_IsAnimDone(u32 slot, s32 screen)
{
    if (slot >= MAX_BATTLE_SPRITES) {
        return 1;
    }
    if (screen == BATTLE_SPRITE_MAIN) {
        if (sBattleSpritesMain[slot].flags & SPRITE_IN_USE) {
            return sBattleSpritesMain[slot].finished;
        }
        return 1;
    }
    if (sBattleSpritesSub[slot].flags & SPRITE_IN_USE) {
        return sBattleSpritesSub[slot].finished;
    }
    return 1;
}

/* 0x021FED78 opens a PAK file and reads the places and sizes of PAK_FILES entries, from firstEntry on */
void BattleSprite_OpenPak(const void *path, s32 firstEntry)
{
    FS_InitFile(sBattleSpritePak);
    FS_OpenFile(sBattleSpritePak, path);
    FS_SeekFile(sBattleSpritePak, firstEntry * 8 + 4, 0);
    FS_ReadFile(sBattleSpritePak, sBattleSpritePakEntries, 0x28);
    sBattleSpritePakEntries[1] &= 0x3fffffff;
    sBattleSpritePakEntries[3] &= 0x3fffffff;
    sBattleSpritePakEntries[5] &= 0x3fffffff;
    sBattleSpritePakEntries[7] &= 0x3fffffff;
    sBattleSpritePakEntries[9] &= 0x3fffffff;
}

/* 0x021FEE0C */
void BattleSprite_ClosePak(void)
{
    FS_CloseFile(sBattleSpritePak);
}

/* 0x021FEE20 reads one of the entries of BattleSprite_OpenPak (PAK_) as it is into memory from the end of the heap */
void *BattleSprite_ReadPakEntry(s32 entry)
{
    void *packed;

    FS_SeekFile(sBattleSpritePak, sBattleSpritePakEntries[entry * 2], 0);
    packed = HeapAlloc(sBattleSpritePakEntries[entry * 2 + 1], -8);
    FS_ReadFile(sBattleSpritePak, packed, sBattleSpritePakEntries[entry * 2 + 1]);
    return packed;
}

/* 0x021FEEB8 reads an entry, unpacks it into new memory (*out) and answers the size, 0 = no memory. path is not used: all callers
 * hand over that of the open file */
u32 BattleSprite_LoadPakEntry(void **out, const void *path, u32 entry)
{
    u32 *packed;
    u32 size;

    packed = BattleSprite_ReadPakEntry(entry);
    if (packed == 0) {
        return 0;
    }
    size = ((*packed >> 8) + 0xf) & ~0xf;
    *out = HeapAlloc(size, 0x10);
    if (*out == 0) {
        HeapFree(packed);
        return 0;
    }
    switch (*packed & 0xf0) {
    case 0x10:
        MI_UncompressLZ16(packed, *out);
        break;
    case 0x20:
        MI_UncompressHuffman(packed, *out);
        break;
    case 0x30:
        MI_UncompressRL16(packed, *out);
        break;
    }
    HeapFree(packed);
    return size;
}

/* .data 0x022074C0 [0] main screen, [1] sub screen: first tile of the room for the pictures, -1 = none */
s16 sBattleSpriteFirstTile[2] = { -1, -1 };
/* 0x022074C4 */
char sBattleSpritePathCreate[0x10] = "/dat/BTCHR.PAK";
/* 0x022074D4 */
char sBattleSpritePathImage[0x10] = "/dat/BTCHR.PAK";
/* 0x022074E4 */
char sBattleSpritePathAnim[0x10] = "/dat/BTCHR.PAK";
/* 0x022074F4 */
char sBattleSpritePathCells[0x10] = "/dat/BTCHR.PAK";
/* 0x02207504 */
char sBattleSpritePathCellAnims[0x10] = "/dat/BTCHR.PAK";
/* 0x02207514 */
char sBattleSpritePathPalette[0x10] = "/dat/BTCHR.PAK";


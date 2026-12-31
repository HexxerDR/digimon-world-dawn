#include "types.h"

/* NitroSDK nitro/gx/g2_oam.h; mode, effect, shape and color are enums there. */
typedef enum { GX_OAM_MODE_NORMAL = 0, GX_OAM_MODE_XLU = 1, GX_OAM_MODE_OBJWND = 2, GX_OAM_MODE_BITMAPOBJ = 3 } GXOamMode;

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
    GX_OAM_SHAPE_64x64 = (0 << 14) | (3 << 30)
} GXOamShape;

typedef enum { GX_OAM_COLORMODE_16 = 0, GX_OAM_COLORMODE_256 = 1 } GXOamColorMode;

typedef struct {
    u32 attr01;
    u16 attr2;
    u16 _3;
} GXOamAttr;

/* Without the SDK's affine arm: the ROM has no test of effect before fn+0x17c. The enum parameters are the SDK's; the ROM
 * loads shape (fn+0x1a0) before the expression that uses it. */
static inline void G2_SetOBJAttr(GXOamAttr *oam, int x, int y, int priority, GXOamMode mode, BOOL mosaic,
                                 GXOamEffect effect, GXOamShape shape, GXOamColorMode color, int charName, int cParam)
{
    oam->attr01 =
        (u32)((y & 0xff) | (mode << 10) | (mosaic << 12) | (color << 13) | shape | ((x & 0x1ff) << 16) | effect);
    oam->attr2 = (u16)(charName | (priority << 10) | (cParam << 12));
}

/* One frame of a map character's animation file. */
typedef struct {
    s16 x;
    s16 y;
    u16 width;
    u16 height;
    u16 flip;
} MapAnimFrame;

typedef struct {
    u8 unk0[0xA];
    MapAnimFrame frames[1];
} MapAnimFile;

typedef struct {
    u16 graphics;
    u16 anim;
    u8 unk4[4];
} MapCharacter;

/* A map sprite (DWDS struct MapSprite). */
typedef struct {
    u8 unk0[2];
    s16 x;              /* 0x02 */
    u8 unk4[2];
    s16 y;              /* 0x06 */
    u8 unk8[0x10];
    s32 index;          /* 0x18 */
    u8 unk1C[2];
    u16 character;      /* 0x1E */
    u32 flags;          /* 0x20 */
    u8 unk24[2];
    s16 halfWidth;      /* 0x26 */
    s16 halfHeight;     /* 0x28 */
    s16 cell;           /* 0x2A */
    s16 drawnCell;      /* 0x2C */
    s16 frameTime;      /* 0x2E */
    s16 starts;         /* 0x30 */
    u16 animation;      /* 0x32 */
    GXOamShape shapeSize; /* 0x34 */
    u16 priority;       /* 0x38 */
    u16 unk3A;
    u16 charsPerCell;   /* 0x3C */
    u16 vramBlock;      /* 0x3E */
    u16 unk40;
    u16 unk42;
    u8 unk44[4];
    void *graphics;     /* 0x48 */
    MapAnimFile *animFile;   /* 0x4C */
    MapAnimFrame *animFrame; /* 0x50 */
} MapSprite;

typedef struct {
    u8 unk0[6];
    s16 x; /* 0x06 */
    u8 unk8[2];
    s16 y; /* 0x0A */
} MapState;

extern MapCharacter D_020FEDD8[];
extern void *D_02172FD8[];
extern MapAnimFile *D_021721F0[];
extern MapSprite *D_022142CC[];
extern MapState D_0218A4A0;
extern s16 D_022141F0[];
extern u8 D_02217274[];

void sub_02200380(void);
void sub_021ff678(s32 index);
void sub_020752f8(GXOamAttr *attr, u16 priority);
void func_ov00_021FF5C0(s32 index);
s16 sub_021ffe04(MapAnimFrame **frame, u16 animation, s16 *frameTime);

/* Draws the main screen's map sprites (DWDS tickMainMapSprites). */
void func_ov00_021FFEF0(void)
{
    s32 i;
    GXOamEffect effect = GX_OAM_EFFECT_NONE;
    MapSprite *sprite;
    u16 character;
    MapAnimFrame *frame;
    s16 x;
    s16 y;
    GXOamAttr attr;

    sub_02200380();
    for (i = 0; i < 0x30; i++) {
        sprite = D_022142CC[i];
        if (!(sprite->flags & 1)) {
            break;
        }
        if (sprite->flags & 0x1000) {
            continue;
        }
        character = sprite->character;
        sprite->graphics = D_02172FD8[D_020FEDD8[character].graphics];
        sprite->animFile = D_021721F0[D_020FEDD8[character].anim];
        sprite->animFrame = sprite->animFile->frames;
        sprite->cell = sub_021ffe04(&sprite->animFrame, sprite->animation, &sprite->frameTime);
        if (sprite->frameTime == 0) {
            sprite->starts++;
            if (sprite->starts >= 2) {
                sprite->starts = 0;
                sub_021ff678(sprite->index);
            }
        }
        sprite->halfWidth = sprite->animFrame->width >> 1;
        sprite->halfHeight = sprite->animFrame->height >> 1;
        sprite->frameTime++;
        frame = sprite->animFrame;
        x = sprite->x - D_0218A4A0.x - frame->x;
        y = sprite->y - D_0218A4A0.y - frame->y;
        if (x < -64 || x > 256 || y < -64 || y > 192) {
            continue;
        }
        switch (frame->flip) {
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
        G2_SetOBJAttr(&attr, x, y, sprite->priority, GX_OAM_MODE_NORMAL, FALSE, effect, sprite->shapeSize,
                      GX_OAM_COLORMODE_256,
                      sprite->cell * sprite->charsPerCell + sprite->vramBlock + D_022141F0[0], sprite->unk42 >> 4);
        sub_020752f8(&attr, sprite->unk3A);
        sprite->drawnCell = sprite->cell;
    }
    for (i = 0; i < 0x30; i++) {
        if (D_02217274[i] != 0) {
            D_02217274[i] = 0;
            func_ov00_021FF5C0(i);
        }
    }
}
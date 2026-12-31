/* ov00 0x021FEC98-0x02200578: the map's sprites (characters) of both screens: load, draw, sort, free.
 * .data 0x0220EE40, .bss 0x022141F0. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/heap.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/arm9_args.h"
#include "shared/ov00.h"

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
    u16 unk44;
    u8 unk46[2];
    void *graphics;     /* 0x48 */
    MapAnimFile *animFile;   /* 0x4C */
    MapAnimFrame *animFrame; /* 0x50 */
    u8 unk54[4];
} MapSprite;
/* The VRAM tiles of the sprites of the two screens and their load tasks */
typedef struct MapSpriteVram {
    s16 mainBase;  /* 0x00 */
    s16 subLimit;  /* 0x02 */
    s16 subUsed;   /* 0x04 */
    s16 mainUsed;  /* 0x06 */
    s16 subBase;   /* 0x08 */
    s16 mainLimit; /* 0x0a */
    s32 unkC;
    s32 mainTask;  /* 0x10: -1 = none */
    s32 unk14;
    s32 subTask;   /* 0x18 */
} MapSpriteVram;
typedef struct { s32 f0; void *src; s32 dst; s32 f0c; s32 f10; s16 f14; s16 f16; } Req;

void func_ov00_021FF5C0(u32 i);
void func_ov00_021FF678(u32 i);
void func_ov00_021FF6AC(u32 i);
void func_ov00_021FF764(u32 i);
s32 func_ov00_021FF798(s32 i, u16 b);
s32 func_ov00_021FF908(s32 i, u16 b);
void func_ov00_021FFAC0(s32 i);
void func_ov00_021FFB4C(s32 i, u16 j);
void func_ov00_021FFC08(s32 i);
s32 func_ov00_021FFE04(MapAnimFrame **pp, u16 n, s16 *t);
void func_ov00_02200380(void);
void func_ov00_0220042C(void);
s32 func_ov00_022004D8(s16 x);
void func_ov00_02200510(s16 x);
s32 func_ov00_02200528(s16 x);
void func_ov00_02200560(s16 x);

/* .data 0x0220EE40-0x0220EE80 is the eight string literals of 021FF798, 021FF908, 021FFAC0 and 021FFB4C, in that order:
 * the ROM holds "/dat/mchr/" four times, so the file is built with -str noreuse. */

/* .bss 0x022141F0, in reverse order of definition */
u8 D_022172A4[0x30];       /* sub screen: sprites to free after drawing */
u8 D_02217274[0x30];       /* main screen */
MapSprite D_022161F4[48];  /* main screen */
MapSprite D_02215174[48];  /* sub screen */
u16 D_02214A80[890];       /* main screen: tile of the loaded graphics, 0xffff = none */
u16 D_0221438C[890];       /* sub screen */
MapSprite *D_022142CC[48]; /* main screen, in drawing order */
MapSprite *D_0221420C[48]; /* sub screen */
MapSpriteVram D_022141F0;

/* 0x021FEC98 */
void func_ov00_021FEC98(void)
{
    s32 i;
    MapSprite *p;
    __clear(D_022161F4, sizeof(D_022161F4));
    p = D_022161F4;
    for (i = 0; i < 0x30; i++) {
        D_022142CC[i] = p;
        p++;
    }
    sub_0201a154(D_02217274, 0, 0x30);
    __clear(D_02215174, sizeof(D_02215174));
    p = D_02215174;
    for (i = 0; i < 0x30; i++) {
        D_0221420C[i] = p;
        p++;
    }
    sub_0201a154(D_022172A4, 0, 0x30);
    sub_0201a154(D_02214A80, 0xff, 0x6f4);
    sub_0201a154(D_0221438C, 0xff, 0x6f4);
    D_022141F0.mainTask = -1;
    D_022141F0.subTask = -1;
    D_022141F0.mainUsed = 0;
    D_022141F0.subUsed = 0;
    D_022141F0.mainBase = -1;
    D_022141F0.subBase = -1;
    D_022141F0.mainLimit = 0x80;
    D_022141F0.subLimit = 0x80;
}

/* 0x021FEDC8 */
void func_ov00_021FEDC8(void)
{
    u8 *e = sub_02082320(func_ov00_021FFEF0, 0x121);
    D_022141F0.mainTask = sub_020824b8(e);
    *(s32 *)(e + 0x10) = 0;
    D_022141F0.mainBase = sub_0204b8e4(4, D_022141F0.mainLimit);
}

/* 0x021FEE14 */
void func_ov00_021FEE14(void)
{
    u8 *e = sub_02082320(func_ov00_02200138, 0x121);
    D_022141F0.subTask = sub_020824b8(e);
    *(s32 *)(e + 0x10) = 0;
    D_022141F0.subBase = sub_0204b90c(4, D_022141F0.subLimit);
}

/* 0x021FEE60 */
void func_ov00_021FEE60(void)
{
    if (D_022141F0.mainTask != -1) {
        sub_020823e8(D_022141F0.mainTask);
        D_022141F0.mainTask = -1;
        sub_0204b934(4, D_022141F0.mainBase);
    }
}

/* 0x021FEE9C */
void func_ov00_021FEE9C(void)
{
    if (D_022141F0.subTask != -1) {
        sub_020823e8(D_022141F0.subTask);
        D_022141F0.subTask = -1;
        sub_0204b99c(4, D_022141F0.subBase);
    }
}

/* 0x021FEED8 */
void func_ov00_021FEED8(u16 a, s32 b)
{
    s32 t = b + 0x30;
    func_ov00_021FF908(a, t);
    func_ov00_021FFAC0(a);
    func_ov00_021FFB4C(a, t);
}

/* 0x021FEF0C */
void func_ov00_021FEF0C(u16 i)
{
    u32 k;
    func_ov00_021FFC08(i);
    k = D_020FEDD8[i].id;
    if (D_0217E308[k] != 0) return;
    if (D_02214A80[k] == 0xFFFF) return;
    func_ov00_02200510(D_02214A80[k]);
    D_02214A80[k] = 0xFFFF;
}

/* 0x021FEF7C */
void func_ov00_021FEF7C(u16 i)
{
    u32 k;
    func_ov00_021FFC08(i);
    k = D_020FEDD8[i].id;
    if (D_0217E308[k] != 0) return;
    if (D_0221438C[k] == 0xFFFF) return;
    func_ov00_02200560(D_0221438C[k]);
    D_0221438C[k] = 0xFFFF;
}

/* 0x021FEFEC */
s32 func_ov00_021FEFEC(u16 id, s32 x, s32 y, s32 d)
{
    s32 i;
    s32 r;
    MapSprite *s;
    MapSprite *p;
    u32 q;
    MapConfig *c;
    s32 dd;
    p = &D_022161F4[47];
    i = 0x2f;
    do {
        if ((p->flags & 1) == 0) {
            r = i;
            break;
        }
        p--;
        i--;
    } while (i >= 0);
    if (i == 0x30) {
        return -1;
    }
    s = &D_022161F4[i];
    s->x = x;
    s->y = y;
    s->index = i;
    s->character = id;
    s->animation = 8;
    s->frameTime = 0;
    s->starts = 0;
    dd = d + 0x30;
    s->flags = s->flags | 1;
    q = func_ov00_021FF798(id, dd);
    s->unk40 = (q & 0xffff0000) >> 16;
    s->vramBlock = q;
    s->unk44 = 0;
    func_ov00_021FFAC0(id);
    s->graphics = D_02172FD8[D_020FEDD8[s->character].id];
    s->animFile = D_021721F0[D_020FEDDA[s->character].id];
    s->animFrame = s->animFile->frames;
    s->halfWidth = s->animFrame->width >> 1;
    s->halfHeight = s->animFrame->height >> 1;
    switch (s->animFile->shape) {
    case 0:
        s->shapeSize = 0;
        s->charsPerCell = 1;
        break;
    case 1:
        s->shapeSize = 0x40000000;
        s->charsPerCell = 2;
        break;
    case 2:
        s->shapeSize = 0x80000000;
        s->charsPerCell = 8;
        break;
    case 3:
        s->shapeSize = 0xc0000000;
        s->charsPerCell = 0x20;
        break;
    case 4:
        s->shapeSize = 0x4000;
        s->charsPerCell = 1;
        break;
    case 5:
        s->shapeSize = 0x40004000;
        s->charsPerCell = 2;
        break;
    case 6:
        s->shapeSize = 0x80004000;
        s->charsPerCell = 4;
        break;
    case 7:
        s->shapeSize = 0xc0004000;
        s->charsPerCell = 0x10;
        break;
    case 8:
        s->shapeSize = 0x8000;
        s->charsPerCell = 1;
        break;
    case 9:
        s->shapeSize = 0x40008000;
        s->charsPerCell = 2;
        break;
    case 10:
        s->shapeSize = 0x80008000;
        s->charsPerCell = 4;
        break;
    case 11:
        s->shapeSize = 0xc0008000;
        s->charsPerCell = 0x10;
        break;
    default:
        s->shapeSize = 0;
        s->charsPerCell = 1;
        break;
    }
    s->cell = func_ov00_021FFE04(&s->animFrame, s->animation, &s->frameTime);
    s->drawnCell = -1;
    c = D_0218A868;
    s->unk42 = dd;
    if (c != 0) {
        s->priority = c->flags;
    } else {
        s->priority = 3;
    }
    s->unk3A = 0x40;
    return r;
}

/* 0x021FF2B8 */
s32 func_ov00_021FF2B8(u16 id, s32 x, s32 y, s32 d)
{
    s32 i;
    s32 r;
    MapSprite *s;
    MapSprite *p;
    u32 q;
    MapConfig *c;
    s32 dd;
    p = &D_02215174[47];
    i = 0x2f;
    do {
        if ((p->flags & 1) == 0) {
            r = i;
            break;
        }
        p--;
        i--;
    } while (i >= 0);
    if (i == 0x30) {
        return -1;
    }
    s = &D_02215174[i];
    s->x = x;
    s->y = y;
    s->index = i;
    s->character = id;
    s->animation = 8;
    s->frameTime = 0;
    s->starts = 0;
    dd = d + 0x30;
    s->flags = s->flags | 1;
    s->unk44 = 0;
    q = func_ov00_021FF908(id, dd);
    s->unk40 = (q & 0xffff0000) >> 16;
    s->vramBlock = q;
    s->graphics = D_02172FD8[D_020FEDD8[s->character].id];
    func_ov00_021FFAC0(id);
    s->animFile = D_021721F0[D_020FEDDA[s->character].id];
    s->animFrame = s->animFile->frames;
    s->halfWidth = s->animFrame->width >> 1;
    s->halfHeight = s->animFrame->height >> 1;
    switch (s->animFile->shape) {
    case 0:
        s->shapeSize = 0;
        s->charsPerCell = 1;
        break;
    case 1:
        s->shapeSize = 0x40000000;
        s->charsPerCell = 2;
        break;
    case 2:
        s->shapeSize = 0x80000000;
        s->charsPerCell = 8;
        break;
    case 3:
        s->shapeSize = 0xc0000000;
        s->charsPerCell = 0x20;
        break;
    case 4:
        s->shapeSize = 0x4000;
        s->charsPerCell = 1;
        break;
    case 5:
        s->shapeSize = 0x40004000;
        s->charsPerCell = 2;
        break;
    case 6:
        s->shapeSize = 0x80004000;
        s->charsPerCell = 4;
        break;
    case 7:
        s->shapeSize = 0xc0004000;
        s->charsPerCell = 0x10;
        break;
    case 8:
        s->shapeSize = 0x8000;
        s->charsPerCell = 1;
        break;
    case 9:
        s->shapeSize = 0x40008000;
        s->charsPerCell = 2;
        break;
    case 10:
        s->shapeSize = 0x80008000;
        s->charsPerCell = 4;
        break;
    case 11:
        s->shapeSize = 0xc0008000;
        s->charsPerCell = 0x10;
        break;
    default:
        s->shapeSize = 0;
        s->charsPerCell = 1;
        break;
    }
    s->cell = func_ov00_021FFE04(&s->animFrame, s->animation, &s->frameTime);
    s->drawnCell = -1;
    s->unk42 = dd;
    c = D_0218A86C;
    if (c != 0) {
        s->priority = c->flags;
    } else {
        s->priority = 3;
    }
    s->unk3A = 0x40;
    return r;
}

/* 0x021FF580 */
void func_ov00_021FF580(void)
{
    s32 i = 0;
    do {
        func_ov00_021FF5C0(i);
        i++;
    } while (i < 0x30);
}

/* 0x021FF5A0 */
void func_ov00_021FF5A0(void)
{
    s32 i = 0;
    do {
        func_ov00_021FF6AC(i);
        i++;
    } while (i < 0x30);
}

/* 0x021FF5C0 */
void func_ov00_021FF5C0(u32 i)
{
    MapSprite *p;
    u32 k;
    if (i >= 0x30) {
        return;
    }
    p = &D_022161F4[i];
    if ((p->flags & 1) == 0) {
        return;
    }
    func_ov00_021FFC08(p->character);
    k = D_020FEDD8[p->character].id;
    if (D_0217E308[k] == 0) {
        if (D_02214A80[k] != 0xFFFF) {
            func_ov00_02200510(D_02214A80[k]);
            D_02214A80[D_020FEDD8[p->character].id] = 0xFFFF;
        }
    }
    sub_0201a154(p, 0, 0x58);
}

/* 0x021FF678 */
void func_ov00_021FF678(u32 i)
{
    MapSprite *p;
    if (i >= 0x30) {
        return;
    }
    p = &D_022161F4[i];
    if (p->flags & 1) {
        D_02217274[i] = 1;
    }
}

/* 0x021FF6AC */
void func_ov00_021FF6AC(u32 i)
{
    MapSprite *p;
    u32 k;
    if (i >= 0x30) {
        return;
    }
    p = &D_02215174[i];
    if ((p->flags & 1) == 0) {
        return;
    }
    func_ov00_021FFC08(p->character);
    k = D_020FEDD8[p->character].id;
    if (D_0217E308[k] == 0) {
        if (D_0221438C[k] != 0xFFFF) {
            func_ov00_02200560(D_0221438C[k]);
            D_0221438C[D_020FEDD8[p->character].id] = 0xFFFF;
        }
    }
    sub_0201a154(p, 0, 0x58);
}

/* 0x021FF764 */
void func_ov00_021FF764(u32 i)
{
    MapSprite *p;
    if (i >= 0x30) {
        return;
    }
    p = &D_02215174[i];
    if (p->flags & 1) {
        D_022172A4[i] = 1;
    }
}

/* 0x021FF798 */
s32 func_ov00_021FF798(s32 i, u16 b)
{
    u32 k = D_020FEDD8[i].id;
    char c[0x18];
    Req r = {0, 0, 0, 0, 0, 0, 0};
    char a[8];
    if (D_02172FD8[k] == 0) {
        D_0217DF8C[k] = b;
        sub_02004934(a, "%xc", k);
        sub_0207df58(c, "/dat/mchr/", a);
        sub_0207de44(&D_02172FD8[k], c);
    }
    if (D_02214A80[k] == 0xffff) {
        s16 v;
        MapImage *q;
        v = D_02172FD8[k]->frameSize << 1;
        D_02214A80[k] = func_ov00_022004D8(v / 128 + (s16)(v % 128 != 0));
        q = D_02172FD8[k];
        r.src = q->pixels;
        r.dst = (D_022141F0.mainBase + D_02214A80[k]) * 128 + 0x6400000;
        r.f14 = q->frameSize * q->frames;
        sub_02049f5c(&r);
    }
    D_0217E308[k]++;
    return (s16)D_02214A80[k];
}

/* 0x021FF908 */
s32 func_ov00_021FF908(s32 i, u16 b)
{
    char c[0x18];
    Req r = {0, 0, 0, 0, 0, 0, 0};
    char a[8];
    u32 k = D_020FEDD8[i].id;
    void *buf;
    if (D_02172FD8[k] == 0) {
        D_0217DF8C[k] = b;
        sub_02004934(a, "%xc", k);
        sub_0207df58(c, "/dat/mchr/", a);
        sub_0207dd30(&D_02172FD8[k], c);
    }
    if (D_0221438C[k] == 0xffff) {
        s32 d = 0x6600000;
        s16 v = D_02172FD8[k]->frameSize * D_02172FD8[k]->frames * 2;
        D_0221438C[k] = func_ov00_02200528(v / 128 + (s16)(v % 128 != 0));
        buf = sub_0204a05c(D_02172FD8[k]->frameSize * D_02172FD8[k]->frames * 2);
        sub_0207e10c(D_02172FD8[k]->pixels, buf, b << 4, D_02172FD8[k]->frameSize * D_02172FD8[k]->frames);
        r.src = buf;
        d += D_0221438C[k] << 7;
        r.dst = d;
        r.f14 = D_02172FD8[k]->frameSize * D_02172FD8[k]->frames * 2;
        sub_02049f5c(&r);
    }
    D_0217E308[k]++;
    return (s16)D_0221438C[k];
}

/* 0x021FFAC0 */
void func_ov00_021FFAC0(s32 i)
{
    char a[6];
    char b[26];
    u32 k = D_020FEDDA[i].id;
    if (D_021721F0[k] == 0 && D_0217DC10[k] == 0) {
        sub_02004934(a, "%xa", k);
        sub_0207df58(b, "/dat/mchr/", a);
        sub_0207dd30(&D_021721F0[k], b);
    }
    D_0217DC10[k] = D_0217DC10[k] + 1;
}

/* 0x021FFB4C */
void func_ov00_021FFB4C(s32 i, u16 j)
{
    char a[6];
    char b[26];
    u32 k = D_020FEDDC[i].id;
    if (D_02174DC0[k].p == 0 && D_0217E684[k] == 0) {
        sub_02004934(a, "%xp", k);
        sub_0207df58(b, "/dat/mchr/", a);
        D_02174DC0[k].v = sub_0207dd30(&D_02174DC0[k].p, b);
    }
    sub_0204cbb4(j * 0x10 + 0xa00, 0x10, D_02174DC0[k].p);
    D_0217E684[k] = D_0217E684[k] + 1;
}

/* 0x021FFC08 */
void func_ov00_021FFC08(s32 i)
{
    void *p;
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    i = i * 8;
    a = *(u16 *)((u8 *)D_020FEDD8 + i);
    b = *(u16 *)((u8 *)D_020FEDDA + i);
    c = *(u16 *)((u8 *)D_020FEDDC + i);
    d = *(u16 *)((u8 *)D_020FEDDE + i);
    D_0217E308[a]--;
    if (D_0217E308[a] <= 0) {
        D_0217E308[a] = 0;
        p = D_02172FD8[a];
        if (p != 0) {
            HeapFree(p);
            D_02172FD8[a] = 0;
            D_0217DF8C[a] = 0xff;
        }
    }
    D_0217DC10[b]--;
    if (D_0217DC10[b] <= 0) {
        D_0217DC10[b] = 0;
        p = D_021721F0[b];
        if (p != 0) {
            HeapFree(p);
            D_021721F0[b] = 0;
        }
    }
    D_0217E684[c]--;
    if (D_0217E684[c] <= 0) {
        D_0217E684[c] = 0;
        p = D_02174DC0[c].p;
        if (p != 0) {
            HeapFree(p);
            D_02174DC0[c].p = 0;
            D_02174DC0[c].v = 0;
        }
    }
    if (d != 0xffff && (p = D_02171408[d]) != 0) {
        HeapFree(p);
        D_02171408[d] = 0;
    }
}

/* 0x021FFDCC */
void *func_ov00_021FFDCC(u32 i)
{
    if (i >= 0x30) {
        return NULL;
    }
    return &D_022161F4[i];
}

/* 0x021FFDE8 */
void *func_ov00_021FFDE8(u32 i)
{
    if (i >= 0x30) {
        return NULL;
    }
    return &D_02215174[i];
}

/* 0x021FFE04 */
s32 func_ov00_021FFE04(MapAnimFrame **pp, u16 n, s16 *t)
{
    u16 k;
    u32 sum = 0;
    s32 tv;
    MapAnimFrame *base;
    u16 i = 0;
    while (1) {
        if (i == n) {
            break;
        }
        if ((*pp)->cell == 0xFFFF && (*pp)->time == 0xFFFF) {
            i = i + 1;
        }
        *pp = *pp + 1;
    }
    tv = *t;
    base = *pp;
    k = 0;
    do {
        sum = (u16)(sum + base[k].time);
        if (tv < (s32)sum) {
            *pp = *pp + k;
            return (s16)(*pp)->cell;
        }
        k = k + 1;
    } while (!(base[k].x == -1 && base[k].y == -1 &&
               base[k].cell == 0xFFFF && base[k].time == 0xFFFF));
    *t = 0;
    return (s16)(*pp)->cell;
}

/* 0x021FFEF0 */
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

    func_ov00_02200380();
    for (i = 0; i < 0x30; i++) {
        sprite = D_022142CC[i];
        if (!(sprite->flags & 1)) {
            break;
        }
        if (sprite->flags & 0x1000) {
            continue;
        }
        character = sprite->character;
        sprite->graphics = D_02172FD8[D_020FEDD8[character].id];
        sprite->animFile = D_021721F0[D_020FEDD8[character].unk2];
        sprite->animFrame = sprite->animFile->frames;
        sprite->cell = func_ov00_021FFE04(&sprite->animFrame, sprite->animation, &sprite->frameTime);
        if (sprite->frameTime == 0) {
            sprite->starts++;
            if (sprite->starts >= 2) {
                sprite->starts = 0;
                func_ov00_021FF678(sprite->index);
            }
        }
        sprite->halfWidth = sprite->animFrame->width >> 1;
        sprite->halfHeight = sprite->animFrame->height >> 1;
        sprite->frameTime++;
        frame = sprite->animFrame;
        x = sprite->x - D_0218A4A0.x.h.hi - frame->x;
        y = sprite->y - D_0218A4A0.y.h.hi - frame->y;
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
                      sprite->cell * sprite->charsPerCell + sprite->vramBlock + D_022141F0.mainBase, sprite->unk42 >> 4);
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

/* 0x02200138 */
/* Draws the sub screen's map sprites (DWDS tickSubMapSprites). */
void func_ov00_02200138(void)
{
    s32 i;
    GXOamEffect effect = GX_OAM_EFFECT_NONE;
    MapSprite *sprite;
    u16 character;
    MapAnimFrame *frame;
    s16 x;
    s16 y;
    GXOamAttr attr;

    func_ov00_0220042C();
    for (i = 0; i < 0x30; i++) {
        sprite = D_0221420C[i];
        if (!(sprite->flags & 1) || (sprite->flags & 0x1000)) {
            continue;
        }
        character = sprite->character;
        sprite->graphics = D_02172FD8[D_020FEDD8[character].id];
        sprite->animFile = D_021721F0[D_020FEDD8[character].unk2];
        sprite->animFrame = sprite->animFile->frames;
        sprite->cell = func_ov00_021FFE04(&sprite->animFrame, sprite->animation, &sprite->frameTime);
        if (sprite->frameTime == 0) {
            sprite->starts++;
            if (sprite->starts >= 2) {
                sprite->starts = 0;
                func_ov00_021FF764(sprite->index);
            }
        }
        sprite->halfWidth = sprite->animFrame->width >> 1;
        sprite->halfHeight = sprite->animFrame->height >> 1;
        sprite->frameTime++;
        frame = sprite->animFrame;
        x = sprite->x - D_0218A504.x.h.hi - frame->x;
        y = sprite->y - D_0218A504.y.h.hi - frame->y;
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
                      sprite->cell * sprite->charsPerCell + sprite->vramBlock + D_022141F0.subBase, sprite->unk42 >> 4);
        sub_020754a4(&attr, sprite->unk3A);
        sprite->drawnCell = sprite->cell;
    }
    for (i = 0; i < 0x30; i++) {
        if (D_022172A4[i] != 0) {
            D_022172A4[i] = 0;
            func_ov00_021FF6AC(i);
        }
    }
}

/* 0x02200380 */
void func_ov00_02200380(void)
{
    s16 i;
    s16 j;
    for (i = 0; i < 0x2f; i = i + 1) {
        for (j = 0x2f; i < j; j = j - 1) {
            s32 swap = 0;
            MapSprite *a = D_022142CC[j - 1];
            if ((a->flags & 1) == 0) {
                swap = 1;
            } else {
                MapSprite *b = D_022142CC[j];
                if ((b->flags & 1) != 0 && b->y < a->y) swap = 1;
            }
            if (swap) {
                MapSprite *t = D_022142CC[j];
                D_022142CC[j] = a;
                D_022142CC[j - 1] = t;
            }
        }
    }
}

/* 0x0220042C */
void func_ov00_0220042C(void)
{
    s16 i;
    s16 j;
    for (i = 0; i < 0x2f; i = i + 1) {
        for (j = 0x2f; i < j; j = j - 1) {
            s32 swap = 0;
            MapSprite *a = D_0221420C[j - 1];
            if ((a->flags & 1) == 0) {
                swap = 1;
            } else {
                MapSprite *b = D_0221420C[j];
                if ((b->flags & 1) != 0 && b->y < a->y) swap = 1;
            }
            if (swap) {
                MapSprite *t = D_0221420C[j];
                D_0221420C[j] = a;
                D_0221420C[j - 1] = t;
            }
        }
    }
}

/* 0x022004D8 */
s32 func_ov00_022004D8(s16 x)
{
    s16 old = D_022141F0.mainUsed;
    D_022141F0.mainUsed = old + x;
    if (D_022141F0.mainUsed > D_022141F0.mainLimit) {
        D_022141F0.mainUsed = D_022141F0.mainUsed - x;
        return -1;
    }
    return old;
}

/* 0x02200510 */
void func_ov00_02200510(s16 x)
{
    if (D_022141F0.mainUsed > x) {
        D_022141F0.mainUsed = x;
    }
}

/* 0x02200528 */
s32 func_ov00_02200528(s16 x)
{
    s16 old = D_022141F0.subUsed;
    D_022141F0.subUsed = old + x;
    if (D_022141F0.subUsed > D_022141F0.subLimit) {
        D_022141F0.subUsed = D_022141F0.subUsed - x;
        return -1;
    }
    return old;
}

/* 0x02200560 */
void func_ov00_02200560(s16 x)
{
    if (D_022141F0.subUsed > x) {
        D_022141F0.subUsed = x;
    }
}

/* Merged source file: arm9 0x0206018C-0x0206700C, 157 functions, with the file's own data.
 * The characters on the maps: 0x30 records for the main screen and 0x30 for the sub screen, their graphics, the tasks that
 * draw them, and what they do by themselves (follow the player, wander, walk to a place, run a list of commands).
 *   .rodata 0x021191DC  .data 0x02125100-0x02125178  .bss 0x02170F38-0x0217EA10
 * Needs -ipa file: the ROM reaches the variables in front from the address of the start of the .bss. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_args.h"
#include "shared/ov00.h"
#include "shared/globals.h"
#include "shared/heap.h"
#include "shared/globals_b.h"
#include "shared/globals_g.h"
#include "shared/structs_b.h"

typedef struct MapChar MapChar;

/* The last 80 steps of the player, read by the three characters that follow. */
typedef struct MapTrail {
    s32 x[80];              /* 0x000 */
    s32 y[80];              /* 0x140 */
    u16 dir[80];            /* 0x280 */
    u16 lag[3];             /* 0x320: how many steps each one is behind */
    u16 lagStep;            /* 0x326: distance between two of them, 10 to 20 */
    u32 steps;              /* 0x328 */
} MapTrail;

/* Palette of one character while it blinks (buffer of an entry in MapChar.effects). */
typedef struct MapFade {
    MapChar *owner;         /* 0x00 */
    u16 saved[0x10];        /* 0x04 */
    u16 colors[0x10];       /* 0x24 */
    u16 target;             /* 0x44 */
    u16 color;              /* 0x46 */
    s16 level;              /* 0x48 */
    s16 step;               /* 0x4a */
} MapFade;

typedef struct MapEffect {
    void (*fn)(s32, MapFade *);
    s32 unk4;
    MapFade *buffer;        /* 0x08 */
    s32 unkC;
} MapEffect;

/* What a character does by itself. All of them start with the character and stand in the same place (MapChar + 0xf0). */
typedef struct MapFollow {
    MapChar *owner;         /* 0x00 */
    MapTrail *trail;        /* 0x04 */
} MapFollow;

typedef struct MapWander {
    MapChar *owner;         /* 0x00 */
    s32 timer;              /* 0x04 */
    s16 left;               /* 0x08 */
    s16 top;                /* 0x0a */
    s16 right;              /* 0x0c */
    s16 bottom;             /* 0x0e */
    u16 stopped;            /* 0x10 */
} MapWander;

typedef struct MapWalk {
    MapChar *owner;         /* 0x00 */
    MapTrail *trail;        /* 0x04 */
    s16 startX;             /* 0x08 */
    s16 startY;             /* 0x0a */
    s16 goalX;              /* 0x0c */
    s16 goalY;              /* 0x0e */
    s32 stepX;              /* 0x10 */
    s32 stepY;              /* 0x14 */
    s16 signX;              /* 0x18 */
    s16 signY;              /* 0x1a */
    s32 before;             /* 0x1c: action that goes on behind the walk, 1 or 2, -1 = none */
    u8 mode;                /* 0x20: 0 = eight directions, 1 = straight line */
    s8 speed;               /* 0x21 */
} MapWalk;

typedef struct MapScript {
    MapChar *owner;         /* 0x00 */
    MapWalk walk;           /* 0x04 */
    s16 loops;              /* 0x28: -1 = for ever */
    s16 loop;               /* 0x2a */
    s16 pc;                 /* 0x2c */
    s16 end;                /* 0x2e: where the next command is written */
    s16 wait;               /* 0x30 */
    u8 row;                 /* 0x32: list in 02173DC0 */
} MapScript;

/* One character on the map, 0x130 bytes. */
struct MapChar {
    Split32 x;              /* 0x00 */
    Split32 y;              /* 0x04 */
    Split32 lastX;          /* 0x08 */
    Split32 lastY;          /* 0x0c */
    s32 velX;               /* 0x10 */
    s32 velY;               /* 0x14 */
    s16 areaX;              /* 0x18: where it stands in the map of blocked places */
    s16 areaY;              /* 0x1a */
    s16 speed;              /* 0x1c */
    u16 kind;               /* 0x1e */
    s32 slot;               /* 0x20 */
    u32 flags;              /* 0x24 */
    u8 unk28;               /* 0x28 */
    u8 unk29;               /* 0x29 */
    s16 halfW;              /* 0x2a */
    s16 halfH;              /* 0x2c */
    s16 unk2E;              /* 0x2e */
    s16 unk30;              /* 0x30 */
    u8 pad32[2];
    MapEffect effects[4];   /* 0x34: three and the end mark */
    s16 frame;              /* 0x74 */
    s16 drawnFrame;         /* 0x76 */
    s16 time;               /* 0x78 */
    s16 dir;                /* 0x7a: 0 to 7, 8 to 15 when it walks */
    s32 shape;              /* 0x7c */
    s32 mode;               /* 0x80 */
    u16 priority;           /* 0x84 */
    u16 order;              /* 0x86 */
    u16 charNo;             /* 0x88 */
    u16 unk8A;              /* 0x8a */
    u16 palette;            /* 0x8c */
    u16 unk8E;              /* 0x8e */
    MapImage *image;        /* 0x90 */
    MapAnimFile *anim;      /* 0x94 */
    MapAnimFrame *cell;     /* 0x98 */
    SizedFile *colors;      /* 0x9c */
    u8 sides;               /* 0xa0: 1 = up, 2 = left, 4 = down, 8 = right */
    u8 padA1[5];
    s16 x2;                 /* 0xa6: the second picture, drawn below the first (shadow) */
    u8 padA8[2];
    s16 y2;                 /* 0xaa */
    u8 padAC[0x12];
    u16 kind2;              /* 0xbe: 0xffff = none */
    s16 frame2;             /* 0xc0 */
    s16 drawnFrame2;        /* 0xc2 */
    s16 time2;              /* 0xc4 */
    u16 dir2;               /* 0xc6 */
    s32 shape2;             /* 0xc8 */
    u16 priority2;          /* 0xcc */
    u16 order2;             /* 0xce */
    u16 charNo2;            /* 0xd0 */
    u16 unkD2;              /* 0xd2 */
    u16 palette2;           /* 0xd4 */
    u8 padD6[2];
    MapImage *image2;       /* 0xd8 */
    MapAnimFile *anim2;     /* 0xdc */
    MapAnimFrame *cell2;    /* 0xe0 */
    SizedFile *colors2;     /* 0xe4 */
    u8 padE8[4];
    union {
        s32 action;         /* 0xec: 0 to 6, index into 021191DC; -1 = none */
        struct {
            s32 action;
            union {         /* 0xf0 */
                MapFollow follow;   /* 1, 2, 3 */
                MapWander wander;   /* 4 */
                MapWalk walk;       /* 5 */
                MapScript script;   /* 6 */
            } u;
        } d;
        Saved0213AC24Tail act;      /* the same as one block: 020664AC saves it, 0206659C reads it back */
    };
};

/* What 02049F5C puts into the queue of copies to video memory. */
typedef struct Transfer {
    u16 flags;
    u16 unk2;
    void *src;              /* 0x04 */
    u32 dst;                /* 0x08 */
    s32 unkC;
    s32 unk10;
    u16 size;               /* 0x14 */
    u16 unk16;
} Transfer;

/* A task, as far as this file writes it. */
typedef struct Task {
    u8 unk0[0x10];
    void (*onEnd)(void);    /* 0x10 */
} Task;

/* NitroSDK nitro/gx/g2_oam.h */
typedef struct {
    u32 attr01;
    u16 attr2;
    u16 _3;
} GXOamAttr;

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

void func_arm9_02060F88(u16 a0, s32 a1, s32 a2, u16 a3, u32 idx);
void func_arm9_0206143C(u16 a0, s32 a1, s32 a2, u16 a3, u32 idx);
void func_arm9_02061AA8(u32 idx, u32 f);
void func_arm9_02061B58(u32 idx, u32 f);
void func_arm9_02061C08(u32 idx, u32 mask);
void func_arm9_02061C38(u32 idx, u32 mask);
void func_arm9_02061CA8(u32 idx);
void func_arm9_02061D5C(u32 idx);
s16 func_arm9_02061E10(s32 a, s32 v);
s16 func_arm9_02061ED0(s32 a, s32 v);
void func_arm9_02061F90(u16 a);
void func_arm9_02061FF0(u16 a, s32 b);
void func_arm9_0206208C(u16 a, s32 b);
void func_arm9_02062128(u16 a);
void func_arm9_02062174(s32 i);
MapChar *func_arm9_02062338(u32 idx);
MapChar *func_arm9_02062370(u32 idx);
MapAnimFrame *func_arm9_02062440(MapAnimFile *file, u16 idx, s16 *rem);
void func_arm9_02062540(MapChar *o);
void func_arm9_020626D0(MapChar *o);
void func_arm9_02062748(MapChar *o);
void func_arm9_020627C0(MapChar *o);
s32 func_arm9_02062950(MapChar *o);
void func_arm9_02062A40(MapChar *p);
void func_arm9_02062A64(MapChar *o, u8 kk);
void func_arm9_02062B1C(MapChar *o);
void func_arm9_02062B8C(MapChar *p, s32 v);
void func_arm9_02062B9C(MapChar *p, s32 v);
void func_arm9_02062BB4(MapChar *o);
void func_arm9_02062C6C(void);
void func_arm9_02063268(void);
void func_arm9_02063864(void);
void func_arm9_02063908(void);
void func_arm9_020639B4(MapChar *o);
void func_arm9_02063A24(MapChar *o);
void func_arm9_02063AC0(MapChar *unit);
void func_arm9_02063EE8(MapChar *p0);
void func_arm9_02063F04(MapChar *p);
void func_arm9_02064050(s32 a);
void func_arm9_020640D8(s32 a);
void func_arm9_02064160(MapChar *o);
void func_arm9_02064334(MapChar *o);
void func_arm9_02064548(MapWalk *o, MapChar *a, u8 b20, s16 c, s16 d, s8 f);
void func_arm9_0206470C(MapWalk *o, MapChar *s, u8 f, s16 w, s16 h, s8 d);
u8 func_arm9_020649E8(MapWalk *walk);
void func_arm9_02064F90(MapChar *o);
void func_arm9_02065074(MapChar *p);
void func_arm9_02065190(MapChar *p);
void func_arm9_0206622C(s32 a);
void func_arm9_020662A4(s32 a);
void func_arm9_0206631C(s32 unused, MapFade *o);
void func_arm9_020663E4(s32 unused, MapFade *o);
s16 func_arm9_02066F6C(s16 a);
void func_arm9_02066FA4(s16 p0);
s16 func_arm9_02066FBC(s16 a);
void func_arm9_02066FF4(s16 p0);

/* The compiler sorts all variables of the file by size (-ipa file); the order inside one size follows from the order here. */
char D_02125100[0x14] = "/dat/MCHR_CHR.PAK";
char D_02125128[0x14] = "/dat/MCHR_ANM.PAK";
char D_0212513C[0x14] = "/dat/MCHR_PAL.PAK";
char D_02125150[0x14] = "/dat/MCHR_PAL.PAK";
char D_02125114[0x14] = "/dat/MCHR_CHR.PAK";
char D_02125164[0x14] = "/dat/MCHR_HIT.PAK";

void (*const D_021191DC[7])(MapChar *) = {
    func_arm9_020639B4, func_arm9_02063AC0, func_arm9_02063F04, func_arm9_02064160,
    func_arm9_02064334, func_arm9_02064F90, func_arm9_02065190,
};

s16 D_02170F38;                         /* sub screen: end of the characters in video memory (units of 128 bytes) */
s16 D_02170F3C;                         /* main screen: characters in use */
u16 D_02170F42;                         /* slot of the character that was spoken to */
u16 D_02170F3E;                         /* sub screen: slot whose list of commands is being written, 0xffff = none */
s16 D_02170F40;                         /* sub screen: characters in use */
s16 D_02170F48;                         /* main screen: end */
s16 D_02170F46;                         /* sub screen: first character */
u16 D_02170F44;                         /* main screen: slot whose list of commands is being written */
s16 D_02170F4A;                         /* main screen: first character */
s16 D_02173DC0[8][0x100];               /* lists of commands */
SizedFile D_02174DC0[906];
MapChar D_0217A310[0x30];               /* main screen */
MapChar D_02176A10[0x30];               /* sub screen */
u8 D_0217DF8C[890];                     /* palette row the picture was loaded for, 0xff = none */
s8 D_0217DC10[890];                     /* users of each animation file */
s8 D_0217E684[906];                     /* users of each palette */
s8 D_0217E308[890];                     /* users of each picture */
MapTrail D_021710DC;
MapImage *D_02172FD8[890];
MapAnimFile *D_021721F0[890];
MapMask *D_02171408[890];
MapChar *D_0217101C[0x30];              /* main screen, in the order of drawing */
MapChar *D_02170F5C[0x30];              /* sub screen, in the order of drawing */
s32 D_02170F58;                         /* task of the sub screen, -1 = none */
s32 D_02170F54;                         /* task of the main screen, -1 = none */

/* 0x0206018C */
void func_arm9_0206018C(void)
{
    /* The ROM has these three among the variables of the file, but no function reads or writes them. A variable that nobody
       uses keeps its place there only when it is a static of a function. UNDECIDABLE: which function; nothing refers to them. */
    static s16 D_02170F3A;
    static s32 D_02170F4C;
    static s32 D_02170F50;
    s32 i;
    MapChar *p;

    sub_0201a154(D_02173DC0, -1, 0x1000);
    __clear(D_0217A310, 0x3900);
    p = D_0217A310;
    i = 0;
    do {
        D_0217101C[i] = p;
        i = i + 1;
        p = p + 1;
    } while (i < 0x30);
    __clear(D_02176A10, 0x3900);
    p = D_02176A10;
    i = 0;
    do {
        D_02170F5C[i] = p;
        i = i + 1;
        p = p + 1;
    } while (i < 0x30);
    __clear(D_02172FD8, 0xde8);
    sub_0201a154(D_0217E308, 0, 0x37a);
    sub_0201a154(D_0217DF8C, 0xff, 0x37a);
    __clear(D_021721F0, 0xde8);
    sub_0201a154(D_0217DC10, 0, 0x37a);
    __clear(D_02174DC0, 0x1c50);
    sub_0201a154(D_0217E684, 0, 0x38a);
    __clear(D_02171408, 0xde8);
    D_02170F54 = -1;
    D_02170F58 = -1;
    D_02170F44 = 0xffff;
    D_02170F3E = 0xffff;
    D_02170F3C = 0;
    D_02170F40 = 0;
    D_02170F4A = -1;
    D_02170F46 = -1;
    D_02170F48 = 0x300;
    D_02170F38 = 0x300;
}

/* 0x020603A0 */
void func_arm9_020603A0(void)
{
    Task *p = sub_02082320(func_arm9_02062C6C, 0x121);
    s32 h = sub_020824b8(p);
    D_02170F54 = h;
    p->onEnd = 0;
    D_02170F48 = 0x300;
    D_02170F4A = sub_0204b8e4(4, 0x300);
}

/* 0x020603F0 */
void func_arm9_020603F0(void)
{
    Task *p = sub_02082320(func_arm9_02063268, 0x121);
    s32 h = sub_020824b8(p);
    D_02170F58 = h;
    p->onEnd = 0;
    D_02170F38 = 0x300;
    D_02170F46 = sub_0204b90c(4, 0x300);
}

/* 0x02060440 */
void func_arm9_02060440(s32 a)
{
    Task *o = sub_02082320(func_arm9_02062C6C, 0x121);
    D_02170F54 = sub_020824b8(o);
    o->onEnd = 0;
    D_02170F48 = a;
    D_02170F4A = sub_0204b8e4(4, a);
}

/* 0x02060494 */
void func_arm9_02060494(s32 a)
{
    Task *o = sub_02082320(func_arm9_02063268, 0x121);
    D_02170F58 = sub_020824b8(o);
    o->onEnd = 0;
    D_02170F38 = a;
    D_02170F46 = sub_0204b90c(4, a);
}

/* 0x020604E8 */
void func_arm9_020604E8(void)
{
    s32 h;
    h = D_02170F54;
    if (h == -1) {
        return;
    }
    sub_020823e8(h);
    D_02170F54 = -1;
    sub_0204b934(4, D_02170F4A);
}

/* 0x02060524 */
void func_arm9_02060524(void)
{
    s32 h;
    h = D_02170F58;
    if (h == -1) {
        return;
    }
    sub_020823e8(h);
    D_02170F58 = -1;
    sub_0204b99c(4, D_02170F46);
}

/* 0x02060560 */
/* New character on the main screen, in the last free slot. Without a free slot the result is not set (i ends at -1, the test
   asks for 0x30). */
s32 func_arm9_02060560(u16 a0, s16 a1, s16 a2, u16 a3)
{
    s32 i;
    MapChar *p;
    s32 slot;
    MapChar *e;
    u32 g;
    MapConfig *cfg;

    a0 = sub_020307b4(a0);
    p = &D_0217A310[0x2f];
    i = 0x2f;
    for (;;) {
        if ((p->flags & 1) == 0) {
            slot = i;
            break;
        }
        p--;
        i--;
        if (i < 0) {
            break;
        }
    }
    if (i == 0x30) {
        return -1;
    }

    e = D_0217A310 + slot;
    e->x.h.hi = a1;
    e->y.h.hi = a2;
    e->kind = a0;
    e->slot = slot;
    e->dir = 7;
    e->time = 0;
    e->flags |= 1;
    g = func_arm9_02061E10(a0, a3);
    e->unk8A = 0;
    e->charNo = g;
    e->unk8E = 0;
    e->mode = 0;
    e->action = 0;
    func_arm9_02061F90(a0);
    func_arm9_02061FF0(a0, a3);
    func_arm9_02062128(a0);

    e->image = D_02172FD8[D_020FEDD8[e->kind].id];
    e->anim = D_021721F0[D_020FEDDA[e->kind].id];
    e->cell = e->anim->frames;
    e->colors = &D_02174DC0[D_020FEDDC[e->kind].id];

    e->unk2E = e->cell->width >> 1;
    e->unk30 = e->cell->height >> 1;
    e->halfW = e->cell->width >> 1;
    e->halfH = e->cell->height >> 1;

    switch (e->anim->shape) {
    case 0:
        e->shape = 0;
        break;
    case 1:
        e->shape = 0x40000000;
        break;
    case 2:
        e->shape = 0x80000000;
        break;
    case 3:
        e->shape = 0xC0000000;
        break;
    case 4:
        e->shape = 0x4000;
        break;
    case 5:
        e->shape = 0x40004000;
        break;
    case 6:
        e->shape = 0x80004000;
        break;
    case 7:
        e->shape = 0xC0004000;
        break;
    case 8:
        e->shape = 0x8000;
        break;
    case 9:
        e->shape = 0x40008000;
        break;
    case 10:
        e->shape = 0x80008000;
        break;
    case 11:
        e->shape = 0xC0008000;
        break;
    default:
        e->shape = 0;
        break;
    }

    e->cell = func_arm9_02062440(e->anim, e->dir, &e->time);
    e->frame = e->cell->cell;
    e->drawnFrame = -1;
    cfg = D_0218A868;
    e->palette = a3;
    e->priority = cfg != 0 ? cfg->flags : 3;
    e->order = 0x40;
    sub_0207d54c(e->effects, 3);
    e->kind2 = 0xffff;

    if (e->anim->second != 0xffff) {
        e->x2 = a1;
        e->y2 = a2 + e->halfH;
        e->kind2 = e->anim->second + 0x382;
        e->dir2 = 0;
        e->time2 = 0;
        g = func_arm9_02061E10(e->kind2, 0x2f);
        e->unkD2 = 0;
        e->charNo2 = g;
        func_arm9_02061F90((u16)(e->anim->second + 0x382));
        func_arm9_02061FF0((u16)(e->anim->second + 0x382), 0x2f);
        func_arm9_02062128((u16)(e->anim->second + 0x382));

        e->image2 = D_02172FD8[D_020FEDD8[e->kind2].id];
        e->anim2 = D_021721F0[D_020FEDDA[e->kind2].id];
        e->cell2 = e->anim2->frames;
        e->colors2 = &D_02174DC0[D_020FEDDC[e->kind2].id];

        switch (e->anim2->shape) {
        case 0:
            e->shape2 = 0;
            break;
        case 1:
            e->shape2 = 0x40000000;
            break;
        case 2:
            e->shape2 = 0x80000000;
            break;
        case 3:
            e->shape2 = 0xC0000000;
            break;
        case 4:
            e->shape2 = 0x4000;
            break;
        case 5:
            e->shape2 = 0x40004000;
            break;
        case 6:
            e->shape2 = 0x80004000;
            break;
        case 7:
            e->shape2 = 0xC0004000;
            break;
        case 8:
            e->shape2 = 0x8000;
            break;
        case 9:
            e->shape2 = 0x40008000;
            break;
        case 10:
            e->shape2 = 0x80008000;
            break;
        case 11:
            e->shape2 = 0xC0008000;
            break;
        default:
            e->shape2 = 0;
            break;
        }

        e->cell2 = func_arm9_02062440(e->anim2, e->dir2, &e->time2);
        e->frame2 = e->cell2->cell;
        e->drawnFrame2 = -1;
        e->palette2 = 0x2f;
        cfg = D_0218A868;
        e->priority2 = cfg != 0 ? cfg->flags : 3;
        e->order2 = e->order + 1;
    }
    return slot;
}

/* 0x02060A74 */
/* The same for the sub screen. */
s32 func_arm9_02060A74(u16 a0, s16 a1, s16 a2, u16 a3)
{
    s32 r4;
    MapChar *e;
    s32 i;
    MapChar *p;
    u32 v;
    MapConfig *cb;

    a0 = sub_020307b4(a0);

    i = 0x2f;
    p = &D_02176A10[0x2f];
    for (;;) {
        if (!(p->flags & 1)) {
            r4 = i;
            break;
        }
        p--;
        i--;
        if (i < 0) {
            break;
        }
    }
    if (i == 0x30) {
        return -1;
    }

    e = D_02176A10 + r4;
    e->x.h.hi = a1;
    e->y.h.hi = a2;
    e->kind = a0;
    e->slot = r4;
    e->dir = 7;
    e->time = 0;
    e->flags |= 1;
    e->unk8E = 0;
    e->mode = 0;
    v = func_arm9_02061ED0(a0, a3);
    e->unk8A = 0;
    e->charNo = v;

    e->image = D_02172FD8[D_020FEDD8[e->kind].id];
    func_arm9_02061F90(a0);

    e->anim = D_021721F0[D_020FEDDA[e->kind].id];
    e->cell = e->anim->frames;
    e->unk2E = e->cell->width >> 1;
    e->unk30 = e->cell->height >> 1;
    e->halfW = e->cell->width >> 1;
    e->halfH = e->cell->height >> 1;

    func_arm9_0206208C(a0, a3);

    e->colors = &D_02174DC0[D_020FEDDC[e->kind].id];
    func_arm9_02062128(a0);

    switch (e->anim->shape) {
    case 0:  e->shape = 0; break;
    case 1:  e->shape = 0x40000000; break;
    case 2:  e->shape = 0x80000000; break;
    case 3:  e->shape = 0xc0000000; break;
    case 4:  e->shape = 0x4000; break;
    case 5:  e->shape = 0x40004000; break;
    case 6:  e->shape = 0x80004000; break;
    case 7:  e->shape = 0xc0004000; break;
    case 8:  e->shape = 0x8000; break;
    case 9:  e->shape = 0x40008000; break;
    case 10: e->shape = 0x80008000; break;
    case 11: e->shape = 0xc0008000; break;
    default: e->shape = 0; break;
    }

    e->cell = func_arm9_02062440(e->anim, e->dir, &e->time);
    e->frame = e->cell->cell;
    e->drawnFrame = -1;
    e->palette = a3;

    cb = D_0218A86C;
    e->priority = (cb != 0) ? cb->flags : 3;
    e->order = 0x40;
    e->action = 0;
    sub_0207d54c(e->effects, 3);

    e->kind2 = 0xffff;
    if (e->anim->second != 0xffff) {

    e->x2 = a1;
    e->y2 = a2 + e->halfH;
    e->kind2 = e->anim->second + 0x82 + 0x300;
    e->dir2 = 0;
    e->time2 = 0;

    v = func_arm9_02061ED0(e->kind2, 0x2f);
    e->unkD2 = 0;
    e->charNo2 = v;

    func_arm9_02061F90((u16)(e->anim->second + 0x82 + 0x300));
    func_arm9_02061FF0((u16)(e->anim->second + 0x82 + 0x300), 0x2f);
    func_arm9_02062128((u16)(e->anim->second + 0x82 + 0x300));

    e->image2 = D_02172FD8[D_020FEDD8[e->kind2].id];
    e->anim2 = D_021721F0[D_020FEDDA[e->kind2].id];
    e->cell2 = e->anim2->frames;
    e->colors2 = &D_02174DC0[D_020FEDDC[e->kind2].id];

    switch (e->anim2->shape) {
    case 0:  e->shape2 = 0; break;
    case 1:  e->shape2 = 0x40000000; break;
    case 2:  e->shape2 = 0x80000000; break;
    case 3:  e->shape2 = 0xc0000000; break;
    case 4:  e->shape2 = 0x4000; break;
    case 5:  e->shape2 = 0x40004000; break;
    case 6:  e->shape2 = 0x80004000; break;
    case 7:  e->shape2 = 0xc0004000; break;
    case 8:  e->shape2 = 0x8000; break;
    case 9:  e->shape2 = 0x40008000; break;
    case 10: e->shape2 = 0x80008000; break;
    case 11: e->shape2 = 0xc0008000; break;
    default: e->shape2 = 0; break;
    }

    e->cell2 = func_arm9_02062440(e->anim2, e->dir2, &e->time2);
    e->frame2 = e->cell2->cell;
    e->drawnFrame2 = -1;
    e->palette2 = 0x2f;

    cb = D_0218A86C;
    e->priority2 = (cb != 0) ? cb->flags : 3;
    e->order2 = e->order + 1;
    }
    return r4;
}

/* 0x02060F88 */
/* Same as func_arm9_02060A74 for the main screen, at a slot given by the caller. */
void func_arm9_02060F88(u16 a0, s32 a1, s32 a2, u16 a3, u32 idx)
{
    MapChar *e;
    u32 v;
    MapConfig *cb;

    if (idx >= 0x30) {
        return;
    }
    a0 = sub_020307b4(a0);
    func_arm9_02061CA8(idx);

    e = D_0217A310 + idx;
    e->x.h.hi = a1;
    e->y.h.hi = a2;
    e->kind = a0;
    e->slot = idx;
    e->dir = 7;
    e->time = 0;
    e->flags |= 1;
    e->unk8E = 0;
    e->mode = 0;
    v = func_arm9_02061E10(a0, a3);
    e->unk8A = 0;
    e->charNo = v;

    e->image = D_02172FD8[D_020FEDD8[e->kind].id];
    func_arm9_02061F90(a0);

    e->anim = D_021721F0[D_020FEDDA[e->kind].id];
    e->cell = e->anim->frames;
    e->unk2E = e->cell->width >> 1;
    e->unk30 = e->cell->height >> 1;
    e->halfW = e->cell->width >> 1;
    e->halfH = e->cell->height >> 1;

    func_arm9_02061FF0(a0, a3);

    e->colors = &D_02174DC0[D_020FEDDC[e->kind].id];
    func_arm9_02062128(a0);

    switch (e->anim->shape) {
    case 0:  e->shape = 0; break;
    case 1:  e->shape = 0x40000000; break;
    case 2:  e->shape = 0x80000000; break;
    case 3:  e->shape = 0xc0000000; break;
    case 4:  e->shape = 0x4000; break;
    case 5:  e->shape = 0x40004000; break;
    case 6:  e->shape = 0x80004000; break;
    case 7:  e->shape = 0xc0004000; break;
    case 8:  e->shape = 0x8000; break;
    case 9:  e->shape = 0x40008000; break;
    case 10: e->shape = 0x80008000; break;
    case 11: e->shape = 0xc0008000; break;
    default: e->shape = 0; break;
    }

    e->cell = func_arm9_02062440(e->anim, e->dir, &e->time);
    e->frame = e->cell->cell;
    e->drawnFrame = -1;
    e->palette = a3;

    cb = D_0218A868;
    e->priority = (cb != 0) ? cb->flags : 3;
    e->order = 0x40;
    e->action = 0;
    sub_0207d54c(e->effects, 3);

    e->kind2 = 0xffff;
    if (e->anim->second != 0xffff) {

    e->x2 = a1;
    e->y2 = a2 + e->halfH;
    e->kind2 = e->anim->second + 0x82 + 0x300;
    e->dir2 = 0;
    e->time2 = 0;

    v = func_arm9_02061E10(e->kind2, 0x2f);
    e->unkD2 = 0;
    e->charNo2 = v;

    func_arm9_02061F90(e->kind2);
    func_arm9_02061FF0(e->kind2, 0x2f);
    func_arm9_02062128(e->kind2);

    e->image2 = D_02172FD8[D_020FEDD8[e->kind2].id];
    e->anim2 = D_021721F0[D_020FEDDA[e->kind2].id];
    e->cell2 = e->anim2->frames;
    e->colors2 = &D_02174DC0[D_020FEDDC[e->kind2].id];

    switch (e->anim2->shape) {
    case 0:  e->shape2 = 0; break;
    case 1:  e->shape2 = 0x40000000; break;
    case 2:  e->shape2 = 0x80000000; break;
    case 3:  e->shape2 = 0xc0000000; break;
    case 4:  e->shape2 = 0x4000; break;
    case 5:  e->shape2 = 0x40004000; break;
    case 6:  e->shape2 = 0x80004000; break;
    case 7:  e->shape2 = 0xc0004000; break;
    case 8:  e->shape2 = 0x8000; break;
    case 9:  e->shape2 = 0x40008000; break;
    case 10: e->shape2 = 0x80008000; break;
    case 11: e->shape2 = 0xc0008000; break;
    default: e->shape2 = 0; break;
    }

    e->cell2 = func_arm9_02062440(e->anim2, e->dir2, &e->time2);
    e->frame2 = e->cell2->cell;
    e->drawnFrame2 = -1;
    e->palette2 = 0x2f;

    cb = D_0218A868;
    e->priority2 = (cb != 0) ? cb->flags : 3;
    e->order2 = e->order + 1;
    }
}

/* 0x0206143C */
/* Same as func_arm9_02060A74, at a slot given by the caller. */
void func_arm9_0206143C(u16 a0, s32 a1, s32 a2, u16 a3, u32 idx)
{
    MapChar *e;
    u32 v;
    MapConfig *cb;

    if (idx >= 0x30) {
        return;
    }
    a0 = sub_020307b4(a0);
    func_arm9_02061D5C(idx);

    e = D_02176A10 + idx;
    e->x.h.hi = a1;
    e->y.h.hi = a2;
    e->kind = a0;
    e->slot = idx;
    e->dir = 7;
    e->time = 0;
    e->flags |= 1;
    e->unk8E = 0;
    e->mode = 0;
    v = func_arm9_02061ED0(a0, a3);
    e->unk8A = 0;
    e->charNo = v;

    e->image = D_02172FD8[D_020FEDD8[e->kind].id];
    func_arm9_02061F90(a0);

    e->anim = D_021721F0[D_020FEDDA[e->kind].id];
    e->cell = e->anim->frames;
    e->unk2E = e->cell->width >> 1;
    e->unk30 = e->cell->height >> 1;
    e->halfW = e->cell->width >> 1;
    e->halfH = e->cell->height >> 1;

    func_arm9_0206208C(a0, a3);

    e->colors = &D_02174DC0[D_020FEDDC[e->kind].id];
    func_arm9_02062128(a0);

    switch (e->anim->shape) {
    case 0:  e->shape = 0; break;
    case 1:  e->shape = 0x40000000; break;
    case 2:  e->shape = 0x80000000; break;
    case 3:  e->shape = 0xc0000000; break;
    case 4:  e->shape = 0x4000; break;
    case 5:  e->shape = 0x40004000; break;
    case 6:  e->shape = 0x80004000; break;
    case 7:  e->shape = 0xc0004000; break;
    case 8:  e->shape = 0x8000; break;
    case 9:  e->shape = 0x40008000; break;
    case 10: e->shape = 0x80008000; break;
    case 11: e->shape = 0xc0008000; break;
    default: e->shape = 0; break;
    }

    e->cell = func_arm9_02062440(e->anim, e->dir, &e->time);
    e->frame = e->cell->cell;
    e->drawnFrame = -1;
    e->palette = a3;

    cb = D_0218A86C;
    e->priority = (cb != 0) ? cb->flags : 3;
    e->order = 0x40;
    e->action = 0;
    sub_0207d54c(e->effects, 3);

    e->kind2 = 0xffff;
    if (e->anim->second != 0xffff) {

    e->x2 = a1;
    e->y2 = a2 + e->halfH;
    e->kind2 = e->anim->second + 0x82 + 0x300;
    e->dir2 = 0;
    e->time2 = 0;

    v = func_arm9_02061ED0(e->kind2, 0x2f);
    e->unkD2 = 0;
    e->charNo2 = v;

    func_arm9_02061F90(e->kind2);
    func_arm9_0206208C(e->kind2, 0x2f);
    func_arm9_02062128(e->kind2);

    e->image2 = D_02172FD8[D_020FEDD8[e->kind2].id];
    e->anim2 = D_021721F0[D_020FEDDA[e->kind2].id];
    e->cell2 = e->anim2->frames;
    e->colors2 = &D_02174DC0[D_020FEDDC[e->kind2].id];

    switch (e->anim2->shape) {
    case 0:  e->shape2 = 0; break;
    case 1:  e->shape2 = 0x40000000; break;
    case 2:  e->shape2 = 0x80000000; break;
    case 3:  e->shape2 = 0xc0000000; break;
    case 4:  e->shape2 = 0x4000; break;
    case 5:  e->shape2 = 0x40004000; break;
    case 6:  e->shape2 = 0x80004000; break;
    case 7:  e->shape2 = 0xc0004000; break;
    case 8:  e->shape2 = 0x8000; break;
    case 9:  e->shape2 = 0x40008000; break;
    case 10: e->shape2 = 0x80008000; break;
    case 11: e->shape2 = 0xc0008000; break;
    default: e->shape2 = 0; break;
    }

    e->cell2 = func_arm9_02062440(e->anim2, e->dir2, &e->time2);
    e->frame2 = e->cell2->cell;
    e->drawnFrame2 = -1;
    e->palette2 = 0x2f;

    cb = D_0218A86C;
    e->priority2 = (cb != 0) ? cb->flags : 3;
    e->order2 = e->order + 1;
    }
}

/* 0x020618F0 */
void func_arm9_020618F0(u32 a, u32 b)
{
    if (a >= 0x30 || (D_0217A310[a].flags & 1) == 0) {
        return;
    }
    D_0217A310[a].mode = b;
}

/* 0x02061924 */
void func_arm9_02061924(u32 a, u32 b)
{
    if (a >= 0x30 || (D_02176A10[a].flags & 1) == 0) {
        return;
    }
    D_02176A10[a].mode = b;
}

/* 0x02061958 */
void func_arm9_02061958(u32 idx, u32 f)
{
    MapChar *e;
    u32 k;

    if (idx >= 0x30) {
        return;
    }
    e = &D_0217A310[idx];
    if ((e->flags & 1) == 0) {
        return;
    }
    k = f & 0xf0;
    if (k != 0) {
        e->flags = e->flags & ~0xf0;
    }
    e->flags = f | 1;
    switch (k) {
    case 0x10:
        func_arm9_02063A24(e);
        break;
    case 0x20:
    case 0x30:
    case 0x40:
        e->flags = e->flags | 0x400;
        func_arm9_02063EE8(e);
        break;
    case 0x50:
        func_arm9_02064050(e->slot);
        break;
    }
}

/* 0x02061A00 */
void func_arm9_02061A00(u32 idx, u32 f)
{
    MapChar *e;
    u32 k;

    if (idx >= 0x30) {
        return;
    }
    e = &D_02176A10[idx];
    if ((e->flags & 1) == 0) {
        return;
    }
    k = f & 0xf0;
    if (k != 0) {
        e->flags = e->flags & ~0xf0;
    }
    e->flags = f | 1;
    switch (k) {
    case 0x10:
        func_arm9_02063A24(e);
        break;
    case 0x20:
    case 0x30:
    case 0x40:
        e->flags = e->flags | 0x400;
        func_arm9_02063EE8(e);
        break;
    case 0x50:
        func_arm9_020640D8(e->slot);
        break;
    }
}

/* 0x02061AA8 */
void func_arm9_02061AA8(u32 idx, u32 f)
{
    MapChar *e;
    u32 k;

    if (idx >= 0x30) {
        return;
    }
    e = &D_0217A310[idx];
    if ((e->flags & 1) == 0) {
        return;
    }
    k = f & 0xf0;
    if (k != 0) {
        e->flags = e->flags & ~0xf0;
    }
    e->flags = e->flags | f;
    switch (k) {
    case 0x10:
        func_arm9_02063A24(e);
        break;
    case 0x20:
    case 0x30:
    case 0x40:
        e->flags = e->flags | 0x400;
        func_arm9_02063EE8(e);
        break;
    case 0x50:
        func_arm9_02064050(e->slot);
        break;
    }
}

/* 0x02061B58 */
void func_arm9_02061B58(u32 idx, u32 f)
{
    MapChar *e;
    u32 k;

    if (idx >= 0x30) {
        return;
    }
    e = &D_02176A10[idx];
    if ((e->flags & 1) == 0) {
        return;
    }
    k = f & 0xf0;
    if (k != 0) {
        e->flags = e->flags & ~0xf0;
    }
    e->flags = e->flags | f;
    switch (k) {
    case 0x10:
        func_arm9_02063A24(e);
        break;
    case 0x20:
    case 0x30:
    case 0x40:
        e->flags = e->flags | 0x400;
        func_arm9_02063EE8(e);
        break;
    case 0x50:
        func_arm9_020640D8(e->slot);
        break;
    }
}

/* 0x02061C08 */
void func_arm9_02061C08(u32 idx, u32 mask)
{
    MapChar *p;
    u32 v;
    if (idx < 0x30) {
        p = &D_0217A310[idx];
        v = p->flags;
        if ((v & 1) != 0) {
            p->flags = v & ~mask;
        }
    }
}

/* 0x02061C38 */
void func_arm9_02061C38(u32 idx, u32 mask)
{
    MapChar *p;
    u32 v;
    if (idx < 0x30) {
        p = &D_02176A10[idx];
        v = p->flags;
        if ((v & 1) != 0) {
            p->flags = v & ~mask;
        }
    }
}

/* 0x02061C68 */
void func_arm9_02061C68(void) {
    s32 i = 0;
    do {
        func_arm9_02061CA8(i);
        i = i + 1;
    } while (i < 0x30);
}

/* 0x02061C88 */
void func_arm9_02061C88(void) {
    s32 i = 0;
    do {
        func_arm9_02061D5C(i);
        i = i + 1;
    } while (i < 0x30);
}

/* 0x02061CA8 */
void func_arm9_02061CA8(u32 idx)
{
    MapChar *e;

    if (idx >= 0x30) {
        return;
    }
    e = &D_0217A310[idx];
    if ((e->flags & 1) == 0) {
        return;
    }
    func_arm9_020626D0(e);
    func_arm9_0206622C(idx);
    sub_0207d67c(e->effects);
    func_arm9_02062174(e->kind);
    func_arm9_02066FA4(e->charNo - D_02170F4A);
    if (e->kind2 != 0xffff) {
        func_arm9_02062174(e->kind2);
        func_arm9_02066FA4(e->charNo2 - D_02170F4A);
    }
    sub_02007528(e, 0, 0x130);
}

/* 0x02061D5C */
void func_arm9_02061D5C(u32 idx)
{
    MapChar *e;

    if (idx >= 0x30) {
        return;
    }
    e = &D_02176A10[idx];
    if ((e->flags & 1) == 0) {
        return;
    }
    func_arm9_02062748(e);
    func_arm9_020662A4(idx);
    sub_0207d67c(e->effects);
    func_arm9_02062174(e->kind);
    func_arm9_02066FF4(e->charNo - D_02170F46);
    if (e->kind2 != 0xffff) {
        func_arm9_02062174(e->kind2);
        func_arm9_02066FF4(e->charNo2 - D_02170F46);
    }
    sub_02007528(e, 0, 0x130);
}

/* 0x02061E10 */
s16 func_arm9_02061E10(s32 a, s32 v)
{
    u32 i = D_020FEDD8[a].id;
    s32 w;
    s16 r;
    s16 c;
    if (D_02172FD8[i] == 0) {
        D_0217DF8C[i] = v;
        sub_0208031c(&D_02172FD8[i], D_02125100, i);
    }
    w = (D_02172FD8[i]->frameSize << 17) >> 16;
    c = (w % 128 != 0);
    r = func_arm9_02066F6C(w / 128 + c);
    r += D_02170F4A;
    D_0217E308[i] = D_0217E308[i] + 1;
    return r;
}

/* 0x02061ED0 */
s16 func_arm9_02061ED0(s32 a, s32 v)
{
    u32 i = D_020FEDD8[a].id;
    s32 w;
    s16 r;
    s16 c;
    if (D_02172FD8[i] == 0) {
        D_0217DF8C[i] = v;
        sub_0208031c(&D_02172FD8[i], D_02125114, i);
    }
    w = (D_02172FD8[i]->frameSize << 17) >> 16;
    c = (w % 128 != 0);
    r = func_arm9_02066FBC(w / 128 + c);
    r += D_02170F46;
    D_0217E308[i] = D_0217E308[i] + 1;
    return r;
}

/* 0x02061F90 */
void func_arm9_02061F90(u16 a)
{
    u32 i = D_020FEDDA[a].id;
    if (D_021721F0[i] == 0 && D_0217DC10[i] == 0) {
        sub_0208031c(&D_021721F0[i], D_02125128, i);
    }
    D_0217DC10[i] = D_0217DC10[i] + 1;
}

/* 0x02061FF0 */
void func_arm9_02061FF0(u16 a, s32 b)
{
    s32 idx = D_020FEDDC[a].id;
    if (D_02174DC0[idx].p == 0 && D_0217E684[idx] == 0) {
        D_02174DC0[idx].v = sub_0208031c(&D_02174DC0[idx].p, D_0212513C, idx);
    }
    sub_0204cba0((u16)(b * 16 + 0xa00), 0x10, D_02174DC0[idx].p);
    D_0217E684[idx]++;
}

/* 0x0206208C */
void func_arm9_0206208C(u16 a, s32 b)
{
    s32 idx = D_020FEDDC[a].id;
    if (D_02174DC0[idx].p == 0 && D_0217E684[idx] == 0) {
        D_02174DC0[idx].v = sub_0208031c(&D_02174DC0[idx].p, D_02125150, idx);
    }
    sub_0204cbb4((u16)(b * 16 + 0xa00), 0x10, D_02174DC0[idx].p);
    D_0217E684[idx]++;
}

/* 0x02062128 */
void func_arm9_02062128(u16 a)
{
    u16 idx = D_020FEDDE[a].id;

    if (idx == 0xffff) {
        return;
    }
    if (D_02171408[idx] != 0) {
        return;
    }
    sub_0208031c(&D_02171408[idx], D_02125164, idx);
}


/* 0x02062174 */
void func_arm9_02062174(s32 i)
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

/* 0x02062338 */
MapChar *func_arm9_02062338(u32 idx)
{
    if (idx >= 0x30) {
        return 0;
    }
    if ((D_0217A310[idx].flags & 1) != 0) {
        return &D_0217A310[idx];
    }
    return 0;
}

/* 0x02062370 */
MapChar *func_arm9_02062370(u32 idx)
{
    if (idx >= 0x30) {
        return 0;
    }
    if ((D_02176A10[idx].flags & 1) != 0) {
        return &D_02176A10[idx];
    }
    return 0;
}

/* 0x020623A8 */
MapChar *func_arm9_020623A8(u32 mask)
{
    s32 i;
    MapChar *p = D_0217A310;

    for (i = 0; i < 0x30; i++) {
        if ((p->flags & 1) && mask == (mask & p->flags)) {
            return &D_0217A310[i];
        }
        p++;
    }
    return 0;
}

/* 0x020623F4 */
MapChar *func_arm9_020623F4(u32 mask)
{
    s32 i;
    MapChar *p = D_02176A10;

    for (i = 0; i < 0x30; i++) {
        if ((p->flags & 1) && mask == (mask & p->flags)) {
            return &D_02176A10[i];
        }
        p++;
    }
    return 0;
}

/* 0x02062440 */
/* The frame of animation idx at the time *rem. An animation ends with cell and time 0xffff, the file with 0xfffe. */
MapAnimFrame *func_arm9_02062440(MapAnimFile *file, u16 idx, s16 *rem)
{
    u32 sum = 0;
    u32 i = 0;
    MapAnimFrame *e = file->frames;
    u32 a;
    u32 k;
    MapAnimFrame *p;
    MapAnimFrame *q;

    for (;;) {
        a = e->cell;
        if (a == 0xfffe && e->time == 0xfffe) {
            return file->frames;
        }
        if (idx == i) {
            if (a == 0xffff && e->time == 0xffff) {
                return file->frames;
            }
            break;
        }
        if (a == 0xffff && e->time == 0xffff) {
            i = (u16)(i + 1);
        }
        e++;
    }
    k = 0;
    do {
        p = e + k;
        sum = (u16)(sum + p->time);
        if (*rem < (s32)sum) {
            return p;
        }
        k = (u16)(k + 1);
        q = e + k;
    } while (!(q->x == -1 && q->y == -1 && q->cell == 0xffff && q->time == 0xffff));
    *rem = 0;
    return e;
}

/* 0x02062540 */
void func_arm9_02062540(MapChar *o)
{
    s32 a[4];
    s32 b[4];
    u32 f;

    f = 1;
    if (o->lastX.w == 0 && o->lastY.w == 0) {
        f = 0;
    }
    o->lastX.w = o->x.w;
    o->lastY.w = o->y.w;
    o->x.w = o->x.w + o->velX;
    o->y.w = o->y.w + o->velY;
    if (f != 0) {
        if (o->x.w == o->lastX.w && o->y.w == o->lastY.w) {
            return;
        }
    }
    if ((o->flags & 0x100) == 0) {
        return;
    }
    a[0] = o->areaX;
    a[1] = o->areaY - o->halfH;
    a[2] = o->halfW;
    a[3] = o->halfH;
    if ((o->flags & 0x20000) == 0 || o->unk28 != 0) {
        if ((o->flags & 0x400) == 0) {
            func_ov00_022059D4(a);
        }
        o->unk28 = 0;
    }
    b[0] = o->lastX.h.hi;
    b[1] = o->lastY.h.hi - o->halfH;
    a[0] = o->x.h.hi;
    a[1] = o->y.h.hi - o->halfH;
    a[2] = o->halfW;
    a[3] = o->halfH;
    if ((o->flags & 0x20000) != 0) {
        return;
    }
    func_ov00_02204D20(a, b, o);
    if ((o->flags & 0x400) == 0) {
        func_ov00_0220583C(a);
    }
    o->x.h.hi = a[0];
    o->y.h.hi = a[1] + o->halfH;
    o->areaX = a[0];
    o->areaY = a[1] + o->halfH;
}

/* 0x020626D0 */
void func_arm9_020626D0(MapChar *o)
{
    s32 a[4];
    u32 f;

    a[0] = o->lastX.h.hi;
    a[1] = o->lastY.h.hi - o->halfH;
    a[2] = o->halfW;
    a[3] = o->halfH;
    f = o->flags;
    if ((f & 0x100) == 0) return;
    if ((f & 0xf0) == 0x50) {
        func_ov00_022061BC(o->slot);
        return;
    }
    if ((f & 0x400) == 0) {
        func_ov00_022059D4(a);
    }
}

/* 0x02062748 */
void func_arm9_02062748(MapChar *o)
{
    s32 a[4];
    u32 f;

    a[0] = o->x.h.hi;
    a[1] = o->y.h.hi - o->halfH;
    a[2] = o->halfW;
    a[3] = o->halfH;
    f = o->flags;
    if ((f & 0x100) == 0) return;
    if ((f & 0xf0) == 0x50) {
        func_ov00_02206448(o->slot);
        return;
    }
    if ((f & 0x400) == 0) {
        func_ov00_02205AA0(a);
    }
}

/* 0x020627C0 */
void func_arm9_020627C0(MapChar *o)
{
    s32 a[4];
    s32 b[4];
    u32 f;

    f = 1;
    if (o->lastX.w == 0 && o->lastY.w == 0) {
        f = 0;
    }
    o->lastX.w = o->x.w;
    o->lastY.w = o->y.w;
    o->x.w = o->x.w + o->velX;
    o->y.w = o->y.w + o->velY;
    if (f != 0) {
        if (o->x.w == o->lastX.w && o->y.w == o->lastY.w) {
            return;
        }
    }
    if ((o->flags & 0x100) == 0) {
        return;
    }
    a[0] = o->areaX;
    a[1] = o->areaY - o->halfH;
    a[2] = o->halfW;
    a[3] = o->halfH;
    if ((o->flags & 0x20000) == 0 || o->unk28 != 0) {
        if ((o->flags & 0x400) == 0) {
            func_ov00_02205AA0(a);
        }
        o->unk28 = 0;
    }
    b[0] = o->lastX.h.hi;
    b[1] = o->lastY.h.hi - o->halfH;
    a[0] = o->x.h.hi;
    a[1] = o->y.h.hi - o->halfH;
    a[2] = o->halfW;
    a[3] = o->halfH;
    if ((o->flags & 0x20000) != 0) {
        return;
    }
    func_ov00_02204DBC(a, b, o);
    if ((o->flags & 0x400) == 0) {
        func_ov00_0220590C(a);
    }
    o->x.h.hi = a[0];
    o->y.h.hi = a[1] + o->halfH;
    o->areaX = a[0];
    o->areaY = a[1] + o->halfH;
}

/* 0x02062950 */
s32 func_arm9_02062950(MapChar *o)
{
    s32 s = o->speed;

    if ((sub_02080aac() & 0xf0) != 0) {
        if ((sub_02080aac() & 0x10) != 0) {
            o->velX = o->velX + (s << 16);
            if ((sub_02080aac() & 0x40) != 0) {
                o->velY = o->velY - (s << 15);
            } else if ((sub_02080aac() & 0x80) != 0) {
                o->velY = o->velY + (s << 15);
            }
            return 1;
        }
        if ((sub_02080aac() & 0x20) != 0) {
            o->velX = o->velX - (s << 16);
            if ((sub_02080aac() & 0x40) != 0) {
                o->velY = o->velY - (s << 15);
            } else if ((sub_02080aac() & 0x80) != 0) {
                o->velY = o->velY + (s << 15);
            }
            return 1;
        }
        if ((sub_02080aac() & 0x40) != 0) {
            o->velY = o->velY - (s << 16);
        }
        if ((sub_02080aac() & 0x80) != 0) {
            o->velY = o->velY + (s << 16);
        }
        return 1;
    }
    return 0;
}

/* 0x02062A40 */
void func_arm9_02062A40(MapChar *p) {
    if ((p->flags & 0xF0) != 0x10) {
        return;
    }
    p->speed = 2;
    func_arm9_02062950(p);
}

/* 0x02062A64 */
void func_arm9_02062A64(MapChar *o, u8 kk)
{
    u32 k;
    if ((o->flags & 1) == 0) {
        return;
    }
    k = kk & 0xff;
    o->sides = kk;
    if (k & 4) {
        if (k & 8) {
            o->dir = 11;
        } else if (k & 2) {
            o->dir = 14;
        } else {
            o->dir = 15;
        }
    } else if (k & 1) {
        if (k & 8) {
            o->dir = 9;
        } else if (k & 2) {
            o->dir = 12;
        } else {
            o->dir = 8;
        }
    } else {
        if (k & 8) {
            o->dir = 10;
        } else if (k & 2) {
            o->dir = 13;
        }
    }
    if (o->velX != 0 && o->velY != 0) {
        return;
    }
    if (o->dir >= 8) {
        o->dir = o->dir - 8;
    }
}

/* 0x02062B1C */
void func_arm9_02062B1C(MapChar *o)
{
    if (o->velX == 0 && o->velY == 0) return;
    o->sides = 0;
    if (o->velY > 0) {
        o->sides |= 4;
    } else if (o->velY < 0) {
        o->sides |= 1;
    }
    if (o->velX > 0) {
        o->sides |= 8;
    } else if (o->velX < 0) {
        o->sides |= 2;
    }
}

/* 0x02062B8C */
void func_arm9_02062B8C(MapChar *p, s32 v)
{
    if (p->flags & 1) {
        p->frame = v;
    }
}

/* 0x02062B9C */
void func_arm9_02062B9C(MapChar *p, s32 v)
{
    if (p->flags & 1) {
        p->dir = v;
        p->time = 0;
    }
}

/* 0x02062BB4 */
void func_arm9_02062BB4(MapChar *o)
{
    func_arm9_02062B1C(o);
    if (o->velX != 0 || o->velY != 0) {
        if (o->sides & 4) {
            if (o->sides & 8) {
                o->dir = 11;
            } else if (o->sides & 2) {
                o->dir = 14;
            } else {
                o->dir = 15;
            }
        } else if (o->sides & 1) {
            if (o->sides & 8) {
                o->dir = 9;
            } else if (o->sides & 2) {
                o->dir = 12;
            } else {
                o->dir = 8;
            }
        } else {
            if (o->sides & 8) {
                o->dir = 10;
            } else if (o->sides & 2) {
                o->dir = 13;
            }
        }
        return;
    }
    if (o->dir >= 8) {
        o->dir = o->dir - 8;
    }
}

/* 0x02062C6C */
/* Task: the characters of the main screen. */
void func_arm9_02062C6C(void)
{
    Transfer req = { 0 };
    GXOamAttr oam;
    int effect = GX_OAM_EFFECT_NONE;
    s32 i;
    s16 x;
    s16 y;
    void *buf;

    func_arm9_02063864();
    for (i = 0; i < 0x30; i++) {
        MapChar *a = D_0217101C[i];
        u32 kind;

        if (!(a->flags & 1)) {
            return;
        }
        kind = a->kind;
        a->image = D_02172FD8[D_020FEDD8[kind].id];
        a->anim = D_021721F0[D_020FEDD8[kind].unk2];
        a->cell = a->anim->frames;

        if ((a->flags & 0xf0) == 0x60 || ((a->flags & 0xf0) == 0x50 && !(a->flags & 0x80000))) {
            x = a->x.h.hi - D_0218A4A0.x.h.hi - a->cell->x;
            y = a->y.h.hi - D_0218A4A0.y.h.hi - a->cell->y;
            if (x < -0x40 || x > 0x100 || y < -0x40 || y > 0xc0) {
                continue;
            }
        }
        sub_0207d704(a->effects);
        if (!(a->flags & 0x10000)) {
            if (a->action != -1) {
                D_021191DC[a->action](a);
            }
        } else {
            func_arm9_020639B4(a);
        }
        if ((a->flags & 0x2000) || (a->flags & 0xf0) == 0x10) {
            func_ov00_022041A8(a);
        }
        func_arm9_02062540(a);
        if (!(a->flags & 0x8000)) {
            a->time++;
        }

        x = a->x.h.hi - D_0218A4A0.x.h.hi - a->cell->x;
        y = a->y.h.hi - D_0218A4A0.y.h.hi - a->cell->y;
        if (x < -0x40 || x > 0x100 || y < -0x40 || y > 0xc0) {
            continue;
        }
        if (a->frame != a->drawnFrame) {
            u32 dst = 0x6400000;    /* main OBJ VRAM */

            buf = sub_0204a05c(a->image->frameSize * 2);
            sub_0207e10c(a->image->pixels + a->image->frameSize * a->frame, buf, a->palette << 4, a->image->frameSize);
            req.src = buf;
            dst += a->charNo << 7;
            req.dst = dst;
            req.size = a->image->frameSize * 2;
            sub_02049f5c(&req);
        }
        if (a->flags & 0x1000) {
            continue;
        }
        switch (a->cell->flip) {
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
        G2_SetOBJAttr(&oam, x, y, a->priority, a->mode, FALSE, effect, a->shape, GX_OAM_COLORMODE_256, a->charNo,
                      a->palette >> 4, 0);
        sub_020752f8(&oam, a->order);
        a->drawnFrame = a->frame;

        if (a->flags & 0x40000) {
            continue;
        }
        if (a->kind2 == 0xffff) {
            continue;
        }
        a->time2++;
        a->x2 = a->x.h.hi;
        a->y2 = a->y.h.hi;
        x = a->x2 - D_0218A4A0.x.h.hi - a->cell2->x;
        y = a->y2 - D_0218A4A0.y.h.hi - a->cell2->y;
        if (x < -0x40 || x > 0x100 || y < -0x40 || y > 0xc0) {
            continue;
        }
        if (a->frame2 != a->drawnFrame2) {
            u32 dst = 0x6400000;    /* main OBJ VRAM */

            buf = sub_0204a05c(a->image2->frameSize * 2);
            sub_0207e10c(a->image2->pixels + a->image2->frameSize * a->frame2, buf, a->palette2 << 4, a->image2->frameSize);
            req.src = buf;
            dst += a->charNo2 << 7;
            req.dst = dst;
            req.size = a->image2->frameSize * 2;
            sub_02049f5c(&req);
        }
        switch (a->cell2->flip) {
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
        G2_SetOBJAttr(&oam, x, y, a->priority2, a->mode, FALSE, effect, a->shape2, GX_OAM_COLORMODE_256, a->charNo2,
                      a->palette2 >> 4, 0);
        sub_020752f8(&oam, a->order2);
        a->drawnFrame2 = a->frame2;
    }
}

/* 0x02063268 */
/* Task: the characters of the sub screen. */
void func_arm9_02063268(void)
{
    Transfer req = { 0 };
    GXOamAttr oam;
    int effect = GX_OAM_EFFECT_NONE;
    s32 i;
    s16 x;
    s16 y;
    void *buf;

    func_arm9_02063908();
    for (i = 0; i < 0x30; i++) {
        MapChar *a = D_02170F5C[i];
        u32 kind;

        if (!(a->flags & 1)) {
            return;
        }
        kind = a->kind;
        a->image = D_02172FD8[D_020FEDD8[kind].id];
        a->anim = D_021721F0[D_020FEDD8[kind].unk2];
        a->cell = a->anim->frames;

        if ((a->flags & 0xf0) == 0x60 || ((a->flags & 0xf0) == 0x50 && !(a->flags & 0x80000))) {
            x = a->x.h.hi - D_0218A504.x.h.hi - a->cell->x;
            y = a->y.h.hi - D_0218A504.y.h.hi - a->cell->y;
            if (x < -0x40 || x > 0x100 || y < -0x40 || y > 0xc0) {
                continue;
            }
        }
        sub_0207d704(a->effects);
        if (!(a->flags & 0x10000)) {
            if (a->action != -1) {
                D_021191DC[a->action](a);
            }
        } else {
            func_arm9_020639B4(a);
        }
        if ((a->flags & 0x2000) || (a->flags & 0xf0) == 0x10) {
            func_ov00_022043FC(a);
        }
        func_arm9_020627C0(a);
        if (!(a->flags & 0x8000)) {
            a->time++;
        }

        x = a->x.h.hi - D_0218A504.x.h.hi - a->cell->x;
        y = a->y.h.hi - D_0218A504.y.h.hi - a->cell->y;
        if (x < -0x40 || x > 0x100 || y < -0x40 || y > 0xc0) {
            continue;
        }
        if (a->frame != a->drawnFrame) {
            u32 dst = 0x6600000;    /* sub OBJ VRAM */

            buf = sub_0204a05c(a->image->frameSize * 2);
            sub_0207e10c(a->image->pixels + a->image->frameSize * a->frame, buf, a->palette << 4, a->image->frameSize);
            req.src = buf;
            dst += a->charNo << 7;
            req.dst = dst;
            req.size = a->image->frameSize * 2;
            sub_02049f5c(&req);
        }
        if (a->flags & 0x1000) {
            continue;
        }
        switch (a->cell->flip) {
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
        G2_SetOBJAttr(&oam, x, y, a->priority, a->mode, FALSE, effect, a->shape, GX_OAM_COLORMODE_256, a->charNo,
                      a->palette >> 4, 0);
        sub_020754a4(&oam, a->order);
        a->drawnFrame = a->frame;

        if (a->flags & 0x40000) {
            continue;
        }
        if (a->kind2 == 0xffff) {
            continue;
        }
        a->time2++;
        a->x2 = a->x.h.hi;
        a->y2 = a->y.h.hi;
        x = a->x2 - D_0218A504.x.h.hi - a->cell2->x;
        y = a->y2 - D_0218A504.y.h.hi - a->cell2->y;
        if (x < -0x40 || x > 0x100 || y < -0x40 || y > 0xc0) {
            continue;
        }
        if (a->frame2 != a->drawnFrame2) {
            u32 dst = 0x6600000;    /* sub OBJ VRAM */

            buf = sub_0204a05c(a->image2->frameSize * 2);
            sub_0207e10c(a->image2->pixels + a->image2->frameSize * a->frame2, buf, a->palette2 << 4, a->image2->frameSize);
            req.src = buf;
            dst += a->charNo2 << 7;
            req.dst = dst;
            req.size = a->image2->frameSize * 2;
            sub_02049f5c(&req);
        }
        switch (a->cell2->flip) {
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
        G2_SetOBJAttr(&oam, x, y, a->priority2, a->mode, FALSE, effect, a->shape2, GX_OAM_COLORMODE_256, a->charNo2,
                      a->palette2 >> 4, 0);
        sub_020754a4(&oam, a->order2);
        a->drawnFrame2 = a->frame2;
    }
}

/* 0x02063864 */
/* Sorts the characters of the main screen by y, free slots to the end. */
void func_arm9_02063864(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < 0x2f; i++) {
        for (j = 0x2f; i < j; j--) {
            u32 swap = 0;
            MapChar *b = D_0217101C[j];
            MapChar *a = D_0217101C[j - 1];
            if ((a->flags & 1) == 0) {
                swap = 1;
            } else if ((b->flags & 1) != 0) {
                if (b->y.h.hi < a->y.h.hi) {
                    swap = 1;
                }
            }
            if (swap != 0) {
                D_0217101C[j] = a;
                D_0217101C[j - 1] = b;
            }
        }
    }
}

/* 0x02063908 */
void func_arm9_02063908(void)
{
    s16 i;
    s16 j;
    MapChar *a;
    MapChar *t;
    s32 sw;

    for (i = 0; i < 0x2f; i++) {
        for (j = 0x2f; i < j; j--) {
            sw = 0;
            a = D_02170F5C[j - 1];
            if ((a->flags & 1) == 0) {
                sw = 1;
            } else if ((D_02170F5C[j]->flags & 1) != 0) {
                if (D_02170F5C[j]->y.h.hi < a->y.h.hi) {
                    sw = 1;
                }
            }
            if (sw != 0) {
                t = D_02170F5C[j];
                D_02170F5C[j] = a;
                D_02170F5C[j - 1] = t;
            }
        }
    }
}

/* 0x020639B4 */
void func_arm9_020639B4(MapChar *o)
{
    o->velX = 0;
    o->velY = 0;
    if ((o->flags & 0x4000) == 0) func_arm9_02062BB4(o);
    if ((o->flags & 0x8000) == 0) {
        o->cell = func_arm9_02062440(o->anim, o->dir, &o->time);
        o->frame = o->cell->cell;
    }
    o->halfW = o->cell->width >> 1;
    o->halfH = o->cell->height >> 1;
}

/* 0x02063A24 */
/* The player: all 80 steps of the trail start where it stands. */
void func_arm9_02063A24(MapChar *o)
{
    MapTrail *p;
    s32 i;
    s32 j;
    MapTrail *q;
    p = &D_021710DC;
    for (i = 0; i < 0x50; i++) {
        p->x[i] = o->x.w;
        p->y[i] = o->y.w;
        p->dir[i] = o->dir;
    }
    q = &D_021710DC;
    for (i = 0; i < 3; i++) {
        q->lag[i] = (i + 1) * 8;
    }
    D_021710DC.lagStep = 8;
    D_021710DC.steps = 0;
    o->action = 1;
    o->d.u.follow.owner = o;
    o->d.u.follow.trail = q;
}

/* 0x02063AC0 */
/* Action 1: the player. Moves it, writes the trail, looks for a character in front of it when A is pressed. */
void func_arm9_02063AC0(MapChar *unit)
{
    Split32 dx;
    Split32 dy;
    s32 vx;
    s32 vy;
    s32 i;
    s16 x;
    s16 y;
    s16 otherY;
    s16 otherX;
    s16 w;
    s16 h;
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
    u8 dir;
    MapChar *other;
    u8 side;

    unit->d.u.follow.trail = &D_021710DC;
    unit->velX = 0;
    unit->velY = 0;
    if (sub_0202eafc(0xc2c) == 0 && sub_0202eafc(0xbb9) == 0) {
        func_arm9_02062A40(unit);
    }
    if ((unit->flags & 0x4000) == 0) {
        func_arm9_02062BB4(unit);
    }
    if ((unit->flags & 0x8000) == 0) {
        unit->cell = func_arm9_02062440(unit->anim, unit->dir, &unit->time);
        unit->frame = unit->cell->cell;
    }
    unit->halfW = unit->cell->width >> 1;
    unit->halfH = unit->cell->height >> 1;

    if (unit->speed == 1) {
        if (unit->d.u.follow.trail->lagStep < 20) {
            unit->d.u.follow.trail->lagStep++;
        } else {
            unit->d.u.follow.trail->lagStep = 20;
        }
    } else if (unit->speed == 2) {
        if (unit->d.u.follow.trail->lagStep < 10) {
            unit->d.u.follow.trail->lagStep++;
        } else {
            unit->d.u.follow.trail->lagStep = 10;
        }
    }

    dx.w = unit->x.w - unit->d.u.follow.trail->x[0];
    if (dx.w < 0) {
        dx.w *= -1;
    }
    dy.w = unit->y.w - unit->d.u.follow.trail->y[0];
    if (dy.w < 0) {
        dy.w *= -1;
    }
    vx = unit->velX;
    if (vx < 0) {
        vx *= -1;
    }
    vy = unit->velY;
    if (vy < 0) {
        vy *= -1;
    }
    if ((dx.h.hi != 0 || dy.h.hi != 0) && (vx != 0 || vy != 0)) {
        unit->d.u.follow.trail->steps++;
        if (unit->d.u.follow.trail->lagStep > unit->d.u.follow.trail->lag[0]) {
            unit->d.u.follow.trail->lag[0]++;
        } else if (unit->d.u.follow.trail->lagStep < unit->d.u.follow.trail->lag[0]) {
            unit->d.u.follow.trail->lag[0]--;
        }
        if (unit->d.u.follow.trail->lagStep * 2 > unit->d.u.follow.trail->lag[1]) {
            unit->d.u.follow.trail->lag[1]++;
        } else if (unit->d.u.follow.trail->lagStep * 2 < unit->d.u.follow.trail->lag[1]) {
            unit->d.u.follow.trail->lag[1]--;
        }
        if (unit->d.u.follow.trail->lagStep * 3 > unit->d.u.follow.trail->lag[2]) {
            unit->d.u.follow.trail->lag[2]++;
        } else if (unit->d.u.follow.trail->lagStep * 3 < unit->d.u.follow.trail->lag[2]) {
            unit->d.u.follow.trail->lag[2]--;
        }
        for (i = 79; i > 0; i--) {
            unit->d.u.follow.trail->x[i] = unit->d.u.follow.trail->x[i - 1];
            unit->d.u.follow.trail->y[i] = unit->d.u.follow.trail->y[i - 1];
            unit->d.u.follow.trail->dir[i] = unit->d.u.follow.trail->dir[i - 1];
        }
        unit->d.u.follow.trail->x[0] = unit->x.w;
        unit->d.u.follow.trail->y[0] = unit->y.w;
        unit->d.u.follow.trail->dir[0] = unit->dir;
    }

    if (D_02217345 == 0) {
        return;
    }
    if ((sub_02080abc() & 1) == 0) {
        return;
    }
    if (sub_0202eafc(0xc2c) != 0) {
        return;
    }

    x = unit->x.h.hi;
    y = unit->y.h.hi;
    dir = 0;
    other = D_02176A10;
    for (i = 0; i < 48; i++, other++) {
        if ((other->flags & 1) != 0 && (other->flags & 0xf0) != 0x10 &&
            (other->flags & 0xf0) != 0x20 && (other->flags & 0xf0) != 0x30 &&
            (other->flags & 0xf0) != 0x40) {
            otherX = other->x.h.hi;
            otherY = other->y.h.hi;
            w = other->cell->width * 2 + 16;
            h = other->cell->height * 2 + 10;
            left = otherX - w / 2;
            top = otherY - h / 2;
            right = w + left;
            bottom = h + top;
            if (x >= left && x <= right && y >= top && y <= bottom) {
                side = 0;
                if (y > otherY) {
                    side |= 1;
                    dir |= 4;
                } else {
                    side |= 4;
                    dir |= 1;
                }
                if (x > otherX) {
                    side |= 2;
                    dir |= 8;
                } else {
                    side |= 8;
                    dir |= 2;
                }
                if ((unit->sides & side) == 0) {
                    return;
                }
                sub_0203e8ec(-0x7ff5, i + 100);
                D_02170F42 = i;
                if ((other->flags & 0xf0) == 0x50) {
                    return;
                }
                func_arm9_02062A64(other, dir);
                return;
            }
        }
    }
}

/* 0x02063EE8 */
void func_arm9_02063EE8(MapChar *p0)
{
    p0->action = 2;
    p0->d.u.follow.owner = p0;
    p0->d.u.follow.trail = &D_021710DC;
}

/* 0x02063F04 */
/* Action 2: follows the player. Flags 0x20, 0x30 and 0x40 = the first, second and third behind it; k is not set with any
   other flag (the ROM reads it all the same). */
void func_arm9_02063F04(MapChar *p)
{
    s32 k;

    p->d.u.follow.trail = &D_021710DC;
    if (sub_0202eafc(0xc2d) == 0) {
        u32 v = p->flags & 0xf0;
        if (v == 0x20) {
            k = p->d.u.follow.trail->lag[0] - 1;
        } else if (v == 0x30) {
            k = p->d.u.follow.trail->lag[1] - 1;
        } else if (v == 0x40) {
            k = p->d.u.follow.trail->lag[2] - 1;
        }
        p->velX = p->d.u.follow.trail->x[k] - p->x.w;
        p->velY = p->d.u.follow.trail->y[k] - p->y.w;
        p->dir = p->d.u.follow.trail->dir[k];
        if ((p->flags & 0x4000) == 0) {
            if (p->x.w == p->lastX.w && p->y.w == p->lastY.w) {
                p->dir = p->dir - 8;
            }
            if (p->dir < 0) {
                p->dir = p->dir + 8;
            }
        }
    }
    if ((p->flags & 0x8000) == 0) {
        p->cell = func_arm9_02062440(p->anim, p->dir, &p->time);
        p->frame = p->cell->cell;
    }
    p->halfW = p->cell->width >> 1;
    p->halfH = p->cell->height >> 1;
}

/* 0x02064050 */
void func_arm9_02064050(s32 a)
{
    MapChar *o = func_arm9_02062338(a);

    o->flags = (o->flags & ~0xf0) | 0x50;
    o->image = D_02172FD8[D_020FEDD8[o->kind].id];
    o->anim = D_021721F0[D_020FEDDA[o->kind].id];
    o->cell = o->anim->frames;
    func_ov00_02205B6C(a);
    o->action = 3;
    o->d.u.follow.owner = o;
}

/* 0x020640D8 */
void func_arm9_020640D8(s32 a)
{
    MapChar *o = func_arm9_02062370(a);

    o->flags = (o->flags & ~0xf0) | 0x50;
    o->image = D_02172FD8[D_020FEDD8[o->kind].id];
    o->anim = D_021721F0[D_020FEDDA[o->kind].id];
    o->cell = o->anim->frames;
    func_ov00_02205E94(a);
    o->action = 3;
    o->d.u.follow.owner = o;
}

/* 0x02064160 */
/* Action 3: stands still. */
void func_arm9_02064160(MapChar *o)
{
    if ((o->flags & 0x8000) == 0) {
        o->cell = func_arm9_02062440(o->anim, o->dir, &o->time);
        o->frame = o->cell->cell;
    }
    o->halfW = o->cell->width >> 1;
    o->halfH = o->cell->height >> 1;
}

/* 0x020641B4 */
void func_arm9_020641B4(s32 x, s32 w, s32 h)
{
    MapChar *o = func_arm9_02062338(x);
    MapWander *q;
    o->flags = (o->flags & ~0xf0) | 0x60;
    o->action = 4;
    q = &o->d.u.wander;
    q->owner = o;
    q->timer = 0;
    q->left = o->x.h.hi - (w >> 1);
    q->top = o->y.h.hi - (h >> 1);
    q->right = q->left + w;
    q->bottom = q->top + h;
    q->stopped = 0;
}

/* 0x02064224 */
void func_arm9_02064224(s32 x, s32 w, s32 h)
{
    MapChar *o = func_arm9_02062370(x);
    MapWander *q;
    o->flags = (o->flags & ~0xf0) | 0x60;
    o->action = 4;
    q = &o->d.u.wander;
    q->owner = o;
    q->timer = 0;
    q->left = o->x.h.hi - (w >> 1);
    q->top = o->y.h.hi - (h >> 1);
    q->right = q->left + w;
    q->bottom = q->top + h;
    q->stopped = 0;
}

/* 0x02064294 */
void func_arm9_02064294(s32 a)
{
    MapChar *p = func_arm9_02062338(a);
    if (p != 0) {
        p->d.u.wander.stopped = 1;
    }
}

/* 0x020642B0 */
void func_arm9_020642B0(s32 a)
{
    MapChar *p = func_arm9_02062370(a);
    if (p != 0) {
        p->d.u.wander.stopped = 1;
    }
}

/* 0x020642CC */
void func_arm9_020642CC(s32 a)
{
    MapChar *p = func_arm9_02062338(a);
    if (p != 0) {
        p->d.u.wander.stopped = 0;
    }
}

/* 0x020642E8 */
void func_arm9_020642E8(s32 a)
{
    MapChar *p = func_arm9_02062370(a);
    if (p != 0) {
        p->d.u.wander.stopped = 0;
    }
}

/* 0x02064304 */
void func_arm9_02064304(s32 a)
{
    MapChar *r = func_arm9_02062338(a);
    if (r != 0) {
        r->action = 0;
    }
}

/* 0x0206431C */
void func_arm9_0206431C(s32 a)
{
    MapChar *r = func_arm9_02062370(a);
    if (r != 0) {
        r->action = 0;
    }
}

/* 0x02064334 */
/* Action 4: wanders about inside its area; every 16 frames a new direction, one time in eight it walks. */
void func_arm9_02064334(MapChar *o)
{
    MapWander *q = &o->d.u.wander;
    s32 r;
    s32 k;
    s32 x;
    s32 y;
    MapAnimFrame *res;

    if (q->stopped != 0) {
        o->velX = 0;
        o->velY = 0;
    } else {
        q->timer = q->timer + 1;
        if (q->timer >= 0x10) {
            x = o->x.h.hi;
            y = o->y.h.hi;
            q->timer = 0;
            r = sub_02082090(0xffff);
            o->velX = 0;
            o->velY = 0;
            if (r % 8 == 0) {
                r = sub_02082090(0xffff);
                k = r % 3;
                if (k == 0 && x < q->right) {
                    o->velX = o->velX + 0x10000;
                    if (r < 0x5555 && y > q->top) {
                        o->velY = o->velY - 0x8000;
                    } else if (r < 0xaaaa && y < q->bottom) {
                        o->velY = o->velY + 0x8000;
                    }
                } else if (k == 1 && x > q->left) {
                    o->velX = o->velX - 0x10000;
                    if (r < 0x5555 && y > q->top) {
                        o->velY = o->velY - 0x8000;
                    } else if (r < 0xaaaa && y < q->bottom) {
                        o->velY = o->velY + 0x8000;
                    }
                } else {
                    if (r < 0x5555 && y > q->top) {
                        o->velY = o->velY - 0x10000;
                    } else if (r < 0xaaaa && y < q->bottom) {
                        o->velY = o->velY + 0x10000;
                    }
                }
            }
        }
        if ((o->flags & 0x4000) == 0) {
            func_arm9_02062BB4(o);
        }
    }
    if ((o->flags & 0x8000) == 0) {
        res = func_arm9_02062440(o->anim, o->dir, &o->time);
        o->cell = res;
        o->frame = res->cell;
    }
    o->halfW = o->cell->width >> 1;
    o->halfH = o->cell->height >> 1;
}

/* 0x02064548 */
/* Starts a walk to (c, d) with the speed f; -1 = there at once. */
void func_arm9_02064548(MapWalk *o, MapChar *a, u8 b20, s16 c, s16 d, s8 f)
{
    Split32 A;
    Split32 B;
    Split32 C;

    A.w = 0;
    B.w = 0;
    C.w = 0;
    o->owner = a;
    o->mode = b20;
    o->startX = a->x.h.hi;
    o->startY = a->y.h.hi;
    o->goalX = c;
    o->goalY = d;
    o->speed = f;
    if (o->mode == 1) {
        s16 y0;
        s16 y1;
        s16 x0;
        s16 x1;
        x1 = o->goalX;
        x0 = o->startX;
        y0 = o->startY;
        y1 = o->goalY;

        A.h.hi = x1 - x0;
        B.h.hi = y1 - y0;
        C.h.hi = (s16)sub_020287b0(((float)x1 - (float)x0) * ((float)x1 - (float)x0) +
                                 ((float)y1 - (float)y0) * ((float)y1 - (float)y0));
        if (C.h.hi == 0) {
            C.h.hi = 1;
        }
        o->stepX = A.w / C.h.hi;
        o->stepY = B.w / C.h.hi;
    }
    o->signX = 0;
    o->signY = 0;
    if (o->goalX < o->startX) {
        o->signX = -1;
    } else if (o->goalX > o->startX) {
        o->signX = 1;
    }
    if (o->goalY < o->startY) {
        o->signY = -1;
    } else if (o->goalY > o->startY) {
        o->signY = 1;
    }
    o->trail = &D_021710DC;
}

/* 0x0206470C */
/* The same with a fixed number of steps d. */
void func_arm9_0206470C(MapWalk *o, MapChar *s, u8 f, s16 w, s16 h, s8 d)
{
    s32 t0 = 0;
    s32 t1 = 0;

    o->owner = s;
    o->mode = f;
    o->startX = s->x.h.hi;
    o->startY = s->y.h.hi;
    o->goalX = w;
    o->goalY = h;
    o->speed = 1;
    if (o->mode == 1) {
        ((s16 *)&t0)[1] = o->goalX - o->startX;
        ((s16 *)&t1)[1] = o->goalY - o->startY;
        o->stepX = sub_02028d40(t0, d);
        o->stepY = sub_02028d40(t1, d);
    }
    o->signX = 0;
    o->signY = 0;
    if (o->goalX < o->startX) {
        o->signX = -1;
    } else if (o->goalX > o->startX) {
        o->signX = 1;
    }
    if (o->goalY < o->startY) {
        o->signY = -1;
    } else if (o->goalY > o->startY) {
        o->signY = 1;
    }
    o->trail = &D_021710DC;
}

/* 0x02064800 */
void func_arm9_02064800(s32 x, u8 a, s16 b, s16 c, s8 d)
{
    MapChar *p = func_arm9_02062338(x);
    if (p != 0 && p->action != 5) {
        p->d.u.walk.before = -1;
        if (p->action - 1U <= 1) p->d.u.walk.before = p->action;
        p->action = 5;
        func_arm9_02064548(&p->d.u.walk, p, a, b, c, d);
    }
}

/* 0x0206486C */
void func_arm9_0206486C(s32 x, u8 a, s16 b, s16 c, s8 d)
{
    MapChar *p = func_arm9_02062370(x);
    if (p != 0 && p->action != 5) {
        p->d.u.walk.before = -1;
        if (p->action - 1U <= 1) p->d.u.walk.before = p->action;
        p->action = 5;
        func_arm9_02064548(&p->d.u.walk, p, a, b, c, d);
    }
}

/* 0x020648D8 */
void func_arm9_020648D8(s32 idx, u8 a, s32 b, s32 c, s8 d)
{
    MapChar *o = func_arm9_02062338(idx);

    if (o == 0 || o->action == 5) {
        return;
    }
    o->d.u.walk.before = -1;
    if ((u32)(o->action - 1) <= 1) {
        o->d.u.walk.before = o->action;
    }
    o->action = 5;
    func_arm9_02064548(&o->d.u.walk, o, a, (s16)(o->x.h.hi + b), (s16)(o->y.h.hi + c), d);
}

/* 0x02064960 */
void func_arm9_02064960(s32 idx, u8 a, s32 b, s32 c, s8 d)
{
    MapChar *o = func_arm9_02062370(idx);

    if (o == 0 || o->action == 5) {
        return;
    }
    o->d.u.walk.before = -1;
    if ((u32)(o->action - 1) <= 1) {
        o->d.u.walk.before = o->action;
    }
    o->action = 5;
    func_arm9_02064548(&o->d.u.walk, o, a, (s16)(o->x.h.hi + b), (s16)(o->y.h.hi + c), d);
}

/* 0x020649E8 */
/* Moves the actor toward the goal; bit 0 = y reached, bit 1 = x reached. */
u8 func_arm9_020649E8(MapWalk *walk)
{
    u8 reached = 0;
    MapChar *actor = walk->owner;
    Split32 dx;
    Split32 dy;
    s32 velX;
    s32 velY;
    s32 i;

    actor->speed = walk->speed;
    switch (walk->mode) {
    case 0:
        actor->velX = 0;
        actor->velY = 0;
        if (walk->goalY < actor->y.h.hi) {
            if (walk->goalX < actor->x.h.hi) {
                actor->velX -= walk->speed << 16;
                actor->velY -= walk->speed << 15;
            } else if (walk->goalX > actor->x.h.hi) {
                actor->velX += walk->speed << 16;
                actor->velY -= walk->speed << 15;
            } else {
                actor->velX = 0;
                actor->velY -= walk->speed << 16;
            }
        } else if (walk->goalY > actor->y.h.hi) {
            if (walk->goalX < actor->x.h.hi) {
                actor->velX -= walk->speed << 16;
                actor->velY += walk->speed << 15;
            } else if (walk->goalX > actor->x.h.hi) {
                actor->velX += actor->speed << 16;
                actor->velY += walk->speed << 15;
            } else {
                actor->velX = 0;
                actor->velY += walk->speed << 16;
            }
        } else {
            if (walk->goalX < actor->x.h.hi) {
                actor->velX -= walk->speed << 16;
                actor->velY = 0;
            } else if (walk->goalX > actor->x.h.hi) {
                actor->velX += walk->speed << 16;
                actor->velY = 0;
            } else {
                actor->velX = 0;
                actor->velY = 0;
            }
        }
        break;
    case 1:
        actor->velX = walk->stepX * walk->speed;
        actor->velY = walk->stepY * walk->speed;
        break;
    }

    if (walk->speed == -1) {
        actor->x.h.hi = walk->goalX;
        actor->y.h.hi = walk->goalY;
    }

    if (walk->signY == -1) {
        if (walk->signX == -1) {
            if (actor->y.h.hi <= walk->goalY) {
                actor->y.h.hi = walk->goalY;
                reached |= 1;
            }
            if (actor->x.h.hi <= walk->goalX) {
                actor->x.h.hi = walk->goalX;
                reached |= 2;
            }
        } else if (walk->signX == 1) {
            if (actor->y.h.hi <= walk->goalY) {
                actor->y.h.hi = walk->goalY;
                reached |= 1;
            }
            if (actor->x.h.hi >= walk->goalX) {
                actor->x.h.hi = walk->goalX;
                reached |= 2;
            }
        } else if (actor->y.h.hi <= walk->goalY) {
            actor->y.h.hi = walk->goalY;
            actor->x.h.hi = walk->goalX;
            reached |= 3;
        }
    } else if (walk->signY == 1) {
        if (walk->signX == -1) {
            if (actor->y.h.hi >= walk->goalY) {
                actor->y.h.hi = walk->goalY;
                reached |= 1;
            }
            if (actor->x.h.hi <= walk->goalX) {
                actor->x.h.hi = walk->goalX;
                reached |= 2;
            }
        } else if (walk->signX == 1) {
            if (actor->y.h.hi >= walk->goalY) {
                actor->y.h.hi = walk->goalY;
                reached |= 1;
            }
            if (actor->x.h.hi >= walk->goalX) {
                actor->x.h.hi = walk->goalX;
                reached |= 2;
            }
        } else if (actor->y.h.hi >= walk->goalY) {
            actor->y.h.hi = walk->goalY;
            actor->x.h.hi = walk->goalX;
            reached |= 3;
        }
    } else {
        if (walk->signX == -1) {
            if (actor->x.h.hi <= walk->goalX) {
                actor->y.h.hi = walk->goalY;
                actor->x.h.hi = walk->goalX;
                reached |= 3;
            }
        } else if (walk->signX == 1) {
            if (actor->x.h.hi >= walk->goalX) {
                actor->y.h.hi = walk->goalY;
                actor->x.h.hi = walk->goalX;
                reached |= 3;
            }
        } else {
            actor->y.h.hi = walk->goalY;
            actor->x.h.hi = walk->goalX;
            reached |= 3;
        }
    }

    if (reached == 3) {
        actor->velX = 0;
        actor->velY = 0;
    }

    if ((actor->flags & 0xf0) != 0x10) {
        return reached;
    }
    if (actor->speed == 1) {
        if (walk->trail->lagStep < 20) {
            walk->trail->lagStep++;
        } else {
            walk->trail->lagStep = 20;
        }
    } else if (actor->speed == 2) {
        if (walk->trail->lagStep < 10) {
            walk->trail->lagStep++;
        } else {
            walk->trail->lagStep = 10;
        }
    }

    dx.w = actor->x.w - walk->trail->x[0];
    if (dx.w < 0) {
        dx.w *= -1;
    }
    dy.w = actor->y.w - walk->trail->y[0];
    if (dy.w < 0) {
        dy.w *= -1;
    }
    velX = actor->velX;
    if (velX < 0) {
        velX *= -1;
    }
    velY = actor->velY;
    if (velY < 0) {
        velY *= -1;
    }

    if ((dx.h.hi != 0 || dy.h.hi != 0) && (velX != 0 || velY != 0)) {
        walk->trail->steps++;
        if (walk->trail->lagStep > walk->trail->lag[0]) {
            walk->trail->lag[0]++;
        } else if (walk->trail->lagStep < walk->trail->lag[0]) {
            walk->trail->lag[0]--;
        }
        if (walk->trail->lag[1] < walk->trail->lagStep * 2) {
            walk->trail->lag[1]++;
        } else if (walk->trail->lagStep * 2 < walk->trail->lag[1]) {
            walk->trail->lag[1]--;
        }
        if (walk->trail->lagStep * 3 > walk->trail->lag[2]) {
            walk->trail->lag[2]++;
        } else if (walk->trail->lagStep * 3 < walk->trail->lag[2]) {
            walk->trail->lag[2]--;
        }
        for (i = 79; i > 0; i--) {
            walk->trail->x[i] = walk->trail->x[i - 1];
            walk->trail->y[i] = walk->trail->y[i - 1];
            walk->trail->dir[i] = walk->trail->dir[i - 1];
        }
        walk->trail->x[0] = actor->x.w;
        walk->trail->y[0] = actor->y.w;
        walk->trail->dir[0] = actor->dir;
    }

    return reached;
}

/* 0x02064F90 */
/* Action 5: walks to a place, then goes on with what it did before. */
void func_arm9_02064F90(MapChar *o)
{
    s32 r = func_arm9_020649E8(&o->d.u.walk);
    if (!(o->flags & 0x4000)) {
        func_arm9_02062BB4(o);
    }
    if (!(o->flags & 0x8000)) {
        MapAnimFrame *e = func_arm9_02062440(o->anim, o->dir, &o->time);
        o->cell = e;
        o->frame = e->cell;
    }
    o->halfW = o->cell->width >> 1;
    o->halfH = o->cell->height >> 1;
    if (r == 3) {
        o->action = 0;
        func_arm9_02065074(o);
    }
}

/* 0x0206501C */
u8 func_arm9_0206501C(s32 a) {
    MapChar *p = func_arm9_02062338(a);
    if (p == 0) {
        return 1;
    }
    return p->action != 5;
}

/* 0x02065048 */
u8 func_arm9_02065048(s32 a) {
    MapChar *p = func_arm9_02062370(a);
    if (p == 0) {
        return 1;
    }
    return p->action != 5;
}

/* 0x02065074 */
void func_arm9_02065074(MapChar *p)
{
    if (p->d.u.walk.before == 1) {
        func_arm9_02063A24(p);
    }
    if (p->d.u.walk.before != 2) {
        return;
    }
    func_arm9_02063EE8(p);
}

/* 0x020650A4 */
void func_arm9_020650A4(s32 a) {
    MapChar *p = func_arm9_02062370(a);
    if (p == 0) {
        return;
    }
    if (p->action != 5) {
        return;
    }
    p->action = 0;
    func_arm9_02065074(p);
}

/* 0x020650D0 */
/* Starts list c for character a; b = how often, -1 = for ever. Main screen. */
void func_arm9_020650D0(u16 a, s16 b, u8 c)
{
    MapChar *p = func_arm9_02062338(a);
    if (p == 0 || p->action == 6) return;
    p->d.u.script.owner = p;
    {
        MapScript *q = &p->d.u.script;
        q->loops = b;
        q->loop = 0;
        q->pc = 0;
        q->end = 0;
        q->row = c;
        q->wait = 0;
    }
    p->action = 6;
    D_02170F44 = a;
}

/* 0x02065130 */
void func_arm9_02065130(u16 a, s16 b, u8 c)
{
    MapChar *p = func_arm9_02062370(a);
    if (p == 0 || p->action == 6) return;
    p->d.u.script.owner = p;
    {
        MapScript *q = &p->d.u.script;
        q->loops = b;
        q->loop = 0;
        q->pc = 0;
        q->end = 0;
        q->row = c;
        q->wait = 0;
    }
    p->action = 6;
    D_02170F3E = a;
}

/* 0x02065190 */
/* Action 6: runs a list of commands. */
void func_arm9_02065190(MapChar *p)
{
    MapScript *s;
    s32 pc;
    s16 *tab;

    s = &p->d.u.script;
    tab = D_02173DC0[s->row];
    pc = s->pc;
    switch (tab[pc]) {
    case 0:
        func_arm9_02064548(&s->walk, p, tab[pc + 1], tab[pc + 2], tab[pc + 3], tab[pc + 4]);
        s->pc = s->pc + 5;
        break;
    case 11:
        func_arm9_0206470C(&s->walk, p, tab[pc + 1], tab[pc + 2], tab[pc + 3], tab[pc + 4]);
        s->pc = s->pc + 5;
        break;
    case 1:
        func_arm9_02064548(&s->walk, p, tab[pc + 1], tab[pc + 2], tab[pc + 3], tab[pc + 4]);
        s->pc = s->pc + 5;
        break;
    case 2:
        if (func_arm9_020649E8(&s->walk) == 3) {
            s->pc = s->pc + 1;
        }
        break;
    case 3:
        s->wait = s->wait + 1;
        if (s->wait >= tab[s->pc + 1]) {
            s->wait = 0;
            s->pc = s->pc + 2;
        }
        break;
    case 4:
        func_arm9_02062A64(p, tab[pc + 1]);
        s->pc = s->pc + 2;
        break;
    case 5:
        if (p->flags & 1) {
            p->flags = p->flags & ~0x4000;
        }
        s->pc = s->pc + 1;
        break;
    case 6:
        if (p->flags & 1) {
            p->flags = p->flags | 0x4000;
        }
        s->pc = s->pc + 1;
        break;
    case 7:
        func_arm9_02062B9C(p, tab[pc + 1]);
        s->pc = s->pc + 2;
        break;
    case 8:
        if (p->flags & 1) {
            p->flags = p->flags & ~0x8000;
        }
        s->pc = s->pc + 1;
        break;
    case 9:
        if (p->flags & 1) {
            p->flags = p->flags | 0x8000;
        }
        s->pc = s->pc + 1;
        break;
    case 10:
        func_arm9_02062B8C(p, tab[pc + 1]);
        s->pc = s->pc + 2;
        break;
    case -1:
        s->loop = s->loop + 1;
        if (s->loops != -1) {
            if (s->loops >= s->loop) {
                p->action = 0;
                return;
            }
        } else {
            s->pc = 0;
            s->loop = 0;
        }
        break;
    }
    if ((p->flags & 0x4000) == 0) {
        func_arm9_02062BB4(p);
    }
    if ((p->flags & 0x8000) == 0) {
        p->cell = func_arm9_02062440(p->anim, p->dir, &p->time);
        p->frame = p->cell->cell;
    }
    p->halfW = p->cell->width >> 1;
    p->halfH = p->cell->height >> 1;
}

/* 0x0206550C */
u8 func_arm9_0206550C(s32 a) {
    MapChar *p = func_arm9_02062338(a);
    if (p == 0) {
        return 1;
    }
    return p->action != 6;
}

/* 0x02065538 */
u8 func_arm9_02065538(s32 a) {
    MapChar *p = func_arm9_02062370(a);
    if (p == 0) {
        return 1;
    }
    return p->action != 6;
}

/* 0x02065564 */
/* The functions down to 02066060 write the commands of the list that 020650D0 or 02065130 has started; this one ends it. */
void func_arm9_02065564(void)
{
    MapChar *p = func_arm9_02062338(D_02170F44);
    MapScript *q;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    D_02173DC0[q->row][q->end] = -1;
    q->end = q->end + 1;
    D_02170F44 = 0xffff;
}

/* 0x020655C0 */
void func_arm9_020655C0(void)
{
    MapChar *p = func_arm9_02062370(D_02170F3E);
    MapScript *q;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    D_02173DC0[q->row][q->end] = -1;
    q->end = q->end + 1;
    D_02170F3E = 0xffff;
}

/* 0x0206561C */
void func_arm9_0206561C(u8 a, s16 b, s16 c, s8 d)
{
    MapChar *p = func_arm9_02062338(D_02170F44);
    MapScript *q;
    s16 *t;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    t = D_02173DC0[q->row];
    t[q->end] = 0;
    t[q->end + 1] = a;
    t[q->end + 2] = b;
    t[q->end + 3] = c;
    t[q->end + 4] = d;
    t[q->end + 5] = 2;
    q->end = q->end + 6;
}

/* 0x020656D0 */
void func_arm9_020656D0(u8 a, s16 b, s16 c, s8 d)
{
    MapChar *p = func_arm9_02062370(D_02170F3E);
    MapScript *q;
    s16 *t;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    t = D_02173DC0[q->row];
    t[q->end] = 0;
    t[q->end + 1] = a;
    t[q->end + 2] = b;
    t[q->end + 3] = c;
    t[q->end + 4] = d;
    t[q->end + 5] = 2;
    q->end = q->end + 6;
}

/* 0x02065784 */
void func_arm9_02065784(u8 a, s16 b, s16 c, s8 d)
{
    MapChar *p;
    MapScript *q;
    s16 *t;
    if (d < 1) {
        d = 1;
    }
    p = func_arm9_02062338(D_02170F44);
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    t = D_02173DC0[q->row];
    t[q->end] = 0xb;
    t[q->end + 1] = a;
    t[q->end + 2] = b;
    t[q->end + 3] = c;
    t[q->end + 4] = d;
    t[q->end + 5] = 2;
    q->end = q->end + 6;
}

/* 0x02065840 */
/* The ROM takes the slot number of the main screen here, with the characters of the sub screen. */
void func_arm9_02065840(u8 a, s16 b, s16 c, s8 d)
{
    MapChar *p;
    MapScript *q;
    s16 *t;
    if (d < 1) {
        d = 1;
    }
    p = func_arm9_02062370(D_02170F44);
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    t = D_02173DC0[q->row];
    t[q->end] = 0xb;
    t[q->end + 1] = a;
    t[q->end + 2] = b;
    t[q->end + 3] = c;
    t[q->end + 4] = d;
    t[q->end + 5] = 2;
    q->end = q->end + 6;
}

/* 0x020658FC */
void func_arm9_020658FC(u8 a, s16 b, s16 c, s8 d)
{
    MapChar *p = func_arm9_02062338(D_02170F44);
    MapScript *q;
    s16 *t;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    t = D_02173DC0[q->row];
    t[q->end] = 1;
    t[q->end + 1] = a;
    t[q->end + 2] = p->x.h.hi + b;
    t[q->end + 3] = p->y.h.hi + c;
    t[q->end + 4] = d;
    t[q->end + 5] = 2;
    q->end = q->end + 6;
}

/* 0x020659C0 */
void func_arm9_020659C0(u8 a, s16 b, s16 c, s8 d)
{
    MapChar *p = func_arm9_02062370(D_02170F3E);
    MapScript *q;
    s16 *t;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    t = D_02173DC0[q->row];
    t[q->end] = 1;
    t[q->end + 1] = a;
    t[q->end + 2] = p->x.h.hi + b;
    t[q->end + 3] = p->y.h.hi + c;
    t[q->end + 4] = d;
    t[q->end + 5] = 2;
    q->end = q->end + 6;
}

/* 0x02065A84 */
void func_arm9_02065A84(void)
{
    MapChar *p = func_arm9_02062338(D_02170F44);
    MapScript *q;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    D_02173DC0[q->row][q->end] = 2;
    q->end = q->end + 1;
}

/* 0x02065AD4 */
void func_arm9_02065AD4(void)
{
    MapChar *p = func_arm9_02062370(D_02170F3E);
    MapScript *q;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    D_02173DC0[q->row][q->end] = 2;
    q->end = q->end + 1;
}

/* 0x02065B24 */
void func_arm9_02065B24(s16 v)
{
    MapChar *p = func_arm9_02062338(D_02170F44);
    MapScript *q;
    s16 *t;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    t = D_02173DC0[q->row];
    t[q->end] = 3;
    t[q->end + 1] = v;
    q->end = q->end + 2;
}

/* 0x02065B88 */
void func_arm9_02065B88(s16 v)
{
    MapChar *p = func_arm9_02062370(D_02170F3E);
    MapScript *q;
    s16 *t;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    t = D_02173DC0[q->row];
    t[q->end] = 3;
    t[q->end + 1] = v;
    q->end = q->end + 2;
}

/* 0x02065BEC */
void func_arm9_02065BEC(u8 v)
{
    MapChar *p = func_arm9_02062338(D_02170F44);
    MapScript *q;
    s16 *t;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    t = D_02173DC0[q->row];
    t[q->end] = 4;
    t[q->end + 1] = v;
    q->end = q->end + 2;
}

/* 0x02065C50 */
void func_arm9_02065C50(u8 v)
{
    MapChar *p = func_arm9_02062370(D_02170F3E);
    MapScript *q;
    s16 *t;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    t = D_02173DC0[q->row];
    t[q->end] = 4;
    t[q->end + 1] = v;
    q->end = q->end + 2;
}

/* 0x02065CB4 */
void func_arm9_02065CB4(void)
{
    MapChar *p = func_arm9_02062338(D_02170F44);
    MapScript *q;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    D_02173DC0[q->row][q->end] = 5;
    q->end = q->end + 1;
}

/* 0x02065D04 */
void func_arm9_02065D04(void)
{
    MapChar *p = func_arm9_02062370(D_02170F3E);
    MapScript *q;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    D_02173DC0[q->row][q->end] = 5;
    q->end = q->end + 1;
}

/* 0x02065D54 */
void func_arm9_02065D54(void)
{
    MapChar *p = func_arm9_02062338(D_02170F44);
    MapScript *q;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    D_02173DC0[q->row][q->end] = 6;
    q->end = q->end + 1;
}

/* 0x02065DA4 */
void func_arm9_02065DA4(void)
{
    MapChar *p = func_arm9_02062370(D_02170F3E);
    MapScript *q;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    D_02173DC0[q->row][q->end] = 6;
    q->end = q->end + 1;
}

/* 0x02065DF4 */
void func_arm9_02065DF4(s16 v)
{
    MapChar *p = func_arm9_02062338(D_02170F44);
    MapScript *q;
    s16 *t;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    t = D_02173DC0[q->row];
    t[q->end] = 7;
    t[q->end + 1] = v;
    q->end = q->end + 2;
}

/* 0x02065E58 */
void func_arm9_02065E58(s16 v)
{
    MapChar *p = func_arm9_02062370(D_02170F3E);
    MapScript *q;
    s16 *t;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    t = D_02173DC0[q->row];
    t[q->end] = 7;
    t[q->end + 1] = v;
    q->end = q->end + 2;
}

/* 0x02065EBC */
void func_arm9_02065EBC(void)
{
    MapChar *p = func_arm9_02062338(D_02170F44);
    MapScript *q;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    D_02173DC0[q->row][q->end] = 8;
    q->end = q->end + 1;
}

/* 0x02065F0C */
void func_arm9_02065F0C(void)
{
    MapChar *p = func_arm9_02062370(D_02170F3E);
    MapScript *q;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    D_02173DC0[q->row][q->end] = 8;
    q->end = q->end + 1;
}

/* 0x02065F5C */
void func_arm9_02065F5C(void)
{
    MapChar *p = func_arm9_02062338(D_02170F44);
    MapScript *q;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    D_02173DC0[q->row][q->end] = 9;
    q->end = q->end + 1;
}

/* 0x02065FAC */
void func_arm9_02065FAC(void)
{
    MapChar *p = func_arm9_02062370(D_02170F3E);
    MapScript *q;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    D_02173DC0[q->row][q->end] = 9;
    q->end = q->end + 1;
}

/* 0x02065FFC */
void func_arm9_02065FFC(s16 v)
{
    MapChar *p = func_arm9_02062338(D_02170F44);
    MapScript *q;
    s16 *t;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    t = D_02173DC0[q->row];
    t[q->end] = 0xa;
    t[q->end + 1] = v;
    q->end = q->end + 2;
}

/* 0x02066060 */
void func_arm9_02066060(s16 v)
{
    MapChar *p = func_arm9_02062370(D_02170F3E);
    MapScript *q;
    s16 *t;
    if (p == 0) {
        return;
    }
    q = &p->d.u.script;
    t = D_02173DC0[q->row];
    t[q->end] = 0xa;
    t[q->end + 1] = v;
    q->end = q->end + 2;
}

/* 0x020660C4 */
void func_arm9_020660C4(s32 a)
{
    MapChar *p = func_arm9_02062338(a);
    if (p->action == 6) {
        p->action = 0;
    }
}

/* 0x020660E0 */
void func_arm9_020660E0(s32 a)
{
    MapChar *p = func_arm9_02062370(a);
    if (p->action == 6) {
        p->action = 0;
    }
}

/* 0x020660FC */
/* Lets character a blink in the color b. Main screen. */
void func_arm9_020660FC(s32 a, u16 b)
{
    MapEffect *t;
    MapFade *q;
    MapChar *o;
    func_arm9_0206622C(a);
    o = func_arm9_02062338(a);
    sub_0207d5a4(o->effects, func_arm9_0206631C, &t, &q, 0x4c, 0);
    q->owner = o;
    sub_0201a0e8(q->saved, o->colors->p, 0x20);
    q->target = b;
    q->color = b;
    q->level = 0;
    q->step = 1;
}

/* 0x02066194 */
void func_arm9_02066194(s32 a, u16 b)
{
    MapEffect *t;
    MapFade *q;
    MapChar *o;
    func_arm9_020662A4(a);
    o = func_arm9_02062370(a);
    sub_0207d5a4(o->effects, func_arm9_020663E4, &t, &q, 0x4c, 0);
    q->owner = o;
    sub_0201a0e8(q->saved, o->colors->p, 0x20);
    q->target = b;
    q->color = b;
    q->level = 0;
    q->step = 1;
}

/* 0x0206622C */
void func_arm9_0206622C(s32 a)
{
    MapChar *p = func_arm9_02062338(a);
    s32 i;
    if (p == 0) return;
    for (i = 0; i < 3; i++) {
        if (p->effects[i].fn == func_arm9_0206631C) break;
    }
    if (i == 3) return;
    sub_0204cba0((u16)(p->palette * 0x10 + 0xa00), 0x10, p->effects[i].buffer->saved);
    sub_0207d750(&p->effects[i]);
}

/* 0x020662A4 */
void func_arm9_020662A4(s32 a)
{
    MapChar *p = func_arm9_02062370(a);
    s32 i;
    if (p == 0) return;
    for (i = 0; i < 3; i++) {
        if (p->effects[i].fn == func_arm9_020663E4) break;
    }
    if (i == 3) return;
    sub_0204cbb4((u16)(p->palette * 0x10 + 0xa00), 0x10, p->effects[i].buffer->saved);
    sub_0207d750(&p->effects[i]);
}

/* 0x0206631C */
void func_arm9_0206631C(s32 unused, MapFade *o)
{
    MapChar *q = o->owner;
    sub_0201a0e8(o->colors, o->saved, 0x20);
    if (o->step > 0) {
        sub_0207df98(&o->color, 0, 0, o->target);
        sub_0207df98(o->colors, 0, 0xf, o->color);
    } else {
        sub_0207e050(&o->color, 0, 0, o->target);
        sub_0207df98(o->colors, 0, 0xf, o->color);
    }
    sub_0204cba0((u16)(q->palette * 16 + 0xa00), 0x10, o->colors);
    o->level = o->level + o->step;
    if (o->level >= 0x10 || o->level <= 0) {
        o->step *= -1;
    }
}

/* 0x020663E4 */
void func_arm9_020663E4(s32 unused, MapFade *o)
{
    MapChar *q = o->owner;
    sub_0201a0e8(o->colors, o->saved, 0x20);
    if (o->step > 0) {
        sub_0207df98(&o->color, 0, 0, o->target);
        sub_0207df98(o->colors, 0, 0xf, o->color);
    } else {
        sub_0207e050(&o->color, 0, 0, o->target);
        sub_0207df98(o->colors, 0, 0xf, o->color);
    }
    sub_0204cbb4((u16)(q->palette * 16 + 0xa00), 0x10, o->colors);
    o->level = o->level + o->step;
    if (o->level >= 0x10 || o->level <= 0) {
        o->step *= -1;
    }
}

/* 0x020664AC */
/* Puts the characters of the sub screen, the trail and the lists of commands into the saved state. Their block stands 4 bytes
   behind 0213AC20, the address from which overlay 0 reaches the parts that follow (+0x2530, +0x2594). */
void func_arm9_020664AC(void)
{
    s32 i;
    Saved0213AC24 *base = &g_021357C8.map.unk4;
    MapChar *s = D_02176A10;
    Saved0213AC24Entry *d = base->entries;

    for (i = 0; i < 0x30; i++, s++, d++) {
        if ((s->flags & 1) == 0) {
            sub_0201a154(d, -1, 0x60);
        } else {
            d->x = s->x.h.hi;
            d->y = s->y.h.hi;
            d->id = s->kind;
            d->unk8 = s->slot;
            d->flags = s->flags;
            d->unk18 = s->unk29;
            d->unk10 = s->dir;
            d->unk12 = s->priority;
            d->unk14 = s->order;
            d->unk16 = s->palette;
            d->unk1C = s->act;
        }
    }
    sub_0201a0e8(base->unk1200, &D_021710DC, 0x32c);
    sub_0201a0e8(base->unk152C, D_02173DC0, 0x1000);
}

/* 0x0206659C */
/* Builds them again. Slots 1 to 3 are the party, by what is in it now. */
void func_arm9_0206659C(void)
{
    s32 i;
    Saved0213AC24Entry *base;
    Saved0213AC24Entry *p;
    MapChar *e;
    Saved0213AC24Entry *cur;
    s32 id;
    u16 v;

    base = g_021357C8.map.unk4.entries;
    for (i = 0, cur = base; i < 0x30; i++, cur++) {
        p = cur;
        if (i >= 1 && i <= 3) {
            if (base[1].id == 0xffff) {
                continue;
            }
            id = sub_02032eac((s16)(i - 1));
            if (id == 0) {
                continue;
            }
            if (cur->id == 0xffff) {
                p = &base[1];
                p->flags &= ~0x70;
                p->unk8 = i;
                if (i == 3) {
                    p->flags |= 0x40;
                } else if (i == 2) {
                    p->flags |= 0x30;
                } else {
                    p->flags |= 0x20;
                }
            }
            v = sub_02030698(((DigimonData *)sub_02032ae4(id))->species);
            p->id = v;
            func_arm9_0206143C(v, p->x, p->y, i, i);
        } else {
            if (cur->id == 0xffff) {
                continue;
            }
            if (func_arm9_02062370(cur->unk8) != 0) {
                continue;
            }
            func_arm9_0206143C(cur->id, cur->x, cur->y, cur->unk16, cur->unk8);
        }
        e = func_arm9_02062370(p->unk8);
        e->flags = p->flags;
        e->dir = p->unk10;
        e->priority = p->unk12;
        e->order = p->unk14;
        if ((p->flags & 0xf0) == 0x50) {
            func_ov00_02205E94(p->unk8);
        }
        e->act = p->unk1C;
        if (p->unk1C.unk0 == 0) {
            e->action = 0;
            e->d.u.follow.owner = e;
        } else if (p->unk1C.unk0 == 2) {
            e->d.u.follow.owner = e;
            e->d.u.follow.trail = &D_021710DC;
        } else if (p->unk1C.unk0 == 1) {
            e->d.u.follow.owner = e;
            e->d.u.follow.trail = &D_021710DC;
        } else if (p->unk1C.unk0 == 3) {
            e->d.u.follow.owner = e;
        } else if (p->unk1C.unk0 == 4) {
            e->d.u.wander.owner = e;
        } else if (p->unk1C.unk0 == 5) {
            e->d.u.walk.owner = e;
            e->d.u.walk.trail = &D_021710DC;
        }
        if (p->unk1C.unk0 == 6) {
            e->d.u.script.owner = e;
        }
    }
}

/* 0x020667A8 */
void func_arm9_020667A8(void)
{
    Saved0213AC24 *b = &g_021357C8.map.unk4;
    sub_0201a0e8(&D_021710DC, b->unk1200, 0x32c);
    sub_0201a0e8(D_02173DC0, b->unk152C, 0x1000);
}

/* 0x020667E4 */
/* Moves the map of the main screen to character a, sc steps at a time; -1 = no movement. */
void func_arm9_020667E4(s32 a, s32 sc)
{
    s16 y0;
    s16 y;
    Split32 A;
    Split32 B;
    MapChar *p;
    s16 x0;
    s16 x;
    s16 n;

    p = func_arm9_02062338(a);
    if (sc != -1) {
        x = p->x.h.hi;
        x0 = D_0218A4A0.layerX[0].h.hi;
        y = p->y.h.hi;
        y0 = D_0218A4A0.layerY[0].h.hi;
        A.h.hi = x - x0 - 0x80;
        B.h.hi = y - y0 - 0x60;
        n = (s16)sub_020287b0(((float)x - (float)x0) * ((float)x - (float)x0) +
                              ((float)y - (float)y0) * ((float)y - (float)y0));
        if (n == 0) {
            n = 1;
        }
        D_0218A4A0.stepX = sc * (A.w / n);
        D_0218A4A0.stepY = sc * (B.w / n);
        D_0218A4A0.shakeX.w = A.w;
        D_0218A4A0.shakeY.w = B.w;
        D_0218A4A0.dirX = 0;
        D_0218A4A0.dirY = 0;
        if (A.h.hi > 0) {
            D_0218A4A0.dirX = -1;
        } else if (A.h.hi < 0) {
            D_0218A4A0.dirX = 1;
        }
        if (B.h.hi > 0) {
            D_0218A4A0.dirY = -1;
        } else if (B.h.hi < 0) {
            D_0218A4A0.dirY = 1;
        }
    } else {
        D_0218A4A0.shakeX.w = 0;
        D_0218A4A0.shakeY.w = 0;
        D_0218A4A0.stepX = 0;
        D_0218A4A0.stepY = 0;
        D_0218A4A0.dirX = 0;
        D_0218A4A0.dirY = 0;
    }
    func_arm9_02061AA8(a, 2);
}

/* 0x020669C4 */
void func_arm9_020669C4(s32 a, s32 sc)
{
    s16 y0;
    s16 y;
    Split32 A;
    Split32 B;
    MapChar *p;
    s16 x0;
    s16 x;
    s16 n;

    p = func_arm9_02062370(a);
    if (sc != -1) {
        x = p->x.h.hi;
        x0 = D_0218A504.layerX[0].h.hi;
        y = p->y.h.hi;
        y0 = D_0218A504.layerY[0].h.hi;
        A.h.hi = x - x0 - 0x80;
        B.h.hi = y - y0 - 0x60;
        n = (s16)sub_020287b0(((float)x - (float)x0) * ((float)x - (float)x0) +
                              ((float)y - (float)y0) * ((float)y - (float)y0));
        if (n == 0) {
            n = 1;
        }
        D_0218A504.stepX = sc * (A.w / n);
        D_0218A504.stepY = sc * (B.w / n);
        D_0218A504.shakeX.w = A.w;
        D_0218A504.shakeY.w = B.w;
        D_0218A504.dirX = 0;
        D_0218A504.dirY = 0;
        if (A.h.hi > 0) {
            D_0218A504.dirX = -1;
        } else if (A.h.hi < 0) {
            D_0218A504.dirX = 1;
        }
        if (B.h.hi > 0) {
            D_0218A504.dirY = -1;
        } else if (B.h.hi < 0) {
            D_0218A504.dirY = 1;
        }
    } else {
        D_0218A504.shakeX.w = 0;
        D_0218A504.shakeY.w = 0;
        D_0218A504.stepX = 0;
        D_0218A504.stepY = 0;
        D_0218A504.dirX = 0;
        D_0218A504.dirY = 0;
    }
    func_arm9_02061B58(a, 2);
}

/* 0x02066BA4 */
void func_arm9_02066BA4(s32 a)
{
    MapScroll *b;
    func_arm9_02061C08(a, 2);
    b = &D_0218A4A0;
    b->shakeX.w = 0;
    b->shakeY.w = 0;
    b->stepX = 0;
    b->stepY = 0;
    b->dirX = 0;
    b->dirY = 0;
    func_ov00_02200724();
}

/* 0x02066BDC */
void func_arm9_02066BDC(s32 a)
{
    MapScroll *b;
    func_arm9_02061C38(a, 2);
    b = &D_0218A504;
    b->shakeX.w = 0;
    b->shakeY.w = 0;
    b->stepX = 0;
    b->stepY = 0;
    b->dirX = 0;
    b->dirY = 0;
    func_ov00_0220073C();
}

/* 0x02066C14 */
void func_arm9_02066C14(s32 a)
{
    func_arm9_02061C08(a, 0x4000);
}

/* 0x02066C24 */
void func_arm9_02066C24(s32 a)
{
    func_arm9_02061C38(a, 0x4000);
}

/* 0x02066C34 */
void func_arm9_02066C34(s32 a)
{
    func_arm9_02061AA8(a, 0x4000);
}

/* 0x02066C44 */
void func_arm9_02066C44(s32 a)
{
    func_arm9_02061B58(a, 0x4000);
}

/* 0x02066C54 */
void func_arm9_02066C54(s32 a)
{
    func_arm9_02061C08(a, 0x8000);
}

/* 0x02066C64 */
void func_arm9_02066C64(s32 a)
{
    func_arm9_02061C38(a, 0x8000);
}

/* 0x02066C74 */
void func_arm9_02066C74(s32 a)
{
    func_arm9_02061AA8(a, 0x8000);
}

/* 0x02066C84 */
void func_arm9_02066C84(s32 a)
{
    func_arm9_02061B58(a, 0x8000);
}

/* 0x02066C94 */
void func_arm9_02066C94(s32 a)
{
    func_arm9_02061C08(a, 0x10000);
}

/* 0x02066CA4 */
void func_arm9_02066CA4(s32 a)
{
    func_arm9_02061C38(a, 0x10000);
}

/* 0x02066CB4 */
void func_arm9_02066CB4(s32 a)
{
    func_arm9_02061AA8(a, 0x10000);
}

/* 0x02066CC4 */
void func_arm9_02066CC4(s32 a)
{
    func_arm9_02061B58(a, 0x10000);
}

/* 0x02066CD4 */
void func_arm9_02066CD4(s32 a)
{
    func_arm9_02061C08(a, 0x1000);
}

/* 0x02066CE4 */
void func_arm9_02066CE4(s32 a)
{
    func_arm9_02061C38(a, 0x1000);
}

/* 0x02066CF4 */
void func_arm9_02066CF4(s32 a)
{
    func_arm9_02061AA8(a, 0x1000);
}

/* 0x02066D04 */
void func_arm9_02066D04(s32 a)
{
    func_arm9_02061B58(a, 0x1000);
}

/* 0x02066D14 */
void func_arm9_02066D14(s32 a)
{
    func_arm9_02061C08(a, 0x20000);
}

/* 0x02066D24 */
void func_arm9_02066D24(s32 a)
{
    func_arm9_02061C38(a, 0x20000);
}

/* 0x02066D34 */
void func_arm9_02066D34(s32 p) {
    MapChar *o = func_arm9_02062338(p);
    if (o == 0) {
        return;
    }
    o->unk28 = 1;
    func_arm9_02061AA8(p, 0x20000);
}

/* 0x02066D60 */
void func_arm9_02066D60(s32 p) {
    MapChar *o = func_arm9_02062370(p);
    if (o == 0) {
        return;
    }
    o->unk28 = 1;
    func_arm9_02061B58(p, 0x20000);
}

/* 0x02066D8C */
void func_arm9_02066D8C(s32 a)
{
    func_arm9_02061C08(a, 0x40000);
}

/* 0x02066D9C */
void func_arm9_02066D9C(s32 a)
{
    func_arm9_02061C38(a, 0x40000);
}

/* 0x02066DAC */
void func_arm9_02066DAC(s32 a)
{
    func_arm9_02061AA8(a, 0x40000);
}

/* 0x02066DBC */
void func_arm9_02066DBC(s32 a)
{
    func_arm9_02061B58(a, 0x40000);
}

/* 0x02066DCC */
void func_arm9_02066DCC(s32 a, u16 k)
{
    MapChar *o = func_arm9_02062338(a);
    if (o == 0) {
        return;
    }
    if (D_0218A868 != 0) {
        switch (k) {
        case 4:
            o->priority = D_0218A868->flags + 1;
            o->priority2 = D_0218A868->flags + 1;
            break;
        case 3:
            o->priority = D_0218A868->flags;
            o->priority2 = D_0218A868->flags;
            break;
        case 2:
            o->priority = D_0218A868->flags - 1;
            o->priority2 = D_0218A868->flags - 1;
            break;
        }
    } else {
        o->priority = k;
        o->priority2 = k;
    }
    if (o->priority > 3) {
        o->priority = 3;
        o->priority2 = 3;
    }
}

/* 0x02066E84 */
void func_arm9_02066E84(s32 a, u16 k)
{
    MapChar *o = func_arm9_02062370(a);
    if (o == 0) {
        return;
    }
    if (D_0218A86C != 0) {
        switch (k) {
        case 4:
            o->priority = D_0218A86C->flags + 1;
            o->priority2 = D_0218A86C->flags + 1;
            break;
        case 3:
            o->priority = D_0218A86C->flags;
            o->priority2 = D_0218A86C->flags;
            break;
        case 2:
            o->priority = D_0218A86C->flags - 1;
            o->priority2 = D_0218A86C->flags - 1;
            break;
        }
    } else {
        o->priority = k;
        o->priority2 = k;
    }
    if (o->priority > 3) {
        o->priority = 3;
        o->priority2 = 3;
    }
}

/* 0x02066F3C */
void func_arm9_02066F3C(s32 p0, u16 p1)
{
    MapChar *r = func_arm9_02062338(p0);
    if (r != 0) {
        r->order = p1;
    }
}

/* 0x02066F54 */
void func_arm9_02066F54(s32 p0, u16 p1)
{
    MapChar *r = func_arm9_02062370(p0);
    if (r != 0) {
        r->order = p1;
    }
}

/* 0x02066F6C */
/* Takes a units of video memory (128 bytes each) for a character; -1 = full. */
s16 func_arm9_02066F6C(s16 a)
{
    s16 old = D_02170F3C;
    D_02170F3C = old + a;
    if (D_02170F3C > D_02170F48) {
        D_02170F3C = D_02170F3C - a;
        return -1;
    }
    return old;
}

/* 0x02066FA4 */
void func_arm9_02066FA4(s16 p0)
{
    if (D_02170F3C > p0) {
        D_02170F3C = p0;
    }
}

/* 0x02066FBC */
s16 func_arm9_02066FBC(s16 a)
{
    s16 old = D_02170F40;
    D_02170F40 = old + a;
    if (D_02170F40 > D_02170F38) {
        D_02170F40 = D_02170F40 - a;
        return -1;
    }
    return old;
}

/* 0x02066FF4 */
void func_arm9_02066FF4(s16 p0)
{
    if (D_02170F40 > p0) {
        D_02170F40 = p0;
    }
}

/* Merged source file: ov08 0x022857B4-0x0228BDA8, 49 functions, with the file's own variables.
 * Written by hand from src/ov08/func_<ADDR>.c; functions are in ROM order. The scene in which two Digimon are combined
 * or one changes with an item: main menu, the lists, the question, the two animations, the new name.
 *   .text   0x022857B4-0x0228BDA8
 *   .rodata 0x0228BE30-0x0228BF28   sTextIds, the start table of 0x02288448's local array
 *   .data   0x02296BBC-0x02296D58   sUnkBBC, sItemIds, sActionAreas, sMenuAreas, sItemAreas, sMenuSprites, sItemSprites
 *   .bss    0x02296D70-0x02296F7C
 * Needs -ipa file: the .bss is sorted by size over all functions, and it holds variables declared inside functions.
 * Variables inside functions: `ready` (0x02288E80), `chosen` (0x02288448) and `result` (0x0228A078) are proven by the order
 * of the stores in the ROM; the others are inferred from having one user. The definition order is one that gives the ROM's
 * layout ; others would do so too.
 * Three variables without any user (0x02296D70, 0x02296D84, 0x02296D94) are there in the ROM; the compiler keeps such a
 * variable only when it is declared inside a function. In which function they stood is not known.
 * The text table 0x0228BF28 stands in ov08_data_0228bf28.c.
 * Edges: behind = end of the overlay (certain); in front = where the variables change (certain for the data; the 7 functions
 * before 0x02285AB4 use no data and are here because they work on the scene object, a guess). */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_f.h"
#include "shared/globals.h"
#include "shared/overlays.h"
#include "shared/overlay_texts.h"

typedef struct {
    u8 b[0x18];
} Scroll;

/* the scene object */
typedef struct {
    u8 pad00[0x1c];
    Scroll scroll1c;
    Scroll scroll34;
    Scroll scroll4c;
    u8 pad64[0x18];
    s32 slot;               /* 0x7c: the Digimon that changes */
    s32 partner;            /* 0x80 */
    s32 unk84;
    u8 pad88[4];
    s32 unk8c;
    u8 pad90[4];
    s8 mainPalettes[5];     /* 0x94 */
    s8 subPalettes[5];      /* 0x99 */
    u8 pad9e[0x20];
    s16 x0;                 /* 0xbe: the three menu lines slide in */
    s16 x1;
    s16 x2;
    u16 timer;              /* 0xc4 */
    u16 item;               /* 0xc6 */
    u8 padc8[2];
    u8 windows[4];          /* 0xca */
    s8 palettes[4];         /* 0xce */
    u8 open[4];             /* 0xd2 */
    u8 step;                /* 0xd6 */
    u8 state;               /* 0xd7 */
    u8 status;              /* 0xd8 */
    u8 unkd9;
    u8 padda[5];
    u8 choice;              /* 0xdf */
    u8 action;              /* 0xe0 */
    u8 cursor;              /* 0xe1 */
    u8 scroll;              /* 0xe2 */
    u8 next;                /* 0xe3 */
    u8 options;             /* 0xe4: 1 = combine, 2 = item, 4 = change back */
    u8 usable;              /* 0xe5: bit per sItemIds */
    u8 changed;             /* 0xe6 */
    u8 nameState;           /* 0xe7 */
} Scene;

typedef struct {
    u16 x0, y0, x1, y1;
} Area;

typedef struct {
    u16 image;
    s16 x;
    s16 y;
    u16 h6;
    u16 h8;
    u16 ha;
    u16 hc;
    u16 he;
} Sprite;

typedef struct {
    u16 v[60];
} TextIds;

typedef struct {
    s16 h0;
    s16 x;
    s16 y;
} Place;

typedef struct {
    s16 h0;
    s16 x;                  /* integer half of a 16.16 position */
    s16 h4;
    s16 y;
} Actor;

typedef struct {
    s16 h0;
    s16 pad2;
    s32 w4;
    s32 w8;
    s8 palette;
    u8 pad0d[3];
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1c;
    s16 h20;
    s16 h22;
    s16 h24;
    u16 h26;
    u16 h28;
    s16 pad2a;
    s32 w2c;
} WindowSpec;

typedef struct {
    u8 pad0[2];
    s8 unk2;
    u8 pad3[5];
    u16 unk8;
} WindowInfo;

typedef struct {
    u8 window;
    u8 pad1;
    s16 h2, h4, h6, h8;
    u8 pada[2];
    DigimonData *digimon;
    s16 h10, h12, h14, h16, h18, h1a, h1c, h1e, h20, h22, h24, h26, h28, h2a;
    u8 b2c;
    u8 pad2d[3];
} StatsPanel;

typedef struct {
    u8 window;
    u8 pad1;
    s16 h2, h4;
    u8 pad6[2];
    DigimonData *digimon;
    s16 hc, he;
    u8 pad10[2];
    s16 h12, h14, h16, h18, h1a, h1c, h1e, h20, h22, h24, h26, h28;
} TraitPanel;

extern u8 g_021F7C24;

/* what no shared header declares */
extern double sub_0202541c(double);     /* sin */
extern void sub_02031a14(DigimonData *, s32 species, void *);
extern void sub_02031dcc(DigimonData *, s32 species, void *);
extern void sub_02058840(void);
extern void sub_02079ff0(void);
extern void sub_0207a014(s32, s32);
extern void sub_0207a03c(void);
extern s32 sub_0207a04c(u16 *text, s32, s32, s32, s32, s32);
extern void sub_0207a22c(s32);
extern s32 sub_0207a274(s32);
extern void sub_020cc1c4(s32);
extern void sub_020cc214(s32);

/* the file before (src/digilab/combine_rules_02283de0.c) */
extern s32 sub_02284188(DigimonData *, DigimonData *);
extern void sub_02284288(DigimonData *, DigimonData *);
extern s32 sub_02285148(DigimonData *, DigimonData *);
extern void sub_022852fc(DigimonData *, DigimonData *, s32);
extern s32 sub_0228569c(DigimonData *, u16);
extern s32 sub_02285748(DigimonData *);

/* NitroSDK gx.h */
static inline void GX_SetDispSelect(s32 sel)
{
    reg_GX_POWCNT = (reg_GX_POWCNT & ~0x8000) | (sel << 15);
}

static inline void GX_SetOBJVRamModeChar(s32 mode)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x00300010) | mode;
}

static inline void GXS_SetOBJVRamModeChar(s32 mode)
{
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x00300010) | mode;
}

static inline void GX_SetBGScrOffset(s32 offset)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x38000000) | (offset << 27);
}

static inline void GX_SetBGCharOffset(s32 offset)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x07000000) | (offset << 24);
}

static Area sMenuAreas[5] = {               /* 0x02296BE8 */
    { 40, 64, 216, 80 }, { 40, 96, 216, 112 }, { 40, 128, 216, 144 }, { 16, 160, 48, 192 }, { 56, 160, 88, 192 },
};
static Area sActionAreas[3] = {             /* 0x02296BD0 */
    { 160, 80, 216, 95 }, { 160, 96, 216, 111 }, { 160, 112, 216, 127 },
};
static Sprite sMenuSprites[6] = {           /* 0x02296C48 */
    { 234, 128, 32, 0, 0, 0, 1, 1 },
    { 597, -256, 56, 1, 0, 0, 1, 1 },
    { 597, -256, 88, 1, 0, 2, 1, 1 },
    { 597, -256, 120, 1, 0, 4, 1, 1 },
    { 366, 16, 192, 3, 0, 0, 1, 1 },
    { 367, 56, 192, 4, 0, 0, 1, 1 },
};
static s32 sTurnAngle = 0;                  /* +28: degrees, -90..90 */
static s32 sUnk10 = 0;                      /* +10: stored, never read */
static DigimonData sResult = { 0 };         /* +A8: what the Digimon becomes */
static float sUnk30 = 0;                    /* +30: stored, never read */
static u8 sActorScreen = 0;                 /* +02 */
static u16 sItemIds[8] = { 289, 290, 291, 292, 293, 294, 295, 296 };    /* 0x02296BC0 */
static u8 sRedraw = 0;                      /* +03 */
static DigimonListState sListParams = { 0 }; /* +74 */
static s32 sMessageB = 0;                   /* +60 */
static s32 sMessageA = 0;                   /* +5C */
static Sprite sItemSprites[11] = {          /* 0x02296CA8 */
    { 26, 16, 48, 0, 0, 0, 0, 1 },
    { 576, -256, 0, 1, 0, 0, 0, 1 },
    { 513, -256, 0, 2, 0, 0, 0, 1 },
    { 513, -256, 0, 2, 0, 0, 0, 1 },
    { 513, -256, 0, 2, 0, 0, 0, 1 },
    { 513, -256, 0, 2, 0, 0, 0, 1 },
    { 513, -256, 0, 2, 0, 0, 0, 1 },
    { 513, -256, 0, 2, 0, 0, 0, 1 },
    { 348, -256, 0, 3, 0, 0, 0, 1 },
    { 351, -256, 0, 4, 0, 0, 0, 1 },
    { 351, -256, 0, 4, 0, 0, 0, 1 },
};
static s32 sUnk20 = 0;                      /* +20: stored, never read */
static Area sItemAreas[7] = {               /* 0x02296C10 */
    { 48, 64, 188, 79 }, { 48, 80, 188, 95 }, { 48, 96, 188, 111 }, { 48, 112, 188, 127 }, { 48, 128, 188, 143 },
    { 48, 144, 188, 159 }, { 192, 64, 208, 144 },
};
static u16 sItemList[8] = { 0 };            /* +64: the items of the list, 0xffff behind the last */
static const TextIds sTextIds = { {         /* 0x0228BE30: ten numbers per kind of message */
    27, 28, 29, 30, 0, 0, 0, 0, 0, 0,
    31, 32, 33, 34, 0, 0, 0, 0, 0, 0,
    35, 36, 37, 0, 0, 0, 0, 0, 0, 0,
    77, 78, 79, 0, 0, 0, 0, 0, 0, 0,
    80, 81, 82, 0, 0, 0, 0, 0, 0, 0,
    83, 84, 85, 0, 0, 0, 0, 0, 0, 0,
} };
static s32 sTurnState = 0;                  /* +0C */
static u8 sActorFlags = 0;                  /* +01: 1 = started, 2 and 4 = first and second shown */
static s32 sTurnSpeed = 0;                  /* +3C: tenths of a degree */

void func_ov08_02285D98(void);
void func_ov08_02285F18(void);
void func_ov08_02285F64(void);
void func_ov08_02287528(s32 screen, s16 b, u16 c);
s32 func_ov08_02287BA8(Scene *o);
s32 func_ov08_02288448(Scene *o);
s32 func_ov08_02288E80(Scene *o);
s32 func_ov08_02289318(Scene *o);
s32 func_ov08_022898B4(Scene *o);
s32 func_ov08_0228A078(Scene *o);
s32 func_ov08_0228AA34(Scene *o);
s32 func_ov08_0228AE7C(Scene *o);
void func_ov08_0228B81C(Scene *o);
void func_ov08_0228B9A0(Scene *o);
void func_ov08_0228BA68(void);
void func_ov08_0228BAA4(void);
void func_ov08_0228BB30(Scene *o);
void func_ov08_0228BBA0(Scene *o);
u16 func_ov08_0228BC0C(DigimonData *p);
s32 func_ov08_0228BC44(Scene *o);

void func_ov08_022857B4(Scene *o, s32 sub, s32 i, s32 d, s16 e, s16 f, s16 g, s16 h, s16 j, s16 k, u16 m, s8 n)
{
    WindowSpec s;

    if (sub == 0) {
        s.h0 = 0;
        o->palettes[i] = sub_0204e8d4(d, -1, n);
    } else {
        s.h0 = 1;
        o->palettes[i] = sub_0204e95c(d, -1, n);
    }
    s.w4 = e;
    s.w8 = f;
    s.palette = o->palettes[i];
    s.w10 = g;
    s.w14 = h;
    s.w18 = j;
    s.w1c = k;
    s.h22 = 0;
    s.h20 = 0;
    s.h24 = m << 1;
    s.h26 = 0;
    s.h28 = 0xFFFF;
    s.w2c = 0;
    o->windows[i] = sub_0204f510(&s);
    o->open[i] = 1;
}

void func_ov08_02285898(Scene *o, s32 sub, s32 i, s32 d, s16 e, s16 f, s16 g, s16 h, s16 j, s16 k, u16 m, s8 n)
{
    WindowSpec s;

    if (sub == 0) {
        s.h0 = 0xC;
        o->palettes[i] = sub_0204ece4(d, -1, n);
    } else {
        s.h0 = 0xD;
        o->palettes[i] = sub_0204ed50(d, -1, n);
    }
    s.w4 = e;
    s.w8 = f;
    s.palette = o->palettes[i];
    s.w10 = g;
    s.w14 = h;
    s.w18 = j;
    s.w1c = k;
    s.h22 = 0;
    s.h20 = 0;
    s.h26 = 0xFFFF;
    s.h24 = m << 1;
    s.h28 = 0xFFFF;
    s.w2c = 0;
    o->windows[i] = sub_0204f510(&s);
    o->open[i] = 1;
}

void func_ov08_0228597C(Scene *o, s32 i)
{
    sub_0204f384(o->palettes[i]);
    sub_0204f99c(o->windows[i]);
    o->open[i] = 0;
}

void func_ov08_022859B0(Scene *o)
{
    u16 i;

    for (i = 0; i < 4; i++) {
        if (o->open[i] != 0) {
            sub_0204f384(o->palettes[i]);
            sub_0204f99c(o->windows[i]);
        }
    }
}

void func_ov08_022859F4(Scene *o, s32 i, s32 a, s32 b, s16 c, u16 d, s32 e, void *text)
{
    sub_02051724(o->windows[i], a, b, c, 2, text, d << 1, 2, e);
}

void func_ov08_02285A4C(Scene *o, s32 i, s32 a, s32 b, s16 c, u16 d, s32 e, void *text)
{
    sub_020517e8(o->windows[i], a, b, c, 2, text, d << 1, 8, 3, 2, e);
}

/* shows one or two Digimon (-1 = none) */
void func_ov08_02285AB4(Scene *o, s32 species0, s32 species1, s32 x0, s16 y0, s16 x1, s16 y1)
{
    static Actor *actor0 = 0;               /* +08: stored, never read */
    static Actor *actor1 = 0;               /* +1C */
    s32 r;
    Place *place;

    if (sRedraw != 0) {
        if (species0 != -1) {
            r = sub_020306dc(species0);
            place = sub_0208020c((u16)r);
            if (sActorScreen == 0) {
                sub_021fc7d0((u16)r, x0 + place->x, y0 + place->y, 0, 0, 0, 0, 0, 0x40);
            } else {
                sub_021fc7d0((u16)r, x0 + place->x, y0 + place->y, 0, 0, 0, 0, 0, 0);
            }
            actor0 = func_021FD930(0, 0);
            sActorFlags |= 2;
        }
        if (species1 != -1) {
            r = sub_020306dc(species1);
            place = sub_0208020c((u16)r);
            if (sActorScreen == 0) {
                sub_021fc7d0((u16)r, x1 + place->x, y1 + place->y, 1, 1, 0, 0, 0, 0x40);
            } else {
                sub_021fc7d0((u16)r, x1 + place->x, y1 + place->y, 1, 1, 0, 0, 0, 0);
            }
            actor1 = func_021FD930(1, 0);
            sActorFlags |= 4;
        }
        sRedraw = 0;
    }

    if (species0 != -1) {
        if (sActorScreen == 0) {
            sub_021fd8f4(0, 0x10, 0x40);
            sub_021fec18(0, 0, 0x40);
        } else {
            sub_021fd8f4(0, 0x10, 0);
            sub_021fec18(0, 0, 0);
        }
    } else {
        if (sActorScreen == 0) {
            func_021FD8BC(0, 0x10, 0x40);
        } else {
            func_021FD8BC(0, 0x10, 0);
        }
    }

    if (species1 != -1) {
        if (sActorScreen == 0) {
            sub_021fd8f4(1, 0x10, 0x40);
            sub_021fec18(1, 0, 0x40);
        } else {
            sub_021fd8f4(1, 0x10, 0);
            sub_021fec18(1, 0, 0);
        }
    } else {
        if (sActorScreen == 0) {
            func_021FD8BC(1, 0x10, 0x40);
        } else {
            func_021FD8BC(1, 0x10, 0);
        }
    }
}

void func_ov08_02285D98(void)
{
    u8 f = sActorFlags;

    if (!(f & 1)) {
        return;
    }
    if (f & 2) {
        return;
    }
    if (f & 4) {
        return;
    }
    sActorFlags = f & ~6;
    sub_021fd070(0x40);
    sub_021fd070(0);
}

/* moves the Digimon shown */
void func_ov08_02285DDC(s32 species0, s32 species1, s16 x0, s16 y0, s16 x1, s16 y1)
{
    Place *place;
    Actor *actor;

    if (species0 != -1) {
        place = sub_0208020c(sub_020306dc(species0));
        if (sActorScreen == 0) {
            actor = func_021FD930(0, 0x40);
            if (actor != 0) {
                actor->x = x0 + place->x;
                actor->y = y0 + place->y;
            }
        } else {
            actor = func_021FD930(0, 0);
            if (actor != 0) {
                actor->x = x0 + place->x;
                actor->y = y0 + place->y;
            }
        }
    }
    if (species1 == -1) {
        return;
    }
    place = sub_0208020c(sub_020306dc(species1));
    if (sActorScreen == 0) {
        actor = func_021FD930(1, 0x40);
        if (actor == 0) {
            return;
        }
        actor->x = x1 + place->x;
        actor->y = y1 + place->y;
        return;
    }
    actor = func_021FD930(1, 0);
    if (actor == 0) {
        return;
    }
    actor->x = x1 + place->x;
    actor->y = y1 + place->y;
}

void func_ov08_02285F18(void)
{
    u8 f = sActorFlags;

    if (f & 1) {
        return;
    }
    sActorFlags = f | 1;
    if (sActorScreen == 0) {
        sub_021fc63c(-1, 0x1E0);
    } else {
        sub_021fc63c(0x1E0, -1);
    }
}

void func_ov08_02285F64(void)
{
    u8 f = sActorFlags;

    if (!(f & 1)) {
        return;
    }
    if ((f & 2) || (f & 4)) {
        sub_021fd070(0x40);
        sub_021fd070(0);
        sActorFlags &= ~1;
    }
    sActorFlags &= ~6;
    sub_021fd194();
}

void func_ov08_02285FC4(u8 v)
{
    sActorScreen = v;
}

void func_ov08_02285FD4(void)
{
    sTurnAngle = -90;
    sTurnSpeed = 1;
    sTurnState = 0;
}

void func_ov08_02285FF8(void)
{
    sTurnAngle = 0;
    sTurnSpeed = 0;
}

void func_ov08_02286010(void)
{
    sub_021fd070(0);
    sub_021fd194();
    sTurnState = 6;
}

#define PI 3.14159265f
#define SIN_DEG(deg) ((float)sub_0202541c(PI * (deg) / 180.0f))

/* swings the two Digimon in and out in turn, faster and faster; with b = -1 brings a in */
s32 func_ov08_02286034(s32 a, s32 b)
{
    s32 angle = sTurnAngle;
    s32 xa = 128.0f + 256.0f * SIN_DEG(angle);
    s32 xb = 128.0f + 256.0f * SIN_DEG(angle);
    Place *place;
    Actor *actor;
    s32 id;
    s32 speed = sTurnSpeed;

    sTurnAngle += speed / 10;
    if (speed < 100) {
        sTurnSpeed = speed + 1;
    }

    if (b != -1) {
        if (sTurnState == 0) {
            sub_021fc63c(0x200, -1);
            sTurnState++;
        } else if (sTurnState == 1) {
            id = sub_020306dc(a);
            place = sub_0208020c(id);
            if (place != 0) {
                sub_021fc7d0(id, xa + place->x, place->y + 0x38, 0, 0, 0, 0, 0, 0);
                sub_021fd8f4(0, 0x10, 0);
                sub_021fec18(0, 0, 0);
            }
            sTurnState++;
        } else if (sTurnState == 2) {
            place = sub_0208020c(sub_020306dc(a));
            if (place != 0) {
                actor = func_021FD930(0, 0);
                if (actor != 0) {
                    actor->x = xa + place->x;
                    actor->y = place->y + 0x38;
                }
                if (sTurnAngle > 90) {
                    sub_02061c68();
                    sub_021fd070(0);
                    sTurnState++;
                    sTurnAngle = -90;
                }
            }
        } else if (sTurnState == 3) {
            id = sub_020306dc(b);
            place = sub_0208020c(id);
            if (place != 0) {
                sub_021fc7d0(id, xb + place->x, place->y + 0x38, 0, 0, 0, 0, 0, 0);
                sub_021fd8f4(0, 0x10, 0);
                sub_021fec18(0, 0, 0);
            }
            sTurnState++;
        } else if (sTurnState == 4) {
            place = sub_0208020c(sub_020306dc(b));
            if (place != 0) {
                actor = func_021FD930(0, 0);
                if (actor != 0) {
                    actor->x = xb + place->x;
                    actor->y = place->y + 0x38;
                }
                if (sTurnAngle > 90) {
                    sub_02061c68();
                    sub_021fd070(0);
                    sTurnState = 1;
                    sTurnAngle = -90;
                }
            }
        }
    } else {
        if (sTurnState == 0) {
            sub_021fc63c(0x200, -1);
            sTurnAngle = -90;
            sTurnSpeed = 100;
            sTurnState++;
        } else if (sTurnState == 1) {
            id = sub_020306dc(a);
            place = sub_0208020c(id);
            if (place != 0) {
                s32 x = 128.0f * SIN_DEG(sTurnAngle);

                sub_021fc7d0(id, x + place->x, place->y + 0x90, 0, 0, 0, 0, 0, 0);
                sub_021fd8f4(0, 0x10, 0);
                sub_021fec18(0, 2, 0);
            }
            sTurnState++;
        } else if (sTurnState == 2) {
            s32 x;

            if (sTurnAngle < 90) {
                sTurnAngle++;
            } else {
                sTurnAngle = 90;
            }
            place = sub_0208020c(sub_020306dc(a));
            x = 128.0f * SIN_DEG(sTurnAngle);
            actor = func_021FD930(0, 0);
            if (actor != 0) {
                actor->x = x + place->x;
                actor->y = place->y + 0x38;
            }
        }
    }
    return 0;
}

void func_ov08_0228653C(void)
{
    sub_02067828();
}

void func_ov08_02286548(void)
{
    sub_02069fc8(0);
    sub_02069dc8(0);
    sub_02067c30();
}

void func_ov08_02286564(Scene *o, DigimonData *digimon)
{
    StatsPanel r;
    WindowInfo *info = sub_0204fbdc(o->windows[1]);

    if (digimon == 0) {
        sub_02069fc8(0);
        sub_02069dc8(0);
        return;
    }
    r.h4 = 5;
    r.h8 = 1;
    r.window = o->windows[1];
    r.h2 = 1;
    r.h6 = 1;
    r.digimon = digimon;
    r.h10 = 9;
    r.h18 = 0;
    r.h1a = 0;
    r.h1c = 0;
    r.h1e = 0;
    r.h20 = 0;
    r.h22 = 0;
    r.h12 = 8;
    r.h14 = 7;
    r.h16 = 6;
    r.h24 = info->unk2;
    r.h26 = info->unk8;
    r.h28 = 2;
    r.b2c = 0;
    r.h2a = 0;
    sub_02069768(0, &r);
}

void func_ov08_02286630(DigimonData *digimon)
{
    sub_0206a030(0, digimon);
}

void func_ov08_02286644(void)
{
    sub_02067828();
}

void func_ov08_02286650(void)
{
    sub_02068e00(1);
    sub_02068ce0(1);
    sub_02069fc8(0);
    sub_02069dc8(0);
    sub_02067c30();
}

void func_ov08_0228667C(Scene *o, DigimonData *digimon)
{
    TraitPanel r2;
    StatsPanel r;
    WindowInfo *info = sub_0204fbdc(o->windows[0]);

    if (digimon == 0) {
        sub_02069fc8(0);
        sub_02069dc8(0);
    } else {
        r.h4 = 5;
        r.h8 = 1;
        r.window = o->windows[0];
        r.h2 = 1;
        r.h6 = 1;
        r.digimon = digimon;
        r.h10 = 9;
        r.h18 = 0;
        r.h1a = 0;
        r.h1c = 0;
        r.h1e = 0;
        r.h20 = 0;
        r.h22 = 1;
        r.h12 = 8;
        r.h14 = 7;
        r.h16 = 6;
        r.h24 = info->unk2;
        r.h26 = info->unk8;
        r.h28 = 2;
        r.b2c = 0;
        r.h2a = 1;
        sub_02069768(0, &r);
    }
    info = sub_0204fbdc(o->windows[1]);
    if (digimon == 0) {
        sub_02068e00(1);
        sub_02068ce0(1);
        return;
    }
    r2.window = o->windows[1];
    r2.h2 = 1;
    r2.h4 = 1;
    r2.digimon = digimon;
    r2.hc = 5;
    r2.he = 4;
    r2.h12 = 2;
    r2.h14 = 3;
    r2.h16 = 0;
    r2.h18 = 0;
    r2.h1a = 0;
    r2.h1c = 0;
    r2.h1e = 0;
    r2.h20 = 1;
    r2.h22 = info->unk2;
    r2.h24 = info->unk8;
    r2.h26 = 2;
    r2.h28 = 1;
    sub_020688c0(1, &r2);
}

void func_ov08_022867E4(Scene *o, s32 on)
{
    if (on == 0) {
        sub_02049bc8(0);
        sub_02049c0c(0);
        sub_0207f990(&o->scroll34);
        sub_0207f990(&o->scroll4c);
        sub_0207f990(&o->scroll1c);
        sub_0204d430(o->unk8c);
        sub_0204d444(o->unk84);
        sub_0204a8e0(2, 0, 0, 0x20, 0x18, 0);
        sub_0204a8e0(3, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(2, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(3, 0, 0, 0x20, 0x18, 0);
        return;
    }
    sub_02049bc8(0x1F);
    sub_02049c0c(0x1B);
    sub_0204a8e0(2, 0, 0, 0x20, 0x18, 0);
    sub_0204a8e0(3, 0, 0, 0x20, 0x18, 0);
    sub_0204a984(2, 0, 0, 0x20, 0x18, 0);
    sub_0204a984(3, 0, 0, 0x20, 0x18, 0);
    sub_0207f158(&o->scroll1c, 0x7F, 3, 3);
    sub_0207f158(&o->scroll4c, 0x6A, 2, 4);
    sub_0207f194(&o->scroll34, 0x7F, 3, 3);
    o->unk84 = sub_0204d1b0(0x32, 0xE, 3, 1, 0x2710);
    o->unk8c = sub_0204d180(0x32, 0xE, 3, 1, 0x2710);
}

void func_ov08_022869D0(Scene *o, s32 on)
{
    if (on == 0) {
        sub_02049bc8(0);
        sub_02049c0c(0);
        sub_0207f990(&o->scroll34);
        sub_0204d444(o->unk84);
        sub_0204a8e0(2, 0, 0, 0x20, 0x18, 0);
        sub_0204a8e0(3, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(2, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(3, 0, 0, 0x20, 0x18, 0);
        sub_0204b6bc(1, 1, 1, 1, 1);
        sub_0204b738(1, 1, 1, 1, 1);
        GX_SetDispSelect(1);
        sub_02001fcc(1);
        sub_020016d8(4);
        sub_02001e60(2);
        sub_0200165c(8);
        sub_02000e3c(1, 0, 0);
        sub_02000e20(0);
        GX_SetOBJVRamModeChar(0x200010);
        GXS_SetOBJVRamModeChar(0x200010);
        sub_02049bc8(0x1F);
        sub_02049c0c(0x1F);
        sub_02049d94(0, 1, 2, 3);
        sub_02049e24(0, 1, 2, 3);
        GX_SetBGScrOffset(0);
        GX_SetBGCharOffset(0);
        sub_02001d4c(0x10);
        sub_02001c94(0x20);
        sub_020015d0(0x80);
        sub_02001544(0x100);
        reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4004;
        reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x420C;
        reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x4414;
        reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x4618;
        reg_G2_BG0CNT = (reg_G2_BG0CNT & 0x43) | 0x4004;
        reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x420C;
        reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x4414;
        reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x4618;
    } else {
        sub_02049bc8(0x1F);
        sub_02049c0c(0x1F);
        sub_0204a8e0(2, 0, 0, 0x20, 0x18, 0);
        sub_0204a8e0(3, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(2, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(3, 0, 0, 0x20, 0x18, 0);
        sub_0207f194(&o->scroll34, 0x7F, 3, 3);
        o->unk84 = sub_0204d1b0(0x32, 0xE, 3, 1, 0x2710);
    }
}

void func_ov08_02286D40(Scene *o, s32 on)
{
    if (on == 0) {
        sub_02049bc8(0);
        sub_02049c0c(0);
        sub_0207f990(&o->scroll1c);
        sub_0207f990(&o->scroll34);
        sub_0204d430(o->unk8c);
        sub_0204d444(o->unk84);
        sub_0204a8e0(2, 0, 0, 0x20, 0x18, 0);
        sub_0204a8e0(3, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(2, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(3, 0, 0, 0x20, 0x18, 0);
        return;
    }
    sub_02049bc8(0x1B);
    sub_02049c0c(0x1B);
    sub_0204a8e0(2, 0, 0, 0x20, 0x18, 0);
    sub_0204a8e0(3, 0, 0, 0x20, 0x18, 0);
    sub_0204a984(2, 0, 0, 0x20, 0x18, 0);
    sub_0204a984(3, 0, 0, 0x20, 0x18, 0);
    sub_0207f158(&o->scroll1c, 0x7F, 3, 3);
    sub_0207f194(&o->scroll34, 0x7F, 3, 3);
    o->unk84 = sub_0204d1b0(0x32, 0xE, 3, 1, 0x2710);
    o->unk8c = sub_0204d180(0x32, 0xE, 3, 1, 0x2710);
}

void func_ov08_02286F10(Scene *o, s32 on)
{
    if (on == 0) {
        sub_02049bc8(0);
        sub_02049c0c(0);
        sub_0207f990(&o->scroll34);
        sub_0207f990(&o->scroll1c);
        sub_0204d430(o->unk8c);
        sub_0204d444(o->unk84);
        sub_0204a8e0(2, 0, 0, 0x20, 0x18, 0);
        sub_0204a8e0(3, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(2, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(3, 0, 0, 0x20, 0x18, 0);
        return;
    }
    sub_02049bc8(0x1F);
    sub_02049c0c(0x1F);
    sub_0204a8e0(2, 0, 0, 0x20, 0x18, 0);
    sub_0204a8e0(3, 0, 0, 0x20, 0x18, 0);
    sub_0204a984(2, 0, 0, 0x20, 0x18, 0);
    sub_0204a984(3, 0, 0, 0x20, 0x18, 0);
    sub_0207f158(&o->scroll1c, 0x7F, 3, 3);
    sub_0207f194(&o->scroll34, 0x7F, 3, 3);
    o->unk84 = sub_0204d1b0(0x32, 0xE, 3, 1, 0x2710);
    o->unk8c = sub_0204d180(0x32, 0xE, 3, 1, 0x2710);
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);
}

void func_ov08_02287108(Scene *o)
{
    switch (o->step) {
    case 0:
        sub_0202eb88(0xD);
        sub_02049d94(0, 1, 2, 3);
        sub_02049e24(0, 1, 2, 3);
        sActorFlags = 0;
        sub_0204b62c(0, 0, 0);
        sub_0204b62c(1, 0, 0);
        sub_0204b62c(2, 0, 0);
        sub_0204b62c(3, 0, 0);
        sub_0204b64c(0, 0, 0);
        sub_0204b64c(1, 0, 0);
        sub_0204b64c(2, 0, 0);
        sub_0204b64c(3, 0, 0);
        o->mainPalettes[0] = sub_0204ef08(2, -1, 0);
        o->mainPalettes[3] = sub_0204ef08(5, -1, 0);
        o->mainPalettes[4] = sub_0204ef08(1, -1, 0);
        o->mainPalettes[1] = sub_0204ef08(0, -1, 1);
        o->mainPalettes[2] = sub_0204ef08(4, -1, 2);
        o->subPalettes[0] = sub_0204edbc(2, -1, 0);
        o->subPalettes[3] = sub_0204edbc(5, -1, 0);
        o->subPalettes[4] = sub_0204edbc(1, -1, 0);
        o->subPalettes[1] = sub_0204edbc(0, -1, 1);
        o->subPalettes[2] = sub_0204edbc(4, -1, 2);
        sub_0204e848(0, 1);
        sub_0204e82c(0, 1);
        o->open[3] = 0;
        o->open[2] = 0;
        o->open[1] = 0;
        o->open[0] = 0;
        o->unkd9 = 0;
        o->status = 0;
        o->state = 0;
        o->step = 1;
        o->next = 0;
        break;
    case 1:
        o->status = 1;
        o->step = 0;
        break;
    }
}

void func_ov08_02287308(Scene *o)
{
    switch (o->step) {
    case 0:
        func_ov08_02287528(0, 2, 0);
        func_ov08_02287528(1, 2, 0);
        o->timer = 0x20;
        o->step = o->step + 1;
        break;
    case 1:
        if (o->timer != 0) {
            o->timer = o->timer - 1;
            return;
        }
        sub_020cc730();
        func_ov08_022859B0(o);
        sub_0207ac0c();
        sub_0207ac30();
        sub_02061c68();
        sub_02061c88();
        sub_0204f2b0(o->subPalettes[2]);
        sub_0204f2b0(o->subPalettes[1]);
        sub_0204f2b0(o->subPalettes[4]);
        sub_0204f2b0(o->subPalettes[3]);
        sub_0204f2b0(o->subPalettes[0]);
        sub_0204f2bc(o->mainPalettes[2]);
        sub_0204f2bc(o->mainPalettes[1]);
        sub_0204f2bc(o->mainPalettes[4]);
        sub_0204f2bc(o->mainPalettes[3]);
        sub_0204f2bc(o->mainPalettes[0]);
        if (o->next == 0) {
            sub_0204bf00();
            o->status = 3;
            g_021F7C24 = 0x40;
            sub_020823d8(sub_0208245c());
            sub_02049bc8(0x1F);
            sub_02049c0c(0x1F);
            return;
        }
        if (o->next == 1) {
            o->status = 4;
            o->step = 0;
            return;
        }
        if (o->next == 2) {
            o->status = 5;
            o->step = 0;
        }
        break;
    }
}

void func_ov08_0228745C(s32 screen, s16 b, u16 c)
{
    if (screen == 0) {
        sub_0204cca4(0, 0x100, c, 0, b);
        sub_0204cca4(0x900, 0x100, c, 0, b);
        sub_0204cca4(0x100, 0x7FD, c, 0, b);
        sub_0204cca4(0xA00, 0x7FD, c, 0, b);
        return;
    }
    sub_0204cd00(0, 0x100, c, 0, b);
    sub_0204cd00(0x900, 0x100, c, 0, b);
    sub_0204cd00(0x100, 0x7FD, c, 0, b);
    sub_0204cd00(0xA00, 0x7FD, c, 0, b);
}

void func_ov08_02287528(s32 screen, s16 b, u16 c)
{
    if (screen == 0) {
        sub_0204cd5c(0, 0x100, c, 0, b);
        sub_0204cd5c(0x900, 0x100, c, 0, b);
        sub_0204cd5c(0x100, 0x7FD, c, 0, b);
        sub_0204cd5c(0xA00, 0x7FD, c, 0, b);
        return;
    }
    sub_0204cdb4(0, 0x100, c, 0, b);
    sub_0204cdb4(0x900, 0x100, c, 0, b);
    sub_0204cdb4(0x100, 0x7FD, c, 0, b);
    sub_0204cdb4(0xA00, 0x7FD, c, 0, b);
}

/* message i, with the species' name and stage put in (-1 = without) */
u16 *func_ov08_022875F4(s32 i, s32 species)
{
    TextIds t = sTextIds;
    u16 *r = sub_0203df2c(t.v[i]);

    if (species != -1) {
        sub_0203db84(0, sub_0203d720(species));
        sub_0203db84(1, sub_0203dd40(sub_02030714(species)));
    }
    return sub_0203c5e8(r);
}

void func_ov08_02287698(Scene *o)
{
    s32 tmp;
    s32 ret;
    u8 st;

    sub_020cc61c();
    st = o->step;
    if (st == 0) {
        o->state = 0;
        o->step = 1;
        sub_0204becc(0x1f);
        return;
    }
    if (st == 1) {
        ret = func_ov08_02287BA8(o);
        if (ret == 0xff) {
            o->status = 2;
            o->step = 0;
            o->state = 0;
            func_ov08_0228BA68();
            return;
        }
        if (ret == 1) {
            o->status = 2;
            o->step = 0;
            o->state = 0;
            o->next = 1;
            return;
        }
        if (ret == 2) {
            o->step = 0x32;
            o->state = 0;
            return;
        }
        if (ret != 3) {
            return;
        }
        o->slot = -1;
        o->partner = -1;
        o->step = 0xa;
        o->state = 0;
        o->options = 0;
        return;
    }
    if (st == 0xa) {
        ret = func_ov08_02288448(o);
        if (ret == 0xff) {
            o->step = 1;
            o->state = 0;
            return;
        }
        if (ret == 1) {
            o->step = 0x1e;
            o->state = 0;
            return;
        }
        if (ret == 2) {
            o->step = 0x28;
            o->state = 0;
            return;
        }
        if (ret != 3) {
            return;
        }
        o->step = 0x29;
        o->state = 0;
        sub_0201a0e8(&sResult, &g_021357C8.digimon[o->slot], sizeof(DigimonData));
        ret = sub_02285748(&g_021357C8.digimon[o->slot]);
        sub_02031dcc(&sResult, ret, &tmp);
        return;
    }
    if (st == 0x1e) {
        ret = func_ov08_02288E80(o);
        if (ret == 0xff) {
            o->step = 0xa;
            o->state = 0;
            return;
        }
        if (ret != 1) {
            return;
        }
        o->step = 0x1f;
        o->state = 0;
        o->changed = 0;
        sub_0201a0e8(&sResult, &g_021357C8.digimon[o->slot], sizeof(DigimonData));
        ret = sub_02285148(&sResult, &g_021357C8.digimon[o->partner]);
        if (ret != -1) {
            sub_022852fc(&sResult, &g_021357C8.digimon[o->partner], (u16)ret);
            o->changed = 1;
            return;
        }
        sub_02284288(&sResult, &g_021357C8.digimon[o->partner]);
        o->changed = 0;
        return;
    }
    if (st == 0x1f) {
        ret = func_ov08_02289318(o);
        if (ret == 0xff) {
            o->step = 0x1e;
            o->state = 0;
            return;
        }
        if (ret != 1) {
            return;
        }
        o->step = 0x20;
        o->state = 0;
        return;
    }
    if (st == 0x20) {
        o->step = 0x21;
        return;
    }
    if (st == 0x21) {
        ret = func_ov08_022898B4(o);
        if (ret == 0) {
            return;
        }
        if (o->changed == 0) {
            o->step = 1;
            o->state = 0;
            return;
        }
        o->step = 0x3c;
        o->state = 0;
        return;
    }
    if (st == 0x28) {
        ret = func_ov08_0228A078(o);
        if (ret == 0xff) {
            o->step = 0xa;
            o->state = 0;
            return;
        }
        if (ret != 1) {
            return;
        }
        o->step = 0x29;
        o->state = 0;
        func_ov08_0228BB30(o);
        return;
    }
    if (st == 0x29) {
        ret = func_ov08_02289318(o);
        if (ret == 0xff) {
            if (o->options & 2) {
                o->step = 0x28;
            } else {
                o->step = 0xa;
            }
            o->state = 0;
            return;
        }
        if (ret != 1) {
            return;
        }
        o->step = 0x2a;
        o->state = 0;
        return;
    }
    if (st == 0x2a) {
        if (func_ov08_0228AE7C(o) == 0) {
            return;
        }
        o->step = 0x3c;
        o->state = 0;
        return;
    }
    if (st == 0x32) {
        ret = func_ov08_0228AA34(o);
        if (ret == 0xff) {
            o->step = 1;
            o->state = 0;
            return;
        }
        if (ret != 1) {
            return;
        }
        o->status = 2;
        o->step = 0;
        o->state = 0;
        o->next = 2;
        return;
    }
    if (st == 0x3c) {
        o->nameState = 0;
        o->step = 0x3d;
        return;
    }
    if (st == 0x3d) {
        if (func_ov08_0228BC44(o) != 1) {
            return;
        }
        o->step = 1;
        o->state = 0;
        return;
    }
}

static float sUnkBBC = 1.0f;                /* 0x02296BBC: stored, never read */

/* the main menu */
s32 func_ov08_02287BA8(Scene *o)
{
    s32 ret = 0;
    u8 key;
    s32 r;
    u8 low;

    if (o->state == 0) {
        func_ov08_022867E4(o, 1);
        sub_020cc730();
        sub_020cc4c8(sMenuSprites, 6);
        o->timer = 0x20;
        func_ov08_022857B4(o, 0, 2, 0x6D, 0, 0, 0, 0, 0x20, 6, 0, 5);
        func_ov08_022857B4(o, 1, 1, 0x64, 0, 0, 0, 0, 0x20, 6, 0x34, 5);
        func_ov08_022859F4(o, 1, 2, 1, 0x1A, 0, 0x80, sub_0203d714(&g_0228BF28,1));
        func_ov08_022857B4(o, 0, 0, 0x64, 0, 0x11, 0, 0, 0x20, 6, 0x34, 7);
        func_ov08_022859F4(o, 0, 2, 1, 0x1A, 0, 0x80, sub_0203d714(&g_0228BF28,0));
        o->slot = -1;
        o->partner = -1;
        func_ov08_0228745C(0, 2, 0);
        func_ov08_0228745C(1, 2, 0);
        o->x0 = -256;
        o->x1 = -272;
        o->x2 = -288;
        sub_020cc7e0(1, 1);
        sub_020cc7e0(2, 1);
        sub_020cc7e0(3, 1);
        sub_020cc7b4(1, 1);
        sub_020cc7e0(4, 1);
        sub_020cc7e0(5, 1);
        o->state = 1;
    } else if (o->state == 1) {
        if (o->timer == 0x1F) {
            sub_020603a0();
            sub_020cc1c4(0x10);
        }
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        o->choice = 0;
        o->state = 2;
    } else if (o->state == 2) {
        r = sub_02055d70(sMenuAreas, 5);
        key = 0xFF;
        if ((r >> 8) != 0xFF) {
            key = r >> 8;
            if (key <= 2) {
                o->choice = key;
                key = 4;
            }
        } else {
            low = r & 0xFF;
            if (low != 0xFF) {
                key = low;
                if (low <= 2) {
                    if (o->choice != low) {
                        sub_0204bfa4(0);
                    }
                    o->choice = key;
                }
                key = 0xFE;
            } else if (sub_02080abc() & 1) {
                key = 4;
            } else if (sub_02080abc() & 2) {
                key = 3;
            }
        }
        if (o->x0 < 0) {
            o->x0 += 8;
        }
        if (o->x1 < 0) {
            o->x1 += 8;
        }
        if (o->x2 < 0) {
            o->x2 += 8;
        }
        sub_020cc81c(1, (s16)(o->x0 + 0x80), 0x38);
        sub_020cc81c(2, (s16)(o->x1 + 0x80), 0x58);
        sub_020cc81c(3, (s16)(o->x2 + 0x80), 0x78);

        if (o->x0 + o->x1 + o->x2 == 0) {
            if (key == 4) {
                sub_0204bfa4(1);
                o->state = 3;
            } else if (key == 3) {
                o->state = 0xA;
                o->timer = 0;
                sub_0204bfa4(3);
            } else {
                if (sub_02080aec() & 0x40) {
                    if (o->choice == 0) {
                        o->choice = 3;
                    }
                    o->choice--;
                    func_ov08_022859F4(o, 1, 2, 1, 0x1A, 0, 0x80, sub_0203d714(&g_0228BF28, o->choice + 1));
                    sub_0204bfa4(0);
                } else if (sub_02080aec() & 0x80) {
                    o->choice++;
                    if (o->choice == 3) {
                        o->choice = 0;
                    }
                    func_ov08_022859F4(o, 1, 2, 1, 0x1A, 0, 0x80, sub_0203d714(&g_0228BF28, o->choice + 1));
                    sub_0204bfa4(0);
                }
            }
        }

        if ((sub_02080aec() & 0x40) || (sub_02080aec() & 0x80) || key == 0xFE) {
            if (o->choice == 0) {
                sub_020cc7b4(1, 1);
                sub_020cc7b4(2, 2);
                sub_020cc7b4(3, 4);
            } else if (o->choice == 1) {
                sub_020cc7b4(1, 0);
                sub_020cc7b4(2, 3);
                sub_020cc7b4(3, 4);
            } else if (o->choice == 2) {
                sub_020cc7b4(1, 0);
                sub_020cc7b4(2, 2);
                sub_020cc7b4(3, 5);
            }
        }
        if (key == 0xFE && o->choice != 0xFF) {
            func_ov08_022859F4(o, 1, 2, 1, 0x1A, 0, 0x80, sub_0203d714(&g_0228BF28, o->choice + 1));
        }
    } else if (o->state == 3) {
        sub_020cc7e0(4, 0);
        sub_020cc7e0(5, 0);
        o->timer = 0;
        o->state = 4;
    } else if (o->state == 4) {
        o->timer++;
        if (o->timer > 1) {
            o->x0 += 8;
        }
        if (o->timer > 3) {
            o->x1 += 8;
        }
        if (o->timer > 5) {
            o->x2 += 8;
        }
        sub_020cc81c(1, (s16)(o->x0 + 0x80), 0x38);
        sub_020cc81c(2, (s16)(o->x1 + 0x80), 0x58);
        sub_020cc81c(3, (s16)(o->x2 + 0x80), 0x78);
        if (o->x2 > 0x100) {
            func_ov08_02287528(0, 2, 0);
            func_ov08_02287528(1, 2, 0);
            o->state = 5;
            o->timer = 0x20;
        }
    } else if (o->state == 5) {
        o->state = 6;
    } else if (o->state == 6) {
        if (o->timer != 0) {
            o->timer--;
            return ret;
        }
        sub_020cc214(o->timer);
        func_ov08_0228597C(o, 0);
        func_ov08_0228597C(o, 1);
        func_ov08_0228597C(o, 2);
        sub_020cc7e0(1, 0);
        sub_020cc7e0(2, 0);
        sub_020cc7e0(3, 0);
        o->state = 7;
    } else if (o->state == 7) {
        sub_020604e8();
        sub_020cc730();
        func_ov08_022867E4(o, 0);
        if (o->choice == 0xFF) {
            ret = 0xFF;
        } else if (o->choice == 0) {
            ret = 1;
        } else if (o->choice == 1) {
            ret = 2;
        } else if (o->choice == 2) {
            sub_020cc730();
            sub_020cc4c8(sItemSprites, 0xB);
            ret = 3;
        }
    } else if (o->state == 0xA) {
        sub_020cc7e0(4, 0);
        sub_020cc7e0(5, 0);
        sub_0202c1ec(sub_0203d714(&g_0228BF28, 0x1F), 1, 0xE, 5, 0);
        o->state = 0xB;
    } else if (o->state == 0xB) {
        r = sub_0202cbc4();
        if (r != -1) {
            if (r == 0x270F || r == 1) {
                o->state = 2;
                o->timer = 0;
                sub_020cc7e0(4, 1);
                sub_020cc7e0(5, 1);
            } else {
                o->state = 3;
                o->timer = 0;
                o->choice = 0xFF;
            }
            sub_0202cb34();
        }
    }

    return ret;
}

/* picks the Digimon and what to do with it */
s32 func_ov08_02288448(Scene *o)
{
    static s32 active = 0;                  /* +2C: set, never read */
    static s32 chosen = 0;                  /* +54 */
    static DigimonData *shown = 0;              /* +44 */
    u16 tab[4][16] = {
        { 0x23, 0x2d, 0x20, 0, 0x23, 0x42, 0x40, 0x42, 0x4f, 0x48, 0x45, 0x4f, 0x3e, 0xffff, 0, 0 },
        { 0x20, 0x4b, 0x46, 0x48, 0x4b, 0xffff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0x21, 0x3a, 0x3c, 0x44, 0xffff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0x20, 0x4b, 0x46, 0x48, 0x4b, 0xffff, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
    };
    static s32 answer = 0;                  /* +58 */
    s32 ret;
    DigimonData *ent;
    u8 act;
    s32 r;
    u8 low;

    if (o->timer != 0) {
        o->timer = o->timer - 1;
        return 0;
    }
    if (o->state == 0) {
        sub_0202a610(2);
        func_ov08_02286D40(o, 1);
        func_ov08_0228BAA4();
        func_ov08_022857B4(o, 0, 0, 0x64, 0, 0, 0, 0, 0x20, 6, 0x28, 5);
        func_ov08_022859F4(o, 0, 2, 1, 0x14, 0, 0x80, sub_0203d714(&g_0228BF28,4));
        func_ov08_0228745C(0, 2, 0);
        func_ov08_0228745C(1, 2, 0);
        o->state = o->state + 1;
        o->timer = 0x20;
        shown = 0;
        answer = 0;
    } else if (o->state == 1) {
        if (o->timer != 0) {
            o->timer = o->timer - 1;
            return 0;
        }
        func_ov08_02285FC4(1);
        func_ov08_02285F18();
        sListParams.pages = 1;
        sListParams.page = 0;
        sListParams.sort = 0;
        sListParams.cursor = 0;
        sListParams.top = 0;
        sListParams.row = 0;
        sListParams.selected = 0;
        sub_020e8fec(sListParams, 4, 5, 0);
        ent = sub_020e9400();
        func_ov08_022857B4(o, 0, 1, 0x62, 0, 6, 0, 0, 0xf, 0x10, 0, 6);
        func_ov08_0228653C();
        if (ent != 0 && ent->species != -1) {
            func_ov08_02286564(o, ent);
        }
        active = 1;
        sRedraw = 1;
        o->state = 2;
    } else if (o->state == 2) {
        if (o->timer == 0) {
            ent = sub_020e9400();
            if (shown != ent && ent->species != -1) {
                func_ov08_02286630(ent);
                func_ov08_02285D98();
                sRedraw = 1;
                func_ov08_02285AB4(o, ent->species, -1, 0xc0, 0xa8, 0, 0);
                shown = ent;
            }
            r = sub_020e9320();
            answer = r;
            if (r == 1) {
                o->slot = func_ov08_0228BC0C(ent);
                sub_020e9330(1);
                o->state = 5;
            } else if (r == 2) {
                o->slot = -1;
                o->state = 3;
            }
        }
    } else if (o->state == 3) {
        sub_020e92e4();
        func_ov08_02286548();
        func_ov08_02285D98();
        func_ov08_02285F64();
        func_ov08_0228597C(o, 1);
        func_ov08_0228597C(o, 0);
        sub_0202a610(1);
        func_ov08_02287528(0, 2, 0);
        func_ov08_02287528(1, 2, 0);
        o->timer = 0x20;
        o->state = 4;
    } else if (o->state == 4) {
        if (sub_020e9304() != 0) {
            func_ov08_02286D40(o, 0);
            sub_020cc730();
            sub_020cc4c8(sMenuSprites, 6);
            ret = 0xff;
            func_ov08_0228BA68();
        }
    } else if (o->state == 5) {
        func_ov08_02285898(o, 1, 3, 0x9f, 0x13, 9, 0, 0x15, 0xa, 8, 0x48, 8);
        func_ov08_0228B81C(o);
        if (o->options & 1) {
            func_ov08_02285A4C(o, 3, 2, 1, 7, 0xa, 0x80, tab[0]);
        } else {
            func_ov08_02285A4C(o, 3, 2, 1, 7, 0xa, 0x40, tab[0]);
        }
        if ((o->options & 6) == 0) {
            func_ov08_02285A4C(o, 3, 2, 3, 7, 0x1c, 0x40, tab[1]);
        }
        if (o->options & 4) {
            func_ov08_02285A4C(o, 3, 2, 3, 7, 0x1c, 0x80, tab[3]);
        }
        if (o->options & 2) {
            func_ov08_02285A4C(o, 3, 2, 3, 7, 0x1c, 0x80, tab[1]);
        }
        func_ov08_02285A4C(o, 3, 2, 5, 7, 0x2e, 0x80, tab[2]);
        o->action = 0;
        sub_020cc7e0(9, 1);
        sub_020cc7e0(0xa, 1);
        sub_020cc7b4(9, 0);
        sub_020cc7b4(0xa, 2);
        sub_020cc81c(9, 0xa0, o->action * 16 + 0x50);
        sub_020cc81c(0xa, 0xe0, o->action * 16 + 0x50);
        chosen = 0;
        o->state = 6;
    } else if (o->state == 6) {
        r = sub_02055d70(sActionAreas, 3);
        act = 0xff;
        if ((r >> 8) != 0xff) {
            o->action = r >> 8;
            act = 4;
        } else {
            low = r & 0xff;
            if (low != 0xff) {
                act = low;
                if (low < 3) {
                    if (o->action != low) {
                        sub_0204bfa4(0);
                    }
                    o->action = act;
                }
                act = 0xfe;
            } else if (sub_02080abc() & 1) {
                act = 4;
            } else if (sub_02080abc() & 2) {
                act = 3;
            }
        }
        if (act == 4) {
            if (o->action == 0 && (o->options & 1)) {
                func_ov08_0228597C(o, 3);
                sub_020cc730();
                sub_020cc4c8(sItemSprites, 0xb);
                o->state = 8;
                sub_020cc7e0(9, 0);
                sub_020cc7e0(0xa, 0);
                sub_0204bfa4(1);
                chosen = 1;
            } else if (o->action == 1 && (o->options & 2)) {
                func_ov08_0228597C(o, 3);
                sub_020cc730();
                sub_020cc4c8(sItemSprites, 0xb);
                sub_020cc7e0(9, 0);
                sub_020cc7e0(0xa, 0);
                o->state = 8;
                sub_0204bfa4(1);
                chosen = 1;
            } else if (o->action == 1 && (o->options & 4)) {
                func_ov08_0228597C(o, 3);
                sub_020cc730();
                sub_020cc4c8(sItemSprites, 0xb);
                sub_020cc7e0(9, 0);
                sub_020cc7e0(0xa, 0);
                o->state = 8;
                sub_0204bfa4(1);
                chosen = 1;
            } else if (o->action == 2) {
                func_ov08_0228597C(o, 3);
                sub_020cc7e0(9, 0);
                sub_020cc7e0(0xa, 0);
                o->state = 7;
                sub_0204bfa4(1);
                chosen = 1;
            } else {
                sub_0204bfa4(4);
            }
        } else if (act == 3) {
            func_ov08_0228597C(o, 3);
            sub_020cc7e0(9, 0);
            sub_020cc7e0(0xa, 0);
            o->state = 7;
            sub_0204bfa4(3);
        } else if ((sub_02080aec() & 0x40) && chosen == 0) {
            if (o->action == 0) {
                o->action = 2;
            } else {
                o->action = o->action - 1;
            }
            sub_0204bfa4(0);
        } else if ((sub_02080aec() & 0x80) && chosen == 0) {
            if (o->action >= 2) {
                o->action = 0;
            } else {
                o->action = o->action + 1;
            }
            sub_0204bfa4(0);
        }
        if (((sub_02080aec() & 0xc0) && chosen == 0) || act == 0xfe) {
            sub_020cc81c(9, 0xa0, o->action * 16 + 0x50);
            sub_020cc81c(0xa, 0xe0, o->action * 16 + 0x50);
        }
    } else if (o->state == 7) {
        sub_020e9330(2);
        o->state = 2;
    } else if (o->state == 8) {
        func_ov08_02287528(0, 2, 0);
        func_ov08_02287528(1, 2, 0);
        o->timer = 0x20;
        o->state = 9;
    } else if (o->state == 9) {
        sub_020e92e4();
        func_ov08_02286548();
        func_ov08_02285D98();
        func_ov08_02285F64();
        func_ov08_0228597C(o, 1);
        func_ov08_0228597C(o, 0);
        func_ov08_02286D40(o, 0);
        o->state = 0;
        if (o->action == 0) {
            ret = 1;
        } else if (o->options & 2) {
            ret = 2;
        } else {
            ret = 3;
        }
    }
    return ret;
}

/* picks the second DigimonData */
s32 func_ov08_02288E80(Scene *o)
{
    static s32 active = 0;                  /* +50: set, never read */
    static s32 ready = 0;                   /* +18 */
    static s32 unk14 = 0;                   /* +14: the ROM shows only its space, no use; this function is a guess */
    static DigimonData *shown = 0;              /* +4C */
    static u8 unk0 = 0;                     /* +00: the ROM shows only its space, no use; this function is a guess */
    static s32 answer = 0;                  /* +48 */
    DigimonData *ent;

    if (o->state == 0) {
        func_ov08_02286D40(o, 1);
        func_ov08_0228B9A0(o);
        func_ov08_0228BAA4();
        func_ov08_022857B4(o, 0, 0, 0x64, 0, 0, 0, 0, 0x20, 6, 0x38, 5);
        func_ov08_022859F4(o, 0, 2, 1, 0x1c, 0, 0x80, sub_0203d714(&g_0228BF28,5));
        ready = 0;
        func_ov08_022857B4(o, 0, 1, 0x62, 0, 6, 0, 0, 0xf, 0x10, 0x70, 6);
        func_ov08_0228653C();
        func_ov08_0228745C(0, 2, 0);
        func_ov08_0228745C(1, 2, 0);
        o->timer = 0x20;
        o->state++;
        shown = 0;
    } else if (o->state == 1) {
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        func_ov08_02285FC4(1);
        func_ov08_02285F18();
        sListParams.pages = 1;
        sListParams.page = 0;
        sListParams.sort = 0;
        sListParams.cursor = 0;
        sListParams.top = 0;
        sListParams.row = 0;
        sListParams.selected = 0;
        sub_020e8fec(sListParams, 4, 5, 0);
        ent = sub_020e9400();
        if (ent && ent->species != -1) {
            func_ov08_02286564(o, ent);
        }
        active = 1;
        sRedraw = 1;
        o->state++;
    } else if (o->state == 2) {
        if (ready == 0) {
            ent = sub_020e9400();
            if (ent) {
                func_ov08_02286630(ent);
                ready++;
            }
        }
        if (o->timer == 0) {
            ent = sub_020e9400();
            if (ent) {
                if (shown != ent && ent->species != -1) {
                    func_ov08_02286630(ent);
                    func_ov08_02285D98();
                    sRedraw = 1;
                    func_ov08_02285AB4(o, ent->species, -1, 0xc0, 0xa8, 0, 0);
                    shown = ent;
                }
                answer = sub_020e9320();
                if (answer == 1) {
                    o->partner = func_ov08_0228BC0C(ent);
                    o->state = 5;
                } else if (answer == 2) {
                    o->partner = -1;
                    o->state = 3;
                }
            } else {
                o->partner = -1;
                o->state = 3;
            }
        }
    } else if (o->state == 3) {
        sub_020e92e4();
        func_ov08_02286548();
        func_ov08_02285D98();
        func_ov08_02285F64();
        func_ov08_0228597C(o, 1);
        func_ov08_0228597C(o, 0);
        func_ov08_02287528(0, 2, 0);
        func_ov08_02287528(1, 2, 0);
        o->timer = 0x20;
        o->state = 4;
    } else if (o->state == 4) {
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        if (sub_020e9304()) {
            func_ov08_02286D40(o, 0);
            func_ov08_0228BA68();
            return 0xff;
        }
    } else if (o->state == 5) {
        sub_020e92e4();
        func_ov08_02286548();
        func_ov08_02285D98();
        func_ov08_02285F64();
        func_ov08_0228597C(o, 1);
        func_ov08_0228597C(o, 0);
        func_ov08_02287528(0, 2, 0);
        func_ov08_02287528(1, 2, 0);
        o->timer = 0x20;
        o->state = 6;
    } else if (o->state == 6) {
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        if (sub_020e9304()) {
            func_ov08_02286D40(o, 0);
            func_ov08_0228BA68();
            return 1;
        }
    }
    return 0;
}

/* shows what comes out and asks */
s32 func_ov08_02289318(Scene *o)
{
    s32 r;
    s32 species;
    u8 st;
    void *text;

    st = o->state;
    if (st == 0) {
        func_ov08_02286D40(o, 1);
        func_ov08_022857B4(o, 0, 0, 0x64, 0, 0, 0, 0, 0x20, 6, 0x28, 5);
        if (o->action == 0) {
            text = sub_0203d714(&g_0228BF28,6);
        } else if (o->options & 2) {
            text = sub_0203d714(&g_0228BF28,7);
        } else {
            text = sub_0203d714(&g_0228BF28,8);
        }
        func_ov08_022859F4(o, 0, 2, 1, 0x14, 0, 0x80, text);
        func_ov08_022857B4(o, 0, 1, 0x62, 0, 6, 0, 0, 0xf, 0x10, 0x70, 6);
        func_ov08_0228653C();
        __memcpy(sResult.name, sub_0203d720((s16)sResult.species), 8 * sizeof(s16));
        sResult.name[8] = -1;
        func_ov08_02286564(o, &sResult);
        func_ov08_02285FC4(1);
        func_ov08_02285F18();
        sRedraw = 1;
        func_ov08_0228745C(0, 2, 0);
        func_ov08_0228745C(1, 2, 0);
        o->state = 1;
    } else if (st == 1) {
        func_ov08_02285AB4(o, sResult.species, -1, 0xc0, 0xa8, 0, 0);
        o->state = 2;
        o->timer = 0x20;
    } else if (st == 2) {
        if (o->timer != 0) {
            o->timer = o->timer - 1;
            return 0;
        }
        if (o->action == 0) {
            if (sResult.species != g_021357C8.digimon[o->slot].species) {
                sub_0203db84(0, (u16 *)g_021357C8.digimon[o->slot].name);
                sub_0203db84(1, (u16 *)g_021357C8.digimon[o->partner].name);
                sub_0203db84(2, (u16 *)sResult.name);
                sub_0202c1a8(0xcc, 1, -1, 8, 0xb, 0x4000);
            } else {
                sub_0203db84(0, (u16 *)g_021357C8.digimon[o->slot].name);
                sub_0203db84(1, (u16 *)g_021357C8.digimon[o->partner].name);
                sub_0203db84(2, (u16 *)sResult.name);
                sub_0202c1a8(0xce, 1, -1, 8, 0xb, 0x4000);
            }
        } else if (o->options & 2) {
            species = sub_0228569c(&g_021357C8.digimon[o->slot], o->item);
            sub_0203db84(0, (u16 *)g_021357C8.digimon[o->slot].name);
            sub_0203db84(1, sub_0203d720((s16)species));
            sub_0202c1a8(0xcd, 1, -1, 8, 0xb, 0x4000);
        } else {
            species = sub_02285748(&g_021357C8.digimon[o->slot]);
            sub_0203db84(0, (u16 *)g_021357C8.digimon[o->slot].name);
            sub_0203db84(1, sub_0203d720((s16)species));
            sub_0202c1a8(0xcf, 1, -1, 8, 0xb, 0x4000);
        }
        o->state = 3;
    } else if (st == 3) {
        r = sub_0202cbc4();
        switch (r) {
        case 0:
            sub_0202cb34();
            o->state = 6;
            break;
        case 1:
        case 0x270f:
            sub_0202cb34();
            o->state = 4;
            break;
        }
    } else if (st == 4) {
        func_ov08_02287528(0, 2, 0);
        func_ov08_02287528(1, 2, 0);
        o->timer = 0x20;
        o->state = 5;
    } else if (st == 5) {
        if (o->timer != 0) {
            o->timer = o->timer - 1;
            return 0;
        }
        func_ov08_0228597C(o, 1);
        func_ov08_0228597C(o, 0);
        func_ov08_02286548();
        func_ov08_02285D98();
        func_ov08_02285F64();
        func_ov08_02286D40(o, 0);
        return 0xff;
    } else if (st == 6) {
        func_ov08_02287528(0, 2, 0);
        func_ov08_02287528(1, 2, 0);
        o->timer = 0x20;
        o->state = 7;
    } else if (st == 7) {
        if (o->timer != 0) {
            o->timer = o->timer - 1;
            return 0;
        }
        func_ov08_0228597C(o, 1);
        func_ov08_0228597C(o, 0);
        func_ov08_02286548();
        func_ov08_02285D98();
        func_ov08_02285F64();
        func_ov08_02286D40(o, 0);
        return 1;
    }
    return 0;
}

/* two Digimon become one */
s32 func_ov08_022898B4(Scene *o)
{
    if (o->state == 0) {
        o->state = 1;
        reg_GX_POWCNT &= ~0x8000;
        func_ov08_022869D0(o, 1);
        func_ov08_0228BA68();
        sub_02079ff0();
        sub_0207a014(-1, 0);
        sUnkBBC = 6.0f;
        sUnk30 = -90.0f;
        sUnk20 = 0;
        func_ov08_02285FD4();
        func_ov08_0228745C(0, 2, 0);
        func_ov08_0228745C(1, 2, 0);
        func_ov08_022857B4(o, 1, 2, 0x6d, 0, 0, 0, 0, 0x20, 6, 0, 5);
    } else if (o->state == 1) {
        s32 bgm;

        sub_0204becc(0x1f);
        switch (sub_02030714(sResult.species)) {
        case 0:
            bgm = 4;
            break;
        case 1:
            bgm = 0;
            break;
        case 2:
            bgm = 1;
            break;
        case 3:
        case 5:
            bgm = 2;
            break;
        case 4:
            bgm = 3;
            break;
        }
        sub_020747b4(bgm, 0, 0x1d, -1);
        sMessageA = sub_0207a04c(func_ov08_022875F4(0x1e, -1), 0x100, 0, 8, -0x100, 0);
        sub_0204bfa4(9);
        o->state = 2;
        o->timer = 0x96;
        sUnk10 = 0;
    } else if (o->state == 2) {
        func_ov08_02286034(g_021357C8.digimon[o->slot].species, g_021357C8.digimon[o->partner].species);
        if (o->timer != 0) {
            o->timer--;
        } else if (sub_0207a274(sMessageA) != 0) {
            o->state = 3;
            func_ov08_02287528(0, 2, 0xffff);
            o->timer = 0x1e;
        }
    } else if (o->state == 3) {
        func_ov08_02286034(g_021357C8.digimon[o->slot].species, g_021357C8.digimon[o->partner].species);
        if (o->timer != 0) {
            o->timer--;
            if (o->timer == 0xf) {
                func_ov08_02286010();
            }
        } else {
            o->state = 4;
        }
    } else if (o->state == 4) {
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        sub_0204bfa4(9);
        if (sResult.species == g_021357C8.digimon[o->slot].species) {
            sMessageA = sub_0207a04c(func_ov08_022875F4(0x1f, sResult.species), 0x100, 0, 8, -0x100, 1);
            sMessageB = sub_0207a04c(func_ov08_022875F4(0x20, sResult.species), 0, 0xac, 0xf8, 0x200, 1);
            o->changed = 0;
        } else {
            sMessageA = sub_0207a04c(func_ov08_022875F4(0x15, sResult.species), 0x100, 0, 8, -0x100, 1);
            sMessageB = sub_0207a04c(func_ov08_022875F4(0x16, sResult.species), 0, 0xac, 0xf8, 0x200, 1);
            o->changed = 1;
        }
        sub_0205f204(g_021357C8.digimon[o->slot].id, 2);
        sub_0205f204(g_021357C8.digimon[o->slot].id, 1);
        sub_0205f204(g_021357C8.digimon[o->slot].id, 0);
        sub_0205f204(g_021357C8.digimon[o->partner].id, 2);
        sub_0205f204(g_021357C8.digimon[o->partner].id, 1);
        sub_0205f204(g_021357C8.digimon[o->partner].id, 0);
        func_ov08_0228597C(o, 2);
        func_ov08_022857B4(o, 1, 0, 0x62, 0, 6, 0, 0, 0xf, 0x10, 0x70, 6);
        func_ov08_022857B4(o, 1, 1, 0x62, 0x10, 6, 0x10, 0, 0xf, 0x10, 0x70, 7);
        func_ov08_02286644();
        func_ov08_0228667C(o, &sResult);
        sub_02049e24(0, 1, 2, 3);
        func_ov08_0228745C(0, 2, 0xffff);
        o->timer = 0x3c;
        o->state = 5;
        sUnk10 = -0x100;
        func_ov08_02285FD4();
        func_ov08_02285FF8();
    } else if (o->state == 5) {
        func_ov08_02286034(sResult.species, -1);
        if (sub_0207a274(sMessageA) != 0 && sub_0207a274(sMessageB) != 0) {
            func_ov08_02287528(0, 2, 0);
            func_ov08_02287528(1, 2, 0);
            o->state = 6;
            o->timer = 0x20;
        }
    } else if (o->state == 6) {
        s16 name[9];

        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        func_ov08_02286650();
        func_ov08_0228597C(o, 1);
        func_ov08_0228597C(o, 0);
        func_ov08_02286010();
        sub_020748c8();
        __memcpy(name, g_021357C8.digimon[o->slot].name, 8 * sizeof(s16));
        name[8] = -1;
        sub_0201a0e8(&g_021357C8.digimon[o->slot], &sResult, sizeof(DigimonData));
        sub_02030d14(g_021357C8.digimon[o->partner].id);
        __memcpy(g_021357C8.digimon[o->slot].name, name, 8 * sizeof(s16));
        g_021357C8.digimon[o->slot].name[8] = -1;
        g_021357C8.digimon[o->slot].unk9C =
            sub_02055810(&g_021357C8.digimon[o->slot], g_021357C8.digimon[o->slot].level);
        sub_020330b8(g_021357C8.digimon[o->slot].species);
        o->state = 7;
        o->timer = 4;
    } else if (o->state == 7) {
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        sub_0207a03c();
        func_ov08_022869D0(o, 0);
        o->state = 8;
    } else if (o->state == 8) {
        reg_GX_POWCNT |= 0x8000;
        sub_0204becc(0x1f);
        return 1;
    }
    return 0;
}

/* picks the item */
s32 func_ov08_0228A078(Scene *o)
{
    static u16 count = 0;                   /* +06 */
    static u16 result = 0;                  /* +04 */
    u32 i;
    u32 j;                      /* the item kinds; later: the list has moved */
    u16 id;
    void *name;
    s32 input;
    s32 hi;
    s32 lo;
    s32 sel;
    u32 y;

    if (o->state == 0) {
        sub_020cc730();
        sub_020cc4c8(sItemSprites, 0xB);
        sub_0201a154(sItemList, 0xFF, sizeof(sItemList));
        count = 0;
        for (i = 0; i < 0x83; i++) {
            for (j = 0; j < 8; j++) {
                if (g_021357C8.unk46F8[i] == sItemIds[j]) {
                    sItemList[count++] = sItemIds[j];
                    break;
                }
            }
        }
        o->cursor = 0;
        o->scroll = 0;
        func_ov08_02286D40(o, 1);
        func_ov08_022857B4(o, 0, 1, 0x62, 0, 6, 0, 0, 0xF, 0x10, 0x46, 5);
        func_ov08_0228653C();
        func_ov08_02286564(o, &g_021357C8.digimon[o->slot]);
        func_ov08_02285FC4(1);
        func_ov08_02285F18();
        sRedraw = 1;
        func_ov08_022857B4(o, 1, 2, 0xB8, 4, 7, 0, 0, 0x17, 0xE, 0x60, 8);
        for (i = 0; i < 6; i++) {
            id = sItemList[o->scroll + i];
            if (id != 0xFFFF) {
                name = sub_0203d528((s16)id);
                if (o->usable & (1 << (sItemList[o->scroll + i] - 0x121))) {
                    func_ov08_022859F4(o, 2, 5, (s16)(i * 2 + 1), 9, (u16)(i * 12), 0x80, name);
                } else {
                    func_ov08_022859F4(o, 2, 5, (s16)(i * 2 + 1), 9, (u16)(i * 12), 0x40, name);
                }
                sub_020cc7e0((u16)(i + 2), 1);
                sub_020cc81c((u16)(i + 2), 0x30, (s16)(i * 16 + 0x40));
            } else {
                sub_020cc7e0((u16)(i + 2), 0);
            }
        }
        func_ov08_0228745C(0, 2, 0);
        func_ov08_0228745C(1, 2, 0);
        func_ov08_022857B4(o, 1, 0, 0x64, 0, 0, 0, 0, 0x20, 6, 0x28, 9);
        name = sub_0203d714(&g_0228BF28, 0xA);
        func_ov08_022859F4(o, 0, 2, 1, 0x14, 0, 0x80, name);
        result = 0;
        o->state = 1;
        o->timer = 0x20;
        sub_020cc7e0(9, 1);
        sub_020cc7e0(0xA, 1);
        sub_020cc7b4(9, 0);
        sub_020cc7b4(0xA, 2);
        func_ov08_02285AB4(o, g_021357C8.digimon[o->slot].species, -1, 0xC0, 0xA8, 0, 0);
    } else if (o->state == 1) {
        sub_020cc81c(9, 0x30, (s16)(o->cursor * 16 + 0x40));
        sub_020cc81c(0xA, 0xB4, (s16)(o->cursor * 16 + 0x40));
        if (count > 6) {
            sub_020cc7e0(8, 1);
            sub_020cc81c(8, 0xC8, (s16)(sub_02028d40(o->scroll * 100, count - 6) + 0x36));
        }
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }

        j = 0;
        input = sub_02055d70(sItemAreas, 7);
        hi = input >> 8;
        sel = 0xFF;
        if (hi != 0xFF) {
            sel = hi & 0xFF;
            if (sel != 6 && sel < count) {
                if (o->cursor == sel) {
                    sel = 7;
                } else {
                    o->cursor = sel;
                }
            }
        } else {
            lo = input & 0xFF;
            if (lo != 0xFF) {
                sel = lo;
                if (lo == 6) {
                    if (count == 7) {
                        j++;
                        if (sub_0208119c() < 0x70) {
                            o->scroll = 0;
                        } else {
                            o->scroll = 1;
                        }
                    } else if (count == 8) {
                        j++;
                        y = sub_0208119c();
                        if (y < 0x60) {
                            o->scroll = 0;
                        } else if (y < 0x80) {
                            o->scroll = 1;
                        } else if (y >= 0x80) {
                            o->scroll = 2;
                        }
                    }
                } else {
                    if (lo < count) {
                        if (o->cursor != lo) {
                            sub_0204bfa4(0);
                        }
                        o->cursor = sel;
                    }
                    sel = 0xFE;
                }
            } else if (sub_02080abc() & 1) {
                sel = 7;
            } else if (sub_02080abc() & 2) {
                sel = 8;
            }
        }

        if (sel == 7) {
            if (o->usable & (1 << (sItemList[o->scroll + o->cursor] - 0x121))) {
                o->item = sItemList[o->scroll + o->cursor];
                result = 1;
                o->state = 2;
                sub_0204bfa4(1);
            } else {
                sub_0204bfa4(4);
            }
        } else if (sel == 8) {
            result = 0xFF;
            o->state = 2;
            sub_0204bfa4(3);
        } else if (sub_02080aec() & 0x40) {
            if (o->cursor != 0) {
                o->cursor--;
            } else if (count > 6) {
                if (o->scroll != 0) {
                    o->scroll--;
                } else {
                    o->scroll = count - 6;
                    o->cursor = 5;
                }
            } else {
                o->cursor = count - 1;
            }
            j++;
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x80) {
            if (count > 6) {
                if (o->cursor < 5) {
                    o->cursor++;
                } else if (o->scroll < count - 6) {
                    o->scroll++;
                } else {
                    o->scroll = 0;
                    o->cursor = 0;
                }
            } else if (o->cursor < count - 1) {
                o->cursor++;
            } else {
                o->cursor = 0;
            }
            j++;
            sub_0204bfa4(0);
        }

        if (j != 0) {
            for (i = 0; i < 6; i++) {
                id = sItemList[o->scroll + i];
                if (id != 0xFFFF) {
                    name = sub_0203d528((s16)id);
                    if (o->usable & (1 << (sItemList[o->scroll + i] - 0x121))) {
                        func_ov08_022859F4(o, 2, 5, (s16)(i * 2 + 1), 9, (u16)(i * 12), 0x80, name);
                    } else {
                        func_ov08_022859F4(o, 2, 5, (s16)(i * 2 + 1), 9, (u16)(i * 12), 0x40, name);
                    }
                    sub_020cc7e0((u16)(i + 2), 1);
                    sub_020cc81c((u16)(i + 2), 0x30, (s16)(i * 16 + 0x40));
                } else {
                    sub_020cc7e0((u16)(i + 2), 0);
                }
            }
        }
    } else if (o->state == 2) {
        func_ov08_02287528(0, 2, 0);
        func_ov08_02287528(1, 2, 0);
        o->timer = 0x20;
        o->state = 3;
    } else if (o->state == 3) {
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        func_ov08_02285D98();
        func_ov08_02285F64();
        func_ov08_02286548();
        sub_020cc7e0(9, 0);
        sub_020cc7e0(0xA, 0);
        sub_020cc7e0(8, 0);
        for (i = 0; i < 6; i++) {
            sub_020cc7e0((u16)(i + 2), 0);
        }
        func_ov08_0228597C(o, 1);
        func_ov08_0228597C(o, 0);
        func_ov08_0228597C(o, 2);
        func_ov08_02286D40(o, 0);
        sub_020cc730();
        sub_020cc4c8(sItemSprites, 0xB);
        return (u8)result;
    }
    return 0;
}

/* picks the Digimon to be renamed (main menu, second line) */
s32 func_ov08_0228AA34(Scene *o)
{
    static s32 active = 0;                  /* +38: set, never read */
    static DigimonData *shown = 0;              /* +34 */
    static s32 unk24 = 0;                   /* +24: the ROM shows only its space, no use; this function is a guess */
    static s32 answer = 0;                  /* +40 */
    DigimonData *ent;

    if (o->state == 0) {
        sub_0202a610(2);
        func_ov08_02286D40(o, 1);
        func_ov08_0228BAA4();
        func_ov08_022857B4(o, 0, 0, 0x64, 0, 0, 0, 0, 0x20, 6, 0x28, 5);
        func_ov08_022859F4(o, 0, 2, 1, 0x14, 0, 0x80, sub_0203d714(&g_0228BF28,4));
        func_ov08_022857B4(o, 0, 1, 0x62, 0, 6, 0, 0, 0xf, 0x10, 0x70, 6);
        func_ov08_0228653C();
        func_ov08_02286564(o, g_021357C8.digimon);
        func_ov08_0228745C(0, 2, 0);
        func_ov08_0228745C(1, 2, 0);
        o->timer = 0x20;
        o->state++;
        shown = 0;
    } else if (o->state == 1) {
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        func_ov08_02285FC4(1);
        func_ov08_02285F18();
        sListParams.pages = 1;
        sListParams.page = 0;
        sListParams.sort = 0;
        sListParams.cursor = 0;
        sListParams.top = 0;
        sListParams.row = 0;
        sListParams.selected = 0;
        sub_020e8fec(sListParams, 4, 5, 0);
        active = 1;
        sRedraw = 1;
        o->state++;
    } else if (o->state == 2) {
        if (o->timer == 0) {
            ent = sub_020e9400();
            if (shown != ent && ent->species != -1) {
                func_ov08_02286630(ent);
                func_ov08_02285D98();
                sRedraw = 1;
                func_ov08_02285AB4(o, ent->species, -1, 0xc0, 0xa8, 0, 0);
                shown = ent;
            }
            answer = sub_020e9320();
            if (answer == 1) {
                o->slot = func_ov08_0228BC0C(ent);
                o->state = 5;
            } else if (answer == 2) {
                o->partner = -1;
                o->state = 3;
            }
        }
    } else if (o->state == 3) {
        sub_020e92e4();
        func_ov08_02286548();
        func_ov08_02285D98();
        func_ov08_02285F64();
        func_ov08_0228597C(o, 1);
        func_ov08_0228597C(o, 0);
        func_ov08_02287528(0, 2, 0);
        func_ov08_02287528(1, 2, 0);
        o->timer = 0x20;
        o->state = 4;
    } else if (o->state == 4) {
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        if (sub_020e9304()) {
            func_ov08_0228BA68();
            func_ov08_02286D40(o, 0);
            sub_0202a610(1);
            return 0xff;
        }
    } else if (o->state == 5) {
        sub_020e92e4();
        func_ov08_02286548();
        func_ov08_02285D98();
        func_ov08_02285F64();
        func_ov08_0228597C(o, 1);
        func_ov08_0228597C(o, 0);
        func_ov08_02287528(0, 2, 0);
        func_ov08_02287528(1, 2, 0);
        o->timer = 0x20;
        o->state = 6;
    } else if (o->state == 6) {
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        if (sub_020e9304()) {
            func_ov08_02286D40(o, 0);
            sub_0202a610(1);
            return 1;
        }
    }
    return 0;
}

/* one Digimon changes, with an item or back */
s32 func_ov08_0228AE7C(Scene *o)
{
    if (o->state == 0) {
        o->state = 1;
        reg_GX_POWCNT &= ~0x8000;
        func_ov08_022869D0(o, 1);
        func_ov08_0228BA68();
        sub_02079ff0();
        sub_0207a014(-1, 0);
        sUnkBBC = 7.0f;
        sUnk30 = -90.0f;
        sUnk20 = 0;
        func_ov08_02285FC4(1);
        func_ov08_02285F18();
        sRedraw = 1;
        func_ov08_02285AB4(o, g_021357C8.digimon[o->slot].species, -1, 0, 0, -100, -100);
        func_ov08_0228745C(0, 2, 0);
        func_ov08_0228745C(1, 2, 0);
        func_ov08_022857B4(o, 1, 2, 0x6d, 0, 0, 0, 0, 0x20, 6, 0, 8);
    } else if (o->state == 1) {
        s32 bgm;

        sub_0204becc(0x1f);
        switch (sub_02030714(sResult.species)) {
        case 0:
            bgm = 4;
            break;
        case 1:
            bgm = 0;
            break;
        case 2:
            bgm = 1;
            break;
        case 3:
        case 5:
            bgm = 2;
            break;
        case 4:
            bgm = 3;
            break;
        }
        sub_020747b4(bgm, 0, 0x1d, -1);
        sub_0204bfa4(9);
        if (o->options & 2) {
            sMessageA = sub_0207a04c(func_ov08_022875F4(0x28, -1), 0x100, 0, 8, -0x100, 0);
        } else {
            sMessageA = sub_0207a04c(func_ov08_022875F4(0x32, -1), 0x100, 0, 8, -0x100, 0);
        }
        o->state = 2;
        o->timer = 0x96;
        func_ov08_02285DDC(g_021357C8.digimon[o->slot].species, -1, 0x80, 0x40, 0, 0);
        sub_0204c8ac(0xa00, 0x100, 0x1f);
        sub_0204c1fc();
    } else if (o->state == 2) {
        func_ov08_02285DDC(g_021357C8.digimon[o->slot].species, -1, 0x80, 0x40, 0, 0);
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        o->state = 3;
    } else if (o->state == 3) {
        func_ov08_02285DDC(g_021357C8.digimon[o->slot].species, -1, 0x80, 0x40, 0, 0);
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        if (sub_0207a274(sMessageA) != 0) {
            sub_0207a22c(sMessageA);
            func_ov08_02287528(0, 2, 0xffff);
            o->timer = 0x1e;
            o->state = 4;
        }
    } else if (o->state == 4) {
        func_ov08_02285DDC(g_021357C8.digimon[o->slot].species, -1, 0x80, 0x40, 0, 0);
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        sub_0204bfa4(9);
        if (o->options & 2) {
            sMessageA = sub_0207a04c(func_ov08_022875F4(0x29, sResult.species), 0x100, 0, 8, -0x100, 1);
            sMessageB = sub_0207a04c(func_ov08_022875F4(0x2a, sResult.species), 0, 0xac, 0xf8, 0x200, 1);
        } else {
            sMessageA = sub_0207a04c(func_ov08_022875F4(0x33, sResult.species), 0x100, 0, 8, -0x100, 1);
            sMessageB = sub_0207a04c(func_ov08_022875F4(0x34, sResult.species), 0, 0xac, 0xf8, 0x200, 1);
        }
        func_ov08_02285D98();
        func_ov08_02285F64();
        sub_0205f204(g_021357C8.digimon[o->slot].id, 2);
        sub_0205f204(g_021357C8.digimon[o->slot].id, 1);
        sub_0205f204(g_021357C8.digimon[o->slot].id, 0);
        func_ov08_0228597C(o, 2);
        func_ov08_022857B4(o, 1, 0, 0x62, 0, 6, 0, 0, 0xf, 0x10, 0x70, 6);
        func_ov08_022857B4(o, 1, 1, 0x62, 0x10, 6, 0x10, 0, 0xf, 0x10, 0x70, 7);
        func_ov08_02286644();
        func_ov08_0228667C(o, &sResult);
        func_ov08_0228745C(0, 2, 0xffff);
        o->timer = 0x3c;
        o->state = 5;
    } else if (o->state == 5) {
        if (o->timer == 0x3b) {
            func_ov08_02285FC4(1);
            func_ov08_02285F18();
            sRedraw = 1;
            func_ov08_02285AB4(o, sResult.species, -1, 0x80, 0x98, 0, 0);
        }
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        if (sub_0207a274(sMessageA) != 0 && sub_0207a274(sMessageB) != 0) {
            sub_0207a22c(sMessageB);
            sub_0207a22c(sMessageA);
            func_ov08_02287528(0, 2, 0);
            func_ov08_02287528(1, 2, 0);
            o->state = 6;
            o->timer = 0x20;
        }
    } else if (o->state == 6) {
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        func_ov08_02286650();
        func_ov08_0228597C(o, 1);
        func_ov08_0228597C(o, 0);
        func_ov08_02285D98();
        func_ov08_02285F64();
        sub_020748c8();
        o->state = 7;
        o->timer = 4;
    } else if (o->state == 7) {
        if (o->timer != 0) {
            o->timer--;
            return 0;
        }
        sub_0207a03c();
        func_ov08_022869D0(o, 0);
        o->state = 8;
    } else if (o->state == 8) {
        s16 name[9];

        if (o->options & 2) {
            __memcpy(name, g_021357C8.digimon[o->slot].name, 8 * sizeof(s16));
            name[8] = -1;
            func_ov08_0228BB30(o);
            sub_0201a0e8(&g_021357C8.digimon[o->slot], &sResult, sizeof(DigimonData));
            __memcpy(g_021357C8.digimon[o->slot].name, name, 8 * sizeof(s16));
            g_021357C8.digimon[o->slot].name[8] = -1;
            g_021357C8.digimon[o->slot].unk9C =
                sub_02055810(&g_021357C8.digimon[o->slot], g_021357C8.digimon[o->slot].level);
        } else {
            __memcpy(name, g_021357C8.digimon[o->slot].name, 8 * sizeof(s16));
            name[8] = -1;
            func_ov08_0228BBA0(o);
            sub_0201a0e8(&g_021357C8.digimon[o->slot], &sResult, sizeof(DigimonData));
            __memcpy(g_021357C8.digimon[o->slot].name, name, 8 * sizeof(s16));
            g_021357C8.digimon[o->slot].name[8] = -1;
            g_021357C8.digimon[o->slot].unk9C =
                sub_02055810(&g_021357C8.digimon[o->slot], g_021357C8.digimon[o->slot].level);
        }
        sub_020330b8(g_021357C8.digimon[o->slot].species);
        reg_GX_POWCNT |= 0x8000;
        sub_020cc730();
        sub_0204becc(0x1f);
        return 1;
    }
    return 0;
}

/* finds out what can be done with the chosen DigimonData */
void func_ov08_0228B81C(Scene *o)
{
    u16 i;
    u16 j;
    u16 hit;

    o->options = 0;
    for (i = 0; i < 40; i++) {
        if (o->slot != i && g_021357C8.digimon[i].id != 0) {
            if (sub_02284188(&g_021357C8.digimon[o->slot], &g_021357C8.digimon[i]) != 0) {
                o->options |= 1;
            }
            if (sub_02285148(&g_021357C8.digimon[o->slot], &g_021357C8.digimon[i]) != -1) {
                o->options |= 1;
            }
        }
    }
    o->usable = 0;
    for (i = 0; i < 0x83; i++) {
        hit = 0xFFFF;
        for (j = 0; j < 8; j++) {
            if (g_021357C8.unk46F8[i] == sItemIds[j]) {
                hit = j;
            }
        }
        if (hit != 0xFFFF && sub_0228569c(&g_021357C8.digimon[o->slot], sItemIds[hit]) != -1) {
            o->options |= 2;
            o->usable |= 1 << hit;
        }
    }
    if (sub_02285748(&g_021357C8.digimon[o->slot]) != -1) {
        o->options |= 4;
    }
}

/* marks the Digimon that cannot be combined with the chosen one */
void func_ov08_0228B9A0(Scene *o)
{
    u16 i;

    for (i = 0; i < 40; i++) {
        u16 n = 0;

        if (sub_02284188(&g_021357C8.digimon[o->slot], &g_021357C8.digimon[i]) != 0) {
            n++;
        }
        if (sub_02285148(&g_021357C8.digimon[o->slot], &g_021357C8.digimon[i]) != -1) {
            n++;
        }
        if (o->slot == i) {
            n = 0;
        }
        if ((u16)g_021357C8.digimon[o->slot].species < 0x41) {
            n = 0;
        }
        if (n == 0) {
            sub_02030b7c(&g_021357C8.digimon[i], 0x100);
        }
    }
}

void func_ov08_0228BA68(void)
{
    u16 i;

    for (i = 0; i < 40; i++) {
        sub_02030bb0(&g_021357C8.digimon[i], 0x100);
    }
}

/* marks the Digimon that cannot be used at all */
void func_ov08_0228BAA4(void)
{
    u16 i;

    for (i = 0; i < 40; i++) {
        if (g_021357C8.digimon[i].species != -1) {
            if (sub_02030c20(&g_021357C8.digimon[i]) & 0x1E) {
                sub_02030b7c(&g_021357C8.digimon[i], 0x100);
            }
            if ((u16)g_021357C8.digimon[i].species < 0x41) {
                sub_02030b7c(&g_021357C8.digimon[i], 0x100);
            }
        }
    }
}

void func_ov08_0228BB30(Scene *o)
{
    s32 species;
    u8 buf[8];

    species = sub_0228569c(&g_021357C8.digimon[o->slot], o->item);
    sub_0201a0e8(&sResult, &g_021357C8.digimon[o->slot], sizeof(DigimonData));
    if (species != -1) {
        sub_02031a14(&sResult, species, buf);
    }
}

void func_ov08_0228BBA0(Scene *o)
{
    s32 species;
    u8 buf[8];

    species = sub_02285748(&g_021357C8.digimon[o->slot]);
    sub_0201a0e8(&sResult, &g_021357C8.digimon[o->slot], sizeof(DigimonData));
    if (species != -1) {
        sub_02031dcc(&sResult, species, buf);
    }
}

u16 func_ov08_0228BC0C(DigimonData *p)
{
    u16 i;

    for (i = 0; i < 40; i++) {
        if (p == &g_021357C8.digimon[i]) {
            return i;
        }
    }
}

/* asks for the new name */
s32 func_ov08_0228BC44(Scene *o)
{
    static u16 text[16] = { 0 };            /* +88 */
    u16 i;
    s16 v;

    if (o->nameState == 0) {
        reg_GX_POWCNT &= ~0x8000;
        func_ov08_02286F10(o, 1);
        sub_0201a154(text, 0xFF, sizeof(text));

        i = 0;
        for (;;) {
            v = g_021357C8.digimon[o->slot].name[i];
            if (v == 0xFFFF) {
                break;
            }
            text[i] = v;
            i++;
            if (i >= 8) {
                break;
            }
        }

        sub_02058898(1, 1, 8, text);
        sub_020588f8(g_021357C8.digimon[o->slot].id);
        sub_02058840();
        sub_020588d4(10, 10);
        sub_020586dc();
        o->nameState = 1;
    } else if (o->nameState == 1 && sub_02058700() == 1) {
        func_ov08_02286F10(o, 0);
        reg_GX_POWCNT |= 0x8000;
        __memcpy(g_021357C8.digimon[o->slot].name, text, sizeof(g_021357C8.digimon[o->slot].name));
        return 1;
    }
    return 0;
}

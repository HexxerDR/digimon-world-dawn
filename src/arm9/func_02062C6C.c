#include "types.h"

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

typedef struct {
    u32 w0;
    s32 size;           /* 0x04: bytes of one frame */
    u8 frames[1];       /* 0x08 */
} Gfx02062C6C;

typedef struct {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
    u16 flip;           /* 0x08 */
} Cell02062C6C;

typedef struct {
    u8 head[10];
    Cell02062C6C cells[1];
} Anim02062C6C;

typedef struct {
    u16 gfx;
    u16 anim;
    u16 h4;
    u16 h6;
} Kind02062C6C;

typedef struct Actor02062C6C {
    s16 h0;
    s16 x;              /* 0x02: integer half of a 16.16 position */
    s16 h4;
    s16 y;              /* 0x06 */
    u8 pad8[0x16];
    u16 kind;           /* 0x1e */
    u8 pad20[4];
    u32 flags;          /* 0x24 */
    u8 pad28[0xc];
    u8 anim34[0x40];    /* 0x34 */
    s16 frame;          /* 0x74 */
    s16 drawnFrame;     /* 0x76 */
    s16 time;           /* 0x78 */
    u8 pad7a[2];
    s32 shape;          /* 0x7c */
    s32 mode;           /* 0x80 */
    u16 priority;       /* 0x84 */
    u16 order;          /* 0x86 */
    u16 charNo;         /* 0x88 */
    u8 pad8a[2];
    u16 palette;        /* 0x8c */
    u8 pad8e[2];
    Gfx02062C6C *gfx;   /* 0x90 */
    Anim02062C6C *anim; /* 0x94 */
    Cell02062C6C *cell; /* 0x98 */
    u8 pad9c[0xa];
    s16 x2;             /* 0xa6 */
    u8 pada8[2];
    s16 y2;             /* 0xaa */
    u8 padac[0x12];
    u16 kind2;          /* 0xbe */
    s16 frame2;         /* 0xc0 */
    s16 drawnFrame2;    /* 0xc2 */
    s16 time2;          /* 0xc4 */
    u8 padc6[2];
    s32 shape2;         /* 0xc8 */
    u16 priority2;      /* 0xcc */
    u16 order2;         /* 0xce */
    u16 charNo2;        /* 0xd0 */
    u8 padd2[2];
    u16 palette2;       /* 0xd4 */
    u8 padd6[2];
    Gfx02062C6C *gfx2;  /* 0xd8 */
    u8 paddc[4];
    Cell02062C6C *cell2; /* 0xe0 */
    u8 pade4[8];
    s32 action;         /* 0xec */
} Actor02062C6C;

typedef struct {
    u16 flags;
    u16 h2;
    void *src;          /* 0x04 */
    u32 dst;            /* 0x08 */
    s32 wc;
    s32 w10;
    u16 size;           /* 0x14 */
    u16 h16;
} Transfer02062C6C;

typedef struct {
    u8 pad0[6];
    s16 x;              /* 0x06 */
    s16 h8;
    s16 y;              /* 0x0a */
} Camera02062C6C;

extern Actor02062C6C *g_0217101C[];
extern Kind02062C6C g_arm9_020FEDD8[];
extern Gfx02062C6C *g_arm9_02172FD8[];
extern Anim02062C6C *g_arm9_021721F0[];
extern void (*g_arm9_021191DC[])(Actor02062C6C *);
extern Camera02062C6C g_arm9_0218A4A0;

extern void sub_02063864(void);
extern void sub_0207D704(void *);
extern void sub_020639B4(Actor02062C6C *);
extern void sub_022041A8(Actor02062C6C *);
extern void sub_02062540(Actor02062C6C *);
extern void *sub_0204A05C(s32);
extern void sub_0207E10C(void *src, void *dst, u8 add, u32 n);
extern void sub_02049F5C(Transfer02062C6C *);
extern void sub_020752F8(GXOamAttr *, u16);

void func_arm9_02062C6C(void)
{
    Transfer02062C6C req = { 0 };
    GXOamAttr oam;
    int effect = GX_OAM_EFFECT_NONE;
    s32 i;
    s16 x;
    s16 y;
    void *buf;

    sub_02063864();
    for (i = 0; i < 0x30; i++) {
        Actor02062C6C *a = g_0217101C[i];
        u32 kind;

        if (!(a->flags & 1)) {
            return;
        }
        kind = a->kind;
        a->gfx = g_arm9_02172FD8[g_arm9_020FEDD8[kind].gfx];
        a->anim = g_arm9_021721F0[g_arm9_020FEDD8[kind].anim];
        a->cell = a->anim->cells;

        if ((a->flags & 0xf0) == 0x60 || ((a->flags & 0xf0) == 0x50 && !(a->flags & 0x80000))) {
            x = a->x - g_arm9_0218A4A0.x - a->cell->x;
            y = a->y - g_arm9_0218A4A0.y - a->cell->y;
            if (x < -0x40 || x > 0x100 || y < -0x40 || y > 0xc0) {
                continue;
            }
        }
        sub_0207D704(a->anim34);
        if (!(a->flags & 0x10000)) {
            if (a->action != -1) {
                g_arm9_021191DC[a->action](a);
            }
        } else {
            sub_020639B4(a);
        }
        if ((a->flags & 0x2000) || (a->flags & 0xf0) == 0x10) {
            sub_022041A8(a);
        }
        sub_02062540(a);
        if (!(a->flags & 0x8000)) {
            a->time++;
        }

        x = a->x - g_arm9_0218A4A0.x - a->cell->x;
        y = a->y - g_arm9_0218A4A0.y - a->cell->y;
        if (x < -0x40 || x > 0x100 || y < -0x40 || y > 0xc0) {
            continue;
        }
        if (a->frame != a->drawnFrame) {
            u32 dst = 0x6400000;    /* sub OBJ VRAM */

            buf = sub_0204A05C(a->gfx->size * 2);
            sub_0207E10C(&a->gfx->frames[a->gfx->size * a->frame], buf, a->palette << 4, a->gfx->size);
            req.src = buf;
            dst += a->charNo << 7;
            req.dst = dst;
            req.size = a->gfx->size * 2;
            sub_02049F5C(&req);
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
        sub_020752F8(&oam, a->order);
        a->drawnFrame = a->frame;

        if (a->flags & 0x40000) {
            continue;
        }
        if (a->kind2 == 0xffff) {
            continue;
        }
        a->time2++;
        a->x2 = a->x;
        a->y2 = a->y;
        x = a->x2 - g_arm9_0218A4A0.x - a->cell2->x;
        y = a->y2 - g_arm9_0218A4A0.y - a->cell2->y;
        if (x < -0x40 || x > 0x100 || y < -0x40 || y > 0xc0) {
            continue;
        }
        if (a->frame2 != a->drawnFrame2) {
            u32 dst = 0x6400000;    /* sub OBJ VRAM */

            buf = sub_0204A05C(a->gfx2->size * 2);
            sub_0207E10C(&a->gfx2->frames[a->gfx2->size * a->frame2], buf, a->palette2 << 4, a->gfx2->size);
            req.src = buf;
            dst += a->charNo2 << 7;
            req.dst = dst;
            req.size = a->gfx2->size * 2;
            sub_02049F5C(&req);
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
        sub_020752F8(&oam, a->order2);
        a->drawnFrame2 = a->frame2;
    }
}


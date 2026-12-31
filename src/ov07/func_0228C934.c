#include "types.h"

typedef union Fx0228C934 {
    s32 all;
    struct {
        u16 frac;
        s16 whole;
    } part;
} Fx0228C934;

typedef struct Sprite0228C934 {
    u16 unk0;
    s16 x;              /* 0x02 */
    u16 unk4;
    s16 y;              /* 0x06 */
    u8 pad8[0x7C];
    s16 h84;
    s16 h86;
} Sprite0228C934;

typedef struct Tree0228C934 {
    u8 pad0[0x60];
    s32 frame[5];       /* 0x060 */
    s32 subFrame[15]; /* 0x074 */
    s32 mark[5];        /* 0x0B0 */
    s32 subMark[15];  /* 0x0C4 */
    u8 pad100[8];
    s32 light[5];       /* 0x108 */
    s16 lightX;         /* 0x11C */
    s16 lightY;         /* 0x11E */
    s32 cursor;         /* 0x120 */
    s32 effect;         /* 0x124 */
    u8 pad128[0x54];
    s32 icon[5];        /* 0x17C */
    s32 subIcon[15];  /* 0x190 */
    u8 pad1cc[0x14];
    s16 x;              /* 0x1E0 */
    s16 y;              /* 0x1E2 */
    s16 iconX[5];       /* 0x1E4 */
    s16 iconY[5];       /* 0x1EE */
    s16 subIconX[15]; /* 0x1F8 */
    s16 subIconY[15]; /* 0x216 */
} Tree0228C934;

typedef struct Scene0228C934 {
    u8 pad0[0x1C];
    Tree0228C934 *tree; /* 0x1C */
    u8 pad20[0x1C];
    s32 target;         /* 0x3C */
} Scene0228C934;

typedef struct LightOffset0228C934 {
    s16 pos[10];
} LightOffset0228C934;

extern const LightOffset0228C934 g_022A43FA;

Sprite0228C934 *sub_02062338(s32 id);
Sprite0228C934 *sub_0207c2f4(s32 id);
void sub_0207d260(s32 id, u8 a);
void sub_0207d320(s32 id, u8 a);
void sub_0207c284(s32 id, u16 mask);
void func_ov07_0228CE40(Scene0228C934 *scene);
void sub_0203d14c(s32 id, Fx0228C934 x, Fx0228C934 y);

void func_ov07_0228C934(Scene0228C934 *scene)
{
    LightOffset0228C934 offset = g_022A43FA;
    Fx0228C934 x;
    Fx0228C934 y;
    Sprite0228C934 *icon;
    Sprite0228C934 *spr;
    Sprite0228C934 *target;
    s32 i;
    s32 j;

    x.all = 0;
    y.all = 0;
    for (i = 0; i < 5; i++) {
        if (scene->tree->icon[i] != -1) {
            icon = sub_02062338(scene->tree->icon[i]);
            if (icon != 0) {
                spr = sub_0207c2f4(scene->tree->frame[i]);
                if (spr != 0) {
                    spr->x = scene->tree->x + scene->tree->iconX[i] - 0x38;
                    spr->y = scene->tree->y + scene->tree->iconY[i];
                    sub_0207d260(scene->tree->frame[i], 2);
                    sub_0207d320(scene->tree->frame[i], 0x43);
                }
                spr = sub_0207c2f4(scene->tree->mark[i]);
                if (spr != 0) {
                    spr->x = scene->tree->x + scene->tree->iconX[i] - 0x10;
                    spr->y = scene->tree->y + scene->tree->iconY[i] - 8;
                    sub_0207d260(scene->tree->mark[i], 2);
                    sub_0207d320(scene->tree->mark[i], 0x43);
                }
                icon->x = scene->tree->x + scene->tree->iconX[i];
                icon->y = scene->tree->y + scene->tree->iconY[i];
                icon->h84 = 2;
                icon->h86 = 0x40;
            }
        }
        for (j = 0; j < 3; j++) {
            if (scene->tree->subIcon[i * 3 + j] != -1) {
                icon = sub_02062338(scene->tree->subIcon[i * 3 + j]);
                if (icon != 0) {
                    spr = sub_0207c2f4(scene->tree->subFrame[i * 3 + j]);
                    if (spr != 0) {
                        spr->x = scene->tree->x + scene->tree->subIconX[i * 3 + j] - 0x10;
                        spr->y = scene->tree->y + scene->tree->subIconY[i * 3 + j] + 8;
                        sub_0207d260(scene->tree->subFrame[i * 3 + j], 2);
                        sub_0207d320(scene->tree->subFrame[i * 3 + j], 0x43);
                    }
                    spr = sub_0207c2f4(scene->tree->subMark[i * 3 + j]);
                    if (spr != 0) {
                        spr->x = scene->tree->x + scene->tree->subIconX[i * 3 + j] - 0x10;
                        spr->y = scene->tree->y + scene->tree->subIconY[i * 3 + j] - 8;
                        sub_0207d260(scene->tree->subMark[i * 3 + j], 2);
                        sub_0207d320(scene->tree->subMark[i * 3 + j], 0x43);
                    }
                    icon->x = scene->tree->x + scene->tree->subIconX[i * 3 + j];
                    icon->y = scene->tree->y + scene->tree->subIconY[i * 3 + j];
                    icon->h84 = 2;
                    icon->h86 = 0x40;
                }
            }
        }
    }

    spr = sub_0207c2f4(scene->tree->cursor);
    if (spr != 0) {
        target = sub_02062338(scene->target);
        if (target != 0) {
            spr->x = target->x + 0x10;
            spr->y = target->y - 0x20;
            sub_0207c284(scene->tree->cursor, 0x10);
            func_ov07_0228CE40(scene);
            if (scene->tree->effect != -1) {
                x.part.whole = spr->x + 8;
                y.part.whole = spr->y;
                sub_0203d14c(scene->tree->effect, x, y);
            }
        }
    }

    for (i = 0; i < 5; i++) {
        spr = sub_0207c2f4(scene->tree->light[i]);
        if (spr != 0) {
            spr->x = scene->tree->lightX + offset.pos[i * 2];
            spr->y = scene->tree->lightY + offset.pos[i * 2 + 1];
            sub_0207c284(scene->tree->light[i], 0x10);
        }
    }
}
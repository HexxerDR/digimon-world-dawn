#include "types.h"

typedef struct Text022A76B4 {
    s32 bg;             /* 0x00 */
    s16 h4;
    s16 h6;
    s16 h8;
    s16 tile;           /* 0x0A */
    s16 color;          /* 0x0C */
    u8 padE[4];
    s16 w;              /* 0x12 */
    s16 h;              /* 0x14 */
    u8 pad16[6];
    s32 chr;            /* 0x1C */
    s32 map;            /* 0x20 */
    u8 pad24[4];
} Text022A76B4;

typedef struct Panel022A76B4 {
    s16 x[2];           /* 0x00 */
    s16 y[2];           /* 0x04 */
    s16 pal[2];         /* 0x08 */
    s16 sprPal[2];      /* 0x0C */
    Text022A76B4 name[2];   /* 0x10 */
    Text022A76B4 level[2];  /* 0x60 */
    s32 sprFrame[2];    /* 0xB0 */
    s32 sprType[2];     /* 0xB8 */
    s32 sprAttr[2];     /* 0xC0 */
    s32 sprIcon[2];     /* 0xC8 */
} Panel022A76B4;

typedef struct Scene022A76B4 {
    u8 pad0[0x48];
    Panel022A76B4 panel;
} Scene022A76B4;

typedef struct Task022A76B4 {
    u8 pad0[0x1C];
    Scene022A76B4 *scene;
} Task022A76B4;

typedef struct Mon022A76B4 {
    s32 uid;
    s32 species;        /* 0x04 */
    u8 pad8[0x12];
    u8 attr;            /* 0x1A */
    u8 pad1B[3];
    u8 type;            /* 0x1E */
    u8 pad1F[0x57];
    s16 level;          /* 0x76 */
} Mon022A76B4;

extern s32 g_arm9_022AB740;
extern s32 g_arm9_022AB700;

Task022A76B4 *sub_02082478(s32 task);
void sub_02051BC4(Text022A76B4 *text);
void sub_0201A154(void *dst, s32 value, u32 size);
u16 *sub_020304ec(Mon022A76B4 *mon);
s32 sub_020743d4(u16 *str);
void *sub_0204a05c(s32 size);
void sub_02051330(Text022A76B4 *text);
void sub_02052a0c(Text022A76B4 *text, u16 *str, s32 a, u16 b);
void sub_02052474(s16 x, s16 y, Text022A76B4 *text);
void sub_0207AD14(s32 spr);
s32 sub_0207aaa8(u16 res, s32 x, s32 y, s32 pal, u16 a);
void sub_0207d358(s32 spr, s32 a);
void sub_0207d298(s32 spr, s32 a);
s32 sub_020cce50(s32 type, s32 a);
void sub_0207c078(s32 spr, s32 anim, s32 a);
void sub_0203d86c(s32 value, s32 digits, u16 *dst, s32 a);
s32 sub_02033448(u8 attr, s32 x, s32 y, s32 pal, u16 a);
void sub_02061D5C(s32 spr);
s32 sub_02030698(s32 species);
s32 sub_02060a74(u16 res, s16 x, s16 y, u16 pal);
void sub_02066e84(s32 spr, s32 a);
void sub_02061b58(s32 spr, s32 a);

void func_ov12_022A76B4(s32 idx, Mon022A76B4 *mon, s32 x, s32 y, u16 tile, s32 pal, u16 sprPal)
{
    Text022A76B4 *text;
    Panel022A76B4 *panel;
    u16 *str;
    u16 *levelStr;
    s32 w;
    s32 iconY;
    s32 sprY;
    s32 iconX;
    s32 sprX;

    if (g_arm9_022AB740 == 0 || mon == 0) {
        return;
    }
    panel = &sub_02082478(g_arm9_022AB700)->scene->panel;
    panel->x[idx] = x;
    panel->y[idx] = y;
    panel->pal[idx] = pal;
    panel->sprPal[idx] = sprPal;

    if (panel->name[idx].w != 0 && panel->name[idx].h != 0) {
        sub_02051BC4(&panel->name[idx]);
        sub_0201A154(&panel->name[idx], 0, sizeof(Text022A76B4));
    }
    text = &panel->name[idx];
    str = sub_020304ec(mon);
    w = sub_020743d4(str);
    text->h4 = 2;
    text->tile = tile + 1;
    text->color = 1;
    text->w = w;
    text->h = 2;
    text->chr = (s32)sub_0204a05c(text->w * 64);
    text->map = (s32)sub_0204a05c(text->w * 4);
    text->bg = 1;
    sub_02051330(text);
    sub_02052a0c(text, str, 0, 9999);
    sub_02052474(x + 3, y + 1, text);

    if (panel->sprFrame[idx] != -1) {
        sub_0207AD14(panel->sprFrame[idx]);
        panel->sprFrame[idx] = -1;
    }
    iconY = y * 8 + 0x18;
    iconX = x * 8;
    sprY = (s16)iconY;
    sprX = (s16)(iconX + 0x70);
    panel->sprFrame[idx] = sub_0207aaa8(0x1EF, sprX, sprY, pal, 0);
    sub_0207d358(panel->sprFrame[idx], 0);
    sub_0207d298(panel->sprFrame[idx], 0);

    if (panel->sprType[idx] != -1) {
        sub_0207AD14(panel->sprType[idx]);
        panel->sprType[idx] = -1;
    }
    panel->sprType[idx] = sub_0207aaa8(0x93, sprX, sprY, pal, 0);
    sub_0207c078(panel->sprType[idx], sub_020cce50(mon->type, 0), -1);
    sub_0207d358(panel->sprType[idx], 1);
    sub_0207d298(panel->sprType[idx], 0);

    if (panel->level[idx].w != 0 && panel->level[idx].h != 0) {
        sub_02051BC4(&panel->level[idx]);
        sub_0201A154(&panel->level[idx], 0, sizeof(Text022A76B4));
    }
    text = &panel->level[idx];
    levelStr = sub_0204a05c(6);
    sub_0203d86c(mon->level, 2, levelStr, 0);
    w = sub_020743d4(levelStr);
    text->h4 = 2;
    text->tile = tile + 0x11;
    text->color = 5;
    text->w = w;
    text->h = 2;
    text->chr = (s32)sub_0204a05c(text->w * 64);
    text->map = (s32)sub_0204a05c(text->w * 4);
    text->bg = 3;
    sub_02051330(text);
    sub_02052a0c(text, levelStr, 0, 9999);
    sub_02052474(x + 0x11, y + 2, text);

    if (panel->sprAttr[idx] != -1) {
        sub_0207AD14(panel->sprAttr[idx]);
        panel->sprAttr[idx] = -1;
    }
    panel->sprAttr[idx] = sub_02033448(mon->attr, sprX, sprY, pal, 0xFFFF);
    sub_0207d298(panel->sprAttr[idx], 0);

    if (panel->sprIcon[idx] != -1) {
        sub_02061D5C(panel->sprIcon[idx]);
        panel->sprIcon[idx] = -1;
    }
    panel->sprIcon[idx] = sub_02060a74(sub_02030698(mon->species), iconX, iconY, sprPal);
    sub_02066e84(panel->sprIcon[idx], 0);
    sub_02061b58(panel->sprIcon[idx], 0x40000);
}
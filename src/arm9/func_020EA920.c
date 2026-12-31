#include "types.h"

typedef struct {
    u8 x, y, w, h;
} Rect8_020EA920;

typedef struct {
    u16 x, y, w, h;
} Rect16_020EA920;

typedef struct {
    Rect8_020EA920 name;    /* 0x00 */
    Rect8_020EA920 price;   /* 0x04 */
    Rect8_020EA920 rows;    /* 0x08 */
    Rect8_020EA920 level;   /* 0x0c */
    Rect16_020EA920 list;   /* 0x10 */
    Rect16_020EA920 title;  /* 0x18 */
} Layout020EA920;

typedef struct {
    u8 pad0[0x1a];
    u8 b1a;
    u8 pad1b[3];
    u8 b1e;
    u8 pad1f[0x57];
    s16 level;              /* 0x76 */
} Mon020EA920;

typedef struct {
    Mon020EA920 *mon;
    u8 rate;
    u8 pad5[3];
} Entry020EA920;

typedef struct {
    u8 b[0x78];
} Farm020EA920;

typedef struct {
    u8 pad0[0x20];
    Farm020EA920 *farms;    /* 0x20 */
    u8 pad24[0xa];
    s8 pal;                 /* 0x2e */
    u8 pad2f[5];
    Mon020EA920 *selected;  /* 0x34 */
    u8 pad38[0x14];
    s8 b4c;
    u8 win;                 /* 0x4d */
    u8 b4e;
    u8 winCount;            /* 0x4f */
    s32 sprites;            /* 0x50 */
    Entry020EA920 *list;    /* 0x54 */
    s32 count;              /* 0x58 */
    s32 total;              /* 0x5c */
    u8 pad60[2];
    s16 top;                /* 0x62 */
    u8 pad64[2];
    u16 page;               /* 0x66 */
} Obj020EA920;

extern Layout020EA920 data_0211CD34;

extern void sub_020ea7d8(Obj020EA920 *);
extern u16 *sub_020ea304(Mon020EA920 *, Farm020EA920 *);
extern void sub_020cfd04(s32, s32);
extern void sub_020cfd94(s32, s32);
extern void sub_0204ff5c(u8, s32, Rect16_020EA920, s32, s32);
extern void sub_020cfe24(s32, s32, s32, s32);
extern s32 sub_020cce9c(Mon020EA920 *);
extern u16 *sub_0203deb4(s32);
extern void sub_02051a04(u8, s16, s16, s16, s16, u16 *, s32, u8, s32, s32, u16);
extern u16 *sub_020ccee8(Mon020EA920 *);
extern u16 *sub_0203d86c(s32, s32, u16 *, s32);
extern s32 sub_020cce50(s32, Mon020EA920 *);
extern void sub_020cfc44(s32, s32, s32, s32);
extern s32 sub_020cce24(s32);
extern s32 sub_020cd5dc(Farm020EA920 *);
extern void sub_02051940(u8, s32, s32, s32, s32, u16 *, s32, s32, s32);
extern void sub_0204ff40(u8);

void func_arm9_020EA920(Obj020EA920 *o)
{
    u16 rateText[8];
    u16 text[8];
    Rect8_020EA920 name = data_0211CD34.name;
    Rect8_020EA920 level = data_0211CD34.level;
    Rect8_020EA920 price = data_0211CD34.price;
    u16 levelText[4];
    Entry020EA920 *e;
    u16 tile = 0;
    u8 win;
    s32 j;
    s32 i;
    s32 first;
    s32 showRate;
    u16 *p;

    sub_020ea7d8(o);
    if (o->page == 2 || o->page == 3 || o->page == 4 || o->page == 5) {
        sub_020cfd04(o->sprites, 0x1c);
        showRate = 1;
    } else {
        sub_020cfd94(o->sprites, 0x1c);
        showRate = 0;
    }

    win = o->win;
    sub_0204ff5c(win, o->b4c, data_0211CD34.list, 0, 0);

    for (i = 0; i < 6; i++) {
        sub_020cfe24(o->sprites, i + 10, 999, 0);
        sub_020cfe24(o->sprites, i + 16, 999, 0);
        sub_020cfe24(o->sprites, i + 22, 999, 0);
    }

    first = o->top;
    for (i = 0; i < 6 && first + i < o->count; i++) {
        s32 icon;

        j = first + i;
        e = &o->list[j];
        icon = sub_020cce9c(e->mon);
        if (e->mon == 0) {
            sub_02051a04(win, name.x, name.y, name.w, name.h, sub_0203deb4(0x10b), tile, o->pal + 1, 3, 1, 0);
        } else {
            s32 d = 1;

            if (e->mon == o->selected) {
                d = 0;
            }
            sub_02051a04(win, name.x, name.y, name.w, name.h, sub_020ccee8(e->mon), tile, o->pal + d, 3, 1, 0);
        }
        tile += name.w * name.h;
        name.y += name.h;

        if (e->mon != 0 && icon == -1) {
            p = sub_0203d86c(e->mon->level, 2, levelText, 0);
            *p = 0xffff;
            sub_02051a04(win, level.x, level.y + 1, level.w, level.h - 1, levelText, tile, o->pal + 1, 3, 5, 2);
            tile += level.w * level.h;
        }
        level.y += level.h;

        if (e->mon != 0) {
            if (!showRate) {
                sub_02051a04(win, price.x, price.y, price.w, price.h, sub_020ea304(e->mon, o->farms), tile,
                             o->pal, 3, 2, 8);
            } else {
                s32 color = 0x80;
                s32 rate = e->rate;

                if (rate > 100) {
                    color = 0x20;
                }
                if (rate < 100) {
                    color = 0x400;
                }
                p = sub_0203d86c(rate, 3, rateText, 2);
                *p = 0xffff;
                sub_02051a04(win, price.x, price.y, price.w, price.h, rateText, tile, o->pal + 1, 3, 2, color | 0xa);
            }
            tile += price.w * price.h;
        }
        price.y += price.h;

        if (e->mon != 0) {
            sub_020cfc44(o->sprites, i + 16, sub_020cce50(e->mon->b1e, e->mon), -1);
            sub_020cfe24(o->sprites, i + 16, 0x60, 0);
            sub_020cfc44(o->sprites, i + 10, sub_020cce24(e->mon->b1a), -1);
            sub_020cfe24(o->sprites, i + 10, 0x60, 0);
            sub_020cfe24(o->sprites, i + 22, 0x60, 0);
            if (icon != -1) {
                sub_020cfc44(o->sprites, i + 16, icon, -1);
                sub_020cfe24(o->sprites, i + 16, 0x5c, 0);
            }
        }
    }

    p = text;
    switch (o->page) {
    case 0:
        p = sub_0203d86c(o->total, 2, p, 0);
        p[0] = 0xb;
        p[1] = 0;
        p = sub_0203d86c(0x28, 2, p + 2, 0);
        *p = 0xffff;
        break;
    case 1:
        p = sub_0203d86c(o->total, 2, p, 0);
        p[0] = 0xb;
        p[1] = 0;
        p = sub_0203d86c(6, 2, p + 2, 0);
        *p = 0xffff;
        break;
    case 2:
        p = sub_0203d86c(o->total, 2, p, 0);
        p[0] = 0xb;
        p[1] = 0;
        p = sub_0203d86c(sub_020cd5dc(&o->farms[0]), 2, p + 2, 0);
        *p = 0xffff;
        break;
    case 3:
        p = sub_0203d86c(o->total, 2, p, 0);
        p[0] = 0xb;
        p[1] = 0;
        p = sub_0203d86c(sub_020cd5dc(&o->farms[1]), 2, p + 2, 0);
        *p = 0xffff;
        break;
    case 4:
        p = sub_0203d86c(o->total, 2, p, 0);
        p[0] = 0xb;
        p[1] = 0;
        p = sub_0203d86c(sub_020cd5dc(&o->farms[2]), 2, p + 2, 0);
        *p = 0xffff;
        break;
    case 5:
        p = sub_0203d86c(o->total, 2, p, 0);
        p[0] = 0xb;
        p[1] = 0;
        p = sub_0203d86c(sub_020cd5dc(&o->farms[3]), 2, p + 2, 0);
        *p = 0xffff;
        break;
    case 6:
        p[0] = 0;
        p[1] = 0xffff;
        break;
    }
    sub_02051940(o->winCount, 0, 0, 6, 2, text, 0, 4, 2);
    sub_0204ff40(win);
}


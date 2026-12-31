#include "types.h"

typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
} Sprite020711E0;

typedef struct {
    u8 pad0[0xe];
    s16 x;
    s16 y;
    s16 w;
} Window020711E0;

typedef struct {
    u8 pad0[0x10];
    u32 low : 24;           /* 0x10 */
    u32 use5 : 1;
    u32 use4 : 1;
    u32 use3 : 1;
    u32 use2 : 1;
    u32 use1 : 1;
    u32 b29 : 2;
    u32 use0 : 1;
} Skill020711E0;

typedef struct {
    u8 win;                 /* 0x00 */
    u8 flags;               /* 0x01 */
    s16 x;                  /* 0x02 */
    s16 y;                  /* 0x04 */
    s16 count;              /* 0x06 */
    s32 icons[7];           /* 0x08 */
    s32 marks[6];           /* 0x24 */
    u16 palettes[7];        /* 0x3c */
    s16 h4a;                /* 0x4a */
    u16 h4c;
    u16 screen;             /* 0x4e */
    u16 h50;
    s16 scroll;             /* 0x52 */
    u8 pad54[0x2ec];
    s16 items[0x4c];        /* 0x340 */
    s32 bar;                /* 0x3d8 */
    s32 w3dc;
} Panel020711E0;

typedef struct {
    u8 pad0[0xbb0];
    Panel020711E0 panel;    /* 0xbb0 = 0x0217F5C0 */
} Work020711E0;

extern Work020711E0 g_arm9_0217EA10;

extern Sprite020711E0 *sub_0207c338(s32 id);
extern Sprite020711E0 *sub_0207c2f4(s32 id);
extern Window020711E0 *sub_0204fbdc(u8 win);
extern Skill020711E0 *sub_02032d88(u16 id);
extern u16 *sub_0204d82c(s32 color);
extern u16 *sub_0204d86c(s32 color);
extern u16 *sub_0204d81c(s32 color);
extern u16 *sub_0204d85c(s32 color);
extern void sub_0200745c(void *dst, const void *src, u32 size);
extern void sub_02073524(u8, u8, u8, u8, u8, u8, s32, s32);
extern void sub_0204fe74(u8 win, s32 x, s32 y, s32 w, s32 h, s32 tile);
extern void sub_0205ffa0(s32 a, s32 b);
extern void sub_0205ffb8(s32 a);
extern u16 *sub_0203df2c(s32 id);
extern s32 sub_020743d4(u16 *text);
extern void sub_02051724(u8 win, s32 x, s32 y, s32 w, s32 h, u16 *text, s32 tile, s32 pal, s32 flags);

void func_arm9_020711E0(void)
{
    s32 count;
    Window020711E0 *win;
    Panel020711E0 *p = &g_arm9_0217EA10.panel;
    s32 i;
    Sprite020711E0 *spr;

    if (!(g_arm9_0217EA10.panel.flags & 1)) {
        return;
    }
    count = 6;
    if (p->count < 6) {
        count = p->count;
    }

    if (p->win == 0xff) {
        if (p->screen & 1) {
            for (i = 0; i < count; i++) {
                spr = sub_0207c338(p->icons[i]);
                if (spr != 0) {
                    spr->x = (p->x + 2) * 8;
                    spr->y = (p->y + 1 + i * 2) * 8;
                }
                spr = sub_0207c338(p->marks[i]);
                if (spr != 0) {
                    spr->x = (p->x + 0x14) * 8;
                    spr->y = (p->y + 1 + i * 2) * 8;
                }
            }
        } else {
            for (i = 0; i < count; i++) {
                spr = sub_0207c2f4(p->icons[i]);
                if (spr != 0) {
                    spr->x = (p->x + 2) * 8;
                    spr->y = (p->y + 1 + i * 2) * 8;
                }
                spr = sub_0207c2f4(p->marks[i]);
                if (spr != 0) {
                    spr->x = (p->x + 0x14) * 8;
                    spr->y = (p->y + 1 + i * 2) * 8;
                }
            }
        }
    } else {
        win = sub_0204fbdc(p->win);
        if (p->screen & 1) {
            for (i = 0; i < count; i++) {
                spr = sub_0207c338(p->icons[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 2)) * 8;
                    spr->y = (win->y + (p->y + 1 + i * 2)) * 8;
                }
                spr = sub_0207c338(p->marks[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 0x14)) * 8;
                    spr->y = (win->y + (p->y + 1 + i * 2)) * 8;
                }
            }
        } else {
            for (i = 0; i < count; i++) {
                spr = sub_0207c2f4(p->icons[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 2)) * 8;
                    spr->y = (win->y + (p->y + 1 + i * 2)) * 8;
                }
                spr = sub_0207c2f4(p->marks[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 0x14)) * 8;
                    spr->y = (win->y + (p->y + 1 + i * 2)) * 8;
                }
            }
        }
    }

    if (!(p->flags & 2)) {
        return;
    }
    p->flags &= ~2;
    for (i = 0; i < count; i++) {
        Skill020711E0 *skill = sub_02032d88(p->items[p->scroll + i] + 0x56);
        u16 *src;

        if (p->screen & 1) {
            src = sub_0204d82c(p->palettes[i] * 16 + 0x900);
            sub_0200745c(sub_0204d86c(p->palettes[i] * 16 + 0x900), src, 0x20);
            sub_02073524(skill->use0, skill->use1, skill->use2, skill->use3, skill->use4, skill->use5, p->palettes[i],
                         1);
        } else {
            src = sub_0204d81c(p->palettes[i] * 16 + 0x900);
            sub_0200745c(sub_0204d85c(p->palettes[i] * 16 + 0x900), src, 0x20);
            sub_02073524(skill->use0, skill->use1, skill->use2, skill->use3, skill->use4, skill->use5, p->palettes[i],
                         0);
        }
    }
    sub_0204fe74(p->win, p->x, p->y, 0x12, 0xc, 0);
    if (count > 0) {
        sub_0205ffa0(p->bar, p->scroll);
        sub_0205ffb8(p->bar);
        sub_0205ffb8(p->w3dc);
    } else {
        u16 *text = sub_0203df2c(0x17);
        s8 w = sub_020743d4(text) + 1;

        /* original bug: win is never set when p->win is 0xff (see bugs.md) */
        sub_02051724(p->win, (win->w - w) / 2, 5, w, 2, text, p->h4a + 1, 2, 0x84);
    }
}


#include "types.h"

typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
} Sprite0206D5D8;

typedef struct {
    u8 pad0[0xe];
    s16 x;
    s16 y;
} Window0206D5D8;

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
} Skill0206D5D8;

typedef struct {
    u8 pad0[0x2e];
    u16 skill;              /* 0x2e */
    u8 pad30[0xd];
    u8 skillLevel[6];       /* 0x3d */
} Species0206D5D8;

typedef struct {
    s32 w0;
    s32 species;            /* 0x04 */
    u8 pad8[0x4c];
    u16 skills[6];          /* 0x54 */
    u8 pad60[2];
    u16 learned[6];         /* 0x62 */
    u8 pad6e[8];
    s16 level;              /* 0x76 */
} Mon0206D5D8;

typedef struct {
    u8 win;                 /* 0x00 */
    u8 flags;               /* 0x01 */
    s16 x;                  /* 0x02 */
    s16 y;                  /* 0x04 */
    Mon0206D5D8 *mon;       /* 0x08 */
    u8 padc[0x14];
    s32 icons[6];           /* 0x20 */
    s32 w38;
    s32 costs[6];           /* 0x3c */
    u16 palettes[6];        /* 0x54 */
    s32 frame;              /* 0x60 */
    s32 w64;
    s32 arrow;              /* 0x68 */
    u8 pad6c[8];
    u16 screen;             /* 0x74 */
    u8 pad76[0x452];
    s32 w4c8;
    s32 w4cc;
    s32 w4d0;
    s32 w4d4;
    u8 b4d8;
} Panel0206D5D8;

typedef struct {
    u8 pad0[0xf90];
    Panel0206D5D8 panel;    /* 0xf90 = 0x0217F9A0 */
} Work0206D5D8;

extern Work0206D5D8 g_arm9_0217EA10;

extern Species0206D5D8 *sub_02032BA4(s32 species);
extern Sprite0206D5D8 *sub_0207c338(s32 id);
extern Sprite0206D5D8 *sub_0207c2f4(s32 id);
extern Skill0206D5D8 *sub_02032E4C(u16 id);
extern Window0206D5D8 *sub_0204fbdc(u8 win);
extern u16 *sub_0204d82c(s32 color);
extern u16 *sub_0204d81c(s32 color);
extern u16 *sub_0204d85c(s32 color);
extern void sub_0200745c(void *dst, const void *src, u32 size);
extern void sub_0207c250(s32 id, s32 mask);
extern void sub_0207c2bc(s32 id, s32 mask);
extern void sub_0207c21c(s32 id, s32 mask);
extern void sub_0207c284(s32 id, s32 mask);
extern void sub_02073524(u8, u8, u8, u8, u8, u8, s32, s32);
extern void sub_0204fe74(u8 win, s32 x, s32 y, s32 w, s32 h, s32 tile);
extern void sub_0205ffb8(s32 a);

void func_arm9_0206D5D8(void)
{
    Species0206D5D8 *species;
    Panel0206D5D8 *p = &g_arm9_0217EA10.panel;
    Sprite0206D5D8 *spr;
    Window0206D5D8 *win;
    Skill0206D5D8 *skill;
    u16 *src;
    s32 i;

    if (!(g_arm9_0217EA10.panel.flags & 1)) {
        return;
    }
    species = sub_02032BA4(p->mon->species);

    if (p->win == 0xff) {
        if (p->screen & 1) {
            for (i = 0; i < 6; i++) {
                spr = sub_0207c338(p->icons[i]);
                if (spr != 0) {
                    spr->x = (p->x + 2) * 8;
                    spr->y = (p->y + 3) * 8 + i * 16;
                }
                spr = sub_0207c338(p->costs[i]);
                if (spr != 0) {
                    spr->x = (p->x + 0x11) * 8;
                    spr->y = (p->y + 1) * 8 + i * 16;
                }
            }
            spr = sub_0207c338(p->frame);
            if (spr != 0) {
                spr->x = (p->x - 3) * 8 + 0x80;
                spr->y = (p->y - 3) * 8 + 0x60;
            }
            spr = sub_0207c338(p->arrow);
            if (spr != 0) {
                spr->x = (p->x + 0x11) * 8;
                spr->y = (p->y + 0xe) * 8;
            }
        } else {
            for (i = 0; i < 6; i++) {
                sub_02032E4C(p->mon->skills[i]);
                spr = sub_0207c2f4(p->icons[i]);
                if (spr != 0) {
                    spr->x = (p->x + 2) * 8;
                    spr->y = (p->y + 3) * 8 + i * 16;
                }
                spr = sub_0207c2f4(p->costs[i]);
                if (spr != 0) {
                    spr->x = (p->x + 0x11) * 8;
                    spr->y = (p->y + 1) * 8 + i * 16;
                }
            }
            spr = sub_0207c2f4(p->frame);
            if (spr != 0) {
                spr->x = (p->x - 3) * 8 + 0x80;
                spr->y = (p->y - 3) * 8 + 0x60;
            }
            spr = sub_0207c2f4(p->arrow);
            if (spr != 0) {
                spr->x = (p->x + 0x11) * 8;
                spr->y = (p->y + 0xe) * 8;
            }
        }
    } else {
        win = sub_0204fbdc(p->win);
        if (p->screen & 1) {
            for (i = 0; i < 6; i++) {
                spr = sub_0207c338(p->icons[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 2)) * 8;
                    spr->y = (win->y + (p->y + 3)) * 8 + i * 16;
                }
                spr = sub_0207c338(p->costs[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 0x11)) * 8;
                    spr->y = (win->y + (p->y + 1)) * 8 + i * 16;
                }
            }
            spr = sub_0207c338(p->frame);
            if (spr != 0) {
                spr->x = (win->x + (p->x - 3)) * 8 + 0x80;
                spr->y = (win->y + (p->y - 3)) * 8 + 0x60;
            }
            spr = sub_0207c338(p->arrow);
            if (spr != 0) {
                spr->x = (win->x + (p->x + 0x11)) * 8;
                spr->y = (win->y + (p->y + 0xe)) * 8;
            }
        } else {
            for (i = 0; i < 6; i++) {
                spr = sub_0207c2f4(p->icons[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 2)) * 8;
                    spr->y = (win->y + (p->y + 3)) * 8 + i * 16;
                }
                spr = sub_0207c2f4(p->costs[i]);
                if (spr != 0) {
                    spr->x = (win->x + (p->x + 0x11)) * 8;
                    spr->y = (win->y + (p->y + 1)) * 8 + i * 16;
                }
            }
            spr = sub_0207c2f4(p->frame);
            if (spr != 0) {
                spr->x = (win->x + (p->x - 3)) * 8 + 0x80;
                spr->y = (win->y + (p->y - 3)) * 8 + 0x60;
            }
            spr = sub_0207c2f4(p->arrow);
            if (spr != 0) {
                spr->x = (win->x + (p->x + 0x11)) * 8;
                spr->y = (win->y + (p->y + 0xe)) * 8;
            }
        }
    }

    if (!(p->flags & 2)) {
        return;
    }
    p->flags &= ~2;

    if (p->screen & 1) {
        for (i = 0; i < 6; i++) {
            if (i == 5) {
                skill = sub_02032E4C(species->skill);
            } else {
                skill = sub_02032E4C(p->mon->skills[i]);
            }
            src = sub_0204d82c(p->palettes[i] * 16 + 0x900);
            sub_0200745c(sub_0204d85c(p->palettes[i] * 16 + 0x900), src, 0x20);
            if (skill != 0) {
                if (p->mon->learned[i] == 0xffff) {
                    if (p->mon->level < species->skillLevel[i]) {
                        sub_0207c250(p->icons[i], 0x10);
                    } else {
                        sub_0207c2bc(p->icons[i], 0x10);
                        sub_02073524(skill->use0, skill->use1, skill->use2, skill->use3, skill->use4, skill->use5,
                                     p->palettes[i], 1);
                    }
                } else {
                    sub_0207c2bc(p->icons[i], 0x10);
                    sub_02073524(skill->use0, skill->use1, skill->use2, skill->use3, skill->use4, skill->use5,
                                 p->palettes[i], 1);
                }
            }
        }
    } else {
        for (i = 0; i < 6; i++) {
            if (i == 5) {
                skill = sub_02032E4C(species->skill);
            } else {
                skill = sub_02032E4C(p->mon->skills[i]);
            }
            src = sub_0204d81c(p->palettes[i] * 16 + 0x900);
            sub_0200745c(sub_0204d85c(p->palettes[i] * 16 + 0x900), src, 0x20);
            if (skill != 0) {
                if (p->mon->learned[i] == 0xffff) {
                    if (p->mon->level < species->skillLevel[i]) {
                        sub_0207c21c(p->icons[i], 0x10);
                    } else {
                        sub_0207c284(p->icons[i], 0x10);
                        sub_02073524(skill->use0, skill->use1, skill->use2, skill->use3, skill->use4, skill->use5,
                                     p->palettes[i], 0);
                    }
                } else {
                    sub_0207c284(p->icons[i], 0x10);
                    sub_02073524(skill->use0, skill->use1, skill->use2, skill->use3, skill->use4, skill->use5,
                                 p->palettes[i], 0);
                }
            }
        }
    }

    sub_0204fe74(p->win, p->x, p->y, 0x1c, 0xe, 0);
    sub_0205ffb8(p->w4c8);
    sub_0205ffb8(p->w4cc);
    if (p->b4d8 == 0) {
        sub_0205ffb8(p->w4d0);
    } else {
        sub_0205ffb8(p->w4d4);
    }
}



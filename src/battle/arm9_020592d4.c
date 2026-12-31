/* Merged source file: arm9 0x020592D4-0x0205A710, 24 functions, with the file's own data.
 * Written from src/arm9/func_<ADDR>.c; functions are in ROM order.
 *   .bss    0x0216FB6C-0x02170E60: slot list (8), moved flags (12), 12 BattleStat, 8 BattleView
 * The map's rows 0x0217009E to 0x02170C40 are inside the view array (0x02170C40 = view[7], walked downwards by
 * 0x020592D4). */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"
#include "shared/arm9_args.h"

/* 32-bit position of something on the screen; the pixel is the upper half */
typedef struct Pos {
    Split32 x;
    Split32 y;
} Pos;

/* text box of one battle unit, 0x28 bytes (GUESS; the field names are unknown) */
typedef struct TextBox {
    s32 w00;
    s16 h04;
    s16 h06;
    u8 pad08[2];
    u16 h0a;
    s16 h0c;
    u8 pad0e[4];
    s16 h12;
    s16 h14;
    u8 pad16[6];
    s32 w1c;
    s32 w20;
    s16 h24;
    u16 h26;
} TextBox;

/* HP or MP gauge, 0xA4 bytes */
typedef struct Gauge {
    u8 b00;
    u8 b01;
    u16 h02;
    u8 b04;
    u8 b05;
    u8 b06;
    u8 b07;
    s32 value;      /* 0x08 */
    s32 w0c;
    s32 max;        /* 0x10 */
    u16 h14;
    s16 h16;
    s16 x;          /* 0x18 */
    s16 y;          /* 0x1A */
    u8 pad1c[0xa4 - 0x1c];
} Gauge;

/* sprites of one battle unit: eight at 0x0216FD60 */
typedef struct BattleView {
    u8 flags;           /* 0x000 */
    s8 unit;            /* 0x001 */
    u16 state;          /* 0x002 */
    u8 size;            /* 0x004: 1-5 */
    u8 sprFrame;        /* 0x005 */
    u8 sprType;         /* 0x006 */
    u8 sprIcon;         /* 0x007 */
    u8 pad8[0x54];
    TextBox level;      /* 0x05C */
    Gauge hp;           /* 0x084 */
    Gauge mp;           /* 0x128 */
    u16 moveFrames;     /* 0x1CC */
    u16 moveWait;       /* 0x1CE */
    Pos pos[9];         /* 0x1D0: 0 frame, 2 HP, 4 MP, 5 type, 6 icon, 7 level */
    s32 speedX;         /* 0x218 */
    s32 speedY;         /* 0x21C */
} BattleView;           /* 0x220 */

/* HP and MP of one unit while the gauges move: twelve at 0x0216FB80 */
typedef struct BattleStat {
    s16 lastHp;         /* 0x00 */
    s16 hp;             /* 0x02 */
    s16 shownHp;        /* 0x04 */
    s16 maxHp;          /* 0x06 */
    s16 mp;             /* 0x08 */
    s16 shownMp;        /* 0x0A */
    s16 maxMp;          /* 0x0C */
    u8 hpFrames;        /* 0x0E */
    u8 mpFrames;        /* 0x0F */
    u8 ailment;         /* 0x10 */
    u8 shownAilment;    /* 0x11 */
    u8 level;           /* 0x12 */
    u8 pad13;
    s32 uid;            /* 0x14 */
    Split32 hpPos;      /* 0x18 */
    Split32 hpStep;     /* 0x1C */
    Split32 mpPos;      /* 0x20 */
    Split32 mpStep;     /* 0x24 */
} BattleStat;           /* 0x28 */

typedef struct Enemy {
    u16 species;        /* 0x00 */
    u8 pad2;
    u8 type;            /* 0x03 */
} Enemy;

/* .bss (defined from the highest address down) */
BattleView g_arm9_0216FD60[8];
BattleStat g_arm9_0216FB80[12];
u8 g_arm9_0216FB74[12];
s8 g_0216FB6C[8];

void func_arm9_02059888(BattleView *p, s32 a, s32 b);
void func_arm9_020597B8(BattleView *p, s32 v);
void func_arm9_02059860(BattleView *p);
void func_arm9_02059E38(s8 a);
s32 func_arm9_02059778(s32 idx);
s32 func_arm9_0205A360(s8 v);
s32 func_arm9_0205A3AC(s32 v);
s32 func_arm9_0205A3F8(s32 v);
void func_arm9_0205A434(s32 a);
void func_arm9_0205A650(s8 a);
/* The five offset blocks are used by 0x02059940 and 0x02059E9C.
   The five arms per block, also where they are equal, are confirmed by Digimon World DS: the same
   text (there dx is declared before dy) compiles to its version of 0x02059E9C, 0x0207D638. */
static inline void SetHpPos(BattleView *st)
{
    s32 dy;
    s32 dx;

    if (st->size == 1) {
        dx = 16;
        dy = -16;
    } else if (st->size == 2) {
        dx = 16;
        dy = -16;
    } else if (st->size == 3) {
        dx = 16;
        dy = -16;
    } else if (st->size == 4) {
        dx = 16;
        dy = -16;
    } else {
        dx = 16;
        dy = -16;
    }
    st->pos[2].x.h.hi = st->pos[0].x.h.hi + dx;
    st->pos[2].y.h.hi = st->pos[0].y.h.hi + dy;
}
static inline void SetMpPos(BattleView *st)
{
    s32 dy;
    s32 dx;

    if (st->size == 1) {
        dx = 16;
        dy = -8;
    } else if (st->size == 2) {
        dx = 0;
        dy = 0;
    } else if (st->size == 3) {
        dx = 0;
        dy = 0;
    } else if (st->size == 4) {
        dx = 0;
        dy = 0;
    } else {
        dx = 0;
        dy = 0;
    }
    st->pos[4].x.h.hi = st->pos[0].x.h.hi + dx;
    st->pos[4].y.h.hi = st->pos[0].y.h.hi + dy;
}
static inline void SetTypePos(BattleView *st)
{
    s32 dy;
    s32 dx;

    if (st->size == 1) {
        dx = 0;
        dy = -24;
    } else if (st->size == 2) {
        dx = 16;
        dy = -24;
    } else if (st->size == 3) {
        dx = 40;
        dy = -24;
    } else if (st->size == 4) {
        dx = 64;
        dy = -24;
    } else {
        dx = 88;
        dy = -24;
    }
    st->pos[5].x.h.hi = st->pos[0].x.h.hi + dx;
    st->pos[5].y.h.hi = st->pos[0].y.h.hi + dy;
}
static inline void SetIconPos(BattleView *st)
{
    s32 dy;
    s32 dx;

    if (st->size == 1) {
        dx = 16;
        dy = -48;
    } else if (st->size == 2) {
        dx = 32;
        dy = -48;
    } else if (st->size == 3) {
        dx = 56;
        dy = -48;
    } else if (st->size == 4) {
        dx = 80;
        dy = -48;
    } else {
        dx = 104;
        dy = -48;
    }
    st->pos[6].x.h.hi = st->pos[0].x.h.hi + dx;
    st->pos[6].y.h.hi = st->pos[0].y.h.hi + dy;
}
static inline void SetLevelPos(BattleView *st)
{
    s32 dy;
    s32 dx;

    if (st->size == 1) {
        dx = 6;
        dy = -24;
    } else if (st->size == 2) {
        dx = 22;
        dy = -24;
    } else if (st->size == 3) {
        dx = 46;
        dy = -24;
    } else if (st->size == 4) {
        dx = 70;
        dy = -24;
    } else {
        dx = 94;
        dy = -24;
    }
    st->pos[7].x.h.hi = st->pos[0].x.h.hi + dx;
    st->pos[7].y.h.hi = st->pos[0].y.h.hi + dy;
}
/* The same 18 writes are 0x02059888. */
static inline void ClearPos(BattleView *st)
{
    /* The y of entries 2 and 3 is never cleared: the ROM stores the y of entry 4 three times (0x02059ECC,
       0x02059ED4, 0x02059EDC, all [r4, #0x1f4]). Kept as in the original, see bugs.md. */
    st->pos[0].x.w = st->pos[0].y.w = 0;
    st->pos[1].x.w = st->pos[1].y.w = 0;
    st->pos[2].x.w = st->pos[4].y.w = 0;
    st->pos[3].x.w = st->pos[4].y.w = 0;
    st->pos[4].x.w = st->pos[4].y.w = 0;
    st->pos[5].x.w = st->pos[5].y.w = 0;
    st->pos[6].x.w = st->pos[6].y.w = 0;
    st->pos[7].x.w = st->pos[7].y.w = 0;
    st->pos[8].x.w = st->pos[8].y.w = 0;
}
/* 0x020592D4 */
void func_arm9_020592D4(void)
{
    s32 i;
    u8 *f;
    BattleStat *e;
    BattleView *p;
    s32 n;

    i = 0;
    f = g_arm9_0216FB74;
    e = g_arm9_0216FB80;
    do {
        *f = 0;
        if (e->hpFrames != 0) {
            *f = 1;
            e->hpPos.w = e->hpPos.w + e->hpStep.w;
            e->shownHp = e->hpPos.h.hi;
            e->hpFrames = e->hpFrames - 1;
            if (e->hpFrames == 0) {
                e->shownHp = e->hp;
            }
        }
        if (e->mpFrames != 0) {
            *f = 1;
            e->mpPos.w = e->mpPos.w + e->mpStep.w;
            e->shownMp = e->mpPos.h.hi;
            e->mpFrames = e->mpFrames - 1;
            if (e->mpFrames == 0) {
                e->shownMp = e->mp;
            }
        }
        if (e->ailment != e->shownAilment) {
            e->shownAilment = e->ailment;
            func_arm9_0205A650(i);
        }
        i = i + 1;
        f = f + 1;
        e = e + 1;
    } while (i < 0xc);
    n = 7;
    p = &g_arm9_0216FD60[7];
    do {
        if ((p->flags & 0x20) != 0) {
            if (g_arm9_0216FB74[p->unit] == 0) {
                g_arm9_0216FB74[p->unit] = 2;
            }
            if ((p->flags & 0x10) == 0) {
                p->flags = p->flags & ~0x20;
            }
        }
        if ((p->flags & 1) != 0) {
            if ((p->flags & 0x40) != 0 && p->state != 0) {
                p->state = p->state - 1;
                if (p->state == 0) {
                    sub_0204c8ac((func_arm9_0205A3F8(p->unit) + 5) * 0x10 + 0x900, 0x10, -11);
                    sub_0204c1fc();
                }
            }
            if ((p->flags & 2) != 0) {
                if (p->moveWait != 0) {
                    p->moveWait = p->moveWait - 1;
                }
                if (p->moveFrames != 0 && p->moveWait == 0) {
                    p->pos[0].x.w = p->pos[0].x.w + p->speedX;
                    p->pos[0].y.w = p->pos[0].y.w + p->speedY;
                    sub_02058f3c(p->sprFrame, p->pos[0].x.h.hi, p->pos[0].y.h.hi);
                    p->pos[2].x.w = p->pos[2].x.w + p->speedX;
                    p->pos[2].y.w = p->pos[2].y.w + p->speedY;
                    p->pos[4].x.w = p->pos[4].x.w + p->speedX;
                    p->pos[4].y.w = p->pos[4].y.w + p->speedY;
                    if (p->sprType != 0xff) {
                        p->pos[5].x.w = p->pos[5].x.w + p->speedX;
                        p->pos[5].y.w = p->pos[5].y.w + p->speedY;
                        sub_02058f3c(p->sprType, p->pos[5].x.h.hi, p->pos[5].y.h.hi);
                    }
                    p->pos[6].x.w = p->pos[6].x.w + p->speedX;
                    p->pos[6].y.w = p->pos[6].y.w + p->speedY;
                    sub_02058f3c(p->sprIcon, p->pos[6].x.h.hi, p->pos[6].y.h.hi);
                    p->pos[7].x.w = p->pos[7].x.w + p->speedX;
                    p->pos[7].y.w = p->pos[7].y.w + p->speedY;
                    p->moveFrames = p->moveFrames - 1;
                    if (p->moveFrames == 0) {
                        p->flags = p->flags & ~2;
                        p->flags = p->flags & ~8;
                        if ((p->flags & 4) != 0) {
                            func_arm9_02059E38(p->unit);
                        }
                    }
                }
            }
            if ((p->flags & 1) != 0) {
            if ((p->flags & 0x10) == 0 && func_arm9_02059778(p->unit) == 1) {
                func_arm9_0205A434(p->unit);
            }
            if ((p->flags & 0x10) == 0) {
                sub_02053444(&p->hp, p->pos[2].x.h.hi, p->pos[2].y.h.hi);
                if (p->unit <= 5) {
                    sub_02053444(&p->mp, p->pos[4].x.h.hi, p->pos[4].y.h.hi);
                }
                if ((p->flags & 8) == 0) {
                    sub_020527d8(&p->level, p->pos[7].x.h.hi, p->pos[7].y.h.hi);
                }
            } else {
                p->flags = p->flags & ~0x10;
            }
            }
        }
        p = p - 1;
        n = n - 1;
    } while (n >= 0);
}

/* 0x0205967C */
void func_arm9_0205967C(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        u8 *t;
        g_0216FB6C[i] = -1;
        g_arm9_0216FD60[i].flags = 0;
        t = sub_0204f2c8(5);
        g_arm9_0216FD60[i].level.h04 = 4;
        g_arm9_0216FD60[i].level.h06 = 0;
        g_arm9_0216FD60[i].level.h0a = 0xffff;
        g_arm9_0216FD60[i].level.h0c = 5;
        g_arm9_0216FD60[i].level.h12 = (*(u16 *)(t + 0xe) * 2 + 8) / 8;
        g_arm9_0216FD60[i].level.h14 = 1;
        g_arm9_0216FD60[i].level.w1c = 0;
        g_arm9_0216FD60[i].level.w20 = 0;
        g_arm9_0216FD60[i].level.h24 = 0;
        g_arm9_0216FD60[i].level.h26 = 0;
        g_arm9_0216FD60[i].level.w00 = 2;
        sub_02051330(&g_arm9_0216FD60[i].level);
    }
}

/* 0x02059724 */
void func_arm9_02059724(void) {
    s32 i = 0;
    BattleView *p = g_arm9_0216FD60;
    do {
        sub_02051bc4(&p->level);
        i++;
        p++;
    } while (i < 8);
}

/* 0x02059750 */
BattleStat *func_arm9_02059750(s8 i) {
    return &g_arm9_0216FB80[i];
}

/* 0x02059764 */
BattleView *func_arm9_02059764(u8 i) {
    return &g_arm9_0216FD60[i];
}

/* 0x02059778 */
s32 func_arm9_02059778(s32 idx) {
    u8 v = g_arm9_0216FB74[idx];
    if (v == 0) {
        return 0;
    }
    if (v == 2) {
        g_arm9_0216FB74[idx] = 0;
    }
    return 1;
}

/* 0x020597A4 */
void func_arm9_020597A4(s32 i) {
    g_arm9_0216FB74[i] = 1;
}

/* 0x020597B8 */
void func_arm9_020597B8(BattleView *p, s32 v) {
    Gauge *s = &p->hp;
    s->b00 = 0;
    s->b01 = 4;
    s->h02 = 0xffff;
    s->b04 = 1;
    s->b05 = 0;
    s->b06 = v;
    s->value = 0;
    s->w0c = 0;
    s->max = 1;
    s->h14 = 0;
    s->h16 = 0;
    sub_02052ec8(s);
    if (p->flags & 0x80) {
        return;
    }
    s = &p->mp;
    s->b00 = 1;
    s->b01 = 4;
    s->h02 = 0xffff;
    s->b04 = 1;
    s->b05 = 0;
    s->b06 = v;
    s->value = 0;
    s->w0c = 0;
    s->max = 1;
    s->h14 = 0;
    s->h16 = 0;
    sub_02052ec8(s);
}

/* 0x02059860 */
void func_arm9_02059860(BattleView *param_1)
{
    if ((param_1->flags & 0x80) == 0) {
        sub_0205335c(&param_1->mp);
    }
    sub_0205335c(&param_1->hp);
}

/* 0x02059888 */
void func_arm9_02059888(BattleView *p, s32 a, s32 b)
{
    s32 off;
    u8 t;

    p->pos[0].y.w = 0;
    p->pos[0].x.w = 0;
    p->pos[1].y.w = 0;
    p->pos[1].x.w = 0;
    p->pos[4].y.w = 0;
    p->pos[2].x.w = 0;
    p->pos[4].y.w = 0;
    p->pos[3].x.w = 0;
    p->pos[4].y.w = 0;
    p->pos[4].x.w = 0;
    p->pos[5].y.w = 0;
    p->pos[5].x.w = 0;
    p->pos[6].y.w = 0;
    p->pos[6].x.w = 0;
    p->pos[7].y.w = 0;
    p->pos[7].x.w = 0;
    p->pos[8].y.w = 0;
    p->pos[8].x.w = 0;
    t = p->size;
    if ((u8)(t + 0xff) <= 1) {
        off = 0;
    } else if ((u8)(t + 0xfd) <= 1) {
        off = -0x30;
    }
    p->pos[0].x.h.hi = a + off;
    p->pos[0].y.h.hi = b;
}

/* 0x02059914 */
void func_arm9_02059914(s8 v) {
    BattleView *p = &g_arm9_0216FD60[func_arm9_0205A360(v)];
    p->unit = v;
    p->sprType = 0xff;
}

/* 0x02059940 */
void func_arm9_02059940(s8 unit, s16 x, s16 y)
{
    s32 anim;
    s32 size;
    s32 frame;
    BattleStat *info;
    BattleView *view;
    s32 idx;
    u8 type;
    s32 slot;
    u8 enemy;
    u16 icon;
    u16 str[10];

    idx = func_arm9_0205A3F8(unit);
    view = &g_arm9_0216FD60[idx];
    info = &g_arm9_0216FB80[view->unit];
    slot = idx + 5;
    view->state = 0;
    view->flags = 0;
    view->sprFrame = slot;
    if (view->sprFrame != 0xff) {
        sub_02058dcc(view->sprFrame);
    }

    if (view->unit <= 5) {
        DigimonData *mon;

        frame = 0x30;
        mon = sub_02032ae4(info->uid);
        icon = sub_020306ec(mon->species);
        type = mon->unk1A;
        size = 1;
        anim = 4;
        enemy = 0;
    } else if (!(sub_0205487c() & 0x40)) {
        Enemy *foe;

        size = sub_02055ca0(info->uid);
        if (size == 2) {
            frame = 0x34;
            anim = 10;
        } else if (size == 3) {
            frame = 0x36;
            anim = 16;
        } else if (size == 4) {
            frame = 0x38;
            anim = 22;
        } else if (size == 5) {
            frame = 0x3a;
            anim = 28;
        } else {
            frame = 0x32;
            anim = 4;
            size = 1;
        }
        foe = sub_02032c38(info->uid);
        icon = sub_020306ec(foe->species);
        type = foe->type;
        enemy = 1;
    } else {
        DigimonData *mon;

        frame = 0x32;
        mon = sub_02053e6c(info->uid);
        icon = sub_020306ec(mon->species);
        type = mon->unk1A;
        size = 1;
        anim = 4;
        enemy = 1;
    }

    view->size = size;
    func_arm9_02059888(view, x, y);
    sub_02058b9c(frame, view->pos[0].x.h.hi, view->pos[0].y.h.hi, 2, 0, view->sprFrame);
    sub_02058eb8(view->sprFrame);
    if (enemy == 1) {
        view->flags |= 0x80;
    }
    func_arm9_020597B8(view, anim);

    SetHpPos(view);
    view->hp.value = info->shownHp;
    view->hp.w0c = info->maxHp;
    view->hp.max = info->maxHp;
    view->hp.x = view->pos[2].x.h.hi;
    view->hp.y = view->pos[2].y.h.hi;
    sub_0205353c(&view->hp);

    if (view->unit <= 5) {
        SetMpPos(view);
        view->mp.value = info->shownMp;
        view->mp.w0c = info->maxMp;
        view->mp.max = info->maxMp;
        view->mp.x = view->pos[4].x.h.hi;
        view->mp.y = view->pos[4].y.h.hi;
        sub_0205353c(&view->mp);
    }

    view->sprType = idx + 0x15;
    SetTypePos(view);
    sub_02058b9c(0x93, view->pos[5].x.h.hi, view->pos[5].y.h.hi, 4, 0, view->sprType);
    sub_02058eb8(view->sprType);
    if (info->ailment == 0xff) {
        sub_020590cc(view->sprType, type);
    } else if (info->ailment != 5) {
        sub_020590cc(view->sprType, info->ailment + 9);
    } else {
        sub_020590cc(view->sprType, type);
    }

    view->sprIcon = idx + 0xd;
    SetIconPos(view);
    sub_02058b9c(icon, view->pos[6].x.h.hi, view->pos[6].y.h.hi, slot, 0, view->sprIcon);
    sub_02058eb8(view->sprIcon);

    if (info->hp <= 0) {
        view->flags |= 0x40;
        view->state = 3;
    }

    sub_0203d86c(info->level, 2, str, 0);
    str[2] = 0xffff;
    SetLevelPos(view);
    sub_02052e94(&view->level, str);
    sub_02052648(&view->level, view->pos[7].x.h.hi, view->pos[7].y.h.hi);
    view->flags |= 0x11;
}

/* 0x02059E38 */
void func_arm9_02059E38(s8 a)
{
    BattleView *p = &g_arm9_0216FD60[func_arm9_0205A3F8(a)];
    if ((p->flags & 1) == 0) {
        return;
    }
    sub_02058dcc(p->sprIcon);
    sub_02058dcc(p->sprType);
    sub_02058dcc(p->sprFrame);
    func_arm9_02059860(p);
    p->flags &= ~1;
    func_arm9_0205A3AC(a);
}

/* 0x02059E9C */
void func_arm9_02059E9C(s8 a, s16 x, s16 y)
{
    BattleView *st = &g_arm9_0216FD60[func_arm9_0205A3F8(a)];

    ClearPos(st);

    st->pos[0].x.h.hi = x;
    st->pos[0].y.h.hi = y;
    sub_02058f3c(st->sprFrame, st->pos[0].x.h.hi, st->pos[0].y.h.hi);

    SetHpPos(st);
    sub_02053444(&st->hp, st->pos[2].x.h.hi, st->pos[2].y.h.hi);

    if (st->unit <= 5) {
        SetMpPos(st);
        sub_02053444(&st->mp, st->pos[4].x.h.hi, st->pos[4].y.h.hi);
    }

    SetTypePos(st);
    sub_02058f3c(st->sprType, st->pos[5].x.h.hi, st->pos[5].y.h.hi);

    SetIconPos(st);
    sub_02058f3c(st->sprIcon, st->pos[6].x.h.hi, st->pos[6].y.h.hi);

    SetLevelPos(st);
    sub_020527d8(&st->level, st->pos[7].x.h.hi, st->pos[7].y.h.hi);
}

/* 0x0205A134 */
/* starts four bytes earlier than its file in src is named: push {r0-r3} */
void func_arm9_0205A134(s32 a, s8 b, Split32 x, Split32 y, u16 e, u16 f)
{
    BattleView *p = &g_arm9_0216FD60[func_arm9_0205A3F8(b)];
    p->speedX = x.w;
    p->speedY = y.w;
    p->moveFrames = e;
    p->moveWait = f;
    p->flags |= 2;
    if (a == 1) {
        p->flags |= 4;
    }
}

/* 0x0205A1A8 */
s32 func_arm9_0205A1A8(s8 a) {
    s32 i = func_arm9_0205A3F8(a);
    return (g_arm9_0216FD60[i].flags & 2) == 0;
}

/* 0x0205A1D4 */
void func_arm9_0205A1D4(s8 a, u16 v)
{
    BattleView *p;
    s32 i;
    i = func_arm9_0205A3F8(a);
    p = &g_arm9_0216FD60[i];
    sub_02059024(p->sprFrame, v);
    p->hp.h14 = v;
    p->mp.h14 = v;
    sub_02059024(p->sprType, v);
    sub_02059024(p->sprIcon, v);
    p->level.h26 = v;
    g_arm9_0216FD60[i].flags |= 0x20;
}

/* 0x0205A238 */
void func_arm9_0205A238(s8 idx, s32 id, s16 a, s16 b)
{
    BattleStat *p = &g_arm9_0216FB80[idx];
    DigimonData *e = sub_02032ae4(id);

    g_arm9_0216FB80[idx].lastHp = a;
    p->shownHp = a;
    p->hp = e->hp;
    p->maxHp = e->hpMax;
    p->shownMp = b;
    p->mp = e->mp;
    p->maxMp = e->mpMax;
    p->shownAilment = 0xff;
    p->ailment = 0xff;
    p->level = e->level;
    p->uid = id;
    if (p->shownHp == p->hp) {
        p->hpFrames = 0;
    } else {
        p->hpFrames = 0x1e;
        p->hpPos.w = 0;
        p->hpPos.h.hi = p->shownHp;
        p->hpStep.h.hi = p->hp - p->shownHp;
        p->hpStep.w = p->hpStep.w / p->hpFrames;
    }
    if (p->shownMp == p->mp) {
        p->mpFrames = 0;
    } else {
        p->mpFrames = 0x1e;
        p->mpPos.w = 0;
        p->mpPos.h.hi = p->shownMp;
        p->mpStep.h.hi = p->mp - p->shownMp;
        p->mpStep.w = p->mpStep.w / p->mpFrames;
    }
}

/* 0x0205A34C */
u8 func_arm9_0205A34C(s8 a) {
    return func_arm9_0205A3F8(a) + 5;
}

/* 0x0205A360 */
s32 func_arm9_0205A360(s8 v)
{
    s8 i = 0;
    s8 *p = g_0216FB6C;
    do {
        if (*p == -1) {
            g_0216FB6C[i] = v;
            return i;
        }
        i++;
        p++;
    } while (i < 8);
    return -1;
}

/* 0x0205A3AC */
s32 func_arm9_0205A3AC(s32 v)
{
    s8 i = 0;
    s8 *p = g_0216FB6C;
    do {
        if (*p == v) {
            g_0216FB6C[i] = -1;
            return 1;
        }
        i++;
        p++;
    } while (i < 8);
    return 0;
}

/* 0x0205A3F8 */
s32 func_arm9_0205A3F8(s32 v)
{
    s32 i;
    s8 *p;
    i = 0;
    p = g_0216FB6C;
    do {
        if (*p == v) {
            return i;
        }
        i = (s8)(i + 1);
        p++;
    } while (i < 8);
    return -1;
}

/* 0x0205A434 */
void func_arm9_0205A434(s32 a)
{
    BattleView *o;
    BattleStat *e;
    u16 buf[10];
    u16 v;

    o = &g_arm9_0216FD60[func_arm9_0205A3F8(a)];
    e = &g_arm9_0216FB80[o->unit];
    if (e->lastHp > 0 && e->shownHp <= 0) {
        sub_0204c8ac((func_arm9_0205A3F8(a) + 5) * 0x10 + 0x900, 0x10, -11);
        sub_0204c1fc();
        o->flags = o->flags | 0x40;
        e->ailment = 0xff;
        e->shownAilment = 0xff;
    } else if (e->lastHp <= 0 && e->shownHp > 0) {
        sub_0204c8ac((func_arm9_0205A3F8(a) + 5) * 0x10 + 0x900, 0x10, 0);
        sub_0204c1fc();
        o->flags = o->flags & ~0x40;
        e->ailment = 0xff;
        e->shownAilment = 0xff;
    }
    o->hp.value = e->shownHp;
    o->hp.x = o->pos[2].x.h.hi;
    o->hp.y = o->pos[2].y.h.hi;
    sub_0205353c(&o->hp);
    if (o->unit <= 5) {
        o->mp.value = e->shownMp;
        o->mp.x = o->pos[4].x.h.hi;
        o->mp.y = o->pos[4].y.h.hi;
        sub_0205353c(&o->mp);
    }
    if ((o->flags & 8) == 0) {
        sub_0203d86c(e->level, 2, buf, 0);
        buf[2] = 0xffff;
        sub_02052e94(&o->level, buf);
        sub_02052648(&o->level, o->pos[7].x.h.hi, o->pos[7].y.h.hi);
    }
    o->flags = o->flags | 0x10;
    if (o->unit <= 5) {
        DigimonData *m = sub_02032ae4(e->uid);
        v = m->unk1A;
    } else if ((sub_0205487c() & 0x40) == 0) {
        Enemy *m = sub_02032c38(e->uid);
        v = m->type;
    } else {
        DigimonData *m = sub_02053e6c(e->uid);
        v = m->unk1A;
    }
    if (e->ailment == 0xff) {
        sub_020590cc(o->sprType, v);
        return;
    }
    if (e->ailment != 5) {
        sub_020590cc(o->sprType, e->ailment + 9);
        return;
    }
    sub_020590cc(o->sprType, v);
}

/* 0x0205A650 */
void func_arm9_0205A650(s8 a)
{
    s32 idx = func_arm9_0205A3F8(a);
    BattleView *o = &g_arm9_0216FD60[idx];
    BattleStat *e = &g_arm9_0216FB80[o->unit];
    u8 v;
    s32 t;

    o->flags |= 0x10;
    if (o->unit <= 5) {
        DigimonData *m = sub_02032ae4(e->uid);
        v = m->unk1A;
    } else if ((sub_0205487c() & 0x40) == 0) {
        Enemy *m = sub_02032c38(e->uid);
        v = m->type;
    } else {
        DigimonData *m = sub_02053e6c(e->uid);
        v = m->unk1A;
    }
    t = e->ailment;
    if (t == 0xff) {
        sub_020590cc(o->sprType, v);
        return;
    }
    if (t != 5) {
        sub_020590cc(o->sprType, t + 9);
    } else {
        sub_020590cc(o->sprType, v);
    }
}

/* arm9 0x02077480-0x02077924, 10 functions: eight scroll bars run as tasks.
 * Written by hand from src\arm9\func_<ADDR>.c; functions are in ROM order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/overlays.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"

/* the knob of a bar, the record of 0207C2F4 */
typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
    u8 pad8[0x12];
    u16 h1a;
} Knob;

/* the task of one bar */
typedef struct Bar {
    u8 pad0[0x10];
    void (*end)(void);
    u8 pad14[8];
    s32 id;
    u16 h20;                /* state */
    s16 h22;
    s16 h24;
    s16 h26;                /* value */
    s16 h28;                /* largest value */
    s16 h2a;                /* left */
    s16 h2c;                /* top */
    s16 h2e;                /* right */
    s16 h30;                /* bottom */
    s16 h32;                /* width */
    s16 h34;                /* height */
    u8 b36;
    u8 b37;
    Knob *p38;
    s16 h3c;
    s16 h3e;
    void (*f40)(struct Bar *);
    u8 b44;
    u8 b45;
} Bar;

/* the set-up of one bar */
typedef struct {
    s16 h0;                 /* value */
    s16 h2;
    s16 h4;
    s16 h6;                 /* x */
    s16 h8;                 /* y */
    s16 hA;                 /* width */
    s16 hC;                 /* height */
    s32 w10;                /* knob sprite */
    s16 h14;
    s16 h16;
} BarCfg;

s32 data_02181C18[8];

void func_arm9_02077480(void);
s32 func_arm9_020774A4(s32 a, BarCfg *q);
void func_arm9_0207765C(s32 h);
void func_arm9_020776A8(void);
void func_arm9_0207772C(Bar *o, s32 x, s32 y);
void func_arm9_02077854(s32 h);
void func_arm9_02077880(s32 h);
s32 func_arm9_020778AC(s32 h);
void func_arm9_020778C4(s32 h, s32 v);
Bar *func_arm9_020778DC(s32 h);

/* 0x02077480 */
void func_arm9_02077480(void) {
    s32 i = 0;
    do {
        data_02181C18[i] = -1;
        i = i + 1;
    } while (i < 8);
}

/* 0x020774A4 */
s32 func_arm9_020774A4(s32 a, BarCfg *q)
{
    Bar *o;
    s32 *p;
    s32 i;
    s16 v;
    s16 x;
    s32 d;

    p = 0;
    for (i = 0; i < 8; i++) {
        if (data_02181C18[i] == -1) {
            p = &data_02181C18[i];
            break;
        }
    }
    if (p == 0) {
        return -1;
    }
    o = sub_02082320(func_arm9_020776A8, 0x11f);
    o->end = 0;
    o->id = sub_020824b8(o);
    *p = o->id;
    o->h20 = 0;
    o->h22 = 0;
    o->h24 = 0;
    v = q->h4 - q->h2;
    if (v < 0) {
        v = 0;
    }
    o->h28 = v;
    x = q->h0;
    if (x > v) {
        x = v;
    } else if (x < 0) {
        x = 0;
    }
    o->h26 = x;
    o->h2a = q->h6;
    o->h2c = q->h8;
    o->h2e = q->h6 + q->hA;
    o->h30 = q->h8 + q->hC;
    o->h32 = q->hA;
    o->h34 = q->hC;
    o->b36 = 0;
    o->b37 = 0;
    if (o->h26 > o->h28) {
        o->b36 = 1;
    }
    if (o->h26 < o->h28) {
        o->b37 = 1;
    }
    o->p38 = sub_0207c2f4(q->w10);
    o->p38->h2 = o->h2a + q->h14;
    d = o->h26 * 100 / o->h28;
    o->p38->h6 = q->h16 + (o->h2c + o->h34 * d / 100);
    o->h3c = q->h14;
    o->h3e = q->h16;
    o->f40 = (void (*)(Bar *))a;
    o->b44 = 0;
    return *p;
}

/* 0x0207765C */
void func_arm9_0207765C(s32 h)
{
    s32 i;
    if (h == -1) {
        return;
    }
    i = 0;
    do {
        if (h == data_02181C18[i]) {
            sub_020823e8(h);
            data_02181C18[i] = -1;
            return;
        }
        i++;
    } while (i < 8);
}

/* 0x020776A8 */
void func_arm9_020776A8(void)
{
    Bar *o;
    s32 x;
    s32 y;

    o = sub_0208245c();
    x = -1;
    y = x;
    if (sub_0208113c() != 0) {
        x = (s16)sub_0208118c();
        y = (s16)sub_0208119c();
    }
    switch (o->h20) {
    case 0:
        break;
    case 1:
        return;
    case 2:
        o->h20 = 0;
        break;
    default:
        return;
    }
    if (o->f40 != 0) {
        o->f40(o);
    }
    func_arm9_0207772C(o, x, y);
}

/* 0x0207772C */
void func_arm9_0207772C(Bar *o, s32 x, s32 y)
{
    s32 i;
    s32 acc;
    s32 in = 0;
    s32 lim;
    s16 q;

    o->p38->h6 = o->h3e + (o->h2c + (o->h26 * o->h34) / o->h28);
    if (sub_0208115c() != 0) {
        o->b45 = 0;
    }
    if (o->h2a > x || o->h2e < x || o->h2c > y || o->h30 < y) {
    } else {
        in = 1;
    }
    if (in == 0) {
        if (sub_0208114c() != 0) {
            o->b45 = 1;
        }
        return;
    }
    if (o->b45 == 1) {
        return;
    }
    q = ((s16)(y - o->h2c) * 1000) / o->h34;
    o->p38->h6 = y + o->h3e;
    if (q == 1000) {
        o->h26 = o->h28;
        return;
    }
    lim = o->h28 + 1;
    i = 0;
    if (lim <= 0) {
        return;
    }
    acc = 0;
    do {
        if (q <= acc / lim) {
            o->h26 = i;
            return;
        }
        i++;
        acc += 1000;
    } while (i < lim);
}

/* 0x02077854 */
void func_arm9_02077854(s32 h) {
    Bar *o = func_arm9_020778DC(h);
    if (o == 0) {
        return;
    }
    o->h20 = 1;
    o->p38->h1a = o->p38->h1a | 0x10;
}

/* 0x02077880 */
void func_arm9_02077880(s32 h) {
    Bar *o = func_arm9_020778DC(h);
    if (o == 0) {
        return;
    }
    o->h20 = 2;
    o->p38->h1a = o->p38->h1a & ~0x10;
}

/* 0x020778AC */
s32 func_arm9_020778AC(s32 h)
{
    Bar *r = func_arm9_020778DC(h);
    if (r != 0) {
        return r->h26;
    }
    return 0;
}

/* 0x020778C4 */
void func_arm9_020778C4(s32 h, s32 v)
{
    Bar *r = func_arm9_020778DC(h);
    if (r != 0) {
        r->h26 = v;
    }
}

/* 0x020778DC */
Bar *func_arm9_020778DC(s32 h)
{
    s32 i;
    if (h == -1) {
        return 0;
    }
    i = 0;
    do {
        if (h == data_02181C18[i]) {
            return sub_02082478(h);
        }
        i++;
    } while (i < 8);
    return 0;
}

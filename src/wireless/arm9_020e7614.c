/* arm9_020e7614: 7 functions 0x020E7614-0x020E8B70. A task with two menus of the lower screen. */
#include "types.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_game_h.h"
#include "shared/globals.h"
#include "shared/structs_h.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void); /* destructor */
    u8 pad14[8];
    s32 w1c; /* result of 020CDD2C != 0 */
    s32 state;
    s32 w24; /* sprite set of the first menu, -1 = none */
    s32 w28; /* its choice */
    s32 w2c; /* sprite set of the second menu */
    s32 w30; /* its choice */
    s32 w34;
    s32 w38; /* message that refuses a choice, -1 = none */
    s8 b3c; /* window */
    u8 b3d; /* window of the help line */
    u8 pad3e[2];
    s32 w40; /* help text wanted */
    s32 w44; /* help text shown */
    s32 w48;
    s32 w4c;
} Task020E7614;

void func_arm9_020E7614(void);
s32 func_arm9_020E76A4(void);
void func_arm9_020E76C0(Task020E7614 *o);
void func_arm9_020E772C(void);
s32 func_arm9_020E7754(void);
s32 func_arm9_020E77B0(void);
void func_arm9_020E77BC(void);

u16 g_arm9_0212FCF8[2] = { 0x4d, 0x4e };
u16 g_arm9_0212FCFC[3] = { 0x54, 0x55, 0x56 };
u16 g_arm9_0212FD02[4] = { 0x4f, 0x50, 0x51, 0x52 };

SpriteEntry g_arm9_0212FD0A[4] = {
    { 0x262, -0x80, 0x40, 0, 0, 0, 2, 0, -1, 0 },
    { 0x262, -0x80, 0x60, 0, 0, 0, 2, 2, -1, 0 },
    { 0x170, 0x10, 0xc0, 2, 0, 0, 2, 0, -1, 0 },
    { 0x16f, 0x38, 0xc0, 2, 0, 0, 2, 0, -1, 0 },
};

SpriteEntry g_arm9_0212FD4A[5] = {
    { 0x262, -0x80, 0x28, 0, 0, 0, 2, 14, -1, 0 },
    { 0x262, -0x80, 0x48, 0, 0, 0, 2, 16, -1, 0 },
    { 0x262, -0x80, 0x68, 0, 0, 0, 2, 18, -1, 0 },
    { 0x16e, 0x10, 0xc0, 2, 0, 0, 2, 0, -1, 0 },
    { 0x16f, 0x38, 0xc0, 2, 0, 0, 2, 0, -1, 0 },
};

SpriteEntry g_arm9_0212FD9A[6] = {
    { 0x262, -0x80, 0x20, 0, 0, 0, 2, 4, -1, 0 },
    { 0x262, -0x80, 0x40, 0, 0, 0, 2, 6, -1, 0 },
    { 0x262, -0x80, 0x60, 0, 0, 0, 2, 8, -1, 0 },
    { 0x262, -0x80, 0x80, 0, 0, 0, 2, 10, -1, 0 },
    { 0x16e, 0x10, 0xc0, 2, 0, 0, 2, 0, -1, 0 },
    { 0x16f, 0x38, 0xc0, 2, 0, 0, 2, 0, -1, 0 },
};

/* aligned(4): allowed for this table only. ROM: the script stands at 0x0212FDFC, two bytes behind the end
   of the table before it (0x0212FDFA, all others follow without a gap), and 0x020E77BC, which reads it, loads o->b3d again for the call of
   0204FE74 (the per-function file had b3d volatile for that; volatile is gone). */
s16 g_arm9_0212FDFC[116] __attribute__((aligned(4))) = {
    1, 0, 4, 0, 128, 5, 0, 4, 1, 128, 5, 4, 2, 1, 10, 12,
    0, 0, 8, 1, 0, 1, 13, 0, 1, -1, -1, -1, 11, 12, 0, 1,
    8, 1, 0, 2, 13, 1, 2, -1, -1, -1, 11, 2, 1, 11, 12, 0,
    0, 8, 1, 0, 0, 13, 0, 0, -1, -1, -1, 11, 12, 0, 1, 8,
    1, 0, 3, 13, 1, 3, -1, -1, -1, 11, 2, 1, 20, 5, 0, -32,
    5, 0, 4, 1, 384, 6, 0, 2, 1, 21, 4, 0, 384, 6, 0, 5,
    1, -32, 5, 0, 2, 1, 30, 4, 0, 384, 5, 0, 4, 1, 384, 5,
    4, 2, 15, 0,
}; /* sprite script */

s16 g_arm9_0212FEE4[226] = {
    1, 0, 4, 0, 128, 5, 0, 4, 1, 128, 5, 4, 4, 2, 128, 5,
    8, 2, 1, 10, 12, 0, 0, 8, 1, 0, 15, 13, 0, 15, -1, -1,
    -1, 11, 12, 0, 1, 8, 1, 0, 16, 13, 1, 16, -1, -1, -1, 11,
    12, 0, 2, 8, 1, 0, 18, 13, 2, 18, -1, -1, -1, 11, 2, 1,
    11, 12, 0, 0, 8, 1, 0, 14, 13, 0, 14, -1, -1, -1, 11, 12,
    0, 1, 8, 1, 0, 17, 13, 1, 17, -1, -1, -1, 11, 12, 0, 2,
    8, 1, 0, 18, 13, 2, 18, -1, -1, -1, 11, 2, 1, 12, 12, 0,
    0, 8, 1, 0, 14, 13, 0, 14, -1, -1, -1, 11, 12, 0, 1, 8,
    1, 0, 16, 13, 1, 16, -1, -1, -1, 11, 12, 0, 2, 8, 1, 0,
    19, 13, 2, 19, -1, -1, -1, 11, 2, 1, 20, 5, 0, -32, 5, 0,
    4, 1, 384, 6, 0, 4, 2, 384, 6, 0, 2, 1, 21, 4, 0, 384,
    6, 0, 5, 1, -32, 5, 0, 4, 2, 384, 6, 0, 2, 1, 22, 4,
    0, 384, 6, 0, 4, 1, 384, 6, 0, 5, 2, -32, 5, 0, 2, 1,
    30, 4, 0, 384, 5, 0, 4, 1, 384, 5, 4, 4, 2, 384, 5, 8,
    2, 15,
}; /* sprite script */

s16 g_arm9_021300A8[478] = {
    1, 0, 4, 0, 128, 5, 0, 4, 1, 128, 5, 4, 4, 2, 128, 5,
    8, 4, 3, 128, 5, 12, 8, 0, 1, 0, 13, 3, 10, -1, -1, -1,
    11, 8, 0, 1, 1, 13, 3, 12, -1, -1, -1, 11, 2, 1, 10, 12,
    0, 0, 8, 1, 0, 5, 13, 0, 5, -1, -1, -1, 11, 12, 0, 1,
    8, 1, 0, 6, 13, 1, 6, -1, -1, -1, 11, 12, 0, 2, 8, 1,
    0, 8, 13, 2, 8, -1, -1, -1, 11, 12, 0, 3, 8, 0, 1, 0,
    8, 1, 0, 10, 13, 3, 10, -1, -1, -1, 11, 10, 0, 1, 1, 8,
    1, 0, 12, 13, 3, 12, -1, -1, -1, 11, 11, 2, 1, 11, 12, 0,
    0, 8, 1, 0, 4, 13, 0, 4, -1, -1, -1, 11, 12, 0, 1, 8,
    1, 0, 7, 13, 1, 7, -1, -1, -1, 11, 12, 0, 2, 8, 1, 0,
    8, 13, 2, 8, -1, -1, -1, 11, 12, 0, 3, 8, 0, 1, 0, 8,
    1, 0, 10, 13, 3, 10, -1, -1, -1, 11, 10, 0, 1, 1, 8, 1,
    0, 12, 13, 3, 12, -1, -1, -1, 11, 11, 2, 1, 12, 12, 0, 0,
    8, 1, 0, 4, 13, 0, 4, -1, -1, -1, 11, 12, 0, 1, 8, 1,
    0, 6, 13, 1, 6, -1, -1, -1, 11, 12, 0, 2, 8, 1, 0, 9,
    13, 2, 9, -1, -1, -1, 11, 12, 0, 3, 8, 0, 1, 0, 8, 1,
    0, 10, 13, 3, 10, -1, -1, -1, 11, 10, 0, 1, 1, 8, 1, 0,
    12, 13, 3, 12, -1, -1, -1, 11, 11, 2, 1, 13, 12, 0, 0, 8,
    1, 0, 4, 13, 0, 4, -1, -1, -1, 11, 12, 0, 1, 8, 1, 0,
    6, 13, 1, 6, -1, -1, -1, 11, 12, 0, 2, 8, 1, 0, 8, 13,
    2, 8, -1, -1, -1, 11, 12, 0, 3, 8, 0, 1, 0, 8, 1, 0,
    11, 13, 3, 11, -1, -1, -1, 11, 10, 0, 1, 1, 8, 1, 0, 13,
    13, 3, 13, -1, -1, -1, 11, 11, 2, 1, 20, 5, 0, -32, 5, 0,
    4, 1, 384, 6, 0, 4, 2, 384, 6, 0, 4, 3, 384, 6, 0, 2,
    1, 21, 4, 0, 384, 6, 0, 5, 1, -32, 5, 0, 4, 2, 384, 6,
    0, 4, 3, 384, 6, 0, 2, 1, 22, 4, 0, 384, 6, 0, 4, 1,
    384, 6, 0, 5, 2, -32, 5, 0, 4, 3, 384, 6, 0, 2, 1, 23,
    4, 0, 384, 6, 0, 4, 1, 384, 6, 0, 4, 2, 384, 6, 0, 5,
    3, -32, 5, 0, 2, 1, 30, 4, 0, 384, 5, 0, 4, 1, 384, 5,
    4, 4, 2, 384, 5, 8, 4, 3, 384, 5, 12, 2, 15, 0,
}; /* sprite script */

u32 g_arm9_021FA8DC; /* the task */

/* 0x020E7614 */
void func_arm9_020E7614(void)
{
    Task020E7614 *o;
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    sub_0204e848(0, 1);
    o = sub_02082320(func_arm9_020E77BC, 0x110);
    o->f10 = func_arm9_020E772C;
    o->w24 = -1;
    o->w28 = -1;
    o->w2c = -1;
    o->w30 = -1;
    o->w1c = 0;
    o->b3c = -1;
    o->b3d = 0xff;
    o->w40 = -1;
    o->w44 = -1;
    o->w38 = -1;
    func_arm9_020E76C0(o);
    g_arm9_021FA8DC = sub_020824b8(o);
}

/* 0x020E76A4 */
s32 func_arm9_020E76A4(void)
{
    return g_arm9_021FA8DC == 0;
}

/* 0x020E76C0 */
void func_arm9_020E76C0(Task020E7614 *o)
{
    s32 r;
    o->state = 0;
    r = (sub_020cdd2c() != 0);
    o->w1c = r;
    if (r == 1) g_arm9_0212FD02[3] = 0x53; else g_arm9_0212FD02[3] = 0x52;
    sub_020d3a8c(1, 3, 0xb);
    sub_020d3aa4(0);
    sub_020e7518(o);
    sub_0204becc(0x1c);
}

/* 0x020E772C */
void func_arm9_020E772C(void)
{
    sub_0208245c();
    sub_0204bf00();
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021FA8DC = 0;
}

/* 0x020E7754 */
s32 func_arm9_020E7754(void)
{
    s32 i;
    s32 n;
    DigimonData *p;
    n = 0;
    p = g_021357C8.digimon;
    for (i = 0; i < 0x28; i++, p++) {
        if (p->id != 0 && sub_02030528(p->id) != 1 && (sub_02030c20(p) & 0x1e) == 0) {
            n++;
        }
    }
    return n > 0;
}

/* 0x020E77B0 */
s32 func_arm9_020E77B0(void)
{
    return func_arm9_020E7754();
}

/* 0x020E77BC */
void func_arm9_020E77BC(void)
{
    Task020E7614 *o;
    s32 sel;
    s32 cancel;
    s32 ok;
    s32 hit;
    s32 r;
    s32 x;

    o = sub_0208245c();
    cancel = 0;
    ok = 0;
    switch (o->state) {
    case 0:
        sub_0204ef08(2, -1, 0xf);
        sub_020d2ee8(0, 0, 0);
        sub_020e7090(7, 7);
        o->w28 = 0;
        o->w30 = 0;
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 1;
        break;
    case 1:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) != 1) {
            o->state = 0x3e8;
        }
        break;
    case 0x3e8:
        if (o->w28 < 0 || o->w28 >= 2) {
            o->w28 = 0;
        }
        o->w24 = sub_020cf314(g_arm9_0212FD0A, 4, 0, 1);
        sub_020cf668(o->w24, g_arm9_0212FDFC);
        sub_020cf7c0(o->w24, 0);
        o->state = 0x3e9;
        break;
    case 0x3e9:
        if (sub_020cf9a8(o->w24, -1, 2) == 1) {
            break;
        }
        o->state = 0x3ea;
        sub_020cf7c0(o->w24, o->w28 + 10);
        o->w40 = g_arm9_0212FCF8[o->w28];
    case 0x3ea:
        sel = o->w28;
        if (sub_0208113c() != 0) {
            hit = sub_0208118c();
            x = sub_0208119c();
            hit = sub_020cfb40(o->w24, -1, hit, x);
            if (sub_0208114c() != 0) {
                switch (hit) {
                case 0:
                    if (sel == 0 && sel == o->w28) {
                        ok = 1;
                    }
                    break;
                case 1:
                    if (sel == 1 && sel == o->w28) {
                        ok = 1;
                    }
                    break;
                case 3:
                    ok = 1;
                    break;
                case 2:
                    sub_0204bfa4(1);
                    cancel = 1;
                    break;
                }
            }
            if (ok == 0 && cancel == 0) {
                switch (hit) {
                case 0:
                    sel = 0;
                    break;
                case 1:
                    sel = 1;
                    break;
                }
            }
        } else if (sub_020ccbdc(0x40, o->w28 == 0) != 0) {
            sel = (o->w28 + 1) % 2;
        } else if (sub_020ccbdc(0x80, o->w28 == 1) != 0) {
            sel = (o->w28 + 3) % 2;
        } else if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            cancel = 1;
        } else if (sub_02080abc() & 1) {
            ok = 1;
        }
        if (ok != 0) {
            if (o->w28 >= 2) {
                o->w28 = 2;
            } else if (o->w28 <= 0) {
                o->w28 = 0;
            }
            sub_0204bfa4(1);
            sub_020cf7c0(o->w24, o->w28 + 0x14);
            sub_020cfd94(o->w24, 2);
            sub_020cfd94(o->w24, 3);
            o->w40 = -1;
            o->state = 0x3ed;
        } else if (cancel != 0) {
            o->w40 = -1;
            o->state = 0x3eb;
        } else if (sel != o->w28) {
            sub_0204bfa4(0);
            sub_020cf7c0(o->w24, sel + 10);
            o->w28 = sel;
            o->w40 = g_arm9_0212FCF8[sel];
        }
        break;
    case 0x3eb:
        sub_020cfd94(o->w24, 2);
        sub_020cfd94(o->w24, 3);
        sub_020d3ab4(0x4b, 1);
        o->state = 0x3ec;
        break;
    case 0x3ec:
        if (sub_020d3b28() == 1) {
            break;
        }
        r = sub_020d3ae4(1);
        if (r == -1) {
            break;
        }
        sub_020d3b34();
        if (r == 1) {
            sub_020cfd04(o->w24, 2);
            sub_020cfd04(o->w24, 3);
            o->w40 = g_arm9_0212FCF8[o->w28];
            o->state = 0x3ea;
        } else {
            sub_020cf7c0(o->w24, 0x1e);
            o->w28 = -1;
            o->state = 0x3ed;
        }
        break;
    case 0x3ed:
        if (sub_020cf9a8(o->w24, -1, 6) == 1) {
            break;
        }
        sub_020cf6bc(o->w24);
        o->w24 = -1;
        switch (o->w28) {
        case -1:
        default:
            o->state = 0xfa0;
            break;
        case 0:
            sub_020e713c(1);
            o->w34 = 1;
            o->w30 = 0;
            o->state = 0x7d0;
            break;
        case 1:
            sub_020e713c(2);
            o->w34 = 0;
            o->w30 = 0;
            o->state = 0xbb8;
            break;
        }
        break;
    case 0x7d0:
        if (o->w30 < 0 || o->w30 >= 4) {
            o->w30 = 0;
        }
        o->w2c = sub_020cf314(g_arm9_0212FD9A, 6, 0, 1);
        sub_020cf668(o->w2c, g_arm9_021300A8);
        sub_020cf88c(o->w2c, 1, o->w1c == 1);
        sub_020cf7c0(o->w2c, 0);
        o->state = 0x7d1;
        break;
    case 0x7d1:
        if (sub_020cf9a8(o->w2c, -1, 2) == 1) {
            break;
        }
        o->state = 0x7d2;
        sub_020cf7c0(o->w2c, o->w30 + 10);
        o->w40 = g_arm9_0212FD02[o->w30];
    case 0x7d2:
        sel = o->w30;
        if (sub_0208113c() != 0) {
            hit = sub_0208118c();
            x = sub_0208119c();
            hit = sub_020cfb40(o->w2c, -1, hit, x);
            if (sub_0208114c() != 0) {
                switch (hit) {
                case 0:
                    if (sel == 0 && sel == o->w30) {
                        ok = 1;
                    }
                    break;
                case 1:
                    if (sel == 1 && sel == o->w30) {
                        ok = 1;
                    }
                    break;
                case 2:
                    if (sel == 2 && sel == o->w30) {
                        ok = 1;
                    }
                    break;
                case 3:
                    if (sel == 3 && sel == o->w30) {
                        ok = 1;
                    }
                    break;
                case 5:
                    ok = 1;
                    break;
                case 4:
                    sub_0204bfa4(1);
                    cancel = 1;
                    break;
                }
            }
            if (ok == 0 && cancel == 0) {
                switch (hit) {
                case 0:
                    sel = 0;
                    break;
                case 1:
                    sel = 1;
                    break;
                case 2:
                    sel = 2;
                    break;
                case 3:
                    sel = 3;
                    break;
                }
            }
        } else if (sub_020ccbdc(0x40, o->w30 == 0) != 0) {
            sel = (o->w30 + 3) % 4;
        } else if (sub_020ccbdc(0x80, o->w30 == 3) != 0) {
            sel = (o->w30 + 5) % 4;
        } else if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            cancel = 1;
        } else if (sub_02080abc() & 1) {
            ok = 1;
        }
        if (ok != 0) {
            if (o->w30 >= 4) {
                o->w30 = 4;
            } else if (o->w30 <= 0) {
                o->w30 = 0;
            }
            o->w38 = -1;
            if (o->w30 == 1) {
                if (sub_020cdcc4() == 0) {
                    o->w38 = 0x48;
                }
            } else if (o->w30 == 2) {
                if (func_arm9_020E7754() == 0) {
                    o->w38 = 0x49;
                }
            } else if (o->w30 == 3 && o->w1c == 0) {
                if (sub_020304f4() == 0x28) {
                    o->w38 = 0x44;
                } else if (func_arm9_020E77B0() == 0) {
                    o->w38 = 0x4a;
                }
            }
            if (o->w38 != -1) {
                sub_020cfd94(o->w2c, 4);
                sub_020cfd94(o->w2c, 5);
                o->w40 = -1;
                o->state = 0x7d3;
                break;
            }
            sub_0204bfa4(1);
            sub_020cf7c0(o->w2c, o->w30 + 0x14);
            sub_020cfd94(o->w2c, 4);
            sub_020cfd94(o->w2c, 5);
            o->w40 = -1;
            o->state = 0x7d5;
        } else if (cancel != 0) {
            sub_020e71e0();
            sub_020cf7c0(o->w2c, 0x1e);
            sub_020cfd94(o->w2c, 4);
            sub_020cfd94(o->w2c, 5);
            o->w30 = -1;
            o->w40 = -1;
            o->state = 0x7d5;
        } else if (sel != o->w30) {
            sub_0204bfa4(0);
            sub_020cf7c0(o->w2c, sel + 10);
            o->w30 = sel;
            o->w40 = g_arm9_0212FD02[sel];
        }
        break;
    case 0x7d3:
        sub_0204bfa4(4);
        sub_020d3ab4(o->w38, -1);
        o->state = 0x7d4;
        break;
    case 0x7d4:
        if (sub_020d3ae4(1) == -1) {
            break;
        }
        sub_020d3b34();
        sub_020cfd04(o->w2c, 4);
        sub_020cfd04(o->w2c, 5);
        o->w40 = g_arm9_0212FD02[o->w30];
        o->state = 0x7d2;
        break;
    case 0x7d5:
        if (sub_020cf9a8(o->w2c, -1, 6) == 1) {
            break;
        }
        sub_020cf6bc(o->w2c);
        o->w2c = -1;
        switch (o->w30) {
        case -1:
        default:
            o->state = 0x3e8;
            break;
        case 0:
            sub_020e723c(3);
            o->state = 0x7da;
            break;
        case 1:
            sub_020e723c(4);
            o->state = 0x7da;
            break;
        case 2:
            sub_020e723c(5);
            o->state = 0x7da;
            break;
        case 3:
            sub_020e723c(o->w1c == 0 ? 6 : 7);
            o->state = 0x7da;
            break;
        }
        break;
    case 0x7da:
        sub_020d3ab4(0x4c, 1);
        o->state = 0x7db;
        break;
    case 0x7db:
        if (sub_020d3b28() == 1) {
            break;
        }
        r = sub_020d3ae4(1);
        if (r == -1) {
            break;
        }
        sub_020d3b34();
        if (r != 1) {
            o->state = 0xfa0;
            break;
        }
        sub_020e72e0();
        o->w44 = -1;
        o->state = 0x7d0;
        break;
    case 0xbb8:
        if (o->w30 < 0 || o->w30 >= 3) {
            o->w30 = 0;
        }
        o->w2c = sub_020cf314(g_arm9_0212FD4A, 5, 0, 1);
        sub_020cf668(o->w2c, g_arm9_0212FEE4);
        sub_020cf7c0(o->w2c, 0);
        o->state = 0xbb9;
        break;
    case 0xbb9:
        if (sub_020cf9a8(o->w2c, -1, 2) == 1) {
            break;
        }
        o->state = 0xbba;
        sub_020cf7c0(o->w2c, o->w30 + 10);
        o->w40 = g_arm9_0212FCFC[o->w30];
    case 0xbba:
        sel = o->w30;
        if (sub_0208113c() != 0) {
            hit = sub_0208118c();
            x = sub_0208119c();
            hit = sub_020cfb40(o->w2c, -1, hit, x);
            if (sub_0208114c() != 0) {
                switch (hit) {
                case 0:
                    if (sel == 0 && sel == o->w30) {
                        ok = 1;
                    }
                    break;
                case 1:
                    if (sel == 1 && sel == o->w30) {
                        ok = 1;
                    }
                    break;
                case 2:
                    if (sel == 2 && sel == o->w30) {
                        ok = 1;
                    }
                    break;
                case 4:
                    ok = 1;
                    break;
                case 3:
                    sub_0204bfa4(1);
                    cancel = 1;
                    break;
                }
            }
            if (ok == 0 && cancel == 0) {
                switch (hit) {
                case 0:
                    sel = 0;
                    break;
                case 1:
                    sel = 1;
                    break;
                case 2:
                    sel = 2;
                    break;
                }
            }
        } else if (sub_020ccbdc(0x40, o->w30 == 0) != 0) {
            sel = (o->w30 + 2) % 3;
        } else if (sub_020ccbdc(0x80, o->w30 == 2) != 0) {
            sel = (o->w30 + 4) % 3;
        } else if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            cancel = 1;
        } else if (sub_02080abc() & 1) {
            ok = 1;
        }
        if (ok != 0) {
            if (o->w30 >= 3) {
                o->w30 = 3;
            } else if (o->w30 <= 0) {
                o->w30 = 0;
            }
            o->w38 = -1;
            if (o->w30 != 0) {
                if (sub_020cdcc4() == 0) {
                    o->w38 = 0x48;
                }
            }
            if (o->w38 != -1) {
                sub_020cfd94(o->w2c, 3);
                sub_020cfd94(o->w2c, 4);
                o->w40 = -1;
                o->state = 0xbbb;
                break;
            }
            sub_0204bfa4(1);
            sub_020cf7c0(o->w2c, o->w30 + 0x14);
            sub_020cfd94(o->w2c, 3);
            sub_020cfd94(o->w2c, 4);
            o->w40 = -1;
            o->state = 0xbbd;
        } else if (cancel != 0) {
            sub_020e71e0();
            sub_020cf7c0(o->w2c, 0x1e);
            sub_020cfd94(o->w2c, 3);
            sub_020cfd94(o->w2c, 4);
            o->w30 = -1;
            o->w40 = -1;
            o->state = 0xbbd;
        } else if (sel != o->w30) {
            sub_0204bfa4(0);
            sub_020cf7c0(o->w2c, sel + 10);
            o->w30 = sel;
            o->w40 = g_arm9_0212FCFC[sel];
        }
        break;
    case 0xbbb:
        sub_0204bfa4(4);
        sub_020d3ab4(o->w38, -1);
        o->state = 0xbbc;
        break;
    case 0xbbc:
        if (sub_020d3ae4(1) == -1) {
            break;
        }
        sub_020d3b34();
        sub_020cfd04(o->w2c, 4);
        sub_020cfd04(o->w2c, 5);
        o->w40 = g_arm9_0212FCFC[o->w30];
        o->state = 0xbba;
        break;
    case 0xbbd:
        if (sub_020cf9a8(o->w2c, -1, 6) == 1) {
            break;
        }
        sub_020cf6bc(o->w2c);
        o->w2c = -1;
        switch (o->w30) {
        case -1:
        default:
            o->state = 0x3e8;
            break;
        case 0:
            sub_020e723c(8);
            o->state = 0xbc2;
            break;
        case 1:
            sub_020e723c(9);
            o->state = 0xbc2;
            break;
        case 2:
            sub_020e723c(10);
            o->state = 0xbc2;
            break;
        }
        break;
    case 0xbc2:
        sub_020d3ab4(0x4c, 1);
        o->state = 0xbc3;
        break;
    case 0xbc3:
        if (sub_020d3b28() == 1) {
            break;
        }
        r = sub_020d3ae4(1);
        if (r == -1) {
            break;
        }
        sub_020d3b34();
        if (r != 1) {
            o->state = 0xfa0;
            break;
        }
        sub_020e72e0();
        o->w44 = -1;
        o->state = 0xbb8;
        break;
    case 0xfa0:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0xfa1;
        break;
    case 0xfa1:
        if (sub_020ccba0(0) == 1) {
            break;
        }
        if (sub_020ccba0(1) == 1) {
            break;
        }
        sub_020e7100();
        sub_020d2f58();
        o->state = 0xfa2;
        break;
    case 0xfa2:
        if (sub_020d2f78() == 0) {
            break;
        }
        if (sub_020e7120() == 0) {
            break;
        }
        sub_020e75a8(o);
        sub_0204f25c(2);
        if (o->w28 != -1) {
            o->state = 0x1388;
        } else {
            o->state = 0x1770;
        }
        break;
    case 0x1388:
        o->w48 = 5;
        o->w4c = 0;
        if (o->w34 == 1) {
            if (o->w30 == 0) {
                o->w48 = 0;
                o->w4c = 0;
            } else if (o->w30 == 1) {
                o->w48 = 1;
                o->w4c = 0;
            } else if (o->w30 == 2) {
                o->w48 = 2;
                o->w4c = 0;
            } else if (o->w30 == 3) {
                o->w48 = o->w1c == 0 ? 3 : 4;
                o->w4c = 0;
            }
        } else {
            if (o->w30 == 0) {
                o->w48 = 0;
                o->w4c = 1;
            } else if (o->w30 == 1) {
                o->w48 = 1;
                o->w4c = 1;
            } else if (o->w30 == 2) {
                o->w48 = 1;
                o->w4c = 2;
            }
        }
        sub_020d5c40(o->w48, o->w4c);
        o->state = 0x1389;
        break;
    case 0x1389:
        if (sub_020d5cd8() != 0) {
            o->state = 0x1770;
        }
        break;
    case 0x1770:
        sub_020823d8(sub_0208245c());
        break;
    }
    if (o->b3d == 0xff || o->w40 == o->w44) {
        return;
    }
    sub_0204fe74(o->b3d, 1, 2, 0x1e, 2, 0xffff);
    if (o->w40 >= 0) {
        sub_02051724(o->b3d, 1, 2, 0x1e, 2, sub_0203df14(o->w40), 0, 2, 0x84);
    }
    sub_0204ff40(o->b3d);
    o->w44 = o->w40;
}

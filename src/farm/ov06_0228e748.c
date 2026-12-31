/* From src\ov06\func_<ADDR>.c: ov06_0228e748, 15 functions 0x0228E748-0x0228F140.
 * Bodies are unchanged. Blocks "CLASH n" are switched off: solve them by hand, see the report. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/ov06.h"
#include "shared/ov14.h"
#include "shared/arm9_args.h"

/* The task object of 0228EA5C */
typedef struct { void *f0; u8 pad4[0xc]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; s32 f30; s32 f34; s8 f38; u8 f39; u8 pad3a[2]; s32 f3c; } Obj0228E830;
typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg0228F030;

/* Own data: .data 0x0229839C-0x022987A0, .bss 0x02298B38. 022983B8 and 02298418 are pure tables generated from the ROM. */
s32 g_0229839c = -1;
s16 g_022983a0[3][4] = {
    { 211, 212, -1, -1 },
    { 213, 214, -1, -1 },
    { 215, 216, 217, 218 }
};
u16 g_022983b8[6][8] = {
    { 599, 128, 96, 3, 512, 0, 1, 0 },
    { 600, 128, 96, 3, 512, 0, 1, 0 },
    { 601, 128, 96, 3, 512, 0, 1, 0 },
    { 602, 128, 96, 3, 513, 0, 1, 0 },
    { 351, 999, 999, 5, 256, 0, 1, 0 },
    { 351, 999, 999, 5, 256, 0, 1, 0 }
};
s16 g_02298418[452] = {
    1, 0, 3, 4, 0, 3, 5, 0, 14, 0, 0, 14, 1, 2, 14, 2,
    2, 13, 0, 1, 1, 2, -1, 12, 7, 1, 8, 0, 7, 1, 13, 1,
    3, 1, 0, -1, 10, 0, 7, 2, 13, 1, 3, 1, 0, -1, 11, 12,
    7, 2, 8, 0, 7, 1, 13, 2, 3, 1, 0, -1, 10, 0, 7, 2,
    13, 2, 3, 1, 0, -1, 11, 13, 3, 1, 1, -1, -1, 2, 1, 1,
    3, 4, 0, 3, 5, 0, 14, 0, 2, 14, 1, 0, 14, 2, 2, 12,
    7, 0, 8, 0, 7, 1, 13, 0, 3, 1, 0, -1, 10, 0, 7, 2,
    13, 0, 3, 1, 0, -1, 11, 13, 1, 1, 1, 2, -1, 12, 7, 2,
    8, 0, 7, 1, 13, 2, 3, 1, 0, -1, 10, 0, 7, 2, 13, 2,
    3, 1, 0, -1, 11, 13, 3, 2, 1, -1, -1, 2, 1, 2, 3, 4,
    0, 3, 5, 0, 14, 0, 2, 14, 1, 2, 14, 2, 0, 12, 7, 0,
    8, 0, 7, 1, 13, 0, 3, 1, 0, -1, 10, 0, 7, 2, 13, 0,
    3, 1, 0, -1, 11, 12, 7, 1, 8, 0, 7, 1, 13, 1, 3, 1,
    0, -1, 10, 0, 7, 2, 13, 1, 3, 1, 0, -1, 11, 13, 2, 1,
    1, 2, -1, 13, 3, 3, 1, -1, -1, 2, 1, 4, 3, -1, 0, 13,
    0, 0, 1, -1, -1, 13, 1, 0, 1, -1, -1, 13, 2, 0, 1, -1,
    -1, 13, 3, 0, 1, -1, -1, 2, 1, 5, 3, -1, 1, 2, 1, 10,
    13, 5, 2, -1, -1, -1, 13, 4, 0, -1, -1, -1, 8, 0, 0, 0,
    4, 4, 16, 0, 0, 4, 5, 96, 0, 0, 10, 0, 0, 1, 4, 4,
    88, 0, 0, 4, 5, 168, 0, 0, 10, 0, 0, 2, 4, 4, 160, 0,
    0, 4, 5, 240, 0, 0, 11, 8, 0, 1, 0, 5, 4, 96, 0, 0,
    5, 5, 96, 0, 0, 10, 0, 1, 1, 5, 4, 112, 0, 0, 5, 5,
    112, 0, 0, 10, 0, 1, 2, 5, 4, 128, 0, 0, 5, 5, 128, 0,
    0, 10, 0, 1, 3, 5, 4, 144, 0, 0, 5, 5, 144, 0, 0, 11,
    3, 4, 1, 3, 5, 1, 2, 1, 20, 8, 0, 1, 0, 5, 4, 96,
    1, 0, 5, 5, 96, 1, 0, 10, 0, 1, 1, 5, 4, 112, 1, 0,
    5, 5, 112, 1, 0, 10, 0, 1, 2, 5, 4, 128, 1, 0, 5, 5,
    128, 1, 0, 10, 0, 1, 3, 5, 4, 144, 1, 0, 5, 5, 144, 1,
    0, 11, 2, 15
};
/* The task id */
s32 g_02298b38;

/* Own functions (the others stand in ov06.h) */
void func_ov06_0228E748(s32 a);
void func_ov06_0228E774(s32 n);
Obj0228E830 *func_ov06_0228E80C(void);
void func_ov06_0228E8E8(Obj0228E830 *o, s32 arg);
void func_ov06_0228E9D4(void);
s32 func_ov06_0228ECB4(Obj0228E830 *o);
s32 func_ov06_0228EE4C(Obj0228E830 *p);
s32 func_ov06_0228EF6C(s32 a);
s32 func_ov06_0228EFBC(Obj0228E830 *o);
void func_ov06_0228F030(Obj0228E830 *o);
void func_ov06_0228F104(Obj0228E830 *p);

/* 0x0228E748 */
void func_ov06_0228E748(s32 a)
{
    if (a < 0 || a > 3) {
        return;
    }
    sub_0207eee8(0, 0xc, 0x20, 8);
}

/* 0x0228E774 */
void func_ov06_0228E774(s32 n)
{
    s32 i = 0;
    s32 x = 100;
    s32 y = 12;
    for (; i < 4; i++) {
        if (g_022983a0[n][i] >= 0) {
            u16 *h = sub_0203d714(D_0210D5D0, g_022983a0[n][i]);
            if (h != 0) {
                sub_0207ef4c(n * 9 + 2, y, h, 2, x);
            }
        }
        x += 40;
        y += 2;
    }
}

/* 0x0228E80C */
Obj0228E830 *func_ov06_0228E80C(void)
{
    if (g_02298b38 != 0) {
        return sub_02082478(g_02298b38);
    }
    return 0;
}

/* 0x0228E830 */
void func_ov06_0228E830(s32 a)
{
    Obj0228E830 *o = sub_02082320(func_ov06_0228EA5C, 0x110);
    o->f10 = func_ov06_0228E9D4;
    o->f0 = func_ov06_0228EA5C;
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = 0;
    o->f28 = 0;
    o->f2c = 0;
    o->f30 = -1;
    o->f34 = 0;
    o->f38 = -1;
    o->f39 = 0xFF;
    o->f3c = a;
    g_0229839c = -1;
    func_ov06_0228E8E8(o, 0);
    g_02298b38 = sub_020824b8(o);
}

/* 0x0228E8BC */
s32 func_ov06_0228E8BC(void)
{
    return g_02298b38 == 0;
}

/* 0x0228E8D8 */
s32 func_ov06_0228E8D8(void)
{
    return g_0229839c;
}

/* 0x0228E8E8 */
void func_ov06_0228E8E8(Obj0228E830 *o, s32 arg)
{
    u32 t;
    s32 m;
    o->f1c = 0;
    o->f20 = sub_020cf314(g_022983b8, 6, arg, 1);
    sub_020cf668(o->f20, g_02298418);
    t = o->f3c & 0xffff0000;
    switch (t) {
    case 0:
        o->f24 = 0;
        break;
    case 0x10000:
        o->f24 = 1;
        break;
    case 0x20000:
        o->f24 = 2;
        break;
    }
    if (o->f24 > 3) {
        o->f24 = 3;
    } else if (o->f24 < 0) {
        o->f24 = 0;
    }
    o->f28 = o->f3c & 0xffff;
    m = func_ov06_0228EF6C(o->f24);
    o->f2c = m;
    if (o->f28 > m) {
        o->f28 = m;
    } else if (o->f28 < 0) {
        o->f28 = 0;
    }
    sub_0204ef08(0, -1, 0xe);
    o->f3c = -1;
}

/* 0x0228E9D4 */
void func_ov06_0228E9D4(void)
{
    Obj0228E830 *o = sub_0208245c();
    if (o->f20 >= 0) {
        sub_020cf6bc(o->f20);
    }
    if (o->f38 >= 0) {
        sub_0204f4a4(o->f38);
    }
    sub_0204f25c(0);
    o->f3c = o->f28;
    if (o->f24 == 1) {
        o->f3c += 0x10000;
    }
    if (o->f24 == 2) {
        o->f3c += 0x20000;
    }
    g_0229839c = o->f3c;
    g_02298b38 = 0;
}

/* 0x0228EA5C */
void func_ov06_0228EA5C(void)
{
    Obj0228E830 *o = func_ov06_0228E80C();
    s32 r;
    o->f34 = 0;
    switch (o->f1c) {
    case 0:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        sub_020cf88c(o->f20, 0, o->f24);
        sub_020cf88c(o->f20, 1, o->f28);
        sub_020cf7c0(o->f20, o->f24);
        o->f30 = -1;
        func_ov06_0228F030(o);
        o->f1c = 10;
        return;
    case 10:
        r = func_ov06_0228ECB4(o);
        if (r != 0 || o->f30 < 0) {
            if (sub_020cf9a8(o->f20, 3, 8) == 1) {
                func_ov06_0228E774(o->f24);
                o->f30 = o->f24;
                sub_020cf88c(o->f20, 0, o->f24);
                sub_020cf88c(o->f20, 1, o->f28);
                sub_020cf7c0(o->f20, 10);
            }
        } else {
            r = func_ov06_0228EE4C(o);
        }
        if (r != 0) {
            return;
        }
        if (sub_02080abc() & 1) {
            o->f34 = 1;
        }
        if (o->f34 == 0) {
            return;
        }
        sub_0204bfa4(1);
        func_ov06_0228E748(o->f24);
        sub_020cf7c0(o->f20, 4);
        o->f1c = 30;
        return;
    case 30:
        func_ov06_0228F104(o);
        if (o->f24 == 0 && o->f28 == 1) {
            sub_0202c1ec(sub_0203d714(D_0210D5D0, 0xd2), 1, 10, 6, 0);
            o->f1c = 35;
            return;
        }
        o->f1c = 100;
        return;
    case 35:
        r = sub_0202cbc4();
        if (sub_0202cbf8() == 0 && (sub_02080abc() & 2)) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            o->f1c = 100;
            return;
        }
        sub_020cf7c0(o->f20, 5);
        o->f1c = 0;
        return;
    case 100:
        if (o->f20 >= 0) {
            sub_020cf6bc(o->f20);
        }
        sub_020823e8(g_02298b38);
        return;
    }
}

/* 0x0228ECB4 */
s32 func_ov06_0228ECB4(Obj0228E830 *o)
{
    s32 changed = 0;
    if (sub_0208113c() != 0) {
        s32 a = sub_0208118c();
        s32 v = sub_020cfb40(o->f20, -1, a, sub_0208119c());
        if (!(v != 0 && v != 1 && v != 2) && v != o->f24) {
            func_ov06_0228E748(o->f24);
            o->f30 = -1;
            o->f24 = v;
            o->f28 = 0;
            changed = 1;
        }
    } else {
        s32 d = 0;
        if (sub_020ccbdc(0x20, o->f24 == 0) != 0) {
            d = -1;
        }
        if (sub_020ccbdc(0x10, o->f24 == 2) != 0) {
            d = 1;
        }
        if (d != 0) {
            func_ov06_0228E748(o->f24);
            o->f30 = -1;
            o->f24 = (o->f24 + 3 + d) % 3;
            o->f28 = 0;
            changed = 1;
        } else if ((sub_02080abc() & 2) && o->f24 != 0) {
            func_ov06_0228E748(o->f24);
            o->f30 = -1;
            o->f24 = 0;
            o->f28 = 0;
            o->f2c = func_ov06_0228EF6C(o->f24);
            changed = 1;
        }
    }
    if (changed != 0) {
        sub_0204bfa4(0xd);
        o->f2c = func_ov06_0228EF6C(o->f24);
        sub_020cf88c(o->f20, 0, o->f24);
        sub_020cf88c(o->f20, 1, o->f28);
        sub_020cf7c0(o->f20, o->f24);
    }
    return changed;
}

/* 0x0228EE4C */
s32 func_ov06_0228EE4C(Obj0228E830 *p)
{
    s32 r = 0;
    s32 t;
    s32 d;
    if (sub_0208113c()) {
        t = func_ov06_0228EFBC(p);
        if (sub_0208114c()) {
            if (t == p->f28) {
                p->f34 = 1;
            }
        } else if (t >= 0 && t < p->f2c && t != p->f28) {
            p->f28 = t;
            r = 1;
        }
    } else {
        d = 0;
        if (sub_020ccbdc(0x40, p->f28 == 0)) {
            d = -1;
        }
        if (sub_020ccbdc(0x80, p->f28 == p->f2c - 1)) {
            d = 1;
        }
        if (d != 0) {
            p->f28 = (d + (p->f28 + p->f2c)) % p->f2c;
            r = 1;
        }
    }
    if (r == 1) {
        sub_0204bfa4(0);
        sub_020cf88c(p->f20, 0, p->f24);
        sub_020cf88c(p->f20, 1, p->f28);
        sub_020cf7c0(p->f20, 0x14);
    }
    return r;
}

/* 0x0228EF6C */
s32 func_ov06_0228EF6C(s32 a)
{
    s32 i;
    if (a < 0 || a > 3) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (g_022983a0[a][i] == -1) {
            break;
        }
    }
    return i;
}

/* 0x0228EFBC */
s32 func_ov06_0228EFBC(Obj0228E830 *o)
{
    s32 x = sub_0208118c();
    s32 y = sub_0208119c();
    Box8 q;
    q.x = o->f24 * 9 + 2;
    q.y = 12;
    q.w = 10;
    q.h = 2;
    return sub_020ccd2c(q, o->f2c, x, y);
}

/* 0x0228F030 */
void func_ov06_0228F030(Obj0228E830 *o)
{
    Cfg0228F030 c;
    u16 *h;
    o->f38 = sub_0204e95c(0x65, -1, 8);
    c.a = 1;
    c.b = 0;
    c.c = 1;
    c.d = o->f38;
    c.e = 0;
    c.f = 8;
    c.g = 0x20;
    c.h = 4;
    c.i = 0;
    c.j = 0;
    c.k = 0x40;
    c.l = 0xffff;
    c.m = 0xffff;
    c.n = 0;
    o->f39 = sub_0204f510(&c);
    sub_0204fbdc(o->f39);
    h = sub_0203d714(D_0210D5D0, 0x53);
    sub_02051724(o->f39, 2, 1, 0x1c, 2, h, 0, 0, 0x84);
}

/* 0x0228F104 */
void func_ov06_0228F104(Obj0228E830 *p)
{
    if (p->f39 != 0xff) {
        sub_0204f99c(p->f39);
        p->f39 = 0xff;
    }
    if (p->f38 < 0) {
        return;
    }
    sub_0204f4a4(p->f38);
    p->f38 = -1;
}

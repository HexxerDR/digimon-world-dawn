/* From src\ov06\func_<ADDR>.c: ov06_0228fa88, 10 functions 0x0228FA88-0x02290034.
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

/* The task object of 0228FDE8 */
typedef struct { void *vt; u8 pad4[0xc]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; s32 f24; s32 f28; s8 f2c; u8 f2d; u8 pad2e[2]; s32 f30; s32 f34; } Obj0228FAAC;
typedef struct { s32 a; s32 b; } P2;
typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg0228FC2C;

/* Own data: .rodata 0x02297E64, .data 0x022987A0-0x02298834, .bss 0x02298B40 */
const P2 g_02297e64 = { 208, 209 };
u16 g_022987a0[4][8] = {
    { 368, 16, 192, 2, 512, 0, 0xffff, 0 },
    { 367, 56, 192, 2, 512, 0, 0xffff, 0 },
    { 598, 128, 72, 0, 512, 0, 0xffff, 0 },
    { 598, 128, 102, 0, 512, 2, 0xffff, 0 }
};
s16 g_022987e0[42] = {
    1, 0, 13, 2, 1, 1, -1, -1,
    13, 3, 2, 1, -1, -1, 2, 1,
    1, 13, 2, 0, 1, -1, -1, 13,
    3, 3, 1, -1, -1, 2, 1, 3,
    3, -1, 0, 2, 1, 4, 3, -1,
    1, 2
};
/* The task id */
s32 g_02298b40;

/* Own functions (the others stand in ov06.h) */
Obj0228FAAC *func_ov06_0228FA88(void);
void func_ov06_0228FBA8(Obj0228FAAC *o);
void func_ov06_0228FC2C(Obj0228FAAC *o, s32 n);

/* 0x0228FA88 */
Obj0228FAAC *func_ov06_0228FA88(void)
{
    if (g_02298b40 != 0) {
        return sub_02082478(g_02298b40);
    }
    return 0;
}

/* 0x0228FAAC */
void func_ov06_0228FAAC(s32 a)
{
    Obj0228FAAC *o = sub_02082320(func_ov06_0228FDE8, 0x110);
    o->f10 = func_ov06_0228FD34;
    o->vt = func_ov06_0228FDE8;
    func_ov06_0228FC2C(o, a);
    g_02298b40 = sub_020824b8(o);
}

/* 0x0228FAFC */
void func_ov06_0228FAFC(void)
{
    if (g_02298b40 != 0) {
        sub_020823e8(g_02298b40);
    }
}

/* 0x0228FB1C */
s32 func_ov06_0228FB1C(void)
{
    return func_ov06_0228FA88()->f34;
}

/* 0x0228FB2C */
void func_ov06_0228FB2C(s32 a)
{
    Obj0228FAAC *o = func_ov06_0228FA88();
    switch (a) {
    case 100:
        sub_020cfd94(o->f30, 0);
        sub_020cfd94(o->f30, 1);
        o->f1c = 0;
        break;
    case 101:
        sub_020cfd04(o->f30, 0);
        sub_020cfd04(o->f30, 1);
        o->f1c = 1;
        break;
    }
}

/* 0x0228FB98 */
s32 func_ov06_0228FB98(void)
{
    return func_ov06_0228FA88()->f28;
}

/* 0x0228FBA8 */
void func_ov06_0228FBA8(Obj0228FAAC *o)
{
    P2 t;
    u16 *h;
    t = g_02297e64;
    h = sub_0203d714(D_0210D5D0, ((s32 *)&t)[o->f24]);
    sub_02051a04(o->f2d, 2, 2, 0x1c, 2, h, 0, 1, 3, 2, 4);
}

/* 0x0228FC2C */
void func_ov06_0228FC2C(Obj0228FAAC *o, s32 n)
{
    Cfg0228FC2C c;
    o->f20 = 0;
    o->f1c = 1;
    o->f28 = n;
    o->f24 = n;
    if (n >= 1) {
        o->f24 = 1;
    } else if (n <= 0) {
        o->f24 = 0;
    }
    o->f2c = -1;
    o->f2d = 0xff;
    o->f2c = sub_0204e95c(100, -1, 1);
    c.a = 3;
    c.b = 0;
    c.c = 1;
    c.d = o->f2c;
    c.e = 0;
    c.f = 0;
    c.g = 0x20;
    c.h = 6;
    c.i = 0;
    c.j = 0;
    c.k = 0xffff;
    c.l = 0x38;
    c.m = 0xffff;
    c.n = 0;
    o->f2d = sub_0204f510(&c);
    o->f30 = -1;
    o->f30 = sub_020cf314(g_022987a0, 4, 0, 1);
    sub_020cf668(o->f30, g_022987e0);
    sub_020cf7c0(o->f30, o->f24);
    func_ov06_0228FBA8(o);
}

/* 0x0228FD34 */
void func_ov06_0228FD34(void)
{
    u8 a;
    u8 b;
    Obj0228FAAC *o = sub_0208245c();
    if (o->f30 >= 0) {
        sub_020cf6bc(o->f30);
        o->f30 = -1;
    }
    if (o->f2d != 0xFF) {
        sub_0204f99c(o->f2d);
        o->f2d = 0xFF;
    }
    if (o->f2c >= 0) {
        sub_0204f4a4(o->f2c);
        o->f2c = -1;
    }
    sub_0204e880(&a, &b);
    sub_0204a984(a, 0, 0, 0x20, 0x18, 0);
    sub_0204a984(b, 0, 0, 0x20, 0x18, 0);
    g_02298b40 = 0;
}

/* 0x0228FDE8 */
void func_ov06_0228FDE8(void)
{
    Obj0228FAAC *o = func_ov06_0228FA88();
    o->f34 = 0;
    if (o->f1c == 0) {
        return;
    }
    if (o->f20 != 0) {
        if (o->f20 == 999) {
            o->f20 = 0;
        }
        return;
    }
    if (sub_0208113c() != 0) {
        s32 cur = o->f24;
        s32 a = sub_0208118c();
        s32 r = sub_020cfb40(o->f30, -1, a, sub_0208119c());
        s32 h = sub_0208114c();
        switch (r) {
        case 0:
            if (h != 0) {
                sub_0204bfa4(3);
                o->f34 = 2;
                o->f20 = 999;
            }
            break;
        case 1:
            if (h != 0) {
                sub_0204bfa4(1);
                o->f34 = 1;
                o->f20 = 999;
            }
            break;
        case 2:
            if (h != 0 && o->f24 == 0) {
                sub_0204bfa4(1);
                o->f34 = 1;
                o->f20 = 999;
            } else {
                cur = 0;
            }
            break;
        case 3:
            if (h != 0 && o->f24 == 1) {
                sub_0204bfa4(1);
                o->f34 = 1;
                o->f20 = 999;
            } else {
                cur = 1;
            }
            break;
        }
        if (cur != o->f24) {
            sub_0204bfa4(0);
            o->f24 = cur;
            sub_020cf7c0(o->f30, cur);
            func_ov06_0228FBA8(o);
        }
    } else {
        s32 d = 0;
        if (sub_020ccbdc(0x40, o->f24 == 0) != 0) {
            d = -1;
        }
        if (sub_020ccbdc(0x80, o->f24 == 1) != 0) {
            d = 1;
        }
        if (d != 0) {
            s32 v;
            sub_0204bfa4(0);
            v = (o->f24 + 2 + d) % 2;
            o->f24 = v;
            sub_020cf7c0(o->f30, v);
            func_ov06_0228FBA8(o);
        }
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            o->f34 = 2;
            o->f20 = 999;
        } else if (sub_02080abc() & 1) {
            o->f34 = 1;
            sub_0204bfa4(1);
            o->f20 = 999;
        }
    }
    o->f28 = o->f24;
}

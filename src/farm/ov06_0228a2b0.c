/* From src\ov06\func_<ADDR>.c: ov06_0228a2b0, 10 functions 0x0228A2B0-0x0228BBBC.
 * Bodies are unchanged. Blocks "CLASH n" are switched off: solve them by hand, see the report. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/ov06.h"
#include "shared/ov14.h"

typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg0228A43C;
typedef struct { u8 pad0[8]; u16 f8; } R0228A43C;
typedef struct { u8 pad0[0x30]; s32 f30[8]; s32 f50[8]; } P_0228AA50;
/* The task object of the file (0x110 bytes, created in 0228A2D4). */
typedef struct {
    u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; u8 f24; u8 f25; u8 pad26[2]; s32 f28; s32 f2c; s32 f30;
    P_0228AA50 *f34; void *f38; void *f3c; u8 pad40[0x18]; s8 f58; u8 f59; u8 f5a; u8 f5b; s32 f5c; u16 *f60;
} Obj0228A2D4;
/* 0228A774 sees the three window numbers as an array */
typedef struct { u8 pad0[0x1c]; u32 f1c; u8 pad20[4]; u8 f24; u8 f25; u8 pad26[0x32]; s8 f58; u8 a59[3]; s32 f5c; } S0228A774;
typedef struct { u8 pad0[8]; u16 f8; } R0228A8B0;
typedef struct { u16 w[7]; } T0228A8B0;
typedef struct { s16 a; s16 b; s16 c; s16 d; } A_0228AA50;
typedef struct { u8 pad0[8]; u16 f8; } RC_0228AA50;
typedef struct { u16 w[8]; } C_0228AA50;
typedef struct { s32 w[8]; } D_0228AA50;
typedef struct { u8 pad0[0x1a]; u8 f1a; u8 pad1b[3]; u8 f1e; u8 pad1f[0x57]; s16 f76; } E_0228AA50;
/* A button of 020CF314, the same layout as in ov06_0228bbbc */
typedef struct {
    u16 image;
    s16 x;
    s16 y;
    u8 d;
    u8 e;
    u8 f;
    u8 g;
    s16 h;
    s16 i;
    u16 padE;
} Button;

/* own data */
const A_0228AA50 g_02297dec = { 14, 21, 18, 2 };
const Rect16 g_02297df4 = { 14, 45, 18, 2 };
const T0228A8B0 g_02297dfc = { { 0xdf, 0xe0, 0xe1, 0xe3, 0xe6, 0xe7, 0xe8 } };
const C_0228AA50 g_02297e0a = { { 0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xfd, 0xfe, 0xff } };
const D_0228AA50 g_02297e1c = { { 0, 1, 2, 3, 4, 5, 6, 7 } };

Button g_022980b8[25] = {
    { 0xf0, 0x80, 0x60, 10, 0, 0, 0, 0, 1, 0 },
    { 0x93, 0x12c, 0x28, 9, 0, 1, 0, 0, 1, 0 },
    { 0x93, 0x12c, 0x38, 9, 0, 1, 0, 1, 1, 0 },
    { 0x93, 0x12c, 0x48, 9, 0, 1, 0, 2, 1, 0 },
    { 0x93, 0x12c, 0x58, 9, 0, 1, 0, 3, 1, 0 },
    { 0x93, 0x12c, 0x68, 9, 0, 1, 0, 4, 1, 0 },
    { 0x93, 0x12c, 0x78, 9, 0, 1, 0, 5, 1, 0 },
    { 0x93, 0x12c, 0x88, 9, 0, 1, 0, 6, 1, 0 },
    { 0x93, 0x12c, 0x98, 9, 0, 1, 0, 7, 1, 0 },
    { 0x93, 0x11c, 0x28, 9, 0, 0, 0, 18, 1, 0 },
    { 0x93, 0x11c, 0x38, 9, 0, 0, 0, 18, 1, 0 },
    { 0x93, 0x11c, 0x48, 9, 0, 0, 0, 18, 1, 0 },
    { 0x93, 0x11c, 0x58, 9, 0, 0, 0, 18, 1, 0 },
    { 0x93, 0x11c, 0x68, 9, 0, 0, 0, 18, 1, 0 },
    { 0x93, 0x11c, 0x78, 9, 0, 0, 0, 18, 1, 0 },
    { 0x93, 0x11c, 0x88, 9, 0, 0, 0, 18, 1, 0 },
    { 0x93, 0x11c, 0x98, 9, 0, 0, 0, 18, 1, 0 },
    { 0x1ef, 0x11c, 0x28, 9, 0, 1, 0, 0, 1, 0 },
    { 0x1ef, 0x11c, 0x38, 9, 0, 1, 0, 0, 1, 0 },
    { 0x1ef, 0x11c, 0x48, 9, 0, 1, 0, 0, 1, 0 },
    { 0x1ef, 0x11c, 0x58, 9, 0, 1, 0, 0, 1, 0 },
    { 0x1ef, 0x11c, 0x68, 9, 0, 1, 0, 0, 1, 0 },
    { 0x1ef, 0x11c, 0x78, 9, 0, 1, 0, 0, 1, 0 },
    { 0x1ef, 0x11c, 0x88, 9, 0, 1, 0, 0, 1, 0 },
    { 0x1ef, 0x11c, 0x98, 9, 0, 1, 0, 0, 1, 0 },
};

/* .bss 0x02298AE0: the id of the task */
s32 g_02298ae0;

Obj0228A2D4 *func_ov06_0228A2B0(void);
void func_ov06_0228A43C(Obj0228A2D4 *o);
void func_ov06_0228A774(void);
void func_ov06_0228A89C(void);
void func_ov06_0228A8B0(Obj0228A2D4 *o, s32 idx);
void func_ov06_0228AA50(Obj0228A2D4 *o);

/* 0x0228A2B0 */
Obj0228A2D4 *func_ov06_0228A2B0(void)
{
    if (g_02298ae0 != 0) {
        return sub_02082478(g_02298ae0);
    }
    return 0;
}

/* 0x0228A2D4 */
void func_ov06_0228A2D4(s32 a, s32 b, u16 *c)
{
    Obj0228A2D4 *o = sub_02082320(func_ov06_0228A89C, 0x110);
    o->f10 = func_ov06_0228A774;
    o->f1c = a;
    o->f20 = b;
    if ((o->f1c & 1) != 0) {
        sub_0204e864(&o->f24, &o->f25);
    } else {
        sub_0204e880(&o->f24, &o->f25);
    }
    o->f58 = -1;
    o->f59 = 0xFF;
    o->f5a = 0xFF;
    o->f5b = 0xFF;
    o->f28 = 0;
    o->f2c = 0;
    o->f34 = 0;
    o->f38 = 0;
    o->f30 = -1;
    o->f5c = -1;
    o->f60 = c;
    func_ov06_0228A43C(o);
    g_02298ae0 = sub_020824b8(o);
}

/* 0x0228A384 */
s32 func_ov06_0228A384(void)
{
    return g_02298ae0 == 0;
}

/* 0x0228A3A0 */
s32 func_ov06_0228A3A0(s32 a, s32 b)
{
    func_ov06_0228A2B0();
    if (a == 1) {
        sub_020823e8(g_02298ae0);
    }
    return 1;
}

/* 0x0228A3CC */
void func_ov06_0228A3CC(s32 a, void *b, void *c, void *d)
{
    Obj0228A2D4 *o = func_ov06_0228A2B0();
    if (o->f38 != 0 || o->f3c != 0) {
        if (o->f34 == b && o->f30 == a && o->f38 == c) {
            return;
        }
    }
    o->f30 = a;
    o->f34 = b;
    o->f38 = c;
    o->f3c = d;
    func_ov06_0228A8B0(o, a);
    func_ov06_0228AA50(o);
}

/* 0x0228A43C */
void func_ov06_0228A43C(Obj0228A2D4 *o)
{
    Cfg0228A43C c1;
    Cfg0228A43C c2;
    Cfg0228A43C c3;
    R0228A43C *rc;
    u16 w;
    u16 *sv;
    o->f58 = sub_0204e8d4(0x97, -1, (s8)(o->f20 + 7));
    c1.a = ((o->f1c & 1) == 0) | 2;
    c1.b = 0;
    c1.c = 0;
    c1.d = o->f58;
    c1.e = 0;
    c1.f = 0x18;
    c1.g = 0x20;
    c1.h = 0x18;
    c1.i = 0;
    c1.j = 0;
    c1.k = 0xffff;
    c1.l = 0xffff;
    c1.m = 0xffff;
    c1.n = 0;
    o->f59 = sub_0204f510(&c1);
    if ((o->f1c & 8) == 0) {
        sub_0204fda8(o->f59, 0xe, 0x15, 0x12, 2, 0xffff);
    }
    c2.a = ((o->f1c & 1) == 0) | 4;
    c2.b = 2;
    c2.c = 4;
    c2.d = 0;
    c2.e = 2;
    c2.f = 4;
    c2.g = 0xb;
    c2.h = 10;
    c2.i = 0;
    c2.j = 0;
    c2.k = 0x4e;
    c2.l = 0xffff;
    c2.m = 0xffff;
    c2.n = 0;
    o->f5a = sub_0204f510(&c2);
    if ((o->f1c & 2) != 0) {
        rc = sub_0204fbdc(o->f5a);
        w = rc->f8;
        sv = sub_0203deb4(0xde);
        sub_02051724(o->f5a, 0, 0, 0xb, 10, sv, w, 2, 0x80);
    } else if ((o->f1c & 0x10) != 0) {
        rc = sub_0204fbdc(o->f5a);
        w = rc->f8;
        if (o->f60 != 0) {
            sub_0203db84(0, o->f60);
        }
        sub_02051724(o->f5a, 0, 0, 0xb, 10, sub_0203deb4(0xe9), w, 2, 0x80);
    }
    c3.a = ((o->f1c & 1) == 0) | 4;
    c3.b = 0x10;
    c3.c = 3;
    c3.d = 0;
    c3.e = 0x10;
    c3.f = 3;
    c3.g = 0xe;
    c3.h = 0x14;
    c3.i = 0;
    c3.j = 0;
    c3.k = 0x118;
    c3.l = 0xffff;
    c3.m = 0xffff;
    c3.n = 0;
    o->f5b = sub_0204f510(&c3);
    o->f5c = sub_020cf314(g_022980b8, 0x19, o->f20, 0);
    if ((o->f1c & 1) != 0) {
        sub_0204edbc(1, -1, 0xd);
        sub_0204edbc(4, -1, 0xb);
        sub_0204edbc(5, -1, 0xc);
    } else {
        sub_0204ef08(1, -1, 0xd);
        sub_0204ef08(4, -1, 0xb);
        sub_0204ef08(5, -1, 0xc);
    }
    o->f28 = 0;
    if ((o->f1c & 4) != 0) {
        sub_020cfc44(o->f5c, 0, 3, -1);
    }
    if ((o->f1c & 8) != 0) {
        sub_020cfc44(o->f5c, 0, 2, -1);
    }
}

/* 0x0228A774 */
void func_ov06_0228A774(void)
{
    S0228A774 *o = sub_0208245c();
    s32 i;
    if (o->f5c >= 0) {
        sub_020cf6bc(o->f5c);
    }
    for (i = 0; i < 3; i++) {
        if (o->a59[i] != 0xff) {
            sub_0204f99c(o->a59[i]);
            o->a59[i] = 0xff;
        }
    }
    if (o->f58 >= 0) {
        sub_0204f4a4(o->f58);
        o->f58 = -1;
    }
    if ((o->f1c & 1) != 0) {
        sub_0204a8e0(o->f24, 0, 0, 0x20, 0x18, 0);
        sub_0204a8e0(o->f25, 0, 0, 0x20, 0x18, 0);
    } else {
        sub_0204a984(o->f24, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(o->f25, 0, 0, 0x20, 0x18, 0);
    }
    if ((o->f1c & 1) != 0) {
        sub_0204f208(1);
        sub_0204f208(4);
        sub_0204f208(5);
    } else {
        sub_0204f25c(1);
        sub_0204f25c(4);
        sub_0204f25c(5);
    }
    g_02298ae0 = 0;
}

/* 0x0228A89C */
void func_ov06_0228A89C(void)
{
    func_ov06_0228A2B0()->f2c = 0;
}

/* 0x0228A8B0 */
void func_ov06_0228A8B0(Obj0228A2D4 *o, s32 idx)
{
    T0228A8B0 t;
    R0228A8B0 *rc;
    u16 h;
    u16 msg;
    t = g_02297dfc;
    rc = sub_0204fbdc(o->f5a);
    h = rc->f8;
    if ((o->f1c & 0x12) != 0) {
        if ((o->f1c & 2) != 0) {
            msg = 0xde;
        } else {
            msg = 0xe9;
            if (o->f60 != 0) {
                sub_0203db84(0, o->f60);
            }
        }
    } else {
        if (idx == -1) {
            idx = 0;
        }
        msg = t.w[idx];
    }
    if (msg == 0xe1) {
        if (sub_020cd588(o->f34) == 0) {
            msg = 0xe2;
        } else {
            sub_0203db84(0, sub_0203decc(sub_020cd588(o->f34)));
        }
    }
    if (msg == 0xe3) {
        if ((o->f1c & 4) != 0) {
            if (sub_020cd50c(o->f34) == 0) {
                msg = 0xe5;
            } else {
                sub_0203db84(0, sub_0203decc(sub_020cd50c(o->f34) + 0x11));
            }
        } else {
            if (sub_020cd50c(o->f34) == 0) {
                msg = 0xe4;
            } else {
                sub_0203db84(0, sub_0203decc(sub_020cd50c(o->f34) + 0x11));
            }
        }
    }
    sub_02051724(o->f5a, 0, 0, 0xb, 10, sub_0203deb4(msg), h, 2, 0x80);
}

/* 0x0228AA50 */
void func_ov06_0228AA50(Obj0228A2D4 *o)
{
    RC_0228AA50 *rc;
    s32 q;
    s32 n;
    u16 buf[16];
    C_0228AA50 c;
    D_0228AA50 d;
    Box8 r1;
    Box8 r2;
    Rect16 b;
    A_0228AA50 a;
    s32 t94[5];
    s32 t80[5];
    s32 t60[8];
    s32 t40[8];
    s32 i;
    s32 cnt;
    s32 tot;
    s32 k;
    s32 v;
    s32 col;
    s32 x1;
    s32 x2;
    E_0228AA50 *e;
    u16 *p;
    s8 *t;
    void *s;
    s16 ay;
    s32 cnt1;

    rc = sub_0204fbdc(o->f5b);
    n = rc->f8;
    b = g_02297df4;
    a = g_02297dec;
    c = g_02297e0a;
    d = g_02297e1c;
    if (o->f5b == 0xff) {
        return;
    }
    sub_0204fe74(o->f5b, -1, -1, -1, -1, 0xffff);
    for (i = 0; i < 8; i++) {
        sub_020cfe24(o->f5c, i + 1, 300, 0);
        sub_020cfe24(o->f5c, i + 9, 300, 0);
        sub_020cfe24(o->f5c, i + 0x11, 300, 0);
    }
    ay = a.b;
    sub_0204fda8(o->f59, *(s16 *)&a, ay, a.c, a.d, 0xffff);
    if (o->f34 == 0) {
        buf[0] = 0;
        buf[1] = 0xffff;
        sub_02051724(o->f5b, 0, 0, 8, 0x10, buf, (u16)n, 2,0x8a);
        sub_0204ff40(o->f59);
        return;
    }
    switch (o->f30) {
    case 0:
        sub_020cfc44(o->f5c, 0, 0, -1);
        cnt = sub_020cd5f4(o->f34);
        tot = sub_020cd5dc(o->f34);
        r1.x = 0;
        r1.y = 0;
        r1.w = 8;
        r1.h = 2;
        r2.x = 0xc;
        r2.y = 1;
        r2.w = 2;
        r2.h = 2;
        for (i = 0; i < cnt; i++) {
            e = sub_020cdc34(o->f38, o->f34->f50[i]);
            k = sub_020cce9c(e);
            n = sub_020d2ce8(o->f5b, sub_020ccee8(e), 0x80, r1, 1, n);
            r1.y += r1.h;
            sub_020cfc44(o->f5c, i + 9, sub_020cce50(e->f1e, e), -1);
            sub_020cfe24(o->f5c, i + 9, 200, 0);
            if (k != -1) {
                sub_020cfc44(o->f5c, i + 9, k, -1);
                sub_020cfe24(o->f5c, i + 9, 0xc4, 0);
            }
            sub_020cfc44(o->f5c, i + 1, sub_020cce24(e->f1a), 1);
            sub_020cfe24(o->f5c, i + 1, 200, 0);
            sub_020cfe24(o->f5c, i + 0x11, 200, 0);
            if (k == -1) {
                p = sub_0203d86c(e->f76, 2, buf, 0);
                *p = 0xffff;
                n = sub_020d2ce8(o->f5b, buf, 0x82, r2, 5, n);
            }
            r2.y += r2.h;
        }
        for (; i < tot; i++) {
            n = sub_020d2ce8(o->f5b, sub_0203deb4(0x10b), 0x82, r1, 1, n);
            r1.y += r1.h;
        }
        break;
    case 1:
        r1.x = 0;
        r1.y = 0;
        r1.w = 10;
        r1.h = 2;
        r2.x = 10;
        r2.y = 0;
        r2.w = 4;
        r2.h = 2;
        sub_020cfc44(o->f5c, 0, 1, -1);
        cnt1 = sub_020cdad8(o->f34);
        if (cnt1 == 0) {
            buf[0] = 0;
            buf[1] = 0xffff;
            sub_02051724(o->f5b, 0, 0, 1, 1, buf, (u16)n, 2,0x8a);
            break;
        }
        for (i = 0; i < cnt1; i++) {
            n = sub_020d2ce8(o->f5b, sub_0203defc(sub_020cde08(o->f3c, o->f34->f30[i])), 0x80, r1, 2, n);
            r1.y += r1.h;
            p = sub_0203da18(sub_020cddd4(o->f3c, o->f34->f30[i]), buf, 0);
            p[0] = 0x26;
            p[1] = 0xffff;
            n = sub_020d2ce8(o->f5b, buf, 0x8a, r2, 2, n);
            r2.y += r2.h;
        }
        break;
    case 2:
        sub_0204ff5c(o->f59, o->f58, b, a.a, ay);
        sub_020cfc44(o->f5c, 0, 2, -1);
        for (i = 0; i < 8; i++) {
            sub_020cfc44(o->f5c, i + 1, sub_020cce24(i), -1);
            sub_020cfe24(o->f5c, i + 1, 0x7e, 0);
        }
        r1.x = 2;
        r1.y = 0;
        r1.w = 7;
        r1.h = 2;
        n = sub_020d2be8(o->f5b, c.w, 8, 0x80, r1, n);
        r1.x = 9;
        r1.y = 0;
        r1.w = 5;
        r1.h = 2;
        tot = 0;
        for (i = 0; i < 8; i++) {
            v = sub_020cd0cc(sub_020cd588(o->f34), d.w[i]);
            tot += v;
            p = sub_0203da18(v, buf, 3);
            *p = 0xffff;
            sub_02051724(o->f5b, r1.x, r1.y, r1.w, r1.h, buf, (u16)n, 2,0x8a);
            r1.y += r1.h;
            n += r1.w * r1.h;
        }
        sub_02007444(0, buf, 0x10);
        r1.x = 8;
        r1.y = 0x12;
        r1.w = 6;
        r1.h = 2;
        p = sub_0203da18(tot, buf, 3);
        *p = 0xffff;
        sub_02051724(o->f5b, r1.x, r1.y, r1.w, r1.h, buf, (u16)n, 2,0x8a);
        break;
    case 3:
        sub_020cfc44(o->f5c, 0, 3, -1);
        for (i = 0; i < 8; i++) {
            sub_020cfc44(o->f5c, i + 1, sub_020cce24(i), -1);
            sub_020cfe24(o->f5c, i + 1, 0x7e, 0);
        }
        r1.x = 2;
        r1.y = 0;
        r1.w = 7;
        r1.h = 2;
        n = sub_020d2be8(o->f5b, c.w, 8, 0x80, r1, n);
        r1.x = 9;
        r1.y = 0;
        r1.w = 5;
        r1.h = 2;
        for (i = 0; i < 8; i++) {
            /* The cursor starts at the buffer before the lookup, here and in case 5: a guess from the ROM's
               order (it prepares buf's address with the first part of the loop). Passing buf to
               sub_0203da18 directly gives another order. 0x020EA920 starts its cursor the same way. */
            p = buf;
            t = sub_020cd0e8(sub_020cd50c(o->f34));
            v = t[d.w[i]];
            if (v > 0) {
                col = 0x20;
            } else if (v < 0) {
                col = 0x400;
            } else {
                col = 0x80;
            }
            p = sub_0203da18(v, p, 7);
            p[0] = 0xc;
            p[1] = 0xffff;
            sub_02051724(o->f5b, r1.x, r1.y, r1.w, r1.h, buf, (u16)n, 2,col | 0xa);
            r1.y += r1.h;
            n += r1.w * r1.h;
        }
        break;
    case 4:
        x1 = sub_020cdf4c(o->f34, g_021357C8.items);
        x2 = sub_020ce040(o->f34, g_021357C8.digimon, t94, t80);
        sub_0204ff5c(o->f59, o->f58, b, a.a, ay);
        sub_020cfc44(o->f5c, 0, 4, -1);
        r1.x = 0;
        r1.y = 0;
        r1.w = 8;
        r1.h = 2;
        s = sub_0203deb4(0x108);
        sub_02051724(o->f5b, r1.x, r1.y, r1.w, r1.h, s, (u16)n, 2,0x80);
        n += r1.w * r1.h;
        r1.x = 0;
        r1.y = 4;
        r1.w = 0xe;
        r1.h = 2;
        s = sub_0203deb4(0x109);
        sub_02051724(o->f5b, r1.x, r1.y, r1.w, r1.h, s, (u16)n, 2,0x80);
        n += r1.w * r1.h;
        r1.x = 0;
        r1.y = 6;
        r1.w = 10;
        r1.h = 0xc;
        s = sub_0203deb4(0x10a);
        for (i = 0; i < 5; i++) {
            sub_0203dbac(i, t94[i], 1);
        }
        sub_02051724(o->f5b, r1.x, r1.y, r1.w, r1.h, s, (u16)n, 2,0x80);
        n += r1.w * r1.h;
        sub_02007444(0, buf, 0x10);
        r1.x = 8;
        r1.y = 0;
        r1.w = 6;
        r1.h = 2;
        p = sub_0203d86c(x1, 5, buf, 0);
        p[0] = 0x5d;
        p[1] = 0xffff;
        sub_02051724(o->f5b, r1.x, r1.y, r1.w, r1.h, buf, (u16)n, 2,0x8a);
        n += r1.w * r1.h;
        r1.x = 8;
        r1.y = 6;
        r1.w = 6;
        r1.h = 2;
        for (q = 0; q < 5; q++) {
            sub_02007444(0, buf, 0x10);
            p = sub_0203d9a4(-t80[q], 4, buf);
            p[0] = 0x5d;
            p[1] = 0xffff;
            sub_02051724(o->f5b, r1.x, r1.y, r1.w, r1.h, buf, (u16)n, 2,0x8a);
            n += r1.w * r1.h;
            r1.y += r1.h;
        }
        sub_02007444(0, buf, 0x10);
        r1.x = 8;
        r1.y = 0x12;
        r1.w = 6;
        r1.h = 2;
        p = sub_0203d9a4(x1 - x2, 5, buf);
        p[0] = 0x5d;
        p[1] = 0xffff;
        sub_02051724(o->f5b, r1.x, r1.y, r1.w, r1.h, buf, (u16)n, 2,0x8a);
        break;
    case 5:
        sub_020ce180(o->f34, g_021357C8.digimon, g_021357C8.items, t60);
        sub_020cfc44(o->f5c, 0, 3, -1);
        for (i = 0; i < 8; i++) {
            sub_020cfc44(o->f5c, i + 1, sub_020cce24(i), -1);
            sub_020cfe24(o->f5c, i + 1, 0x7e, 0);
        }
        r1.x = 2;
        r1.y = 0;
        r1.w = 7;
        r1.h = 2;
        n = sub_020d2be8(o->f5b, c.w, 8, 0x80, r1, n);
        r1.x = 9;
        r1.y = 0;
        r1.w = 5;
        r1.h = 2;
        for (i = 0; i < 8; i++) {
            s32 col5;

            p = buf;
            v = t60[d.w[i]];
            if (v > 100) {
                col5 = 0x20;
            } else if (v < 100) {
                col5 = 0x400;
            } else {
                col5 = 0x80;
            }
            p = sub_0203da18(v, p, 0);
            p[0] = 0xc;
            p[1] = 0xffff;
            sub_02051724(o->f5b, r1.x, r1.y, r1.w, r1.h, buf, (u16)n, 2,col5 | 0xa);
            r1.y += r1.h;
            n += r1.w * r1.h;
        }
        break;
    case 6:
        x1 = sub_020ce3c0(o->f34, o->f3c, t40);
        sub_0204ff5c(o->f59, o->f58, b, a.a, ay);
        sub_020cfc44(o->f5c, 0, 2, -1);
        for (i = 0; i < 8; i++) {
            sub_020cfc44(o->f5c, i + 1, sub_020cce24(i), -1);
            sub_020cfe24(o->f5c, i + 1, 0x7e, 0);
        }
        r1.x = 2;
        r1.y = 0;
        r1.w = 7;
        r1.h = 2;
        n = sub_020d2be8(o->f5b, c.w, 8, 0x80, r1, n);
        r1.x = 9;
        r1.y = 0;
        r1.w = 5;
        r1.h = 2;
        for (i = 0; i < 8; i++) {
            p = sub_0203da18(t40[d.w[i]], buf, 1);
            *p = 0xffff;
            sub_02051724(o->f5b, r1.x, r1.y, r1.w, r1.h, buf, (u16)n, 2,0x8a);
            r1.y += r1.h;
            n += r1.w * r1.h;
        }
        sub_02007444(0, buf, 0x10);
        r1.x = 8;
        r1.y = 0x12;
        r1.w = 6;
        r1.h = 2;
        p = sub_0203da18(x1, buf, 1);
        *p = 0xffff;
        sub_02051724(o->f5b, r1.x, r1.y, r1.w, r1.h, buf, (u16)n, 2,0x8a);
        break;
    }
    sub_0204ff40(o->f59);
}

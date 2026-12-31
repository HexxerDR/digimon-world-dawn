/* From src\ov06\func_<ADDR>.c: ov06_02290034, 13 functions 0x02290034-0x02290DCC.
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

/* The task object of 0229021C */
typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; s32 f24; s32 f28; void *f2c; u8 f30; s8 f31; u8 pad32[2]; u8 f34[0x18]; s32 f4c; s32 f50; s32 f54; s32 f58; s32 f5c; s32 f60; s32 f64; } Obj02290058;
/* The record that 020CE9F4 returns */
typedef struct { u16 h0; s16 h2; s16 h4; s16 h6; s16 h8; s16 ha; } Rec022908C4;

/* Own data: .rodata 0x02297E6C-0x02297E80, .bss 0x02298B44. Text boxes of the panel; the last four bytes of .rodata are
   the start value of buf in 022908C4. */
const Box8 g_02297e6c[4] = { { 19, 6, 8, 2 }, { 3, 17, 5, 2 }, { 4, 13, 3, 2 }, { 1, 1, 9, 2 } };
/* The task id */
s32 g_02298b44;

/* Own functions (the others stand in the shared headers) */
Obj02290058 *func_ov06_02290034(void);
void func_ov06_02290158(Obj02290058 *o);
void func_ov06_0229021C(void);
void func_ov06_022902CC(Obj02290058 *o);
void func_ov06_02290660(Obj02290058 *o, s32 idx);
void func_ov06_02290834(Obj02290058 *o);
void func_ov06_022908C4(Obj02290058 *o, s32 idx);

/* 0x02290034 */
Obj02290058 *func_ov06_02290034(void)
{
    if (g_02298b44 != 0) {
        return sub_02082478(g_02298b44);
    }
    return 0;
}

/* 0x02290058 */
void func_ov06_02290058(void *a, s32 b, s32 c, s32 d)
{
    Obj02290058 *o = sub_02082320(func_ov06_022902C0, 0x110);
    o->f10 = func_ov06_0229021C;
    o->f2c = a;
    o->f1c = b;
    o->f20 = c;
    o->f24 = d;
    o->f4c = -1;
    sub_0204e864(&o->f30, &o->f31);
    o->f50 = -1;
    o->f58 = -1;
    o->f54 = -1;
    o->f60 = -1;
    o->f5c = -1;
    o->f64 = -1;
    func_ov06_02290158(o);
    g_02298b44 = sub_020824b8(o);
}

/* 0x022900EC */
void func_ov06_022900EC(void)
{
    if (g_02298b44 != 0) {
        sub_020823e8(g_02298b44);
    }
}

/* 0x0229010C */
s32 func_ov06_0229010C(void)
{
    return g_02298b44 == 0;
}

/* 0x02290128 */
void func_ov06_02290128(void)
{
    func_ov06_022902CC(func_ov06_02290034());
}

/* 0x02290138 */
void func_ov06_02290138(s32 a)
{
    Obj02290058 *r = func_ov06_02290034();
    if (a >= 0x4e) {
        a = -1;
    }
    func_ov06_022908C4(r, a);
}

/* 0x02290158 */
void func_ov06_02290158(Obj02290058 *o)
{
    o->f28 = 0;
    sub_02060440(0x100);
    sub_0207f1d0(o->f34, 0x97, o->f31, o->f1c, 0, 0, 0x20, 0, 0x20, 0x18, 0x40, 0x30);
    func_ov06_022902CC(o);
    o->f64 = sub_0207a944(0x1e4, 0x80, 0x60, o->f20 + 2, 0);
    sub_0207d260(o->f64, 1);
    sub_0207d47c(o->f64);
    sub_0202e268(0, 0x1e);
}

/* 0x0229021C */
void func_ov06_0229021C(void)
{
    Obj02290058 *o = sub_0208245c();
    if (o->f64 >= 0) {
        sub_0207ac54(o->f64);
        o->f64 = -1;
    }
    func_ov06_02290834(o);
    if (o->f4c >= 0) {
        sub_0207ac54(o->f4c);
        o->f4c = -1;
    }
    sub_0207f990(o->f34);
    sub_0204a8e0(o->f30, 0, 0, 0x20, 0x18, 0);
    sub_0204a8e0((u8)o->f31, 0, 0, 0x20, 0x18, 0);
    sub_020604e8();
    g_02298b44 = 0;
}

/* 0x022902C0 */
void func_ov06_022902C0(void)
{
    func_ov06_02290034();
}

/* 0x022902CC */
void func_ov06_022902CC(Obj02290058 *o)
{
    s32 acc;
    u16 buf1[8];
    u16 buf2[8];
    u16 *p;
    acc = 0;
    if (o->f2c != 0) {
        s32 v1;
        s32 v2;
        if (o->f4c >= 0) {
            sub_0207ac54(o->f4c);
            o->f4c = -1;
        }
        acc = sub_020d2c94(sub_020cd308(o->f2c), 4, g_02297e6c[3], 0);
        v1 = sub_020cd5f4(o->f2c);
        v2 = sub_020cd5dc(o->f2c);
        p = sub_0203d86c(v1, 1, buf1, 0);
        *p++ = 0xB;
        p = sub_0203d86c(v2, 1, p, 0);
        *p = 0xFFFF;
        acc = sub_020d2c94(buf1, 2, g_02297e6c[2], acc);
        v1 = sub_020cda84(o->f2c, g_021357C8.items);
        v2 = sub_020cda6c(o->f2c);
        p = sub_0203d86c(v1, 2, buf2, 0);
        *p++ = 0xB;
        p = sub_0203d86c(v2, 2, p, 0);
        *p = 0xFFFF;
        acc = sub_020d2c94(buf2, 2, g_02297e6c[1], acc);
        o->f4c = sub_0207a944(sub_020ccfbc(sub_020cd588(o->f2c)), 0xC, 0x1C, o->f24, 0);
        sub_0207d320(o->f4c, 1);
        sub_0207d260(o->f4c, 1);
    } else {
        sub_0204a8e0((u8)o->f31, 0, 0, 0xB, 0x14, 0);
    }
    {
        Box8 a = g_02297e6c[0];
        Box8 b = a;
        acc = sub_020d2c94(sub_0203deb4(0x101), 0, a, acc);
        b.y += b.h;
        acc = sub_020d2c94(sub_0203deb4(0x102), 0, b, acc);
        b.y += b.h;
        acc = sub_020d2c94(sub_0203deb4(0x103), 0, b, acc);
        b.y += b.h;
        b.y += b.h;
        sub_020d2c94(sub_0203deb4(0x104), 0, b, acc);
    }
}

/* 0x02290660 */
void func_ov06_02290660(Obj02290058 *o, s32 idx)
{
    s16 *p;
    s16 xy[2];
    if (o->f50 == idx) {
        return;
    }
    func_ov06_02290834(o);
    if (idx < 0) {
        return;
    }
    p = sub_020cea84(idx);
    sub_020ceab4(idx, xy);
    if (p[0] != -1) {
        o->f54 = sub_02060560((u16)p[0], xy[0] + 0x78, xy[1] + 0x8c, o->f24 + 2);
        sub_02066dcc(o->f54, 0);
        sub_02066f3c(o->f54, 0x40);
    }
    if (p[1] != -1) {
        o->f58 = sub_02060560((u16)p[1], xy[0] + 0x78, xy[1] + 0x8c, o->f24 + 3);
        sub_02066dcc(o->f58, 0);
        sub_02066f3c(o->f58, 0x3c);
    }
    {
        s32 r = sub_020ce9c4(idx);
        if ((r != 0x2f) & (r != -1)) {
            s32 q = sub_020ceb60(r);
            o->f5c = sub_0207a944(0x25b, 0x80, 0x68, o->f20, 0);
            sub_0207d260(o->f5c, 0);
            sub_0207d320(o->f5c, 1);
            o->f60 = sub_0207a944(q, 0xe0, 0x9a, o->f20 + 1, 0);
            sub_0207d260(o->f60, 0);
            sub_0207d320(o->f60, 0);
        }
    }
    o->f50 = idx;
}

/* 0x02290834 */
void func_ov06_02290834(Obj02290058 *o)
{
    if (o->f50 == -1) {
        return;
    }
    if (o->f54 != -1) {
        sub_02061ca8(o->f54);
        o->f54 = -1;
    }
    if (o->f58 != -1) {
        sub_02061ca8(o->f58);
        o->f58 = -1;
    }
    if (o->f5c != -1) {
        sub_0207ac54(o->f5c);
        o->f5c = -1;
    }
    if (o->f60 != -1) {
        sub_0207ac54(o->f60);
        o->f60 = -1;
    }
    o->f50 = -1;
}

/* 0x022908C4 */
void func_ov06_022908C4(Obj02290058 *o, s32 idx)
{
    Box8 t;
    Box8 u;
    u16 buf[2] = { 0, 0xffff }; /* empty text */
    u16 *N;
    u16 *L;
    u16 *P;
    u16 *Q;
    Rec022908C4 *pp;
    s32 D;
    u16 *Mx;
    u16 *k;
    s32 v;
    s32 C;
    s32 Z;
    u16 *E;
    s32 Y;
    s32 B;
    s32 X;
    u16 *M;
    s16 s;
    u16 r8;

    func_ov06_02290660(o, idx);
    t.x = 0x13;
    t.y = 2;
    t.w = 8;
    t.h = 2;
    u = t;
    if (idx < 0) {
        k = buf;
    } else {
        k = sub_0203defc((u16)sub_020ce934(idx));
    }
    X = sub_020d2c94(k, 0, u, 0x80);

    M = sub_0204a05c(8);
    if (idx < 0) {
        M[0] = 0;
    } else {
        switch (sub_020ce994(idx)) {
        case 0: M[0] = 0x32; break;
        case 1: M[0] = 0x20; break;
        case 2: M[0] = 0x21; break;
        case 3: M[0] = 0x22; break;
        case 4: M[0] = 0x23; break;
        default: M[0] = 0x37; break;
        }
    }
    M[1] = 0xffff;
    t.x = 0x1c;
    t.y = 6;
    t.w = 2;
    t.h = 2;
    B = sub_020d2c94(M, 0xa, t, X);

    N = sub_0204a05c(0x10);
    if (idx < 0) {
        N[0] = 0;
        P = N + 1;
    } else {
        P = sub_0203da18(sub_020ce964(idx), N, 0);
        P[0] = 0x26;
        P = P + 1;
    }
    P[0] = 0xffff;
    t.x = 0x1a;
    t.y = 8;
    t.w = 4;
    t.h = 2;
    Y = sub_020d2c94(N, 0xa, t, B);

    if (idx < 0) {
        k = buf;
    } else {
        pp = sub_020ce9f4(idx);
        v = (pp->h0 & 0xff) + 0x123;
        if (v == 0x134) {
            v = 0x142;
        }
        k = sub_0203deb4((u16)v);
    }
    t.x = 0x13;
    t.y = 0xc;
    t.w = 0xb;
    t.h = 2;
    Z = sub_020d2c94(k, 8, t, Y);

    L = sub_0204a05c(0x10);
    E = L;
    if (idx < 0) {
        L[0] = 0;
        E = E + 1;
    } else {
        pp = sub_020ce9f4(idx);
        r8 = pp->h0 & 0xff00;
        pp = sub_020ce9f4(idx);
        s = pp->ha;
        if (r8 == 0x300 || r8 == 0x400 || s < 0) {
            L[0] = 0x18;
            L[1] = 0x18;
            L[2] = 0x18;
            L[3] = 0x18;
            E = E + 4;
        } else {
            E = sub_0203da18(s, L, 0);
        }
    }
    E[0] = 0xffff;
    t.x = 0x1a;
    t.y = 0xe;
    t.w = 4;
    t.h = 2;
    C = sub_020d2c94(L, 0xa, t, Z);

    t.x = 0;
    t.y = 0x16;
    t.w = 0x1f;
    t.h = 2;
    if (idx < 0) {
        u = t;
        sub_020d2c94(buf, 8, u, C);
        return;
    }

    Mx = sub_0204a05c(0xa);
    pp = sub_020ce9f4(idx);
    switch (pp->h0 & 0xff00) {
    case 0x100:
    default: D = 0x10c; break;
    case 0x200: D = 0x10d; break;
    case 0x300: D = 0x10e; break;
    case 0x400: D = 0x10f; break;
    case 0x500: D = 0; break;
    }

    pp = sub_020ce9f4(idx);
    v = (pp->h0 & 0xff) + 0x123;
    k = sub_0203deb4((u16)v);
    sub_0203db84(0, k);
    pp = sub_020ce9f4(idx);
    s = pp->h6;
    Q = sub_0203da18(s, Mx, 0);
    Q[0] = 0xffff;
    sub_0203db84(1, Mx);
    k = sub_0203c5e8(sub_0203deb4((u16)D));
    u = t;
    sub_020d2c94(k, 8, u, C);
}

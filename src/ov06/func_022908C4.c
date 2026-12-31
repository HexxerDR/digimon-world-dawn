#include "types.h"

typedef struct { u8 a, b, c, d; } B4;
typedef struct { u16 a, b; } H2;
typedef struct { u8 pad0[0x10]; u16 h10; u16 h12; } G02297E6C;
extern volatile G02297E6C g_02297e6c;

extern void func_ov06_02290660(void *o, s32 idx);
extern s32 sub_020ce934(s32);
extern s32 sub_0203defc(u16);
extern s32 sub_020d2c94(s32, s32, B4, s32);
extern u16 *sub_0204a05c(s32);
extern s32 sub_020ce994(s32);
extern s32 sub_020ce964(s32);
extern u16 *sub_0203da18(s32, void *, s32);
extern u16 *sub_020ce9f4(s32);
extern s32 sub_0203deb4(u16);
extern void sub_0203db84(s16, s32);
extern s32 sub_0203c5e8(s32);

void func_ov06_022908C4(void *o, s32 idx)
{
    B4 t;
    B4 u;
    u16 buf[2];
    u16 h12;
    u16 h10;
    u16 *N;
    u16 *L;
    u16 *P;
    u16 *Q;
    u16 *pp;
    s32 D;
    u16 *Mx;
    s32 k;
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

    h12 = g_02297e6c.h12;
    h10 = g_02297e6c.h10;
    ((volatile u16 *)buf)[1] = h12;
    ((volatile u16 *)buf)[0] = h10;
    func_ov06_02290660(o, idx);
    t.a = 0x13;
    t.b = 2;
    t.c = 8;
    t.d = 2;
    u = t;
    if (idx < 0) {
        k = (s32)buf;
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
    t.a = 0x1c;
    t.b = 6;
    t.c = 2;
    t.d = 2;
    B = sub_020d2c94((s32)M, 0xa, t, X);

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
    t.a = 0x1a;
    t.b = 8;
    t.c = 4;
    t.d = 2;
    Y = sub_020d2c94((s32)N, 0xa, t, B);

    if (idx < 0) {
        k = (s32)buf;
    } else {
        pp = sub_020ce9f4(idx);
        v = (pp[0] & 0xff) + 0x123;
        if (v == 0x134) {
            v = 0x142;
        }
        k = sub_0203deb4((u16)v);
    }
    t.a = 0x13;
    t.b = 0xc;
    t.c = 0xb;
    t.d = 2;
    Z = sub_020d2c94(k, 8, t, Y);

    L = sub_0204a05c(0x10);
    E = L;
    if (idx < 0) {
        L[0] = 0;
        E = E + 1;
    } else {
        pp = sub_020ce9f4(idx);
        r8 = pp[0] & 0xff00;
        pp = sub_020ce9f4(idx);
        s = (s16)pp[5];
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
    t.a = 0x1a;
    t.b = 0xe;
    t.c = 4;
    t.d = 2;
    C = sub_020d2c94((s32)L, 0xa, t, Z);

    t.a = 0;
    t.b = 0x16;
    t.c = 0x1f;
    t.d = 2;
    if (idx < 0) {
        u = t;
        sub_020d2c94((s32)buf, 8, u, C);
        return;
    }

    Mx = sub_0204a05c(0xa);
    pp = sub_020ce9f4(idx);
    k = pp[0] & 0xff00;
    switch (k) {
    case 0x100:
    default: D = 0x10c; break;
    case 0x200: D = 0x10d; break;
    case 0x300: D = 0x10e; break;
    case 0x400: D = 0x10f; break;
    case 0x500: D = 0; break;
    }

    v = (sub_020ce9f4(idx)[0] & 0xff) + 0x123;
    k = sub_0203deb4((u16)v);
    sub_0203db84(0, k);
    s = (s16)sub_020ce9f4(idx)[3];
    Q = sub_0203da18(s, Mx, 0);
    Q[0] = 0xffff;
    sub_0203db84(1, (s32)Mx);
    k = sub_0203c5e8(sub_0203deb4((u16)D));
    u = t;
    sub_020d2c94(k, 8, u, C);
}

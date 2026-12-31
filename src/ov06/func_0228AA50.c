#include "types.h"

typedef struct { u8 a; u8 b; u8 c; u8 d; } R4_0228AA50;
typedef struct { u16 a; u16 b; u16 c; u16 d; } Q_0228AA50;
typedef struct { s16 a; s16 b; s16 c; s16 d; } A_0228AA50;
typedef struct { u8 pad0[8]; u16 f8; } RC_0228AA50;
typedef struct { u16 w[8]; } C_0228AA50;
typedef struct { s32 w[8]; } D_0228AA50;
typedef struct { A_0228AA50 a; Q_0228AA50 b; } AB_0228AA50;
typedef struct { u8 pad0[0x1a]; u8 f1a; u8 pad1b[3]; u8 f1e; u8 pad1f[0x57]; s16 f76; } E_0228AA50;
typedef struct { u8 pad0[0x30]; s32 f30[8]; s32 f50[8]; } P_0228AA50;
typedef struct {
    u8 pad0[0x30];
    s32 f30;
    P_0228AA50 *f34;
    s32 f38;
    s32 f3c;
    u8 pad40[0x18];
    s8 f58;
    u8 f59;
    u8 f5a;
    u8 f5b;
    s32 f5c;
} O_0228AA50;

extern RC_0228AA50 *sub_0204fbdc(u8);
extern void sub_0204fe74(u8, s32, s32, s32, s32, s32);
extern void sub_020cfe24(s32, s32, s32, s32);
extern void sub_020cfc44(s32, s32, s32, s32);
extern void sub_0204fda8(u8, s32, s32, s32, s32, s32);
extern void sub_02051724(u8, s32, s32, s32, s32, void *, u16, u16, u16);
extern void sub_0204ff40(u8);
extern void sub_0204ff5c(u8, s8, Q_0228AA50, s32, s32);
extern s32 sub_020cd5f4(P_0228AA50 *);
extern s32 sub_020cd5dc(P_0228AA50 *);
extern E_0228AA50 *sub_020cdc34(s32, s32);
extern s32 sub_020cce9c(E_0228AA50 *);
extern void *sub_020ccee8(E_0228AA50 *);
extern s32 sub_020cce50(u8, E_0228AA50 *);
extern s32 sub_020cce24(s32);
extern s32 func_arm9_020D2CE8(u8, void *, s32, R4_0228AA50, s32, s32);
extern s32 func_arm9_020D2BE8(u8, u16 *, s32, s32, R4_0228AA50, s32);
extern u16 *sub_0203d86c(s32, s32, u16 *, s32);
extern void *sub_0203deb4(s32);
extern void *sub_0203defc(u16);
extern s32 sub_020cdad8(P_0228AA50 *);
extern s32 sub_020cde08(s32, s32);
extern s32 sub_020cddd4(s32, s32);
extern u16 *sub_0203da18(s32, u16 *, s32);
extern s32 sub_020cd588(P_0228AA50 *);
extern s32 sub_020cd0cc(s32, s32);
extern s32 sub_020cd50c(P_0228AA50 *);
extern s8 *sub_020cd0e8(s32);
extern void sub_02007444(s32, void *, s32);
extern s32 sub_020cdf4c(P_0228AA50 *, void *);
extern s32 sub_020ce040(P_0228AA50 *, void *, s32 *, s32 *);
extern void sub_0203dbac(s16, s32, s32);
extern u16 *sub_0203d9a4(s32, s32, u16 *);
extern void sub_020ce180(P_0228AA50 *, void *, void *, s32 *);
extern s32 sub_020ce3c0(P_0228AA50 *, s32, s32 *);
extern u8 g_021393dc[];
extern AB_0228AA50 g_02297dec;
extern C_0228AA50 g_02297e0a;
extern D_0228AA50 g_02297e1c;
extern u8 g_02135a50[];

void func_ov06_0228AA50(O_0228AA50 *o)
{
    s32 q;
    s32 n;
    u16 buf[16];
    C_0228AA50 c;
    D_0228AA50 d;
    R4_0228AA50 r1;
    R4_0228AA50 r2;
    Q_0228AA50 b;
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
    s32 ay;
    s32 cnt1;

    n = sub_0204fbdc(o->f5b)->f8;
    b = g_02297dec.b;
    a = g_02297dec.a;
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
        sub_02051724(o->f5b, 0, 0, 8, 0x10, buf, n, 2, 0x8a);
        sub_0204ff40(o->f59);
        return;
    }
    switch (o->f30) {
    case 0:
        sub_020cfc44(o->f5c, 0, 0, -1);
        cnt = sub_020cd5f4(o->f34);
        tot = sub_020cd5dc(o->f34);
        r1.a = 0;
        r1.b = 0;
        r1.c = 8;
        r1.d = 2;
        r2.a = 0xc;
        r2.b = 1;
        r2.c = 2;
        r2.d = 2;
        for (i = 0; i < cnt; i++) {
            e = sub_020cdc34(o->f38, o->f34->f50[i]);
            k = sub_020cce9c(e);
            n = func_arm9_020D2CE8(o->f5b, sub_020ccee8(e), 0x80, r1, 1, n);
            r1.b += r1.d;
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
                n = func_arm9_020D2CE8(o->f5b, buf, 0x82, r2, 5, n);
            }
            r2.b += r2.d;
        }
        for (; i < tot; i++) {
            n = func_arm9_020D2CE8(o->f5b, sub_0203deb4(0x10b), 0x82, r1, 1, n);
            r1.b += r1.d;
        }
        break;
    case 1:
        r1.a = 0;
        r1.b = 0;
        r1.c = 10;
        r1.d = 2;
        r2.a = 10;
        r2.b = 0;
        r2.c = 4;
        r2.d = 2;
        sub_020cfc44(o->f5c, 0, 1, -1);
        cnt1 = sub_020cdad8(o->f34);
        if (cnt1 == 0) {
            buf[0] = 0;
            buf[1] = 0xffff;
            sub_02051724(o->f5b, 0, 0, 1, 1, buf, n, 2, 0x8a);
            break;
        }
        for (i = 0; i < cnt1; i++) {
            n = func_arm9_020D2CE8(o->f5b, sub_0203defc(sub_020cde08(o->f3c, o->f34->f30[i])), 0x80, r1, 2, n);
            r1.b += r1.d;
            p = sub_0203da18(sub_020cddd4(o->f3c, o->f34->f30[i]), buf, 0);
            p[0] = 0x26;
            p[1] = 0xffff;
            n = func_arm9_020D2CE8(o->f5b, buf, 0x8a, r2, 2, n);
            r2.b += r2.d;
        }
        break;
    case 2:
        sub_0204ff5c(o->f59, o->f58, b, a.a, ay);
        sub_020cfc44(o->f5c, 0, 2, -1);
        for (i = 0; i < 8; i++) {
            sub_020cfc44(o->f5c, i + 1, sub_020cce24(i), -1);
            sub_020cfe24(o->f5c, i + 1, 0x7e, 0);
        }
        r1.a = 2;
        r1.b = 0;
        r1.c = 7;
        r1.d = 2;
        n = func_arm9_020D2BE8(o->f5b, c.w, 8, 0x80, r1, n);
        r1.a = 9;
        r1.b = 0;
        r1.c = 5;
        r1.d = 2;
        tot = 0;
        for (i = 0; i < 8; i++) {
            v = sub_020cd0cc(sub_020cd588(o->f34), d.w[i]);
            tot += v;
            p = sub_0203da18(v, buf, 3);
            *p = 0xffff;
            sub_02051724(o->f5b, r1.a, r1.b, r1.c, r1.d, buf, n, 2, 0x8a);
            r1.b += r1.d;
            n += r1.c * r1.d;
        }
        sub_02007444(0, buf, 0x10);
        r1.a = 8;
        r1.b = 0x12;
        r1.c = 6;
        r1.d = 2;
        p = sub_0203da18(tot, buf, 3);
        *p = 0xffff;
        sub_02051724(o->f5b, r1.a, r1.b, r1.c, r1.d, buf, n, 2, 0x8a);
        break;
    case 3:
        sub_020cfc44(o->f5c, 0, 3, -1);
        for (i = 0; i < 8; i++) {
            sub_020cfc44(o->f5c, i + 1, sub_020cce24(i), -1);
            sub_020cfe24(o->f5c, i + 1, 0x7e, 0);
        }
        r1.a = 2;
        r1.b = 0;
        r1.c = 7;
        r1.d = 2;
        n = func_arm9_020D2BE8(o->f5b, c.w, 8, 0x80, r1, n);
        r1.a = 9;
        r1.b = 0;
        r1.c = 5;
        r1.d = 2;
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
            sub_02051724(o->f5b, r1.a, r1.b, r1.c, r1.d, buf, n, 2, col | 0xa);
            r1.b += r1.d;
            n += r1.c * r1.d;
        }
        break;
    case 4:
        x1 = sub_020cdf4c(o->f34, g_021393dc);
        x2 = sub_020ce040(o->f34, g_02135a50, t94, t80);
        sub_0204ff5c(o->f59, o->f58, b, a.a, ay);
        sub_020cfc44(o->f5c, 0, 4, -1);
        r1.a = 0;
        r1.b = 0;
        r1.c = 8;
        r1.d = 2;
        s = sub_0203deb4(0x108);
        sub_02051724(o->f5b, r1.a, r1.b, r1.c, r1.d, s, n, 2, 0x80);
        n += r1.c * r1.d;
        r1.a = 0;
        r1.b = 4;
        r1.c = 0xe;
        r1.d = 2;
        s = sub_0203deb4(0x109);
        sub_02051724(o->f5b, r1.a, r1.b, r1.c, r1.d, s, n, 2, 0x80);
        n += r1.c * r1.d;
        r1.a = 0;
        r1.b = 6;
        r1.c = 10;
        r1.d = 0xc;
        s = sub_0203deb4(0x10a);
        for (i = 0; i < 5; i++) {
            sub_0203dbac(i, t94[i], 1);
        }
        sub_02051724(o->f5b, r1.a, r1.b, r1.c, r1.d, s, n, 2, 0x80);
        n += r1.c * r1.d;
        sub_02007444(0, buf, 0x10);
        r1.a = 8;
        r1.b = 0;
        r1.c = 6;
        r1.d = 2;
        p = sub_0203d86c(x1, 5, buf, 0);
        p[0] = 0x5d;
        p[1] = 0xffff;
        sub_02051724(o->f5b, r1.a, r1.b, r1.c, r1.d, buf, n, 2, 0x8a);
        n += r1.c * r1.d;
        r1.a = 8;
        r1.b = 6;
        r1.c = 6;
        r1.d = 2;
        for (q = 0; q < 5; q++) {
            sub_02007444(0, buf, 0x10);
            p = sub_0203d9a4(-t80[q], 4, buf);
            p[0] = 0x5d;
            p[1] = 0xffff;
            sub_02051724(o->f5b, r1.a, r1.b, r1.c, r1.d, buf, n, 2, 0x8a);
            n += r1.c * r1.d;
            r1.b += r1.d;
        }
        sub_02007444(0, buf, 0x10);
        r1.a = 8;
        r1.b = 0x12;
        r1.c = 6;
        r1.d = 2;
        p = sub_0203d9a4(x1 - x2, 5, buf);
        p[0] = 0x5d;
        p[1] = 0xffff;
        sub_02051724(o->f5b, r1.a, r1.b, r1.c, r1.d, buf, n, 2, 0x8a);
        break;
    case 5:
        sub_020ce180(o->f34, g_02135a50, g_021393dc, t60);
        sub_020cfc44(o->f5c, 0, 3, -1);
        for (i = 0; i < 8; i++) {
            sub_020cfc44(o->f5c, i + 1, sub_020cce24(i), -1);
            sub_020cfe24(o->f5c, i + 1, 0x7e, 0);
        }
        r1.a = 2;
        r1.b = 0;
        r1.c = 7;
        r1.d = 2;
        n = func_arm9_020D2BE8(o->f5b, c.w, 8, 0x80, r1, n);
        r1.a = 9;
        r1.b = 0;
        r1.c = 5;
        r1.d = 2;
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
            sub_02051724(o->f5b, r1.a, r1.b, r1.c, r1.d, buf, n, 2, col5 | 0xa);
            r1.b += r1.d;
            n += r1.c * r1.d;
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
        r1.a = 2;
        r1.b = 0;
        r1.c = 7;
        r1.d = 2;
        n = func_arm9_020D2BE8(o->f5b, c.w, 8, 0x80, r1, n);
        r1.a = 9;
        r1.b = 0;
        r1.c = 5;
        r1.d = 2;
        for (i = 0; i < 8; i++) {
            p = sub_0203da18(t40[d.w[i]], buf, 1);
            *p = 0xffff;
            sub_02051724(o->f5b, r1.a, r1.b, r1.c, r1.d, buf, n, 2, 0x8a);
            r1.b += r1.d;
            n += r1.c * r1.d;
        }
        sub_02007444(0, buf, 0x10);
        r1.a = 8;
        r1.b = 0x12;
        r1.c = 6;
        r1.d = 2;
        p = sub_0203da18(x1, buf, 1);
        *p = 0xffff;
        sub_02051724(o->f5b, r1.a, r1.b, r1.c, r1.d, buf, n, 2, 0x8a);
        break;
    }
    sub_0204ff40(o->f59);
}

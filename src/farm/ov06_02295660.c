/* From src\ov06\func_<ADDR>.c: ov06_02295660, 15 functions 0x02295660-0x02296218.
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

/* The task object of 02295A4C */
typedef struct {
    u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 *f20; s32 f24; s32 f28; s32 f2c; s8 f30; u8 f31; u8 pad32[2];
    s32 f34; s32 f38; s32 f3c; u8 f40; u8 pad41; s16 f42; s16 f44; s16 f46; s16 f48;
} Obj02295684;
typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg02295770;
typedef struct { u16 v; u16 h[7]; } T02295770;
typedef enum { Z0, Z1 } ZE;
typedef struct { u16 a; u16 b; } H2;
typedef struct { u8 pad0[0x72]; s16 f72; } M02295FC8;
/* The task object of 02296118 */
typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; s32 f24; M02295FC8 *f28; s32 f2c; u8 f30; u8 f31; u16 f32; u8 f34; u8 f35; u8 f36; u8 pad37; s32 f38; s32 f3c; s32 f40; s16 f44; s16 f46; s16 f48; s16 f4a; } S02295FC8;
typedef struct { u8 pad0[2]; s16 f2; u8 pad4[2]; s16 f6; } Pos02296118;
typedef struct { u8 pad0[2]; s16 f2; u8 pad4[0x2c]; u8 f30; } Spr02296118;
typedef struct { s16 x; s16 y; } P02296118;

/* Own data: .rodata 0x02297ED0, .data 0x0229897C-0x02298A20, .bss 0x02298B60 */
const H2 g_02297ed0 = { 0, 0xffff };
s32 g_0229897c = -1;
T02295770 g_02298980[10] = {
    { 293, { 236, 96, 3, 512, 0, 1, 0 } },
    { 294, { 236, 128, 4, 512, 0, 1, 0 } },
    { 295, { 236, 160, 5, 512, 0, 1, 0 } },
    { 296, { 236, 192, 6, 512, 0, 1, 0 } },
    { 297, { 236, 224, 7, 512, 0, 1, 0 } },
    { 298, { 236, 256, 8, 512, 0, 1, 0 } },
    { 299, { 236, 288, 9, 512, 0, 1, 0 } },
    { 300, { 236, 320, 10, 512, 0, 1, 0 } },
    { 366, { 16, 192, 11, 256, 0, 0xffff, 0 } },
    { 238, { 220, 96, 12, 513, 0, 0xffff, 0 } }
};
/* The task id */
s32 g_02298b60;

/* Own functions (the others stand in ov06.h) */
Obj02295684 *func_ov06_02295660(void);
void func_ov06_02295770(Obj02295684 *o);
void func_ov06_02295980(void);
s32 func_ov06_02295D88(Obj02295684 *o, s32 sel, s32 flag);
void func_ov06_02295E64(Obj02295684 *o);
void func_ov06_02295FC8(S02295FC8 *p);

/* 0x02295660 */
Obj02295684 *func_ov06_02295660(void)
{
    if (g_02298b60 == 0) {
        return 0;
    }
    return sub_02082478(g_02298b60);
}

/* 0x02295684 */
void func_ov06_02295684(s32 a, s32 *list, s32 n)
{
    Obj02295684 *o;
    s32 i;
    for (i = 0; i < n; i++) {
        if (list[i] < 0 || list[i] >= 0x30) {
            return;
        }
    }
    o = sub_02082320(func_ov06_02295A4C, 0x110);
    o->f10 = func_ov06_02295980;
    o->f1c = a;
    o->f20 = list;
    o->f24 = n;
    g_0229897c = o->f1c;
    o->f28 = 0;
    o->f30 = -1;
    o->f31 = 0xFF;
    o->f2c = 0;
    o->f34 = -1;
    o->f38 = -1;
    o->f3c = 0;
    o->f40 = 0;
    func_ov06_02295770(o);
    g_02298b60 = sub_020824b8(o);
}

/* 0x02295744 */
s32 func_ov06_02295744(void)
{
    return g_02298b60 == 0;
}

/* 0x02295760 */
s32 func_ov06_02295760(void)
{
    return g_0229897c;
}

/* 0x02295770 */
void func_ov06_02295770(Obj02295684 *o)
{
    Cfg02295770 c;
    s32 i;
    o->f2c = 0;
    if (o->f24 == 0) {
        o->f2c = 1;
    }
    if (o->f2c == 1) {
        o->f28 = 1000;
        return;
    }
    o->f28 = 0;
    o->f30 = sub_0204e95c(0x65, -1, 8);
    c.a = 1;
    c.b = 0;
    c.c = 1;
    c.d = o->f30;
    c.e = 0;
    c.f = 8;
    c.g = 0x20;
    c.h = 4;
    c.i = 0;
    c.j = 0;
    c.k = 0x3c;
    c.l = 0xffff;
    c.m = 0xffff;
    c.n = 0;
    o->f31 = sub_0204f510(&c);
    sub_0204fbdc(o->f31);
    sub_02051724(o->f31, 1, 1, 0x1e, 2, sub_0203deb4(0x15c), 0, 0, 0x84);
    i = 0;
    if (o->f24 > 0) {
        do {
            g_02298980[i].v = sub_020ceb60(o->f20[i]);
            i++;
        } while (i < o->f24);
    }
    o->f34 = sub_020cf314(g_02298980, 10, 0, 1);
    for (i = o->f24; i < 8; i++) {
        sub_020cfe24(o->f34, i, 0x14f, 0);
    }
    o->f38 = sub_0204d620(0x9c8, 2, 0x7fff, 0x50, 0, 1, 0x2710);
    i = 0;
    if (o->f24 > 0) {
        do {
            if (o->f1c == o->f20[i]) {
                break;
            }
            i++;
        } while (i < o->f24);
    }
    if (i == o->f24) {
        i = 0;
    }
    o->f3c = func_ov06_02295D88(o, i, 1);
}

/* 0x02295980 */
void func_ov06_02295980(void)
{
    u8 a[2];
    Obj02295684 *o = sub_0208245c();
    if (o->f38 >= 0) {
        sub_0204d044(o->f38);
        o->f38 = -1;
    }
    if (o->f34 >= 0) {
        sub_020cf6bc(o->f34);
        o->f34 = -1;
    }
    if (o->f31 != 0xff) {
        sub_0204f99c(o->f31);
        o->f31 = 0xff;
    }
    if (o->f30 >= 0) {
        sub_0204f384(o->f30);
        o->f30 = -1;
    }
    sub_0204e864(&a[1], &a[0]);
    sub_0204a984(a[1], 0, 0, 0x20, 0x18, 0);
    sub_0204a984(a[0], 0, 0, 0x20, 0x18, 0);
    g_02298b60 = 0;
}

/* 0x02295A4C */
void func_ov06_02295A4C(void)
{
    Obj02295684 *o = func_ov06_02295660();
    s32 idx;
    s32 k = 0;
    s32 r;
    s32 d;
    s32 v;
    switch (o->f28) {
    case 0:
        idx = o->f3c;
        if (sub_0208113c() != 0) {
            r = sub_020cfb40(o->f34, -1, sub_0208118c(), sub_0208119c());
            if (sub_0208114c() != 0) {
                o->f42 = sub_0208118c();
                o->f44 = sub_0208119c();
                if (r == 8) {
                    k = 2;
                }
            }
            o->f46 = sub_0208118c();
            o->f48 = sub_0208119c();
            d = o->f48 - o->f44;
            if (k != 0 || o->f46 < 0xcc) {
                d = 0;
            }
            if (d >= 0) {
                v = d;
            } else {
                v = -d;
            }
            if (v >= 20) {
                if (d > 0) {
                    idx = o->f3c - 1;
                } else {
                    idx = o->f3c + 1;
                }
            }
        } else if (sub_0208117c() != 0) {
            r = sub_020cfb40(o->f34, o->f3c, sub_0208118c(), sub_0208119c());
            if (r != -1) {
                k = 1;
            }
        } else if ((sub_02080abc() & 2) != 0) {
            k = 2;
        } else if ((sub_02080abc() & 1) != 0) {
            k = 1;
        } else if ((sub_02080aec() & 0x40) != 0) {
            idx = o->f3c - 1;
        } else if ((sub_02080aec() & 0x80) != 0) {
            idx = o->f3c + 1;
        }
        if (k == 1) {
            if (sub_020cf9a8(o->f34, -1, 6) == 0) {
                sub_0204bfa4(1);
                func_ov06_0228CB8C();
                o->f28 = 100;
                break;
            }
        } else if (k == 2) {
            sub_0204bfa4(3);
            o->f1c = -1;
            sub_020823e8(g_02298b60);
            break;
        }
        v = o->f24 - 1;
        if (idx >= v) {
            idx = v;
        } else if (idx <= 0) {
            idx = 0;
        }
        if (idx != o->f3c) {
            o->f3c = func_ov06_02295D88(o, idx, 0);
            o->f42 = o->f46;
            o->f44 = o->f48;
            sub_0204bfa4(0);
        }
        o->f1c = o->f20[o->f3c];
        break;
    case 100:
        func_ov06_02295E64(o);
        o->f40 = sub_0203e578(0xe6);
        sub_0203ec14(o->f40, sub_020cf91c(o->f34, o->f3c));
        o->f28 = 0x6e;
        break;
    case 0x6e:
        if (sub_0203e924(o->f40) != 1) {
            o->f1c = o->f20[o->f3c];
            sub_020823e8(g_02298b60);
        }
        break;
    case 1000:
        sub_0202c1ec(sub_0203deb4(0x15b), 1, 9, 0xd, 2);
        sub_0204bfa4(4);
        o->f28 = 0x3f2;
        break;
    case 0x3f2:
        if (sub_0202cbc4() != -1) {
            sub_0202cb34();
            o->f1c = -1;
            sub_020823e8(g_02298b60);
        }
        break;
    }
    g_0229897c = o->f1c;
}

/* 0x02295D88 */
s32 func_ov06_02295D88(Obj02295684 *o, s32 sel, s32 flag)
{
    ZE z; /* fo157 enum 0/1 local keeps arm order */
    s32 i;
    if (flag != 0) z = Z0; else z = Z1;
    for (i = 0; i < o->f24; i++) {
        if (i == sel) {
            sub_020cfe24(o->f34, i, 0xdc, z);
        } else {
            sub_020cfe24(o->f34, i, 0xec, z);
        }
        sub_020cfec4(o->f34, i, (i - sel) * 0x20 + 0x60, z);
    }
    sub_0207f064(0x12, 0xc, sub_0203dee4(sub_020ceb30(o->f20[sel])), 2, 0x3c, 0x81, 9);
    return sel;
}

/* 0x02295E64 */
void func_ov06_02295E64(Obj02295684 *o)
{
    H2 t;
    s32 i;
    t = g_02297ed0;
    sub_020cfd94(o->f34, 9);
    sub_0207f064(0x12, 0xc, &t, 2, 0x3c, 0x81, 9);
    for (i = 0; i < o->f24; i++) {
        if (i != o->f3c) {
            sub_020cfe24(o->f34, i, 0x114, 3);
        }
    }
    sub_0204fc2c(o->f31, 0, -0x28, 0, 1);
}

/* 0x02295F2C */
s32 func_ov06_02295F2C(s32 a, s32 b)
{
    S02295FC8 *o = sub_02082320(func_ov06_02296118, 0x120);
    o->f10 = func_ov06_022960E8;
    o->f1c = 0;
    o->f20 = a;
    o->f24 = b;
    o->f2c = -1;
    o->f28 = 0;
    func_ov06_02295FC8(o);
    return sub_020824b8(o);
}

/* 0x02295F84 */
void func_ov06_02295F84(s32 id)
{
    S02295FC8 *p = sub_02082478(id);
    if (p->f2c >= 0) {
        sub_0207ad14(p->f2c);
        p->f2c = -1;
    }
    sub_020823e8(id);
}

/* 0x02295FB8 */
void *func_ov06_02295FB8(s32 id)
{
    S02295FC8 *p = sub_02082478(id);
    return p->f28;
}

/* 0x02295FC8 */
void func_ov06_02295FC8(S02295FC8 *p)
{
    p->f28 = sub_02032ae4(p->f24);
    p->f2c = sub_0207aaa8(0xed, 999, 999, 6, 0);
    sub_0207d298(p->f2c, 2);
    sub_0207d358(p->f2c, 0x3a);
    if (p->f28->f72 == 5) {
        sub_0207c078(p->f2c, 1, 1);
    } else {
        sub_0207c078(p->f2c, 0, 1);
    }
    if (p->f28->f72 == 5) {
        p->f30 = 2;
    } else {
        p->f30 = 4;
    }
    p->f31 = 4;
    p->f32 = 0xffff;
    p->f34 = 7;
    p->f35 = 0;
    p->f36 = 3;
    p->f38 = p->f28->f72 * 0x14;
    p->f3c = p->f28->f72 * 0x14;
    p->f40 = 100;
    p->f44 = 2;
    p->f46 = 0x3b;
    p->f48 = 999;
    p->f4a = 999;
    sub_02052f98(&p->f30);
    sub_0205353c(&p->f30);
}

/* 0x022960E8 */
void func_ov06_022960E8(void)
{
    S02295FC8 *p = sub_0208245c();
    sub_0205335c(&p->f30);
    if (p->f2c < 0) {
        return;
    }
    sub_0207ad14(p->f2c);
    p->f2c = -1;
}

/* 0x02296118 */
void func_ov06_02296118(void)
{
    S02295FC8 *o = sub_0208245c();
    Pos02296118 *p = sub_02062370(o->f20);
    P02296118 a;
    P02296118 b;
    Spr02296118 *s;
    s16 t;
    sub_0207edac(&a, &b, 0, 0);
    o->f3c = o->f28->f72 * 0x14;
    if (o->f3c != o->f38) {
        if (o->f3c > o->f38) {
            o->f38 = o->f38 + 1;
        } else {
            o->f38 = o->f38 - 1;
        }
    }
    o->f48 = p->f2 - a.y - 0xb;
    o->f4a = p->f6 - b.y;
    sub_0205353c(&o->f30);
    s = sub_0207c338(o->f2c);
    s->f2 = p->f2 - a.y;
    ((s16 *)s)[3] = p->f6 - b.y;
    t = (o->f3c == 100);
    if (s->f30 != t) {
        o->f30 = (t == 1) ? 2 : 4;
        sub_0207c078(o->f2c, t, 1);
    }
}

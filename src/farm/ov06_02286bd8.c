/* Merged source file: ov06 0x02286BD8-0x02288574, 18 functions, with the file's own data. */
#include "types.h"
#include "nitro_hwreg.h"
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

/* The task object of the file (0x111 bytes) */
typedef struct Ov2EC4 {
    u8 pad0[0x10];
    void *f10;
    u8 pad14[8];
    s32 state;
    s32 f20;
    s32 f24;
    s32 f28;
    u8 f2c[0x18];
    s32 f44;
    s8 f48;
    u8 f49;
    u16 a[8];
    u16 b[8];
    u16 c[8];
    u16 f7a;
    u16 f7c;
    u8 pad7e[2];
    s32 f80;
} Ov2EC4;
typedef struct Cfg2EC4 {
    s16 c1c;
    u8 p1e[2];
    s32 c20;
    s32 c24;
    s8 c28;
    u8 p29[3];
    s32 c2c;
    s32 c30;
    s32 c34;
    s32 c38;
    s16 c3c;
    s16 c3e;
    s16 c40;
    u16 c42;
    u16 c44;
    u8 p46[2];
    s32 c48;
} Cfg2EC4;
typedef struct Frame2EC4 {
    s32 out[7];
    Cfg2EC4 cfg;
} Frame2EC4;
/* one action: who, the item (0 = none), which move. 022878A8 fills it in; passed by value to 02287C0C */
typedef struct { s32 a; s32 b; s32 c; } S3;
typedef struct { u8 a; u8 b; } T2;
typedef struct { u8 a; u8 b; u8 c; } T3;
typedef struct { u8 pad0[0x30]; s32 a[1]; } T022878A8;
typedef struct { u8 pad0[4]; u16 f4; } E022878A8;

/* own data */
u8 g_02297ef4[4] = { 3, 6, 9, 100 };
u8 g_02297ef8[12] = { 100, 100, 80, 100, 60, 100, 40, 100, 20, 100, 0, 100 };
u8 g_02297f04[20] = { 90, 100, 100, 55, 95, 100, 30, 90, 100, 10, 70, 100, 5, 45, 100, 0, 10, 100 };

/* .bss 0x02298A58: the id of the task */
s32 g_02298a58;

void func_ov06_02286C6C(Ov2EC4 *o);
void func_ov06_02286D28(Ov2EC4 *o);
void func_ov06_02286D8C(Ov2EC4 *o, s32 arg);
void func_ov06_02286E70(void);
void func_ov06_02286EC4(void);
s32 func_ov06_02287334(s32 idx);
void func_ov06_02287464(Ov2EC4 *o);
s32 func_ov06_02287498(Ov2EC4 *o);
void func_ov06_02287574(Ov2EC4 *o);
s32 func_ov06_022875DC(s32 a, s32 v);
void func_ov06_02287620(Ov2EC4 *o);
s32 func_ov06_02287734(s32 unused, u32 mask);
void func_ov06_022877DC(s32 a, u32 bits);
s32 func_ov06_022877F8(s32 a);
s32 func_ov06_022878A8(Ov2EC4 *o, S3 *out);
void func_ov06_02287C0C(S3 s, s32 d);

/* 0x02286BD8 */
void func_ov06_02286BD8(s32 a)
{
    Ov2EC4 *o = sub_02082320(func_ov06_02286EC4, 0x111);
    o->f48 = -1;
    o->f49 = 0xff;
    o->f7a = 0xf000;
    /* Allowed, only here; no version without volatile found: the ROM reads f7a back right after storing it (+0x2c, +0x30). The field itself is not
       volatile: 02286EC4 tests and copies it with ONE load (+0x18c). Only this read is written as volatile (lo) */
    o->f7c = (u32)*(volatile u16 *)&o->f7a >> 3;
    o->f80 = 0;
    func_ov06_02286D8C(o, a);
    g_02298a58 = sub_020824b8(o);
}

/* 0x02286C44 */
void func_ov06_02286C44(void)
{
    if (g_02298a58 == 0) {
        return;
    }
    {
        Ov2EC4 *p = sub_02082478(g_02298a58);
        p->f24 = 1;
    }
}

/* 0x02286C6C */
void func_ov06_02286C6C(Ov2EC4 *o)
{
    if (o->f20 < 0) {
        return;
    }
    sub_0207f158((u8 *)o + 0x2c, 0x93, 1, 0xB);
    sub_0202e268(2, 0x23);
    o->f44 = sub_0207a944(0xDF, 0xFF, 0xC, 0, 0);
    sub_0207d260(o->f44, 1);
    sub_0207d320(o->f44, 0);
    sub_0207c034(o->f44, sub_0202eafc(0xBBC) != 0, -1);
    if (o->f28 <= 0) {
        sub_0207c1b4(o->f44, 0x10);
    } else {
        sub_0207c284(o->f44, 0x10);
    }
}

/* 0x02286D28 */
void func_ov06_02286D28(Ov2EC4 *o)
{
    if (o->f20 < 0) {
        return;
    }
    sub_0207f990(o->f2c);
    sub_0204a8e0(1, 0, 0, 0x20, 0x18, 0);
    if (o->f44 < 0) {
        return;
    }
    sub_0207ac54(o->f44);
    o->f44 = -1;
}

/* 0x02286D8C */
void func_ov06_02286D8C(Ov2EC4 *o, s32 arg)
{
    s32 i;
    o->state = 0;
    sub_0202de40();
    sub_0202eb88(1);
    for (i = 0; i < 4; i++) {
        sub_0204b62c(i, 0, 0);
    }
    sub_0204e82c(0, 1);
    o->f20 = func_ov06_02287334(arg);
    o->f24 = 0;
    o->f10 = func_ov06_02286E70;
    sub_0204edbc(2, -1, 0xf);
    sub_0204edbc(1, -1, 0xe);
    o->f28 = 0;
    for (i = 0; i < 4; i++) {
        if (g_021357C8.farms[i].id != 0) {
            o->f28 = o->f28 + sub_020cd5f4(&g_021357C8.farms[i]);
        }
    }
}

/* 0x02286E70 */
void func_ov06_02286E70(void)
{
    s32 i;
    sub_0208245c();
    for (i = 0; i < 4; i++) {
        sub_0204b62c(i, 0, 0);
    }
    sub_0204f208(2);
    sub_0204f208(1);
    sub_0202de40();
    g_02298a58 = 0;
}

/* 0x02286EC4 */
void func_ov06_02286EC4(void)
{
    Cfg2EC4 cfg;
    Ov2EC4 *p;
    s32 r5;

    p = (Ov2EC4 *)sub_0208245c();
    switch (p->state) {
    case 0:
        p->f44 = -1;
        if (p->f20 >= 0) {
            func_ov06_0228C7E8(sub_020cd588(sub_020cd158(p->f20)), 0, 0);
        }
        func_ov06_02286C6C(p);
        p->f48 = (s8)sub_0204ece4(0x91, -1, 8);

        cfg.c1c = 0xc;
        cfg.c20 = 0;
        cfg.c24 = 0;
        cfg.c28 = p->f48;
        if (p->f20 < 0) {
            r5 = 0x20;
        } else {
            r5 = 0;
        }
        r5 = (s16)r5;
        cfg.c2c = r5;
        cfg.c30 = 0;
        cfg.c34 = 0x20;
        cfg.c38 = 0x18;
        cfg.c3c = 0;
        cfg.c3e = 0;
        cfg.c40 = 0x14;
        cfg.c42 = 0xffff;
        cfg.c44 = 0xffff;
        cfg.c48 = 0;
        p->f49 = sub_0204f510(&cfg);

        if (p->f20 >= 0) {
            sub_020518c0(p->f49, 0x15, 0x15, 9, 2, sub_020cd308(sub_020cd158(p->f20)), 0, 0, 3, 2, 4);
        }

        if (g_021357C8.unk250 > p->f7a) {
            g_021357C8.unk250 = p->f7a;
            sub_0207c034(p->f44, 1, -1);
        }
        func_ov06_02287464(p);
        func_ov06_02287574(p);
        reg_GX_DISPCNT = reg_GX_DISPCNT & ~0x1f00;
        sub_02049bc8(0);
        p->state = 5;
        return;

    case 5:
        if (p->f20 >= 0) {
            func_ov06_0228CE64((u8 *)sub_020cd158(p->f20) + 0x30, g_021357C8.items);
            func_ov06_0228CDA8((u8 *)sub_020cd158(p->f20) + 0x50, g_021357C8.digimon, 1);
        }
        sub_020cc960(1, 0, 4);
        sub_02049bc8(0x1f);
        p->state = 0xa;
        return;

    case 0xa:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (sub_020ccba0(0) == 1) {
            return;
        }
        func_ov06_0228CB04();
        sub_0203e548();
        p->state = 0x14;
        return;

    case 0x14:
        if (p->f24 == 1) {
            sub_020cca80(1, 0, 4);
            p->state = 0x2328;
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_0202eafc(0xbbd) != 0) {
            return;
        }
        if (sub_0202eafc(0xbbc) != 0) {
            return;
        }
        if (sub_0202eafc(0xc3d) != 0) {
            return;
        }
        if (p->f80 == 1) {
            if (p->f28 > 0 && p->f20 >= 0) {
                func_ov06_0228CDA8((u8 *)sub_020cd158(p->f20) + 0x50, g_021357C8.digimon, 1);
                func_ov06_0228CB04();
                func_ov06_02286C6C(p);
            }
            p->f80 = 0;
        }
        if (p->f28 <= 0) {
            return;
        }
        if (func_ov06_02287498(p) == 1) {
            sub_0207c034(p->f44, 1, -1);
            sub_0202ea00(0xbbc);
            return;
        }
        func_ov06_02287620(p);
        return;

    case 0x2328:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (p->f20 >= 0) {
            func_ov06_0228CEBC();
            func_ov06_0228CE1C();
            func_ov06_0228C860();
        }
        func_ov06_02286D28(p);
        if (p->f49 != 0xff) {
            sub_0204f99c(p->f49);
            p->f49 = 0xff;
        }
        if (p->f48 >= 0) {
            sub_0204f4a4(p->f48);
            p->f48 = -1;
        }
        p->state = 0x2332;
        /* fall through */

    case 0x2332:
        if (func_ov06_0228C88C() == 0) {
            return;
        }
        sub_020823e8(g_02298a58);
        p->state = 0x270f;
        return;

    default:
        return;
    }
}

/* 0x02287334 */
s32 func_ov06_02287334(s32 idx)
{
    s32 a[32];
    s32 cnt;
    s32 i;
    s32 j;
    u16 n;
    s32 v;
    SaveFarm *e;
    cnt = sub_020cd124();
    if (cnt == 0) {
        return -1;
    }
    if (cnt == 1) {
        return 0;
    }
    if (idx >= 0) {
        if (idx < cnt) {
            idx = -1;
        }
        return idx;
    }
    for (i = 0; i < 32; i++) {
        a[i] = 0;
    }
    n = 0;
    for (i = 0; i < cnt; i++) {
        e = sub_020cd158(i);
        j = 0;
        do {
            v = e->members[j];
            if (v == 0) {
                break;
            }
            j++;
            a[n] = v;
            n = n + 1;
        } while (j < 8);
    }
    if (n != 0) {
        e = sub_020cd7fc(a[sub_02082090(n)]);
        for (i = 0; i < cnt; i++) {
            void *w = sub_020cd158(i);
            if (w == e) {
                return i;
            }
        }
        return -1;
    }
    return sub_02082090((u16)cnt);
}

/* 0x02287464 */
void func_ov06_02287464(Ov2EC4 *o)
{
    sub_0200745c(sub_0204d85c(0x88), o->b, 0x10);
    sub_0200745c(sub_0204d85c(0x98), o->a, 0x10);
}

/* 0x02287498 */
s32 func_ov06_02287498(Ov2EC4 *o)
{
    u32 v, d, q;
    if (g_021357C8.unk250 > o->f7a) {
        return 1;
    }
    if (sub_0202eafc(0xc4a) == 0) {
        g_021357C8.unk250 = g_021357C8.unk250 + 1;
    } else {
        v = g_021357C8.unk250;
        g_021357C8.unk250 = v + 0xf00;
        d = o->f7c;
        q = (v + 0xf00) / d;
        if (q > v / d) {
            g_021357C8.unk250 = d * q;
        }
    }
    sub_0202ea98(0xc4a);
    d = o->f7c;
    v = g_021357C8.unk250;
    if (v % d == 0) {
        g_021357C8.unk250 = d * (v / d);
        sub_0202ea00(0xbb8);
    }
    return 0;
}

/* 0x02287574 */
void func_ov06_02287574(Ov2EC4 *o)
{
    s32 n = g_021357C8.unk250 / o->f7c;
    if (n >= 8) {
        n = 8;
    } else if (n <= 0) {
        n = 0;
    }
    sub_0200745c(o->a, o->c, 0x10);
    sub_0200745c(o->b, o->c, n << 1);
    sub_0204cba0(0x88, 8, o->c);
}

/* 0x022875DC */
s32 func_ov06_022875DC(s32 a, s32 v)
{
    s32 *p = sub_020cd158(a);
    s32 i;
    if (v == 0) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (v == p[12 + i]) {
            return i;
        }
    }
    return -1;
}

/* 0x02287620 */
void func_ov06_02287620(Ov2EC4 *o)
{
    S3 t;
    s8 r;
    s32 m;
    void *h;
    s32 e;
    void *p;
    if (sub_0202eafc(0xbb8) == 0) {
        return;
    }
    func_ov06_02287574(o);
    if (func_ov06_022878A8(o, &t) == 1) {
        func_ov06_02286D28(o);
        func_ov06_0228CB8C();
        func_ov06_0228CE1C();
        o->f80 = 1;
        sub_0202ea00(0xbbd);
        e = func_ov06_022875DC(o->f20, t.b);
        m = sub_020cec44(t.c);
        p = func_ov06_0228CFE8(e);
        r = m;
        if (sub_020cec20(*(u16 *)sub_020ce9f4(t.c)) == 5) {
            r = -1;
        }
        func_ov06_02287C0C(t, m);
        sub_02034470(o->f20, t.a, t.c, r);
        h = sub_020cd158(o->f20);
        func_ov06_02288574(h, t.c, m, sub_02032ae4(t.a), p);
    }
    sub_0202ea98(0xbb8);
}

/* 0x02287734 */
s32 func_ov06_02287734(s32 unused, u32 mask)
{
    s32 picks[8];
    SaveFarm *l = sub_020cd158(unused);
    s32 i;
    s32 n;
    s32 cnt;
    n = sub_020cd5f4(l);
    i = 0;
    cnt = 0;
    for (; i < n; i++) {
        DigimonData *m = sub_02032ae4(l->members[i]);
        if ((m->flags & 0x14) == 0 && (m->unk11C & mask) != 0 && (m->unk11C & 0x1000) == 0) {
            picks[cnt] = l->members[i];
            cnt++;
        }
    }
    if (cnt == 0) {
        return 0;
    }
    return picks[sub_02082090((u16)cnt)];
}

/* 0x022877DC */
void func_ov06_022877DC(s32 a, u32 bits)
{
    DigimonData *m = sub_02032ae4(a);
    m->unk11C |= bits;
}

/* 0x022877F8 */
s32 func_ov06_022877F8(s32 a)
{
    s32 picks[8];
    s32 i;
    s32 n;
    SaveFarm *l;
    s32 cnt;
    l = sub_020cd158(a);
    n = sub_020cd5dc(l);
    i = 0;
    cnt = 0;
    for (; i < n; i++) {
        if (l->members[i] == 0) {
            break;
        }
        if ((sub_02030c20(sub_02032ae4(l->members[i])) & 0x14) == 0) {
            picks[cnt] = l->members[i];
            cnt++;
        }
    }
    if (cnt <= 0) {
        return 0;
    }
    return picks[sub_02082090((u16)(cnt * 100)) / 100];
}

/* 0x022878A8 */
s32 func_ov06_022878A8(Ov2EC4 *o, S3 *out)
{
    s32 a;
    s32 q;
    s32 r;
    s32 k;
    s32 v;
    s32 w;
    T022878A8 *t;
    E022878A8 *e;
    s16 *p;
    a = func_ov06_02287734(o->f20, 8);
    if (a != 0) {
        out->a = a;
        out->b = 0;
        out->c = 0x55;
        func_ov06_022877DC(a, 0x1000);
        return 1;
    }
    a = func_ov06_02287734(o->f20, 4);
    if (a != 0) {
        out->a = a;
        out->b = 0;
        out->c = 0x54;
        func_ov06_022877DC(a, 0x1000);
        return 1;
    }
    a = func_ov06_022877F8(o->f20);
    if (a == 0) {
        return 0;
    }
    k = -1;
    r = sub_02082090((s16)g_02297ef4[3] * 100) / 100;
    if (r < g_02297ef4[0]) {
        q = sub_02082090((s16)((T3 *)g_02297f04)[g_021357C8.unk3A28].c * 100) / 100;
        if (q < ((T3 *)g_02297f04)[g_021357C8.unk3A28].a) {
            k = 0;
        } else if (q < ((T3 *)g_02297f04)[g_021357C8.unk3A28].b) {
            k = 1;
        } else {
            k = 2;
        }
    } else if (r < g_02297ef4[1]) {
        q = sub_02082090((s16)((T2 *)g_02297ef8)[g_021357C8.unk3A28].b * 100) / 100;
        if (q < ((T2 *)g_02297ef8)[g_021357C8.unk3A28].a) {
            k = 3;
        } else {
            k = 4;
        }
    } else if (r < g_02297ef4[2]) {
        k = 5;
    }
    if (k == 0) {
        out->a = a;
        out->b = 0;
        out->c = 0x50;
        return 1;
    }
    if (k == 1) {
        out->a = a;
        out->b = 0;
        out->c = 0x51;
        return 1;
    }
    if (k == 2) {
        out->a = a;
        out->b = 0;
        out->c = 0x52;
        return 1;
    }
    if (k == 3) {
        out->a = a;
        out->b = 0;
        out->c = 0x4e;
        return 1;
    }
    if (k == 4) {
        out->a = a;
        out->b = 0;
        out->c = 0x4f;
        return 1;
    }
    if (k == 5 && sub_0202eafc(o->f20 + 0xbc2) == 0 && sub_020ce564(o->f20) == 0) {
        out->a = a;
        out->b = 0;
        out->c = 0x53;
        sub_0202ea00(o->f20 + 0xbc2);
        return 1;
    }
    t = sub_020cd158(o->f20);
    w = sub_020cdad8(t);
    if (w == 0) {
        return 0;
    }
    v = t->a[sub_02082090((u16)(w * 100)) / 100];
    e = sub_020cdda0(g_021357C8.items, v);
    q = e->f4;
    p = sub_020cea24(q);
    if (sub_02082090(0x2710) / 100 < *p) {
        out->a = a;
        out->b = v;
        out->c = q;
        return 1;
    }
    return 0;
}

/* 0x02287C0C (src: func_ov06_02287C10; the function starts with the push {r0-r3} in front of that address) */
void func_ov06_02287C0C(S3 s, s32 d)
{
    s32 x;
    s32 y;
    s32 i;
    u16 *r8;
    DigimonData *m;

    r8 = sub_020ce9f4(s.c);
    if (r8 == 0) {
        return;
    }
    m = sub_02032ae4(s.a);
    if (m == 0) {
        return;
    }
    y = (s16)r8[5];
    x = 0;
    switch (d) {
    case 0:
        x = (s16)r8[1];
        break;
    case 1:
        x = (s16)r8[2];
        break;
    case 2:
        x = (s16)r8[3];
        break;
    case 3:
        x = (s16)r8[4];
        break;
    }
    switch (r8[0]) {
    case 0x101:
        sub_020ced7c(m, x, y, 0, 0);
        return;
    case 0x102:
        sub_020cee50(m, x, y, 0, 0);
        return;
    case 0x103:
        sub_020cef34(0, m, x, y, 0, 0);
        return;
    case 0x104:
        sub_020cef34(1, m, x, y, 0, 0);
        return;
    case 0x105:
        sub_020cef34(2, m, x, y, 0, 0);
        return;
    case 0x106:
        sub_020cef34(3, m, x, y, 0, 0);
        return;
    case 0x107:
        sub_020cef34(4, m, x, y, 0, 0);
        return;
    case 0x108:
        sub_020cef34(5, m, x, y, 0, 0);
        return;
    case 0x209:
        sub_020cf160(0, m, x, y, 0, 0);
        return;
    case 0x20a:
        sub_020cf160(1, m, x, y, 0, 0);
        return;
    case 0x20b:
        sub_020cf160(2, m, x, y, 0, 0);
        return;
    case 0x20c:
        sub_020cf160(3, m, x, y, 0, 0);
        return;
    case 0x20d:
        sub_020cf160(4, m, x, y, 0, 0);
        return;
    case 0x20e:
        sub_020cf160(5, m, x, y, 0, 0);
        return;
    case 0x20f:
        sub_020cf160(6, m, x, y, 0, 0);
        return;
    case 0x210:
        sub_020cf160(7, m, x, y, 0, 0);
        return;
    case 0x211:
        for (i = 0; i < 8; i++) {
            sub_020cf160(i, m, x, y, 0, 0);
        }
        return;
    case 0x312:
        sub_020cf284(0, m, x);
        return;
    case 0x313:
        sub_020cf284(1, m, x);
        return;
    case 0x314:
        sub_020cf284(2, m, x);
        return;
    case 0x315:
        sub_020cf284(3, m, x);
        return;
    case 0x316:
        sub_020cf284(4, m, x);
        return;
    case 0x317:
        sub_020cf284(5, m, x);
        return;
    case 0x318:
        sub_020cf284(6, m, x);
        return;
    case 0x319:
        sub_020cf284(7, m, x);
        return;
    case 0x31a:
        for (i = 0; i < 8; i++) {
            sub_020cf284(i, m, x);
        }
        return;
    case 0x41b:
    case 0x51d:
    case 0x51e:
        return;
    case 0x51c:
        if (x <= 0) {
            return;
        }
        sub_02033918(x);
        return;
    case 0x51f:
        if (d != 1) {
            return;
        }
        m->hpMax = m->hpMax * 90 / 100;
        if (m->hpMax >= 9999) {
            m->hpMax = 9999;
        } else if (m->hpMax <= 1) {
            m->hpMax = 1;
        }
        m->hp = m->hpMax;
        m->mpMax = m->mpMax * 90 / 100;
        if (m->mpMax >= 9999) {
            m->mpMax = 9999;
        } else if (m->mpMax <= 1) {
            m->mpMax = 1;
        }
        m->mp = m->mpMax;
        m->stat[0] = m->stat[0] * 90 / 100;
        if (m->stat[0] >= 999) {
            m->stat[0] = 999;
        } else if (m->stat[0] <= 1) {
            m->stat[0] = 1;
        }
        m->stat[1] = m->stat[1] * 90 / 100;
        if (m->stat[1] >= 999) {
            m->stat[1] = 999;
        } else if (m->stat[1] <= 1) {
            m->stat[1] = 1;
        }
        m->stat[2] = m->stat[2] * 90 / 100;
        if (m->stat[2] >= 999) {
            m->stat[2] = 999;
        } else if (m->stat[2] <= 1) {
            m->stat[2] = 1;
        }
        m->stat[3] = m->stat[3] * 90 / 100;
        if (m->stat[3] >= 999) {
            m->stat[3] = 999;
        } else if (m->stat[3] <= 1) {
            m->stat[3] = 1;
        }
        return;
    }
}

/* From src\ov06\func_<ADDR>.c: ov06_0228c7e8, 36 functions 0x0228C7E8-0x0228E748.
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
#include "shared/ov00.h"
#include "shared/ov06.h"
#include "shared/ov14.h"

/* the block of 0x4C bytes at 0x02298AEC that the task points at (+0x80) */
typedef struct { void *f0; s32 *f4; struct { s32 a; s32 b; } e[8]; s32 f48; } Block02298AEC;
typedef struct { s32 id; u8 pad[0x160]; } Elem0228C790;
/* the task object of the file */
typedef struct {
    void *f0; u8 pad4[0xc]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; u32 f24; s32 f28; s16 f2c; s16 f2e; u8 f30; u8 f31; u8 pad32[2];
    s16 f34; s16 f36; s16 f38; s16 f3a; s16 f3c; s16 f3e; s32 f40; s32 f44; Elem0228C790 *f48; s32 *f4c; s32 a50[8]; s32 f70; s32 f74;
    s32 f78; s32 f7c; Block02298AEC *f80; s32 f84; s32 f88; s32 a8c[16]; s32 fcc; s32 fd0; s32 fd4;
} Task0228D10C;
typedef struct { u8 pad0[2]; s16 x; u8 pad4[2]; s16 y; } Pos0228C9F0;
typedef struct { u8 pad0[0x78]; s16 f78; s16 f7a; } Obj0228CC50b;
typedef struct { u8 pad0[0x78]; s16 f78; s16 f7a; } Obj0228CCFCb;
typedef struct { u8 pad0[2]; s16 x; u8 pad4[2]; s16 y; } Pos0228CEE0;
typedef struct { u8 pad0[2]; s16 f2; u8 pad4[2]; s16 f6; } R0228CFE8;
typedef struct { s16 x; s16 y; } P0228CFE8;
typedef struct { u8 pad0[2]; s16 f2; u8 pad4[2]; s16 f6; } Pos0228D280;
typedef struct { u8 pad0[2]; s16 f2; u8 pad4[2]; s16 f6; } R0228D880;
typedef struct { u8 pad0[4]; u16 f4; } E0228E484;

Elem0228C790 *func_ov06_0228C790(Task0228D10C *o, s32 idx);
void func_ov06_0228D10C(Task0228D10C *o);
void func_ov06_0228D24C(void);
void func_ov06_0228D310(Task0228D10C *sb);
void func_ov06_0228D740(Task0228D10C *o);
void func_ov06_0228D880(Task0228D10C *p);
void func_ov06_0228D994(Task0228D10C *o);
void func_ov06_0228DB78(Task0228D10C *p);
void func_ov06_0228DBB0(Task0228D10C *p);
void func_ov06_0228DBF0(Task0228D10C *o);
void func_ov06_0228DCA0(Task0228D10C *o);
void func_ov06_0228DD6C(Task0228D10C *p);
void func_ov06_0228DDA0(Task0228D10C *o, s32 mode);
void func_ov06_0228E108(Task0228D10C *o);
void func_ov06_0228E3D4(Task0228D10C *o);
void func_ov06_0228E484(Task0228D10C *o);
void func_ov06_0228E680(Task0228D10C *o);

/* own data (.bss): the task's id and its block */
Block02298AEC g_02298aec;
s32 g_02298ae8;

/* 0x0228C790 (moved here from the file in front: it reads +0x48 and +0x4C of this file's task and only this file calls
   it) */
Elem0228C790 *func_ov06_0228C790(Task0228D10C *o, s32 idx)
{
    s32 i;
    s32 id;
    Elem0228C790 *p;
    Elem0228C790 *e;
    id = o->f4c[idx];
    if (id == 0) { return NULL; }
    e = o->f48;
    if (e == NULL) { return NULL; }
    p = e;
    for (i = 0; i < 0x28; i++) {
        if (id == p->id) { return &e[i]; }
        p++;
    }
    return NULL;
}

/* 0x0228C7E8 */
void func_ov06_0228C7E8(s32 a, s32 b, s32 c)
{
    Task0228D10C *o = sub_02082320(func_ov06_0228D280, 0x110);
    sub_02007528(&g_02298aec, 0, 0x4c);
    o->f80 = &g_02298aec;
    o->f1c = a;
    o->f20 = c;
    o->f24 = b;
    func_ov06_0228D10C(o);
    g_02298ae8 = sub_020824b8(o);
    o->f40 = -1;
    o->f44 = -1;
}

/* 0x0228C860 */
void func_ov06_0228C860(void)
{
    if (g_02298ae8 == 0) {
        return;
    }
    func_ov06_0228CAA0();
    sub_020823e8(g_02298ae8);
}

/* 0x0228C88C */
s32 func_ov06_0228C88C(void)
{
    return g_02298ae8 == 0;
}

/* 0x0228C8A8 */
s32 func_ov06_0228C8A8(s32 id, s32 x, s32 y)
{
    Task0228D10C *o;
    s32 dx;
    s32 dy;
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    if (sub_020cc8e4(o->f24 & 1) == 0) {
        return 0;
    }
    if (o->f30 == 2) {
        func_ov06_0228CB8C();
    }
    if (x < 0 && y < 0) {
        o->f34 = o->f3c + 0x80;
        o->f36 = o->f3e + 0x60;
    } else {
        o->f34 = x;
        o->f36 = y;
    }
    dx = (s16)(o->f34 - o->f3c);
    dy = (s16)(o->f36 - o->f3e);
    if (o->f40 == -1) {
        o->f40 = sub_020d0f38((o->f24 & 1) == 0, id < 0 ? 0xea : id, dx, dy, o->f20, 0);
        sub_020d10c4((o->f24 & 1) == 0, o->f40, 0);
    }
    o->f30 = 1;
    o->f38 = o->f34;
    o->f3a = o->f36;
    o->f31 = 1;
    return 1;
}

/* 0x0228C9F0 */
s32 func_ov06_0228C9F0(s32 mode, s16 *px, s16 *py)
{
    Task0228D10C *o;
    Pos0228C9F0 *p;
    if (g_02298ae8 == 0) {
        return -2;
    }
    o = sub_02082478(g_02298ae8);
    if (o->f30 != 1) {
        return -2;
    }
    p = sub_020d1054((o->f24 & 1) == 0, o->f40);
    if (px != 0) {
        *px = p->x;
        if (mode == 0) {
            *px += o->f3c;
        }
    }
    if (py != 0) {
        *py = p->y;
        if (mode == 0) {
            *py += o->f3e;
        }
    }
    return -1;
}

/* 0x0228CAA0 */
s32 func_ov06_0228CAA0(void)
{
    Task0228D10C *o;
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    if (o->f40 < 0) {
        return 0;
    }
    sub_020d0f7c((o->f24 & 1) == 0, o->f40);
    o->f40 = -1;
    o->f31 = 0;
    o->f30 = 0;
    return 1;
}

/* 0x0228CB04 */
s32 func_ov06_0228CB04(void)
{
    Task0228D10C *o;
    s32 i;
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    func_ov06_0228CAA0();
    o->fd0 = 0;
    for (i = 0; i < o->f70 && o->fd0 < 16; i++) {
        o->a8c[o->fd0++] = o->a50[i];
    }
    o->fcc = 0;
    o->f88 = 0xB4;
    o->f30 = 2;
    return 1;
}

/* 0x0228CB8C */
s32 func_ov06_0228CB8C(void)
{
    Task0228D10C *o;
    BOOL r = 1;
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    if (o->f30 != 2) {
        r = 0;
    }
    if (sub_020d1294((o->f24 & 1) == 0) != 0) {
        sub_020d12b0((o->f24 & 1) == 0);
    }
    sub_020d12cc((o->f24 & 1) == 0, &o->f3c, &o->f3e, 0, 0);
    o->f30 = 0;
    o->f31 = 0;
    return r;
}

/* 0x0228CC28 */
s32 func_ov06_0228CC28(void)
{
    if (g_02298ae8 == 0) {
        return 0;
    }
    {
        Task0228D10C *o = sub_02082478(g_02298ae8);
        return o->f74;
    }
}

/* 0x0228CC50 */
s32 func_ov06_0228CC50(s32 n)
{
    Task0228D10C *o;
    Obj0228CC50b *p;
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    if (o->f40 >= 0) {
        sub_020d0fe8((o->f24 & 1) == 0, o->f40, 0x10);
    }
    if (o->f84 >= 0) {
        sub_020d0fe8((o->f24 & 1) == 0, o->f84, 0x10);
    }
    o->fd4 = o->a50[n];
    p = sub_020d1180((o->f24 & 1) == 0, o->fd4);
    p->f78 = 0;
    p->f7a = 0x10;
    return o->fd4;
}

/* 0x0228CCFC */
void func_ov06_0228CCFC(void)
{
    Task0228D10C *o;
    Obj0228CCFCb *p;
    if (g_02298ae8 == 0) {
        return;
    }
    o = sub_02082478(g_02298ae8);
    if (o->fd4 == -1) {
        return;
    }
    if (o->f40 >= 0) {
        sub_020d1030((o->f24 & 1) == 0, o->f40, 0x10);
    }
    if (o->f84 >= 0) {
        sub_020d1030((o->f24 & 1) == 0, o->f84, 0x10);
    }
    if ((o->f24 & 1) != 0) {
        p = sub_02062370(o->fd4);
    } else {
        p = sub_02062338(o->fd4);
    }
    p->f78 = 0;
    p->f7a = 0;
    o->fd4 = -1;
}

/* 0x0228CDA8 */
void func_ov06_0228CDA8(void *a, void *b, s32 c)
{
    Task0228D10C *o;
    u8 m;
    if (g_02298ae8 == 0) {
        return;
    }
    o = sub_02082478(g_02298ae8);
    m = o->f30;
    if (m == 2) {
        func_ov06_0228CB8C();
    }
    if (o->f48 != 0) {
        func_ov06_0228E3D4(o);
    }
    o->f48 = b;
    o->f4c = a;
    func_ov06_0228DDA0(o, c);
    if (m != 2) {
        return;
    }
    func_ov06_0228CB04();
}

/* 0x0228CE1C */
void func_ov06_0228CE1C(void)
{
    Task0228D10C *o;
    u8 m;
    if (g_02298ae8 == 0) {
        return;
    }
    o = sub_02082478(g_02298ae8);
    m = o->f30;
    if (m == 2) {
        func_ov06_0228CB8C();
    }
    func_ov06_0228E3D4(o);
    if (m != 2) {
        return;
    }
    func_ov06_0228CB04();
}

/* 0x0228CE64 */
void func_ov06_0228CE64(void *a, void *b)
{
    Task0228D10C *o;
    if (g_02298ae8 == 0) {
        return;
    }
    o = sub_02082478(g_02298ae8);
    if (o->f80->f0 != 0) {
        func_ov06_0228E680(o);
    }
    o->f80->f0 = b;
    o->f80->f4 = a;
    func_ov06_0228E484(o);
}

/* 0x0228CEBC */
void func_ov06_0228CEBC(void)
{
    if (g_02298ae8 != 0) {
        func_ov06_0228E680(sub_02082478(g_02298ae8));
    }
}

/* 0x0228CEE0 */
s32 func_ov06_0228CEE0(s16 *out)
{
    Task0228D10C *o;
    Pos0228CEE0 *p;
    if (out == NULL) {
        return 0;
    }
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    if (o->f30 != 1) {
        return 0;
    }
    p = sub_020d1054((o->f24 & 1) == 0, o->f40);
    out[0] = p->x;
    out[1] = p->y;
    return 1;
}

/* 0x0228CF50 */
s32 func_ov06_0228CF50(s32 i)
{
    Task0228D10C *o;
    if (g_02298ae8 == 0) {
        return -1;
    }
    o = sub_02082478(g_02298ae8);
    if (i < 0 || i > o->f70) {
        return -1;
    }
    return o->a50[i];
}

/* 0x0228CF9C */
s32 func_ov06_0228CF9C(s32 i)
{
    Task0228D10C *o;
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    if (i < 0 || i > o->f70) {
        return 0;
    }
    return o->f4c[i];
}

/* 0x0228CFE8 */
void *func_ov06_0228CFE8(s32 n)
{
    R0228CFE8 *r;
    P0228CFE8 pt;
    s32 x;
    s32 y;
    void *ret;
    Task0228D10C *o;
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    if (n < 0 || n >= o->f80->f48) {
        sub_020cd09c(o->f1c, &pt);
        x = pt.x;
        y = pt.y;
        ret = 0;
    } else {
        r = sub_020d1180((o->f24 & 1) == 0, o->f80->e[n].a);
        x = r->f2;
        y = r->f6;
        ret = &o->f80->e[n];
    }
    o->f34 = x;
    o->f36 = y;
    o->f38 = o->f34;
    o->f3a = o->f36;
    o->f3c = o->f34 - 0x80;
    o->f3e = o->f36 - 0x60;
    if (o->f3c > o->f2c) {
        o->f3c = o->f2c;
    } else if (o->f3c < 0) {
        o->f3c = 0;
    }
    if (o->f3e > o->f2e) {
        o->f3e = o->f2e;
    } else if (o->f3e < 0) {
        o->f3e = 0;
    }
    sub_020d131c((o->f24 & 1) == 0, o->f3c, o->f3e, -1);
    return ret;
}

/* 0x0228D10C */
void func_ov06_0228D10C(Task0228D10C *o)
{
    s32 i;
    o->f28 = sub_020ccfd4(o->f1c);
    o->f30 = 0;
    o->f31 = 0;
    o->f34 = 0x80;
    o->f36 = 0x60;
    o->f38 = o->f34;
    o->f3a = o->f36;
    o->f3c = o->f34 - 0x80;
    o->f3e = o->f36 - 0x60;
    func_ov06_0228D994(o);
    o->f48 = 0;
    o->f4c = 0;
    for (i = 0; i < 8; i++) {
        o->a50[i] = -1;
    }
    o->f70 = 0;
    o->f74 = -1;
    func_ov06_0228DBF0(o);
    o->f80->f0 = 0;
    o->f80->f4 = 0;
    for (i = 0; i < 8; i++) {
        o->f80->e[i].a = -1;
        o->f80->e[i].b = -1;
    }
    o->f80->f48 = 0;
    if (o->f3c > o->f2c) {
        o->f3c = o->f2c;
    } else if (o->f3c < 0) {
        o->f3c = 0;
    }
    if (o->f3e > o->f2e) {
        o->f3e = o->f2e;
    } else if (o->f3e < 0) {
        o->f3e = 0;
    }
    o->f10 = func_ov06_0228D24C;
    o->f0 = func_ov06_0228D280;
    o->fd4 = -1;
}

/* 0x0228D24C */
void func_ov06_0228D24C(void)
{
    void *p = sub_0208245c();
    func_ov06_0228DD6C(p);
    func_ov06_0228E3D4(p);
    func_ov06_0228DBB0(p);
    g_02298ae8 = 0;
}

/* 0x0228D280 */
void func_ov06_0228D280(void)
{
    Task0228D10C *o = sub_0208245c();
    if (o->fd4 == -1) {
        if (o->f31 == 0) {
            func_ov06_0228D310(o);
        } else {
            func_ov06_0228D740(o);
        }
        if (o->f40 >= 0) {
            Pos0228D280 *p = sub_020d1054((o->f24 & 1) == 0, o->f40);
            p->f2 = o->f34 - o->f3c;
            p->f6 = o->f36 - o->f3e;
        }
    }
    func_ov06_0228DB78(o);
    func_ov06_0228E108(o);
    func_ov06_0228DCA0(o);
}

/* 0x0228D310 */
void func_ov06_0228D310(Task0228D10C *sb)
{
    s32 r4, r5, r6, r7, r8;
    Rect16 o;

    r7 = (s16)(sb->f34 - sb->f3c);
    r8 = (s16)(sb->f36 - sb->f3e);
    r4 = 0;
    r5 = 0;
    if (sb->f30 != 1) {
        goto u_;
    }
    if (sub_0208113c() == 0) {
        goto a_;
    }
    r7 = (s16)sub_0208118c();
    {
        s32 q = sub_0208119c();
        r4 = 1;
        r5 = 1;
        r8 = (s16)q;
    }
    goto t_;

a_:
    if ((sub_02080aac() & 0xf0) == 0) {
        goto f_;
    }
    if ((sub_02080aac() & 0x40) == 0) {
        goto c_;
    }
    r8 = (s16)(r8 - 4);
    if (r8 < 0x30) {
        r5 = 1;
    }
    goto d_;

c_:
    if ((sub_02080aac() & 0x80) == 0) {
        goto d_;
    }
    r8 = (s16)(r8 + 4);
    if (r8 > 0x90) {
        r5 = 1;
    }

d_:
    if ((sub_02080aac() & 0x20) == 0) {
        goto e_;
    }
    r7 = (s16)(r7 - 4);
    if (r7 < 0x40) {
        r4 = 1;
    }
    goto t_;

e_:
    if ((sub_02080aac() & 0x10) == 0) {
        goto t_;
    }
    r7 = (s16)(r7 + 4);
    if (r7 > 0xc0) {
        r4 = 1;
    }
    goto t_;

f_:
    if ((sub_02080abc() & 0x300) == 0) {
        goto t_;
    }
    if (sb->f70 <= 0) {
        goto t_;
    }
    r6 = r4;
    if ((sub_02080abc() & 0x200) != 0) {
        r6 = -1;
        goto g_;
    }
    if ((sub_02080abc() & 0x100) != 0) {
        r6 = 1;
    }

g_:
    if (r6 == 0) {
        goto t_;
    }
    if (sb->f74 == -1) {
        sb->f74 = 0;
        goto l4c4_;
    }
    if ((sub_02030c20(func_ov06_0228C790(sb, sb->f74)) & 0x10) == 0) {
        sub_020d1234(!(sb->f24 & 1), sb->a50[sb->f74]);
    }
    sb->f74 = (sb->f74 + sb->f70 + r6) % sb->f70;

l4c4_:
    o = sub_020d1348(!(sb->f24 & 1), sb->a50[sb->f74]);
    sb->f38 = (s16)(sb->f3c + (o.x + o.w / 2));
    sb->f3a = (s16)(sb->f3e + (o.y + o.h / 2));
    sb->f31 = 1;
    return;

t_:
    if (r7 > 0xf8) {
        r7 = 0xf8;
        goto u2_;
    }
    if (r7 < 4) {
        r7 = 4;
    }

u2_:
    if (r8 > 0xbc) {
        r8 = 0xbc;
        goto u_;
    }
    if (r8 < 8) {
        r8 = 8;
    }

u_:
    if (r4 == 0) {
        goto z_;
    }
    if (r7 >= 0x20) {
        goto x_;
    }
    sb->f3c = (s16)(sb->f3c - 4);
    goto y_;

x_:
    if (r7 >= 0x40) {
        goto y_;
    }
    sb->f3c = (s16)(sb->f3c - 2);
    if (sb->f3c > 0) {
        r7 = (s16)(r7 + 2);
    }

y_:
    if (r7 > 0xe0) {
        sb->f3c = (s16)(sb->f3c + 4);
        goto z_;
    }
    if (r7 > 0xc0) {
        sb->f3c = (s16)(sb->f3c + 2);
        if (sb->f3c < sb->f2c) {
            r7 = (s16)(r7 - 2);
        }
    }

z_:
    if (r5 == 0) {
        goto v_;
    }
    if (r8 >= 0x18) {
        goto aa_;
    }
    sb->f3e = (s16)(sb->f3e - 4);
    goto w_;

aa_:
    if (r8 >= 0x30) {
        goto w_;
    }
    sb->f3e = (s16)(sb->f3e - 2);
    if (sb->f3e > 0) {
        r8 = (s16)(r8 + 2);
    }

w_:
    if (r8 > 0xa8) {
        sb->f3e = (s16)(sb->f3e + 4);
        goto v_;
    }
    if (r8 > 0x90) {
        sb->f3e = (s16)(sb->f3e + 2);
        if (sb->f3e < sb->f2e) {
            r8 = (s16)(r8 - 2);
        }
    }

v_:
    if (sb->f3c > sb->f2c) {
        sb->f3c = sb->f2c;
    } else if (sb->f3c < 0) {
        sb->f3c = 0;
    }
    if (sb->f3e > sb->f2e) {
        sb->f3e = sb->f2e;
    } else if (sb->f3e < 0) {
        sb->f3e = 0;
    }
    sb->f38 = (s16)(r7 + sb->f3c);
    sb->f3a = (s16)(r8 + sb->f3e);
    sb->f34 = sub_020cc924(sb->f34, sb->f38);
    sb->f36 = sub_020cc924(sb->f36, sb->f3a);
    if (sb->f30 != 2) {
        return;
    }
    if (sub_020d1294(!(sb->f24 & 1)) != 1) {
        return;
    }
    if (sb->f88 > 0) {
        sb->f88 = sb->f88 - 1;
        return;
    }
    func_ov06_0228D880(sb);
}

/* 0x0228D740 */
void func_ov06_0228D740(Task0228D10C *o)
{
    s32 moved = 0;
    s32 x = (s16)(o->f38 - 0x80);
    s32 y;
    s32 dx;
    s32 dy;
    if (x < 0) {
        x = 0;
    }
    if (x > o->f2c) {
        x = o->f2c;
    }
    y = (s16)(o->f3a - 0x60);
    if (y < 0) {
        y = 0;
    }
    if (y > o->f2e) {
        y = o->f2e;
    }
    dx = (s16)(x - o->f3c);
    dy = (s16)(y - o->f3e);
    if (o->f3c < x && dx > 0x20) {
        o->f3c = o->f3c + 8;
        moved = 1;
    } else if (o->f3c > x && dx < -0x20) {
        moved = 1;
        o->f3c -= 8;
    }
    if (o->f3e < y && dy > 0x18) {
        o->f3e = o->f3e + 8;
        moved = 1;
    } else if (o->f3e > y && dy < -0x18) {
        moved = 1;
        o->f3e -= 8;
    }
    o->f34 = sub_020cc924(o->f34, o->f38);
    o->f36 = sub_020cc924(o->f36, o->f3a);
    if (moved == 0 && o->f34 == o->f38 && o->f36 == o->f3a) {
        o->f31 = 0;
    }
}

/* 0x0228D880 */
void func_ov06_0228D880(Task0228D10C *p)
{
    s32 x;
    s32 y;
    R0228D880 *r;
    s32 h;
    if (p->fd0 == 0) {
        x = sub_02082090((u16)p->f2c);
        y = sub_02082090((u16)p->f2e);
    } else if (p->fd0 == 1) {
        if (p->fcc == 0) {
            r = sub_020d1180((p->f24 & 1) == 0, p->a8c[p->fcc]);
            x = r->f2 - 0x80;
            y = r->f6 - 0x60;
            p->fcc = 1;
        } else {
            x = sub_02082090((u16)p->f2c);
            y = sub_02082090((u16)p->f2e);
            p->fcc = 0;
        }
    } else {
        h = p->a8c[p->fcc];
        p->fcc = (p->fcc + 1) % p->fd0;
        r = sub_020d1180((p->f24 & 1) == 0, h);
        x = r->f2 - 0x80;
        y = r->f6 - 0x60;
    }
    p->f3c = x;
    p->f3e = y;
    p->f88 = sub_02082090(0xb4) + 0x78;
    sub_020d131c((p->f24 & 1) == 0, p->f3c, p->f3e, 1);
}

/* 0x0228D994 */
void func_ov06_0228D994(Task0228D10C *o)
{
    u16 x;
    u16 y;
    if (o->f24 & 1) {
        sub_0202de5c();
        sub_0202eb88(2);
        sub_0204b64c(0, 0, 0);
        sub_0204b64c(1, 0, 0);
        sub_0204b64c(2, 0, 0);
        sub_0204b64c(3, 0, 0);
        func_ov00_022007AC();
        sub_020603f0();
        func_ov00_022009DC(o->f28, 0, 0);
        func_ov00_022034D0();
        func_ov00_022039EC(o->f3c, o->f3e, -1);
        sub_0207edac(0, 0, &x, &y);
    } else {
        sub_0202de40();
        sub_0202eb88(1);
        sub_0204b62c(0, 0, 0);
        sub_0204b62c(1, 0, 0);
        sub_0204b62c(2, 0, 0);
        sub_0204b62c(3, 0, 0);
        func_ov00_02200754();
        sub_020603a0();
        func_ov00_02200808(o->f28, 0, 0);
        func_ov00_022033B0();
        func_ov00_02203818(o->f3c, o->f3e, -1);
        sub_0207ed64(0, 0, &x, &y);
    }
    o->f2c = x * 8 - 0x100;
    o->f2e = y * 8 - 0xc0;
    o->f3c = sub_02082090((u16)o->f2c);
    o->f3e = sub_02082090((u16)o->f2e);
    if (o->f3c > o->f2c) {
        o->f3c = o->f2c;
    } else if (o->f3c < 0) {
        o->f3c = 0;
    }
    if (o->f3e > o->f2e) {
        o->f3e = o->f2e;
    } else if (o->f3e < 0) {
        o->f3e = 0;
    }
    sub_020d131c((o->f24 & 1) == 0, o->f3c, o->f3e, -1);
}

/* 0x0228DB78 */
void func_ov06_0228DB78(Task0228D10C *p)
{
    if (p->f30 == 2) {
        return;
    }
    sub_020d131c((p->f24 & 1) == 0, p->f3c, p->f3e, -1);
}

/* 0x0228DBB0 */
void func_ov06_0228DBB0(Task0228D10C *p)
{
    if (p->f24 & 1) {
        func_ov00_02203628();
        sub_0207ac30();
        sub_02061c88();
        sub_02060524();
        func_02200C94();
    } else {
        func_ov00_022035F0();
        sub_0207ac0c();
        sub_02061c68();
        sub_020604e8();
        func_ov00_02200C64();
    }
}

/* 0x0228DBF0 */
void func_ov06_0228DBF0(Task0228D10C *o)
{
    o->f84 = sub_020d0f38((o->f24 & 1) == 0, 0xEB, 9999, 9999, o->f20 + 1, 0);
    sub_020d10c4((o->f24 & 1) == 0, o->f84, 0x3F);
    sub_020d10a0((o->f24 & 1) == 0, o->f84, 3);
    sub_020d0f9c((o->f24 & 1) == 0, o->f84, 0, -1);
}

/* 0x0228DCA0 */
void func_ov06_0228DCA0(Task0228D10C *o)
{
    Rect16 r;
    s32 x = 9999;
    s32 y = 9999;
    if (o->f84 < 0) {
        return;
    }
    if (o->f70 > 0 && o->f30 == 1 && o->f74 >= 0) {
        r = sub_020d1348((o->f24 & 1) == 0, o->a50[o->f74]);
        x = r.x + r.w / 2;
        y = r.y + r.h;
    }
    if (o->f24 & 1) {
        sub_0207c3c8(o->f84, (u16)x, (u16)y);
    } else {
        sub_0207c37c(o->f84, (u16)x, (u16)y);
    }
}

/* 0x0228DD6C */
void func_ov06_0228DD6C(Task0228D10C *p)
{
    if (p->f84 < 0) {
        return;
    }
    sub_020d0f7c((p->f24 & 1) == 0, p->f84);
    p->f84 = -1;
}

/* 0x0228DDA0 */
void func_ov06_0228DDA0(Task0228D10C *o, s32 mode)
{
    u32 t[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    s16 xy[2];
    u16 i;
    s32 n;
    s32 a;
    s32 b;
    u32 tmp;
    u16 k;
    i = 0;
    do {
        o->a50[i] = -1;
        i = i + 1;
    } while (i < 8);
    n = sub_020ccfec(o->f1c);
    o->f70 = 0;
    for (i = 0; i < n && o->f4c[i] != 0; i = i + 1) {
        o->f70++;
    }
    i = 0;
    if (o->f70 > 0) {
        do {
            t[i] = i;
            i = i + 1;
        } while (i < o->f70);
    }
    if (mode == 1) {
        k = 0;
        do {
            a = sub_02082090((u16)(o->f70 * 10)) / 10;
            b = sub_02082090((u16)(o->f70 * 10)) / 10;
            k = k + 1;
            tmp = t[a];
            t[a] = t[b];
            t[b] = tmp;
        } while (k < 16);
    }
    i = 0;
    if (o->f70 > 0) {
        do {
            s32 v = sub_020d2d58(o->f48, o->f4c[i]);
            sub_020cd004(o->f1c, t[i], xy);
            o->a50[i] = sub_020d1108((o->f24 & 1) == 0, v, xy[0], xy[1], i + 2);
            sub_020d115c((o->f24 & 1) == 0, o->a50[i], 0x100);
            if ((sub_02030c20(func_ov06_0228C790(o, i)) & 0x10) == 0) {
                sub_020d11e8((o->f24 & 1) == 0, o->a50[i], 0x40, 0x30);
            }
            i = i + 1;
        } while (i < o->f70);
    }
    o->f74 = -1;
    o->f78 = sub_020d0f38((o->f24 & 1) == 0, 0xEC, 999, 999, 2, 0);
    sub_020d0f9c((o->f24 & 1) == 0, o->f78, 0, -1);
    sub_020d10a0((o->f24 & 1) == 0, o->f78, 2);
    sub_020d10c4((o->f24 & 1) == 0, o->f78, 3);
    o->f7c = sub_020d0f38((o->f24 & 1) == 0, 0xEC, 999, 999, 2, 0);
    sub_020d0f9c((o->f24 & 1) == 0, o->f7c, 1, -1);
    sub_020d10a0((o->f24 & 1) == 0, o->f7c, 2);
    sub_020d10c4((o->f24 & 1) == 0, o->f7c, 3);
}

/* 0x0228E108 */
void func_ov06_0228E108(Task0228D10C *o)
{
    Rect16 rc;
    s32 sel;
    s32 i;
    s32 b;
    s32 a;
    s32 dx;
    s32 dy;
    a = b = 0;
    dx = o->f34 - o->f3c;
    dy = o->f36 - o->f3e;
    if (o->f48 == 0) {
        return;
    }
    sel = -1;
    for (i = 0; i < o->f70; i++) {
        rc = sub_020d1348((o->f24 & 1) == 0, o->a50[i]);
        if (dx >= rc.x && dy >= rc.y && dx < rc.x + rc.w && dy < rc.y + rc.h) {
            sel = i;
            break;
        }
    }
    for (i = 0; i < o->f70; i++) {
        if (sub_02030c20(func_ov06_0228C790(o, i)) & 2) {
            rc = sub_020d1348((o->f24 & 1) == 0, o->a50[i]);
            sub_020d1074((o->f24 & 1) == 0, o->f78, rc.x + rc.w, rc.y);
            a = 1;
        }
        if (sub_02030c20(func_ov06_0228C790(o, i)) & 8) {
            rc = sub_020d1348((o->f24 & 1) == 0, o->a50[i]);
            sub_020d1074((o->f24 & 1) == 0, o->f7c, rc.x + rc.w, rc.y);
            b = 1;
        }
    }
    if (a == 0) {
        sub_020d1074((o->f24 & 1) == 0, o->f78, 999, 999);
    }
    if (b == 0) {
        sub_020d1074((o->f24 & 1) == 0, o->f7c, 999, 999);
    }
    if (o->f74 == sel) {
        return;
    }
    if (o->f74 != -1 && (sub_02030c20(func_ov06_0228C790(o, o->f74)) & 0x10) == 0) {
        sub_020d1234((o->f24 & 1) == 0, o->a50[o->f74]);
    }
    o->f74 = sel;
    if (o->f74 == -1) {
        return;
    }
    if ((sub_02030c20(func_ov06_0228C790(o, o->f74)) & 0x10) != 0) {
        return;
    }
    sub_020d1214((o->f24 & 1) == 0, o->a50[o->f74]);
}

/* 0x0228E3D4 */
void func_ov06_0228E3D4(Task0228D10C *o)
{
    s32 i;
    if (o->f48 == 0) {
        return;
    }
    for (i = 0; i < o->f70; i++) {
        sub_020d113c((o->f24 & 1) == 0, o->a50[i]);
        o->a50[i] = -1;
    }
    o->f48 = 0;
    o->f4c = 0;
    sub_020d0f7c((o->f24 & 1) == 0, o->f78);
    o->f78 = -1;
    sub_020d0f7c((o->f24 & 1) == 0, o->f7c);
    o->f7c = -1;
}

/* 0x0228E484 */
void func_ov06_0228E484(Task0228D10C *o)
{
    s32 i;
    s32 n;
    s16 xy[2];
    s16 *p;
    Block02298AEC *q;
    i = 0;
    do {
        o->f80->e[i].a = -1;
        o->f80->e[i].b = -1;
        i++;
    } while (i < 8);
    n = sub_020cd044(o->f1c);
    o->f80->f48 = 0;
    for (i = 0; i < n && o->f80->f4[i] != 0; i++) {
        o->f80->f48++;
    }
    q = o->f80;
    i = 0;
    if (q->f48 <= 0) {
        return;
    }
    do {
        s16 v;
        E0228E484 *rec = sub_020cdda0(q->f0, q->f4[i]);
        p = sub_020cea84(rec->f4);
        v = p[0];
        if (v != -1) {
            sub_020cd05c(o->f1c, i, xy);
            o->f80->e[i].a = sub_020d1108((o->f24 & 1) == 0, v, xy[0], xy[1], i + 10);
            sub_020d115c((o->f24 & 1) == 0, o->f80->e[i].a, 0x50);
            sub_020d11a0((o->f24 & 1) == 0, o->f80->e[i].a, 0x40);
        }
        v = p[1];
        if (v != -1) {
            sub_020cd05c(o->f1c, i, xy);
            o->f80->e[i].b = sub_020d1108((o->f24 & 1) == 0, v, xy[0], xy[1], i + 10);
            sub_020d11a0((o->f24 & 1) == 0, o->f80->e[i].b, 0x40);
        }
        i++;
        q = o->f80;
    } while (i < q->f48);
}

/* 0x0228E680 */
void func_ov06_0228E680(Task0228D10C *o)
{
    Block02298AEC *s = o->f80;
    if (s->f0 != 0) {
        s32 i = 0;
        for (; i < s->f48; i++) {
            if (s->e[i].a != -1) {
                sub_020d113c((o->f24 & 1) == 0, s->e[i].a);
                o->f80->e[i].a = -1;
            }
            if (o->f80->e[i].b != -1) {
                sub_020d113c((o->f24 & 1) == 0, o->f80->e[i].b);
                o->f80->e[i].b = -1;
            }
            s = o->f80;
        }
        s->f0 = 0;
        o->f80->f4 = 0;
    }
}

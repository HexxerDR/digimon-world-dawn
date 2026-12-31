/* Overlay 6, file 022950B4, made from src\ov06\func_<ADDR>.c: 10 functions 0x022950B4-0x02295660.
 * .rodata 0x02297EC4 (0xc), .bss 0x02298B5C (4). */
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

/* The task object of 022955C8 */
typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s8 f20; u8 f21; u8 pad22[2]; s32 f24; s32 f28; } Obj022950D8;
typedef struct { u16 w[6]; } T02295174;
typedef struct { u16 w0; u8 pad2[4]; s16 h6; u8 pad8[2]; s16 ha; } B02295174;
typedef struct { u8 pad0[4]; s8 b4; s8 b5; } C02295174;
typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg02295430;

/* Own data: .rodata 0x02297EC4, .bss 0x02298B5C */
const T02295174 g_02297ec4 = { { 290, 287, 288, 289, 290, 0 } };
/* The task id */
s32 g_02298b5c;

/* Own functions (the others stand in ov06.h) */
Obj022950D8 *func_ov06_022950B4(void);
void func_ov06_02295174(s32 x);
void func_ov06_02295430(Obj022950D8 *o);
void func_ov06_022955D4(Obj022950D8 *o, s32 id);
void func_ov06_02295638(Obj022950D8 *p);

/* 0x022950B4 */
Obj022950D8 *func_ov06_022950B4(void)
{
    if (g_02298b5c == 0) {
        return 0;
    }
    return sub_02082478(g_02298b5c);
}

/* 0x022950D8 */
void func_ov06_022950D8(void)
{
    Obj022950D8 *o = sub_02082320(func_ov06_022955C8, 0x110);
    o->f10 = func_ov06_022954FC;
    o->f1c = 0;
    o->f20 = -1;
    o->f21 = 0xff;
    o->f24 = -1;
    o->f28 = -1;
    func_ov06_02295430(o);
    g_02298b5c = sub_020824b8(o);
}

/* 0x02295138 */
void func_ov06_02295138(void)
{
    if (g_02298b5c != 0) {
        sub_020823e8(g_02298b5c);
    }
}

/* 0x02295158 */
s32 func_ov06_02295158(void)
{
    return g_02298b5c == 0;
}

/* 0x02295174 */
void func_ov06_02295174(s32 x)
{
    Obj022950D8 *o;
    T02295174 t;
    s32 k;
    B02295174 *b;
    s32 v;
    o = func_ov06_022950B4();
    sub_0204fe74(o->f21, -1, -1, -1, -1, 0xffff);
    sub_0204ff40(o->f21);
    if (x < 0 || x >= 0x30) {
        func_ov06_022955D4(o, -1);
        return;
    }
    func_ov06_022955D4(o, sub_020ceb60(x));
    sub_02051724(o->f21, 8, 2, 9, 2, sub_0203dee4(sub_020ceb30(x)), 0, 2, 0x80);
    t = g_02297ec4;
    b = sub_020ceb90(x);
    k = sub_020cec20(b->w0);
    sub_0203db84(0, sub_0203deb4((b->w0 & 0xff) + 0x123));
    v = b->h6;
    if (v > 9999) {
        sub_0203dbac(1, v, 9);
    } else if (v > 999) {
        sub_0203dbac(1, v, 4);
    } else if (v > 99) {
        sub_0203dbac(1, v, 3);
    } else if (v > 9) {
        sub_0203dbac(1, v, 2);
    } else {
        sub_0203dbac(1, v, 1);
    }
    v = b->ha;
    if (v > 9999) {
        sub_0203dbac(2, v, 9);
    } else if (v > 999) {
        sub_0203dbac(2, v, 4);
    } else if (v > 99) {
        sub_0203dbac(2, v, 3);
    } else if (v > 9) {
        sub_0203dbac(2, v, 2);
    } else {
        sub_0203dbac(2, v, 1);
    }
    sub_02051724(o->f21, 8, 6, 0x16, 6, sub_0203deb4(t.w[k]), 0x12, 2, 0x80);
    {
        C02295174 *c = sub_020cebc0(x);
        sub_0203dbac(0, c->b4 + c->b5, 3);
    }
    sub_02051724(o->f21, 0x13, 0xc, 4, 2, sub_0203deb4(0xf6), 0x96, 2, 0x8a);
}

/* 0x02295430 */
void func_ov06_02295430(Obj022950D8 *o)
{
    Cfg02295430 c;
    o->f1c = 0;
    o->f20 = sub_0204e8d4(0x97, -1, 1);
    c.c = 4;
    c.a = 0;
    c.b = 0;
    c.d = o->f20;
    c.e = 0;
    c.f = 0x30;
    c.g = 0x20;
    c.h = 0x10;
    c.i = 0;
    c.j = 0;
    c.k = 0x9e;
    c.l = 0xffff;
    c.m = 0xffff;
    c.n = 0;
    o->f21 = sub_0204f510(&c);
    o->f24 = sub_0207a944(0x25b, 0x48, 0, 3, 0);
    sub_0207d260(o->f24, 1);
    sub_0207d320(o->f24, 1);
}

/* 0x022954FC */
void func_ov06_022954FC(void)
{
    u8 a[2];
    Obj022950D8 *o = sub_0208245c();
    if (o->f24 >= 0) {
        sub_0207ac54(o->f24);
        o->f24 = -1;
    }
    if (o->f28 >= 0) {
        sub_0207ac54(o->f28);
        o->f28 = -1;
    }
    if (o->f21 != 0xff) {
        sub_0204f99c(o->f21);
        o->f21 = 0xff;
    }
    if (o->f20 >= 0) {
        sub_0204f384(o->f20);
        o->f20 = -1;
    }
    sub_0204e864(&a[1], &a[0]);
    sub_0204a984(a[1], 0, 0, 0x20, 0x18, 0);
    sub_0204a984(a[0], 0, 0, 0x20, 0x18, 0);
    g_02298b5c = 0;
}

/* 0x022955C8 */
void func_ov06_022955C8(void)
{
    func_ov06_022950B4();
}

/* 0x022955D4 */
void func_ov06_022955D4(Obj022950D8 *o, s32 id)
{
    if (o->f28 != -1) {
        func_ov06_02295638(o);
    }
    if (id < 0) {
        return;
    }
    o->f28 = sub_0207a944(id, 0xa8, 0x30, 4, 0);
    sub_0207d260(o->f28, 1);
    sub_0207d320(o->f28, 0);
}

/* 0x02295638 */
void func_ov06_02295638(Obj022950D8 *p)
{
    if (p->f28 == -1) {
        return;
    }
    sub_0207ac54(p->f28);
    p->f28 = -1;
}

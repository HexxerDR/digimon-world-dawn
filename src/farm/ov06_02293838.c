/* From src\ov06\func_<ADDR>.c: ov06_02293838, 11 functions 0x02293838-0x022950B4.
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

typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg02293924;
typedef struct { u8 pad0[0xe]; s16 w; s16 h; } Rc02293D34;
typedef struct { u16 w0; u8 pad2[2]; u8 b4; } A0229453C;
typedef struct { u8 pad0[2]; s16 h2; u8 pad4[2]; s16 h6; s16 h8; s16 ha; } B0229453C;
typedef struct { u8 pad0[0x94]; B0229453C *f94; } C0229453C;
/* The record at +0x5C of the task object, filled by 0229453C */
typedef struct {
    A0229453C *f0; s16 *f4; u16 f8; u8 fa; u8 padb; u16 fc; s16 fe; s16 f10; u8 pad12[2]; s32 f14;
    s16 f18; s16 f1a; s16 f1c; u8 f1e; u8 f1f; s32 f20; s16 f24; s16 f26; u8 f28; u8 pad29[3]; s32 f2c;
} S0229453C;
/* The task object of 02293BF4 */
typedef struct {
    u8 pad0[0x10]; void *f10; u8 pad14[8]; void *f1c; s32 f20; s8 f24; u8 f25; s8 f26; u8 pad27; s8 f28; u8 f29;
    s8 f2a; u8 pad2b; s32 f2c; s32 f30; s32 f34[8]; s32 f54; s32 f58; S0229453C s; s16 f8c; s16 f8e;
} Obj02293838;
typedef struct Bytes4_02294844 {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
} Bytes4_02294844;
typedef struct Tbl_02294844 {
    Bytes4_02294844 box;
    Rect16 rect;
} Tbl_02294844;

/* Own data: .rodata 0x02297EB8, .data 0x02298954-0x0229897C, .bss 0x02298B58 */
const Tbl_02294844 g_02297eb8 = { { 1, 1, 11, 2 }, { 0, 14, 20, 8 } };
/* panel position: hidden x, y, shown x, y */
s8 g_02298954[4][4] = {
    { 6, -9, 6, 2 },
    { 6, 25, 6, 14 }
};
s16 g_02298964[6][2] = {
    { 281, 276 }, { 282, 277 }, { 283, 278 }, { 284, 279 }, { 285, 280 }
};
/* The task id */
s32 g_02298b58;

/* Own functions (the others stand in ov06.h) */
Obj02293838 *func_ov06_02293838(void);
void func_ov06_02293924(Obj02293838 *o);
void func_ov06_02293BF4(void);
s32 func_ov06_02294284(s32 a, s32 b, s32 c, s32 d);
s32 func_ov06_02294318(s32 x, s32 px, s32 py);
void func_ov06_0229453C(S0229453C *o, s32 mode, s32 id, s32 h);
u16 *func_ov06_022947E8(s32 v, s32 b, u16 *buf);
void func_ov06_02294844(Obj02293838 *o);

/* 0x02293838 */
Obj02293838 *func_ov06_02293838(void)
{
    if (g_02298b58 == 0) {
        return 0;
    }
    return sub_02082478(g_02298b58);
}

/* 0x0229385C */
void func_ov06_0229385C(void *a, s32 b)
{
    s32 i;
    Obj02293838 *o = sub_02082320(func_ov06_02293D34, 0x110);
    i = 0;
    o->f10 = func_ov06_02293BF4;
    o->f1c = a;
    o->f20 = 0;
    o->f24 = -1;
    o->f25 = 0xFF;
    o->f2c = b;
    o->f26 = 0;
    for (; i < 8; i++) {
        o->f34[i] = 0;
    }
    o->f28 = -1;
    o->f29 = 0xFF;
    o->f2a = -1;
    o->f30 = -1;
    o->f8c = -1;
    o->f8e = -1;
    o->s.f8 = 0;
    func_ov06_02293924(o);
    g_02298b58 = sub_020824b8(o);
}

/* 0x02293908 */
s32 func_ov06_02293908(void)
{
    return g_02298b58 == 0;
}

/* 0x02293924 */
void func_ov06_02293924(Obj02293838 *o)
{
    Cfg02293924 c1;
    Cfg02293924 c2;
    s32 i;
    s32 n;
    s32 t;
    o->f20 = 0;
    o->f26 = 0;
    o->f24 = sub_0204e95c(0x65, -1, 8);
    c1.a = 1;
    c1.b = 0;
    t = 1;
    if (o->f26 != 0) {
        t = 0x13;
    }
    c1.c = (s16)t;
    c1.d = o->f24;
    c1.e = 0;
    c1.f = 8;
    c1.g = 0x20;
    c1.h = 4;
    c1.i = 0;
    c1.j = 0;
    c1.k = 0x24;
    c1.l = 0xffff;
    c1.m = 0xffff;
    c1.n = 0;
    o->f25 = sub_0204f510(&c1);
    sub_0204fbdc(o->f25);
    sub_02051724(o->f25, 1, 1, 0x1e, 2, sub_0203deb4(0x15d), 0, 0, 0x84);
    func_ov06_0228C8A8(sub_020ceb60(o->f2c), -1, -1);
    o->f30 = sub_0207aaa8(0x16e, 0x10, 0xc0, 9, 0);
    sub_0207d358(o->f30, 3);
    if (o->f30 >= 0) {
        sub_0207c3c8(o->f30, 0x10, 0xc0);
    }
    n = sub_020cd5f4(o->f1c);
    for (i = 0; i < n; i++) {
        o->f34[i] = func_ov06_02295F2C(func_ov06_0228CF50(i), func_ov06_0228CF9C(i));
    }
    o->f28 = sub_0204e95c(0xa0, -1, 9);
    c2.a = 3;
    c2.b = 9;
    c2.c = 7;
    c2.d = o->f28;
    c2.e = 0;
    c2.f = 0xe;
    c2.g = 0x14;
    c2.h = 8;
    c2.i = 0;
    c2.j = 0;
    c2.k = 0xffff;
    c2.l = 0x6c;
    c2.m = 0xffff;
    c2.n = 0;
    o->f29 = sub_0204f510(&c2);
    o->f2a = sub_0205014c(0x15a, 0x3e7, 0x3e7, 8, 0, 0, 0, -1, o->f29, -1);
    sub_0207c1e8(sub_020502a0(o->f29, o->f2a), 0x10);
    sub_02051a04(o->f29, 1, 1, 0x12, 3, sub_0203deb4(0), 0, 9, 3, 2, 0);
    sub_0204fbf8(o->f29, 0x3e7, 0x3e7);
}

/* 0x02293BF4 */
void func_ov06_02293BF4(void)
{
    Obj02293838 *o;
    s32 i;
    s32 n;
    u8 b[2];
    o = sub_0208245c();
    n = sub_020cd5f4(o->f1c);
    for (i = 0; i < n; i++) {
        func_ov06_02295F84(o->f34[i]);
        o->f34[i] = 0;
    }
    if (o->f30 >= 0) {
        sub_0207ad14(o->f30);
        o->f30 = -1;
    }
    if (o->f25 != 0xff) {
        sub_0204f99c(o->f25);
        o->f25 = 0xff;
    }
    if (o->f24 >= 0) {
        sub_0204f384(o->f24);
        o->f24 = -1;
    }
    if (o->f2a >= 0) {
        sub_020502c4(o->f29, o->f2a);
        o->f2a = -1;
    }
    if (o->f29 != 0xff) {
        sub_0204f99c(o->f29);
        o->f29 = 0xff;
    }
    if (o->f28 >= 0) {
        sub_0204f384(o->f28);
        o->f28 = -1;
    }
    sub_0204e864(&b[1], &b[0]);
    sub_0204a984(b[1], 0, 0, 0x20, 0x18, 0);
    sub_0204a984(b[0], 0, 0, 0x20, 0x18, 0);
    func_ov06_0228CAA0();
    g_02298b58 = 0;
}

/* 0x02293D34 */
void func_ov06_02293D34(void)
{
    Obj02293838 *o;
    Rc02293D34 *rc;
    s32 cancel;
    s16 px;
    s16 py;
    s32 tx;

    o = func_ov06_02293838();
    cancel = 0;
    rc = sub_0204fbdc(o->f29);
    px = (rc->w + 10) * 8;
    rc = sub_0204fbdc(o->f29);
    py = (rc->h + 7) * 8;
    sub_02050304(o->f29, o->f2a, px, py);

    switch (o->f20) {
    case 0:
        {
            s16 p[2] = { 0, 0 };

            func_ov06_0228CEE0(p);
            if (p[1] < 0x30 && o->f26 != 1) {
                sub_0204fbf8(o->f25, 0, 0x13);
                if (o->f30 >= 0) sub_0207c3c8(o->f30, 0x10, 0x20);
                o->f26 = 1;
            } else if (p[1] > 0x90 && o->f26 != 0) {
                sub_0204fbf8(o->f25, 0, 1);
                if (o->f30 >= 0) sub_0207c3c8(o->f30, 0x10, 0xc0);
                o->f26 = 0;
            }
        }
        if (sub_0208114c() != 0) {
            tx = sub_0208118c();
            if (sub_0202c064(o->f30, tx, sub_0208119c())) {
                cancel = 1;
            }
        } else {
            if (sub_02080abc() & 2) {
                cancel = 1;
            }
        }
        if (cancel) {
            sub_0204bfa4(3);
            sub_020823e8(g_02298b58);
            return;
        }
        if (!(sub_02080abc() & 1)) {
            if (sub_0208117c() == 0) return;
        }
        o->f54 = func_ov06_0228CC28();
        if (o->f54 < 0) return;
        if (*(s16 *)((u8 *)func_ov06_02295FB8(o->f34[o->f54]) + 0x72) == 5) {
            sub_0204bfa4(4);
            return;
        }
        o->f58 = sub_020cece0(o->f2c);
        o->f20 = 1;
        return;
    case 1:
        func_ov06_0228C9F0(0, &o->f8c, &o->f8e);
        func_ov06_0228CAA0();
        sub_0204fbf8(o->f25, 0, 0x3e7);
        sub_0207c3c8(o->f30, 0x3e7, 0x3e7);
        func_ov06_0229453C(&o->s, o->f58, o->f2c, o->f54);
        func_ov06_02294844(o);
        sub_0204fbf8(o->f29, g_02298954[o->s.fa][0],
                     g_02298954[o->s.fa][1]);
        if (!(o->s.f8 & 2)) {
            o->f20 = 3;
            return;
        }
        o->s.f1e = func_ov06_02294284(o->s.f1a, o->s.f1c, o->s.f18, 0x28);
        o->f20 = 2;
        return;
    case 2:
        if (o->s.f1f != 0) {
            if (o->s.f1f == 1) sub_0204bfa4(0x15);
            o->s.f1f--;
        }
        if (sub_0203e924(o->s.f1e) == 1) return;
        o->f20 = 3;
        /* fall through */
    case 3:
        if (o->s.f8 & 1) {
            o->s.f14 = sub_0207aaa8(o->s.fc, o->s.fe, o->s.f10, 3, 0);
            sub_0207c078(o->s.f14, 0, 1);
            sub_0204bfa4(*(s16 *)((u8 *)o->s.f0 + 2));
        }
        if (o->s.f8 & 4) {
            o->s.f28 = func_ov06_02294318(o->s.f20, o->s.f24, o->s.f26);
        }
        sub_0204fc2c(o->f29, g_02298954[o->s.fa][2],
                     g_02298954[o->s.fa][3], 2, 2);
        sub_0207c1e8(sub_020502a0(o->f29, o->f2a), 0x10);
        o->f20 = 4;
        return;
    case 4:
        if ((o->s.f8 & 1) && o->s.f14 >= 0) {
            if (sub_0207d400(o->s.f14) == 0) return;
            sub_0207ad14(o->s.f14);
            o->s.f14 = -1;
        }
        if (o->s.f8 & 4) {
            if (sub_0203e924(o->s.f28) == 1) return;
        }
        o->f20 = 5;
        return;
    case 5:
        sub_0207c2bc(sub_020502a0(o->f29, o->f2a), 0x10);
        o->f20 = 6;
        return;
    case 6:
        if (sub_0204fc64(o->f29) == 1) return;
        if (!(sub_02080abc() & 3)) {
            if (sub_0208114c() == 0) return;
        }
        sub_0204bfa4(1);
        sub_0204fc2c(o->f29, g_02298954[o->s.fa][0],
                     g_02298954[o->s.fa][1], 2, 2);
        o->f20 = 7;
        return;
    case 7:
        if (sub_0204fc64(o->f29) != 1) o->f20 = 8;
        return;
    case 8:
        func_ov06_0228C8A8(sub_020ceb60(o->f2c), o->f8c, o->f8e);
        if (o->f26 == 0) {
            sub_0204fbf8(o->f25, 0, 1);
            sub_0207c3c8(o->f30, 0x10, 0xc0);
        } else {
            sub_0204fbf8(o->f25, 0, 0x13);
            sub_0207c3c8(o->f30, 0x10, 0x20);
        }
        o->f20 = 0;
        return;
    default:
        return;
    }
}

/* 0x02294284 */
s32 func_ov06_02294284(s32 a, s32 b, s32 c, s32 d)
{
    s32 h = sub_0203e578(0xE7);
    sub_0203ebf8(h, 0, a);
    sub_0203ebf8(h, 1, b);
    sub_0203ebf8(h, 2, c);
    sub_0203ebf8(h, 3, 0);
    sub_0203ebf8(h, 4, d);
    sub_0203ebf8(h, 5, 0xE2);
    return h;
}

/* 0x02294318 */
s32 func_ov06_02294318(s32 x, s32 px, s32 py)
{
    s32 d;
    s32 w;
    u8 h; /* effect number */
    s32 k;
    s32 o11;
    s32 o10;
    s16 v;
    if (x < 0) {
        v = -x;
    } else {
        v = x;
    }
    if (x > 9999) {
        v = 9999;
    }
    if (v > 999) {
        d = 4;
    } else if (v > 99) {
        d = 3;
    } else if (v > 9) {
        d = 2;
    } else {
        d = 1;
    }
    d = d + 1;
    w = d * 11;
    k = 0;
    o11 = 0;
    o10 = 0;
    for (;;) {
        h = sub_0203e578(0xe5);
        sub_0203ebf8(h, 0, px - o11 + w / 2);
        sub_0203ebf8(h, 1, py);
        sub_0203ebf8(h, 2, v % 10);
        sub_0203ebf8(h, 3, o10);
        sub_0203ebf8(h, 4, 0x3c - o10);
        sub_0203ebf8(h, 5, 0x20);
        v = v / 10;
        if (v == 0) {
            break;
        }
        o11 += 11;
        o10 += 10;
        k++;
    }
    h = sub_0203e578(0xe5);
    sub_0203ebf8(h, 0, px - (k + 1) * 11 + w / 2);
    sub_0203ebf8(h, 1, py);
    if (x < 0) {
        sub_0203ebf8(h, 2, 0xb);
    } else {
        sub_0203ebf8(h, 2, 0xa);
    }
    sub_0203ebf8(h, 3, (k + 1) * 10);
    sub_0203ebf8(h, 4, 0x3c - (k + 1) * 10);
    sub_0203ebf8(h, 5, 0x20);
    sub_0203ebc4(h);
    return h;
}

/* 0x0229453C */
void func_ov06_0229453C(S0229453C *o, s32 mode, s32 id, s32 h)
{
    Rect16 r;
    C0229453C *c;
    s16 cx;
    s16 cy;
    s16 vx;
    s16 vy;
    r = sub_0202b6e8(func_ov06_0228CF50(h));
    c = sub_02062370(func_ov06_0228CF50(h));
    if (r.y < 0x60) {
        o->fa = 1;
    } else {
        o->fa = 0;
    }
    o->f0 = sub_020cebf0(id);
    o->f4 = sub_020ceb90(id);
    switch (o->f0->b4) {
    case 0:
        cx = r.x + r.w / 2;
        cy = r.y + r.h;
        break;
    case 1:
        cx = r.x + r.w / 2;
        cy = r.y + r.h / 2;
        break;
    case 2:
        cx = r.x + r.w / 2;
        cy = r.y + r.h - c->f94->h6;
        break;
    }
    vx = r.x + r.w / 2;
    vy = r.y + r.h - 0x20;
    switch (mode) {
    case 0:
        o->f8 = 6;
        o->f18 = 1;
        o->f1a = vx;
        o->f1c = vy;
        o->f1e = 0;
        o->f1f = 0;
        o->f20 = o->f4[1];
        o->f24 = vx;
        o->f26 = vy;
        o->f28 = 0;
        o->f2c = o->f4[5];
        return;
    case 1:
        o->f8 = 2;
        o->f18 = 2;
        o->f1a = vx;
        o->f1c = vy;
        o->f1e = 0;
        o->f1f = 0;
        return;
    case 2:
        o->f8 = 5;
        o->fc = o->f0->w0;
        o->fe = cx;
        o->f10 = cy;
        o->f14 = -1;
        o->f20 = o->f4[3];
        o->f24 = vx;
        o->f26 = vy;
        o->f28 = 0;
        o->f2c = o->f4[5];
        return;
    case 3:
        o->f8 = 7;
        o->f18 = 0;
        o->f1a = vx;
        o->f1c = vy;
        o->f1e = 0;
        o->f1f = 3;
        o->fc = o->f0->w0;
        o->fe = cx;
        o->f10 = cy;
        o->f14 = -1;
        o->f20 = o->f4[4];
        o->f24 = vx;
        o->f26 = vy;
        o->f28 = 0;
        o->f2c = o->f4[5];
        return;
    }
}

/* 0x022947E8 */
u16 *func_ov06_022947E8(s32 v, s32 b, u16 *buf)
{
    s32 i;
    s32 a = v;
    u16 *r;
    if (v < 0) {
        a = -v;
    }
    r = sub_0203d86c(a, b, buf, 0);
    i = 0;
    while (buf[i] == 0) {
        i++;
    }
    if (v < 0) {
        buf[i - 1] = 0x18;
    }
    return r;
}

/* 0x02294844 */
void func_ov06_02294844(Obj02293838 *o)
{
    Bytes4_02294844 box;
    s32 a;
    s32 b;
    u16 acc;
    s16 v;
    s32 neg;
    s32 msg;
    u16 *buf;
    u16 *p;
    s16 *q;
    s32 n;
    void *res;

    box = g_02297eb8.box;
    acc = 0;
    switch (o->f58) {
    case 0:
    default:
        q = o->s.f4;
        v = q[1];
        break;
    case 1:
        q = o->s.f4;
        v = q[2];
        break;
    case 2:
        q = o->s.f4;
        v = q[3];
        break;
    case 3:
        q = o->s.f4;
        v = q[4];
        break;
    }
    if (v < 0) {
        neg = 1;
    } else {
        neg = 0;
    }
    msg = g_02298964[sub_020cec20((u16)q[0])][neg];
    sub_0204ff5c(o->f29, o->f28, g_02297eb8.rect, 0, 0);

    box.x = 1;
    box.y = 1;
    box.w = 0x12;
    box.h = 2;
    if (o->f58 == 1) {
        box.y += 2;
    }
    sub_02051a04(o->f29, box.x, box.y, box.w, box.h, sub_0203deb4(o->f58 + 0x110), 0, 9, 3, 2, 4);
    acc += box.w * box.h;

    if (o->f58 == 1) {
        func_ov06_022937F8(func_ov06_02295FB8(o->f34[o->f54]));
        return;
    }

    sub_0203db84(0, sub_0203deb4(((u16)o->s.f4[0] & 0xff) + 0x123));
    box.x = 1;
    box.y = 3;
    box.h = 2;
    box.w = 0x12;
    sub_02051a04(o->f29, box.x, box.y, box.w, box.h, sub_0203deb4(msg), acc, 9, 3, 2, 4);
    acc += box.w * box.h;

    buf = (u16 *)sub_0204a05c(0x20);
    a = 0x54d;
    b = 0x9a4;
    n = 0;
    res = func_ov06_02295FB8(o->f34[o->f54]);
    box.x = 1;
    box.y = 5;
    box.w = 0x12;
    box.h = 2;

    switch ((u16)o->s.f4[0]) {
    default:
        a = 0;
        b = 0;
        break;
    case 0x101:
        sub_020ced7c(res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x102:
        sub_020cee50(res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x103:
        sub_020cef34(0, res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x104:
        sub_020cef34(1, res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x105:
        sub_020cef34(2, res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x106:
        sub_020cef34(3, res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x107:
        sub_020cef34(4, res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x108:
        sub_020cef34(5, res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x20b:
        sub_020cf160(2, res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x20d:
        sub_020cf160(4, res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x210:
        sub_020cf160(7, res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x20f:
        sub_020cf160(6, res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x20e:
        sub_020cf160(5, res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x209:
        sub_020cf160(0, res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x20a:
        sub_020cf160(1, res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x20c:
        sub_020cf160(3, res, o->s.f20, o->s.f2c, &a, &b);
        break;
    case 0x211:
        a = 0;
        b = 0;
        break;
    case 0x314:
        n = o->s.f20;
        if (n > 0) {
            sub_020cf284(2, res, n);
        }
        break;
    case 0x315:
        n = o->s.f20;
        if (n > 0) {
            sub_020cf284(3, res, n);
        }
        break;
    case 0x318:
        n = o->s.f20;
        if (n > 0) {
            sub_020cf284(6, res, n);
        }
        break;
    case 0x316:
        n = o->s.f20;
        if (n > 0) {
            sub_020cf284(4, res, n);
        }
        break;
    case 0x319:
        n = o->s.f20;
        if (n > 0) {
            sub_020cf284(7, res, n);
        }
        break;
    case 0x317:
        n = o->s.f20;
        if (n > 0) {
            sub_020cf284(5, res, n);
        }
        break;
    case 0x313:
        n = o->s.f20;
        if (n > 0) {
            sub_020cf284(1, res, n);
        }
        break;
    case 0x312:
        n = o->s.f20;
        if (n > 0) {
            sub_020cf284(0, res, n);
        }
        break;
    }

    if (n == 0) {
        p = func_ov06_022947E8(a, 8, buf);
        *p = 0x57;
        p = func_ov06_022947E8(b, 8, p + 1);
        *p = 0xffff;
        box.h = 2;
        sub_02051a04(o->f29, box.x, box.y, box.w, box.h, buf, acc, 9, 3, 2, 6);
    } else {
        sub_0203dbbc(0, n);
        box.h = 2;
        sub_02051a04(o->f29, box.x, box.y, box.w, box.h, sub_0203deb4(0x11e), acc, 9, 3, 2, 4);
    }
    func_ov06_022937F8(res);
}

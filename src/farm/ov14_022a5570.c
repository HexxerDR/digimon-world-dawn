/* Overlay 14, file 022A5570, made from src\ov14\func_<ADDR>.c: 16 functions 0x022A5570-0x022A67EC.
 * .rodata 0x022A7384 (five objects, 0x1c), .data 0x022A73C8 (0x100), .bss 0x022A7548 (4). */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/ov14.h"

typedef struct P_Spr {
    u16 h00;
    u16 pad02;
    s32 w04;
    s32 w08;
    s8 b0c;
    u8 pad0d[3];
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1c;
    u16 h20;
    u16 h22;
    u16 h24;
    u16 h26;
    u16 h28;
    u16 pad2a;
    s32 w2c;
} P_Spr;
/* Line of the list: 8 of them (0x80 bytes) at Ov14Ctl.f40 */
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    void *d; /* a record with a name, handed to 020CCEE8 */
} Ov14Ent;
/* The object of this screen's task, used by every function of the file */
typedef struct Ov14Ctl {
    u8 pad00[0x10];
    void (*f10)(void); /* called when the task ends */
    u8 pad14[8];
    u16 h1c;
    u16 h1e;
    s8 f20;
    u8 f21;
    u8 pad22[2];
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    s8 f38;
    u8 f39;
    u8 f3a;
    u8 pad3b;
    s32 f3c;
    Ov14Ent *f40;
    s32 f44;
    s32 f48;
    s16 f4c;
    s16 f4e;
    s16 f50;
    u16 h52;
} Ov14Ctl;

Ov14Ctl *func_ov14_022A5570(void);
u16 func_ov14_022A5594(u32 mask, u16 start);
u16 func_ov14_022A55D0(u32 mask, u16 start);
void func_ov14_022A57D0(Ov14Ctl *p);
void func_ov14_022A5AC0(void);
BOOL func_ov14_022A6378(s32 param, s32 mode);
s32 func_ov14_022A63E4(Ov14Ctl *p, s32 mode);
void func_ov14_022A647C(Ov14Ctl *p);
void func_ov14_022A65A4(Ov14Ctl *p);

/* Five objects of 4, 4, 4, 8, 8 bytes; the compiler reaches all of them from the address of the first. As one struct
 * 022A5BA0 copies the third box in another order (10 words). */
const Box8 g_ov14_022A7384 = { 2, 1, 9, 2 };
const Box8 g_ov14_022A7388 = { 18, 1, 9, 2 };
const Box8 g_ov14_022A738C = { 2, 6, 26, 2 };
const Rect16 g_ov14_022A7390 = { 0, 0, 31, 14 };
const Rect16 g_ov14_022A7398 = { 0, 22, 32, 4 };

/* 16 records of 0x10 bytes, handed to 020CF314 */
u32 g_ov14_022A73C8[64] = {
    0x000C00E5, 0x00000008, 0x00050100, 0x0000FFFF,
    0x0008016E, 0x000100C0, 0x00000100, 0x0000FFFF,
    0x00D00659, 0x000100C0, 0x00000100, 0x0000FFFF,
    0x0018015F, 0x00010030, 0x00000100, 0x0000FFFF,
    0x00D8015F, 0x00010030, 0x00020100, 0x0000FFFF,
    0x00780161, 0x00010028, 0x00000100, 0x0000FFFF,
    0x00780161, 0x00010090, 0x00010100, 0x0000FFFF,
    0x00E8015C, 0x00010028, 0x00000100, 0x0000FFFF,
    0x00780165, 0x00010008, 0x00000100, 0x0000FFFF,
    0x00D80165, 0x00010008, 0x00010100, 0x0000FFFF,
    0x006000E4, 0x00030030, 0x00000101, 0x0000FFFF,
    0x006000E4, 0x00030040, 0x00010101, 0x0000FFFF,
    0x006000E4, 0x00030050, 0x00020101, 0x0000FFFF,
    0x006000E4, 0x00030060, 0x00030101, 0x0000FFFF,
    0x006000E4, 0x00030070, 0x00040101, 0x0000FFFF,
    0x006000E4, 0x00030080, 0x00050101, 0x0000FFFF,
};

s32 g_ov14_022A7548;
/* 0x022A5570 */
Ov14Ctl *func_ov14_022A5570(void)
{
    if (g_ov14_022A7548 == 0) {
        return 0;
    }
    return sub_02082478(g_ov14_022A7548);
}

/* 0x022A5594 */
u16 func_ov14_022A5594(u32 mask, u16 start)
{
    u16 cur = start;
    for (;;) {
        if (cur == 5) {
            cur = 0;
        } else {
            cur = (u16)(cur + 1);
        }
        if (mask & (1 << cur)) {
            return cur;
        }
        if (cur == start) {
            return start;
        }
    }
}

/* 0x022A55D0 */
u16 func_ov14_022A55D0(u32 mask, u16 start)
{
    u16 cur = start;
    for (;;) {
        if (cur == 0) {
            cur = 4;
        } else {
            cur = (u16)(cur - 1);
        }
        if (mask & (1 << cur)) {
            return cur;
        }
        if (cur == start) {
            return start;
        }
    }
}

/* 0x022A560C */
void func_ov14_022A560C(u8 a, u8 b)
{
    Ov14Ctl *p = sub_02082320(func_ov14_022A5BA0, 0x110);
    p->f10 = func_ov14_022A5AC0;
    p->f24 = 0;
    p->h1c = 0;
    p->h1e = 0;
    p->f20 = a;
    p->f21 = b;
    p->f38 = -1;
    p->f39 = 0xff;
    p->f3a = 0xff;
    p->f3c = -1;
    p->f40 = NULL;
    p->f44 = 0;
    p->f48 = 0;
    p->f2c = 1;
    p->f30 = 0;
    p->f34 = 0;
    func_ov14_022A57D0(p);
    g_ov14_022A7548 = sub_020824b8(p);
}

/* 0x022A56A0 */
void func_ov14_022A56A0(void)
{
    if (g_ov14_022A7548 == 0) {
        return;
    }
    sub_020823e8(g_ov14_022A7548);
}

/* 0x022A56C0 */
BOOL func_ov14_022A56C0(void)
{
    return g_ov14_022A7548 == 0;
}

/* 0x022A56DC */
s32 func_ov14_022A56DC(void)
{
    Ov14Ctl *p = func_ov14_022A5570();
    return p->f28;
}

/* 0x022A56EC */
void func_ov14_022A56EC(s32 mode)
{
    Ov14Ctl *p = func_ov14_022A5570();
    if (mode == 1) {
        p->f2c = 0;
        sub_020cfc44(p->f3c, 3, 1, 1);
        sub_020cfc44(p->f3c, 4, 3, 1);
        sub_020cfd94(p->f3c, 1);
        sub_020cfd94(p->f3c, 2);
        return;
    }
    if (mode != 2) {
        return;
    }
    p->f2c = 1;
    sub_020cfc44(p->f3c, 3, 0, -1);
    sub_020cfc44(p->f3c, 4, 2, -1);
    sub_020cfd04(p->f3c, 1);
    sub_020cfd04(p->f3c, 2);
}

/* 0x022A57A4 */
s32 func_ov14_022A57A4(void)
{
    Ov14Ctl *p = func_ov14_022A5570();
    if (p->f44 != 0) {
        return p->f40[p->f4c].b;
    }
    return -1;
}

/* 0x022A57D0 */
void func_ov14_022A57D0(Ov14Ctl *p)
{
    P_Spr a;
    P_Spr b;
    s32 r;
    u32 u;
    Ov14Ent *buf;

    p->f24 = 0;
    p->h1e = 0;
    r = sub_020cd124();
    p->h1c = 1;
    switch (r) {
    case 4:
        p->h1c |= 0x10;
    case 3:
        p->h1c |= 8;
    case 2:
        p->h1c |= 4;
    case 1:
        p->h1c |= 2;
    case 0:
    default:
        break;
    }
    p->f38 = sub_0204e95c(0xa0, -1, p->f20);

    a.h00 = 3;
    a.w04 = 1;
    a.w08 = 5;
    a.b0c = p->f38;
    a.w10 = 0;
    a.w14 = 0;
    a.w18 = 0x1f;
    a.w1c = 0xe;
    a.h20 = 0;
    a.h22 = 0;
    a.h24 = 0xffff;
    a.h26 = 0x120;
    a.h28 = 0xffff;
    a.w2c = 0;
    p->f39 = sub_0204f510(&a);

    b.h00 = 3;
    b.w04 = 0;
    b.w08 = 0;
    b.b0c = p->f38;
    b.w10 = 0;
    b.w14 = 0x16;
    b.w18 = 0x20;
    b.w1c = 4;
    b.h20 = 0;
    b.h22 = 0;
    b.h24 = 0xffff;
    b.h26 = 0x12;
    b.h28 = 0xffff;
    b.w2c = 0;
    p->f3a = sub_0204f510(&b);

    p->f3c = sub_020cf314(g_ov14_022A73C8, 0x10, p->f21, 1);
    p->f4c = 0;
    p->f4e = 0;
    p->f50 = 0;
    buf = sub_020c6d68(g_0218EA0C, 0x80, 4);
    if (buf != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_0218EA10) {
            u = g_0218EA10;
        }
        g_0218EA10 = u;
    }
    p->f40 = buf;
    sub_02007528(buf, 0, 0x80);
    p->h52 = p->h1e;
    p->f44 = func_ov14_022A63E4(p, p->h52);
    func_ov14_022A65A4(p);
    sub_020cfd94(p->f3c, 5);
    sub_020cfd94(p->f3c, 6);
    if (p->f4c > p->f44) {
        p->f4c = 0;
        p->f4e = 0;
        p->f50 = 0;
    }
    sub_020cfd94(p->f3c, 3);
    sub_020cfd94(p->f3c, 4);
    sub_020cfec4(p->f3c, 3, p->f50 * 16 + 0x30, 0);
    sub_020cfec4(p->f3c, 4, p->f50 * 16 + 0x30, 0);
    sub_020cfec4(p->f3c, 7, (s32)(96.0f * (float)p->f4e / (float)(p->f44 - 6)) + 0x28, 0);
    sub_020cfd94(p->f3c, 7);
}

/* 0x022A5AC0 */
void func_ov14_022A5AC0(void)
{
    Ov14Ctl *p = sub_0208245c();
    Ov14Ent *r5 = p->f40;
    u8 buf[4];
    if (r5 != 0) {
        if (r5 != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, r5);
        p->f40 = NULL;
    }
    if (p->f3c >= 0) {
        sub_020cf6bc(p->f3c);
        p->f3c = -1;
    }
    if (p->f39 != 0xff) {
        sub_0204f99c(p->f39);
        p->f39 = 0xff;
    }
    if (p->f3a != 0xff) {
        sub_0204f99c(p->f3a);
        p->f3a = 0xff;
    }
    if (p->f38 >= 0) {
        sub_0204f384(p->f38);
        p->f38 = -1;
    }
    sub_0204e864(&buf[1], &buf[0]);
    sub_0204a984(buf[0], 0, 0, 0x20, 0x18, 0);
    g_ov14_022A7548 = 0;
}

/* 0x022A5BA0 */
void func_ov14_022A5BA0(void)
{
    Ov14Ctl *o;
    s32 r5;
    s32 fl;
    s32 r7;
    s32 fp;
    s32 sl;
    s32 t;

    o = sub_0208245c();
    fl = 0;
    o->f28 = fl;
    if (o->f2c == 0) return;

    if (o->f44 <= 6) {
        sub_020cfd94(o->f3c, 7);
    } else {
        sub_020cfd04(o->f3c, 7);
    }
    if (o->f44 == 0) {
        sub_020cfd94(o->f3c, 3);
        sub_020cfd94(o->f3c, 4);
    } else {
        sub_020cfd04(o->f3c, 3);
        sub_020cfd04(o->f3c, 4);
    }

    r5 = o->f50;
    fp = o->f4e;
    sl = o->f4c;

    if (sub_0208113c() != 0) {
    u32 y;
    u32 x;

    x = sub_0208118c();
    y = sub_0208119c();

    r7 = sub_020ccd2c(g_ov14_022A738C, 6, x, y);
    if (o->f44 < 6 && r7 >= o->f44) {
        r7 = -1;
    }
    if (sub_0208114c() != 0) {
        switch (sub_020cfb40(o->f3c, -1, x, y)) {
        case 1:
            fl |= 2;
            break;
        case 2:
            fl |= 1;
            break;
        case 5:
            if (o->f4e > 0 && o->f44 > 0) {
                o->f4e = o->f4e - 1;
                fl |= 0x200;
                o->f4c = o->f4c - 1;
            }
            break;
        case 6:
            if (o->f4e < o->f44 - 6 && o->f44 > 0) {
                o->f4e = o->f4e + 1;
                fl |= 0x200;
                o->f4c = o->f4c + 1;
            }
            break;
        case 9:
            fl = 0x400;
            break;
        case 8:
            fl = 0x800;
            break;
        default:
            break;
        }
    }

    if (fl == 0 && o->f44 > 0 && r7 >= 0) {
        fl |= 0x100;
        o->f4c = o->f4e + r7;
    }
    if (fl != 0) goto END;
    if (o->f44 <= 6) goto END;
    if (x < 0xe8 || x > 0xf8) goto END;
    if (y < 0x28 || y > 0x98) goto END;

    /* float block: f4c/f4e rescaled */
    t = o->f44 - 6;
    r7 = t;
    {
        float a;
        float b;
        s16 q;
        s32 d;

        a = 96.0f / (float)t;
        b = (float)(s32)(y - 0x30) / a;
        q = (s16)(s32)b;
        if (q < 0) q = 0;
        if (q > r7) q = (s16)r7;
        fl |= 0x200;
        d = o->f4c - o->f4e;
        o->f4e = q;
        o->f4c = q + d;
    }
    goto END;
    }
    if (sub_02080abc() & 1) {
        fl |= 1;
        goto END;
    }
    if (sub_02080abc() & 2) {
        fl |= 2;
        goto END;
    }
    if (sub_020ccbdc(0x40, o->f4c == 0) != 0) {
        if (o->f44 > 0) {
            fl |= 8;
            goto END;
        }
    }
    if (sub_020ccbdc(0x80, o->f4c == o->f44 - 1) != 0) {
        if (o->f44 > 0) {
            fl |= 0x10;
            goto END;
        }
    }
    if (sub_02080aec() & 0x20) {
        if (o->f44 > 0) {
            fl |= 0x20;
            goto END;
        }
    }
    if (sub_02080aec() & 0x10) {
        if (o->f44 > 0) {
            fl |= 0x40;
            goto END;
        }
    }
    if (sub_02080abc() & 0x100) {
        fl = 0x400;
        goto END;
    }
    if (sub_02080abc() & 0x200) {
        fl = 0x800;
    }

END:
    if (fl & 2) {
        sub_0204bfa4(3);
        o->f28 = 2;
        return;
    }
    if (fl & 1) {
        sub_0204bfa4(1);
        o->f28 = 1;
    }
    if (fl == 0) goto L610;
    if (fl & 8) {
        o->f4c = (s16)((o->f4c + o->f44 - 1) % o->f44);
        goto L4C8;
    }
    if (fl & 0x10) {
        o->f4c = (s16)((o->f4c + o->f44 + 1) % o->f44);
        goto L4C8;
    }
    if (fl & 0x20) {
        if (o->f44 <= 6) {
            if (o->f4c != 0) o->f4c = 0;
        } else {
            t = o->f4c - o->f4e;
            if (o->f4e == 0) {
                t = 0;
            } else {
                o->f4e = o->f4e - 6;
                if (o->f4e < 0) o->f4e = 0;
            }
            o->f4c = o->f4e + t;
        }
        goto L4C8;
    }
    if (fl & 0x40) {
        if (o->f44 <= 6) {
            if (o->f4c != o->f44 - 1) o->f4c = o->f44 - 1;
        } else {
            t = o->f4c - o->f4e;
            if (o->f4e == o->f44 - 6) {
                t = 5;
            } else {
                o->f4e = o->f4e + 6;
                if (o->f4e >= o->f44 - 6) o->f4e = o->f44 - 6;
            }
            o->f4c = o->f4e + t;
        }
        goto L4C8;
    }
    goto L4C8;

L4C8:
    if (o->f4c < o->f4e || o->f4c >= o->f4e + 6) {
        if (o->f4c < o->f4e) {
            o->f4e = o->f4c;
        } else if (o->f4c >= o->f4e + 6) {
            o->f4e = o->f4c - 5;
        }
    }
    if (o->f4c < o->f4e || o->f4c >= o->f4e + 6) {
        if (o->f4c < o->f4e) {
            o->f50 = 0;
        } else if (o->f4c >= o->f4e + 6) {
            o->f50 = 5;
        }
    } else {
        o->f50 = o->f4c - o->f4e;
    }

    if (r5 != o->f50) {
        sub_020cfec4(o->f3c, 3, (o->f50 << 4) + 0x30, 1);
        sub_020cfec4(o->f3c, 4, (o->f50 << 4) + 0x30, 1);
    }
    if (fp != o->f4e || (fl & 0x200)) {
        func_ov14_022A65A4(o);
    }
    if (!(r5 == o->f50 && sl == o->f4c)) {
        sub_0204bfa4(0);
    }
    r7 = o->f44;
    if (r7 > 6) {
        float v;
        float w;

        v = 96.0f * (float)o->f4e;
        w = v / (float)(r7 - 6);
        t = (s32)w;
        sub_020cfec4(o->f3c, 7, t + 0x28, 1);
    }

L610:
    if (o->f4e == 0) {
        sub_020cfd94(o->f3c, 5);
    } else {
        sub_020cfd04(o->f3c, 5);
    }
    if (o->f4e >= o->f44 - 6) {
        sub_020cfd94(o->f3c, 6);
    } else {
        sub_020cfd04(o->f3c, 6);
    }

    if (fl & 0x400) {
        o->h52 = func_ov14_022A5594(o->h1c, o->h52);
        o->f44 = func_ov14_022A63E4(o, o->h52);
        func_ov14_022A65A4(o);
            o->f4c = 0;
        o->f4e = 0;
        o->f50 = 0;
        sub_020cfec4(o->f3c, 3, (o->f50 << 4) + 0x30, 0);
        sub_020cfec4(o->f3c, 4, (o->f50 << 4) + 0x30, 0);
        sub_020cfec4(o->f3c, 7, 0x28, 0);
        sub_020cfd94(o->f3c, 3);
        sub_020cfd94(o->f3c, 4);
        sub_020cfd94(o->f3c, 7);
        func_ov14_022A65A4(o);
        sub_0204bfa4(0xd);
        return;
    }
    if (!(fl & 0x800)) return;
    o->h52 = func_ov14_022A55D0(o->h1c, o->h52);
    o->f44 = func_ov14_022A63E4(o, o->h52);
    func_ov14_022A65A4(o);
    o->f4c = 0;
    o->f4e = 0;
    o->f50 = 0;
    sub_020cfec4(o->f3c, 3, (o->f50 << 4) + 0x30, 0);
    sub_020cfec4(o->f3c, 4, (o->f50 << 4) + 0x30, 0);
    sub_020cfec4(o->f3c, 7, 0x28, 0);
    sub_020cfd94(o->f3c, 3);
    sub_020cfd94(o->f3c, 4);
    sub_020cfd94(o->f3c, 7);
    func_ov14_022A65A4(o);
    sub_0204bfa4(0xd);
}

/* 0x022A6378 */
BOOL func_ov14_022A6378(s32 param, s32 mode)
{
    switch (mode) {
    case 0:
    default:
        return 1;
    case 1:
        if (param == 0) {
            return 1;
        }
        break;
    case 2:
        if (param == 1) {
            return 1;
        }
        break;
    case 3:
        if (param == 2) {
            return 1;
        }
        break;
    case 4:
        if (param == 3) {
            return 1;
        }
        break;
    }
    return 0;
}

/* 0x022A63E4 */
s32 func_ov14_022A63E4(Ov14Ctl *p, s32 mode)
{
    s32 i;
    s32 cnt;
    Ov14Ent *base;
    s32 *e;
    void *n;
    Ov14Ent *ent;
    base = p->f40;
    cnt = 0;
    sub_02007528(base, 0, 0x80);
    i = 0;
    do {
        e = sub_020344b0(i);
        if (e == NULL) {
            break;
        }
        n = sub_02032ae4(e[1]);
        if (n != 0 && func_ov14_022A6378(e[0], mode) != 0) {
            base[cnt].a = e[0];
            base[cnt].b = e[2];
            base[cnt].c = *(s8 *)((u8 *)e + 0xc);
            base[cnt].d = n;
            cnt++;
        }
        i++;
    } while (i < 8);
    p->f48 = cnt;
    return cnt;
}

/* 0x022A647C */
void func_ov14_022A647C(Ov14Ctl *p)
{
    u16 *r4;
    sub_0204ff5c(p->f3a, p->f38, g_ov14_022A7398, 0, 0);
    switch (p->h52) {
    case 0:
        r4 = sub_0203deb4(0x192);
        break;
    case 1:
        r4 = sub_020cd308(&g_021357C8.farms[0]);
        break;
    case 2:
        r4 = sub_020cd308(&g_021357C8.farms[1]);
        break;
    case 3:
        r4 = sub_020cd308(&g_021357C8.farms[2]);
        break;
    case 4:
        r4 = sub_020cd308(&g_021357C8.farms[3]);
        break;
    }
    sub_02051a04(p->f3a, 0x12, 1, 9, 2, r4, 0, (u8)p->f20, 3, 2, 4);
    sub_0204ff40(p->f3a);
}

/* 0x022A65A4 */
void func_ov14_022A65A4(Ov14Ctl *p)
{
    Ov14Ent *e;
    Box8 a;
    Box8 b;
    u16 off;
    s32 i;
    s32 s;
    s32 id;

    a = g_ov14_022A7384;
    b = g_ov14_022A7388;
    off = 0;
    func_ov14_022A647C(p);
    id = p->f39;
    sub_0204ff5c(id, p->f38, g_ov14_022A7390, 0, 0);
    for (i = 0; i < 6; i++) {
        sub_020cfe24(p->f3c, i + 10, 999, 0);
    }
    s = p->f4e;
    for (i = 0; i < 6 && s + i < p->f44; i++) {
        s32 v;
        e = &p->f40[s + i];
        sub_02051a04(id, a.x, a.y, a.w, a.h, sub_0203defc(e->b), off, (u8)p->f20, 3, 2, 0);
        off = a.w * a.h + off;
        a.y += a.h;
        v = e->c;
        {
            s32 m = 2;
            if (v == 0) m = 4;
            if (v == 1) m = 1;
            if (v == 2) m = 0;
            if (v == 3) m = 3;
            sub_020cfc44(p->f3c, i + 10, m, -1);
        }
        sub_020cfe24(p->f3c, i + 10, 0x60, 0);
        if (e->d != 0) {
            sub_02051a04(id, b.x, b.y, b.w, b.h, sub_020ccee8(e->d), off, (u8)(p->f20 + 1), 3, 1, 0);
            off = b.w * b.h + off;
        }
        b.y += b.h;
    }
    sub_0204ff40(id);
}

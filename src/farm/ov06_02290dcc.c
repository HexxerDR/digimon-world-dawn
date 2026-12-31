/* Overlay 6, 21 functions 0x02290DCC-0x02292DC4: the list screen of 02291294 (list of up to 50 rows, built by 022921BC).
 * Merged from src\ov06\func_<ADDR>.c. */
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

typedef struct { u16 a; u16 pad; s32 b; s32 c; u8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg02290F6C;
/* One row of the list (50 of them, allocated by 022921BC) */
typedef struct {
    s32 f0; u16 f4; u8 pad6[2]; u16 *w8; s32 fc; void *w10; u16 h14; s8 f16; s8 f17;
} Ent02290DCC;
/* The task object of 02291294 */
typedef struct {
    u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 state; s32 w20; s32 w24; u8 pad28[4]; s32 f2c; void *w30;
    u8 f34; u8 f35; s8 f36; u8 f37; s8 f38; u8 b39; u8 b3a; u8 pad3b; s32 w3c; s32 w40; s16 h44; s16 h46; s16 h48;
    u8 pad4a[2]; Ent02290DCC *w4c; s32 w50; s32 w54; s32 w58; s32 w5c; u16 h60;
} Obj02290DCC;
typedef struct { u16 w[4]; } Words4;
typedef struct { u16 v; u16 h[7]; } T02298834;
static inline int Eq22(void *a, void *b) { return a == b; } /* fo153 */
static inline s32 ilog2(s32 x)
{
    s32 r;
    asm { clz x, x }
    r = 31 - x;
    return r;
}
/* Own data: .rodata 0x02297E80 (ten objects, 0x38 bytes; the compiler reaches all of them from the address of the first:
 * as one struct 02291294 copies its two boxes in another order, 20 words), .data 0x02298834, .bss 0x02298B48.
 * The compiler sorts them by size; among equal sizes this order gives the ROM's, it is not proven to be the original's. */
const Box8 g_02297e88 = { 3, 5, 24, 2 };    /* the six list rows on the touch screen */
const Box8 g_02297e8c = { 17, 5, 10, 2 };   /* note */
const Rect16 g_02297ea8 = { 5, 5, 27, 12 };
const Box8 g_02297e84 = { 2, 1, 3, 2 };     /* menu text */
const Box8 g_02297e94 = { 5, 5, 8, 2 };     /* name */
const Box8 g_02297e90 = { 13, 5, 4, 2 };    /* value */
const Rect16 g_02297ea0 = { 0, 8, 7, 10 };
const Box8 g_02297e80 = { 23, 7, 5, 2 };    /* the four menu rows on the touch screen */
const Words4 g_02297e98 = { { 323, 324, 325, 326 } };   /* menu text numbers */
const Rect16 g_02297eb0 = { 10, 2, 5, 2 };
T02298834 g_02298834[18] = {
    { 241, { 128, 96, 3, 256, 1, 0xffff, 0 } },
    { 366, { 8, 192, 4, 256, 0, 1, 0 } },
    { 374, { 28, 144, 4, 256, 0, 1, 0 } },
    { 351, { 24, 40, 4, 256, 0, 0xffff, 0 } },
    { 351, { 216, 40, 4, 256, 2, 0xffff, 0 } },
    { 353, { 120, 32, 4, 256, 0, 0xffff, 0 } },
    { 353, { 120, 136, 4, 256, 1, 0xffff, 0 } },
    { 348, { 232, 32, 4, 256, 0, 0xffff, 0 } },
    { 249, { 24, 40, 6, 256, 0, 1, 0 } },
    { 249, { 24, 56, 6, 256, 0, 1, 0 } },
    { 249, { 24, 72, 6, 256, 0, 1, 0 } },
    { 249, { 24, 88, 6, 256, 0, 1, 0 } },
    { 249, { 24, 104, 6, 256, 0, 1, 0 } },
    { 249, { 24, 120, 6, 256, 0, 1, 0 } },
    { 351, { 188, 999, 4, 0, 0, 0xffff, 0 } },
    { 351, { 220, 999, 4, 0, 2, 0xffff, 0 } },
    { 552, { 208, 214, 5, 0, 0, 0xffff, 0 } },
    { 553, { 208, 214, 5, 0, 0, 0xffff, 0 } }
};
/* The task id */
s32 g_02298b48;

/* Own functions (the others stand in ov06.h) */
Obj02290DCC *func_ov06_02290DCC(void);
void func_ov06_02290F6C(Obj02290DCC *o);
void func_ov06_022911A4(void);
s8 func_ov06_02292188(SaveFarm *p);
void func_ov06_022921BC(Obj02290DCC *o);
void func_ov06_02292380(Obj02290DCC *o);
void func_ov06_022923D0(Obj02290DCC *o, s32 mode);
void func_ov06_0229249C(Obj02290DCC *o);
s32 func_ov06_02292818(Obj02290DCC *o, u32 flags);
s32 func_ov06_0229298C(Obj02290DCC *o);
s32 func_ov06_02292BF0(Ent02290DCC *a, Ent02290DCC *b);
s32 func_ov06_02292CB8(Ent02290DCC *a, Ent02290DCC *b);
s32 func_ov06_02292D4C(Ent02290DCC *a, Ent02290DCC *b);

/* 0x02290DCC */
Obj02290DCC *func_ov06_02290DCC(void)
{
    if (g_02298b48 != 0) {
        return sub_02082478(g_02298b48);
    }
    return 0;
}

/* 0x02290DF0 */
void func_ov06_02290DF0(void *a, s32 b, s32 c)
{
    Obj02290DCC *o = sub_02082320(func_ov06_02291294, 0x110);
    o->f10 = func_ov06_022911A4;
    o->w30 = a;
    o->w20 = 0;
    o->w24 = 1;
    sub_0204e864(&o->f34, &o->f35);
    o->f2c = 0;
    o->f36 = -1;
    o->f37 = 0xFF;
    o->f38 = -1;
    o->b39 = 0xFF;
    o->b3a = 0xFF;
    o->w4c = 0;
    o->w50 = 0;
    o->w3c = -1;
    o->w40 = b;
    if (b >= 2) {
        o->w40 = 2;
    } else if (b <= 0) {
        o->w40 = 0;
    }
    func_ov06_02290F6C(o);
    g_02298b48 = sub_020824b8(o);
}

/* 0x02290EA8 */
void func_ov06_02290EA8(void)
{
    if (g_02298b48 != 0) {
        sub_020823e8(g_02298b48);
    }
}

/* 0x02290EC8 */
s32 func_ov06_02290EC8(void)
{
    return g_02298b48 == 0;
}

/* 0x02290EE4 */
s32 func_ov06_02290EE4(void)
{
    return func_ov06_02290DCC()->w20;
}

/* 0x02290EF4 */
s32 func_ov06_02290EF4(void)
{
    Obj02290DCC *p = func_ov06_02290DCC();
    if (p->w4c == 0) {
        return -1;
    }
    if (p->w50 == 0) {
        return -1;
    }
    return p->w4c[p->h44].f4;
}

/* 0x02290F30 */
s32 func_ov06_02290F30(void)
{
    Obj02290DCC *p = func_ov06_02290DCC();
    if (p->w4c == 0) {
        return 0;
    }
    return p->w4c[p->h44].f0;
}

/* 0x02290F5C */
s32 func_ov06_02290F5C(void)
{
    return func_ov06_02290DCC()->w40;
}

/* 0x02290F6C */
void func_ov06_02290F6C(Obj02290DCC *o)
{
    Cfg02290F6C c1;
    Cfg02290F6C c2;
    Cfg02290F6C c3;
    o->state = 0;
    o->h44 = 0;
    o->h46 = 0;
    o->h48 = 0;
    o->f36 = sub_0204e95c(0x99, -1, 8);
    c1.a = 3;
    c1.b = 0;
    c1.c = 0;
    c1.d = o->f36;
    c1.e = 0;
    c1.f = 0;
    c1.g = 0x20;
    c1.h = 0x18;
    c1.i = 0;
    c1.j = 0;
    c1.k = 0xffff;
    c1.l = 0x108;
    c1.m = 0xffff;
    c1.n = 0;
    o->f37 = sub_0204f510(&c1);
    o->f38 = sub_0204ed50(0x9f, -1, 0xb);
    c2.a = 0xd;
    c2.b = 0x26;
    c2.c = 6;
    c2.d = o->f38;
    c2.e = 0;
    c2.f = 8;
    c2.g = 7;
    c2.h = 10;
    c2.i = 0;
    c2.j = 0;
    c2.k = 0x40;
    c2.l = 0xffff;
    c2.m = 0xffff;
    c2.n = 0;
    o->b39 = sub_0204f510(&c2);
    c3.a = 0xd;
    c3.b = 0xe;
    c3.c = 0x1b;
    c3.d = o->f38;
    c3.e = 0;
    c3.f = 0;
    c3.g = 0x11;
    c3.h = 6;
    c3.i = 0;
    c3.j = 0;
    c3.k = 0x10;
    c3.l = 0xffff;
    c3.m = 0xffff;
    c3.n = 0;
    o->b3a = sub_0204f510(&c3);
    o->w3c = sub_020cf314(g_02298834, 0x12, 0, 1);
    func_ov06_022921BC(o);
    func_ov06_022923D0(o, o->w40);
    func_ov06_0229249C(o);
    sub_020cfc44(o->w3c, 2, o->w40, 1);
    if (o->w50 == 0) {
        sub_020cfe24(o->w3c, 3, 999, 0);
        sub_020cfe24(o->w3c, 4, 999, 0);
        sub_020cfe24(o->w3c, 5, 999, 0);
        sub_020cfe24(o->w3c, 6, 999, 0);
    }
}

/* 0x022911A4 */
void func_ov06_022911A4(void)
{
    Obj02290DCC *o = sub_0208245c();
    if (o->w3c >= 0) {
        sub_020cf6bc(o->w3c);
    }
    if (o->f37 != 0xff) {
        sub_0204f99c(o->f37);
        o->f37 = 0xff;
    }
    if (o->f36 >= 0) {
        sub_0204f4a4(o->f36);
        o->f36 = -1;
    }
    if (o->b39 != 0xff) {
        sub_0204f99c(o->b39);
        o->b39 = 0xff;
    }
    if (o->b3a != 0xff) {
        sub_0204f99c(o->b3a);
        o->b3a = 0xff;
    }
    if (o->f38 >= 0) {
        sub_0204f4a4(o->f38);
        o->f38 = -1;
    }
    sub_0204a984(o->f34, 0, 0, 0x20, 0x18, 0);
    sub_0204a984(o->f35, 0, 0, 0x20, 0x18, 0);
    func_ov06_02292380(o);
    g_02298b48 = 0;
}

/* 0x02291294 */
void func_ov06_02291294(void)
{
    Obj02290DCC *o;
    s32 flags;
    s32 d;
    s32 v;
    s32 r;
    s16 q;
    s16 oh48;
    s16 oh46;
    s16 oh44;
    s32 o58;
    s32 hit;
    s32 id;
    u32 y;
    u32 x;

    o = func_ov06_02290DCC();
    flags = 0;
    o->w20 = 0;
    if (o->w24 != 1) {
        return;
    }
    if (o->w50 <= 6) {
        sub_020cfd94(o->w3c, 7);
    } else {
        sub_020cfd04(o->w3c, 7);
    }

    switch (o->state) {
    case 0:
        if (o->w50 == 0) {
            o->state = 10;
            return;
        }
        oh48 = o->h48;
        oh46 = o->h46;
        oh44 = o->h44;
        if (sub_0208113c() != 0) {
            x = sub_0208118c();
            y = sub_0208119c();
            hit = sub_020ccd2c(g_02297e88, 6, x, y);
            if (o->w50 < 6) {
                if (hit >= o->w50) {
                    hit = -1;
                }
            }
            if (sub_0208114c() != 0) {
                switch ((s32)sub_020cfb40(o->w3c, -1, x, y)) {
                case 0:
                case 3:
                case 4:
                    break;
                case 1:
                    flags |= 2;
                    break;
                case 2:
                    flags |= 4;
                    break;
                case 5:
                    if (o->h46 > 0) {
                        o->h46--;
                        flags |= 0x200;
                        o->h44--;
                    }
                    break;
                case 6:
                    if (o->h46 < o->w50 - 6) {
                        o->h46++;
                        flags |= 0x200;
                        o->h44++;
                    }
                    break;
                case -1:
                    if (o->h44 == o->h46 + hit) {
                        flags |= 1;
                    }
                    break;
                default:
                    break;
                }
            }
            if (flags == 0 && hit >= 0) {
                flags |= 0x100;
                o->h44 = (s16)(o->h46 + hit);
            }
            if (flags == 0 && o->w50 > 6 && x >= 0xe8 && x <= 0xf8 && y >= 0x20 && y <= 0x90) {
                hit = o->w50 - 6;
                x = sub_02028090(0x42c00000, sub_02028540(hit));
                q = (s16)sub_020284cc(sub_02028090(sub_02028540(y - 0x28), x));
                if (q < 0) {
                    q = 0;
                }
                if (q > hit) {
                    q = (s16)hit;
                }
                d = o->h44 - o->h46;
                flags |= 0x200;
                o->h46 = q;
                o->h44 = (s16)(q + d);
            }
        } else {
            if (sub_02080abc() & 1) {
                flags |= 1;
            } else if (sub_02080abc() & 2) {
                flags |= 2;
            } else if (sub_02080abc() & 0x400) {
                flags |= 4;
            } else if (sub_020ccbdc(0x40, o->h44 == 0)) {
                flags |= 8;
            } else if (sub_020ccbdc(0x80, o->h44 == o->w50 - 1)) {
                flags |= 0x10;
            } else if (sub_02080aec() & 0x20) {
                flags |= 0x20;
            } else if (sub_02080aec() & 0x10) {
                flags |= 0x40;
            }
        }

        if (o->w30 == 0) {
            flags &= ~1;
        }
        if (flags & 2) {
            sub_0204bfa4(3);
            o->w20 = 4;
            return;
        }
        if (flags & 4) {
            o->w40 = (o->w40 + 1) % 3;
            if (o->w4c != 0 && o->w50 > 1) {
                func_ov06_022923D0(o, o->w40);
                func_ov06_0229249C(o);
                flags |= 0x80;
                sub_020cfc44(o->w3c, 2, o->w40, 1);
                sub_0204bfa4(0xe);
            }
        } else if (flags & 1) {
            if (o->w4c[o->h44].h14 == 0x80) {
                sub_0204bfa4(1);
                sub_020cfc44(o->w3c, 3, 1, 1);
                sub_020cfc44(o->w3c, 4, 3, 1);
                sub_020cfd94(o->w3c, 1);
                sub_020cfd94(o->w3c, 2);
                o->state = 1;
                return;
            }
            sub_0204bfa4(4);
        }

        if (flags != 0) {
            if (flags & 8) {
                o->h44 = (s16)((o->h44 + o->w50 - 1) % o->w50);
            } else if (flags & 0x10) {
                o->h44 = (s16)((o->h44 + o->w50 + 1) % o->w50);
            } else if (flags & 0x20) {
                if (o->w50 <= 6) {
                    if (o->h44 != 0) {
                        o->h44 = 0;
                    }
                } else {
                    d = o->h44 - o->h46;
                    if (o->h46 == 0) {
                        d = 0;
                    } else {
                        o->h46 = (s16)(o->h46 - 6);
                        if (o->h46 < 0) {
                            o->h46 = 0;
                        }
                    }
                    o->h44 = (s16)(o->h46 + d);
                }
            } else if (flags & 0x40) {
                if (o->w50 <= 6) {
                    if (o->h44 != o->w50 - 1) {
                        o->h44 = (s16)(o->w50 - 1);
                    }
                } else {
                    d = o->h44 - o->h46;
                    if (o->h46 == o->w50 - 6) {
                        d = 5;
                    } else {
                        o->h46 = (s16)(o->h46 + 6);
                        if (o->h46 >= o->w50 - 6) {
                            o->h46 = (s16)(o->w50 - 6);
                        }
                    }
                    o->h44 = (s16)(o->h46 + d);
                }
            }

            if (o->h44 < o->h46 || o->h44 >= o->h46 + 6) {
                if (o->h44 < o->h46) {
                    o->h46 = o->h44;
                } else if (o->h44 >= o->h46 + 6) {
                    o->h46 = (s16)(o->h44 - 5);
                }
            }

            if (o->h44 < o->h46 || o->h44 >= o->h46 + 6) {
                if (o->h44 < o->h46) {
                    o->h48 = 0;
                } else if (o->h44 >= o->h46 + 6) {
                    o->h48 = 5;
                }
            } else {
                o->h48 = (s16)(o->h44 - o->h46);
            }

            if (oh48 != o->h48) {
                sub_020cfec4(o->w3c, 3, o->h48 * 16 + 0x28, 1);
                sub_020cfec4(o->w3c, 4, o->h48 * 16 + 0x28, 1);
            }
            if (oh46 != o->h46 || (flags & 0x200)) {
                func_ov06_0229249C(o);
            }
            if (!(oh48 == o->h48 && oh44 == o->h44)) {
                sub_0204bfa4(0);
            }

            r = o->w50;
            if (r > 6) {
                v = sub_020285d0(0x42c00000, sub_02028540(o->h46));
                sub_020cfec4(o->w3c, 7, sub_020284cc(sub_02028090(v, sub_02028540(r - 6))) + 0x20, 1);
            }
        }

        if (o->h46 == 0) {
            sub_020cfd94(o->w3c, 5);
        } else {
            sub_020cfd04(o->w3c, 5);
        }
        if (o->h46 >= o->w50 - 6) {
            sub_020cfd94(o->w3c, 6);
        } else {
            sub_020cfd04(o->w3c, 6);
        }
        return;

    case 1:
        o->w54 = 0;
        if (o->w30 == 0) {
            o->w54 = 3;
        } else if (o->w4c[o->h44].w10 == 0) {
            o->w54 = 2;
        } else {
            o->w54 = 5;
        }
        o->w58 = func_ov06_02292818(o, o->w54);
        o->w5c = func_ov06_0229298C(o);
        sub_0204fc2c(o->b39, 0x16, 6, 4, 4);
        if (o->w30 != 0) {
            sub_0204fc2c(o->b3a, 0xe, 0x13, 2, 2);
        }
        o->state = 2;
        return;

    case 2:
        if (sub_0204fc64(o->b39) == 1) {
            return;
        }
        if (sub_0204fc64(o->b3a) == 1) {
            return;
        }
        sub_020cfe24(o->w3c, 0xe, 0xbc, 0);
        sub_020cfe24(o->w3c, 0xf, 0xdc, 0);
        sub_020cfec4(o->w3c, 0xe, o->w58 * 16 + 0x38, 0);
        sub_020cfec4(o->w3c, 0xf, o->w58 * 16 + 0x38, 0);
        sub_020cfec4(o->w3c, 0x10, o->w5c == 1 ? 0x96 : 0xd6, 0);
        sub_020cfec4(o->w3c, 0x11, o->w5c == 2 ? 0x96 : 0xd6, 0);
        o->state = 3;
        return;

    case 3:
        o58 = o->w58;
        if (sub_0208113c() != 0) {
            x = sub_0208118c();
            y = sub_0208119c();
            hit = sub_020ccd2c(g_02297e80, 4, x, y);
            if (sub_0208114c() != 0) {
                if (hit == o->w58) {
                    flags |= 1;
                }
            }
            if (flags == 0 && hit >= 0) {
                o->w58 = hit;
                flags |= 0x100;
            }
        } else {
            if (sub_020ccbdc(0x40, o->w58 == 0)) {
                o->w58 = (o->w58 + 3) % 4;
                flags |= 0x100;
            } else if (sub_020ccbdc(0x80, o->w58 == 3)) {
                flags |= 0x100;
                o->w58 = (o->w58 + 5) % 4;
            } else if (sub_02080abc() & 2) {
                flags |= 2;
            } else if (sub_02080abc() & 1) {
                flags |= 1;
            }
        }
        if (flags & 1) {
            if (o->w54 & (1 << o->w58)) {
                flags &= ~1;
            }
        }
        if (flags & 3) {
            sub_020cfec4(o->w3c, 0xe, 0x3e7, 0);
            sub_020cfec4(o->w3c, 0xf, 0x3e7, 0);
            sub_0204fbf8(o->b39, 0x26, 6);
            sub_0204fbf8(o->b3a, 0xe, 0x1b);
            sub_020cfec4(o->w3c, 0x10, 0xd6, 0);
            sub_020cfec4(o->w3c, 0x11, 0xd6, 0);
            sub_0204bfa4(3);
        }
        if (flags & 0x100) {
            sub_020cfec4(o->w3c, 0xe, o->w58 * 16 + 0x38, 1);
            sub_020cfec4(o->w3c, 0xf, o->w58 * 16 + 0x38, 1);
        } else if (flags & 2) {
            sub_0204bfa4(3);
            o->state = 8;
        } else if (flags & 1) {
            sub_0203db84(0, o->w4c[o->h44].w8);
            sub_0204bfa4(1);
            if (o->w58 == 0) {
                id = 0x147;
                if (o->w5c == 2) {
                    sub_0204bfa4(4);
                    sub_0202c1a8(0x14e, 1, 0, 0xc, 7, 2);
                    o->state = 8;
                    return;
                }
            } else if (o->w58 == 1) {
                id = 0x148;
            } else if (o->w58 == 2) {
                id = 0x149;
            } else if (o->w58 == 3) {
                o->state = 8;
                return;
            }
            sub_0202c1a8(id, 1, 0, 0xc, 7, 0);
            o->state = 4;
        }
        if (o58 != o->w58) {
            sub_0204bfa4(0);
        }
        return;

    case 4:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r < 0) {
            return;
        }
        sub_0202cb34();
        switch (r) {
        case 0:
            if (o->w58 == 2) {
                o->state = 5;
                return;
            }
            if (o->w58 == 0) {
                o->h60 = 0x14b;
                o->state = 7;
                return;
            }
            if (o->w58 != 1) {
                return;
            }
            o->h60 = 0x14c;
            o->state = 7;
            return;
        case 1:
            sub_0202cb34();
            o->state = 8;
            return;
        }
        return;

    case 5:
        sub_0203db84(0, o->w4c[o->h44].w8);
        sub_0202c1a8(0x14a, 1, 0, 0xc, 7, 0);
        o->state = 6;
        return;

    case 6:
        if (sub_0202cbf8() == 1) {
            return;
        }
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r < 0) {
            return;
        }
        sub_0202cb34();
        if (r != 0) {
            if (r == 1) {
                o->state = 8;
            }
            return;
        }
        o->h60 = 0x14d;
        o->state = 7;
        return;

    case 7:
        sub_0203db84(0, o->w4c[o->h44].w8);
        sub_0202c1a8(o->h60, 1, 0, 0xc, 7, 2);
        o->state = 9;
        return;

    case 8:
        if (sub_0202cbc4() < 0) {
            return;
        }
        sub_0202cb34();
        sub_020cfc44(o->w3c, 3, 0, -1);
        sub_020cfc44(o->w3c, 4, 2, -1);
        sub_020cfd04(o->w3c, 1);
        sub_020cfd04(o->w3c, 2);
        o->state = 0;
        return;

    case 9:
        if (sub_0202cbc4() < 0) {
            return;
        }
        sub_0202cb34();
        switch (o->h60) {
        case 0x14b:
            o->w20 = 1;
            break;
        case 0x14c:
            o->w20 = 2;
            break;
        case 0x14d:
            o->w20 = 3;
            break;
        }
        o->state = 12;
        return;

    case 10:
        sub_0204bfa4(4);
        sub_0202c1a8(0x14f, 1, 0, 0xc, 7, 2);
        o->state = 11;
        return;

    case 11:
        if (sub_0202cbc4() < 0) {
            return;
        }
        sub_0202cb34();
        o->w20 = 4;
        o->state = 12;
        return;
    }
}

/* 0x02292188 */
s8 func_ov06_02292188(SaveFarm *p)
{
    s32 i;
    SaveFarm *e = g_021357C8.farms;
    for (i = 0; i < 4; i++) {
        if (e == p) {
            return i;
        }
        e++;
    }
    return -1;
}

/* 0x022921BC */
void func_ov06_022921BC(Obj02290DCC *o)
{
    Ent02290DCC *p;
    s32 i;
    s32 n;
    o->w50 = 0;
    p = sub_020c6d68(g_0218EA0C, 0x4b0, 4);
    if (p != 0) {
        sub_020807b4();
    }
    n = sub_0202a5f4();
    if (n != 0) {
        u32 v;
        v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    i = 0;
    o->w4c = p;
    do {
        o->w4c[i].f0 = 0;
        i++;
    } while (i < 0x32);
    n = 0;
    do {
        o->w4c[n].f0 = g_021357C8.items[n].id;
        if (o->w4c[n].f0 == 0) {
            break;
        }
        o->w4c[n].f4 = g_021357C8.items[n].kind;
        o->w4c[n].w8 = sub_0203defc(sub_020ce934(o->w4c[n].f4));
        o->w4c[n].fc = sub_020ce964(o->w4c[n].f4);
        o->w4c[n].w10 = sub_020cda0c(o->w4c[n].f0);
        if (o->w4c[n].w10 == 0 || Eq22(o->w4c[n].w10, o->w30)) {
            o->w4c[n].h14 = 0x80;
        } else {
            o->w4c[n].h14 = 0x40;
        }
        if (o->w30 == 0) {
            o->w4c[n].h14 = 0x80;
        }
        o->w4c[n].f16 = func_ov06_02292188(o->w4c[n].w10);
        o->w4c[n].f17 = func_ov06_02292188(o->w30);
        n++;
        o->w50 = o->w50 + 1;
    } while (n < 0x32);
    o->h44 = 0;
    o->h46 = 0;
    o->h48 = 0;
}

/* 0x02292380 */
void func_ov06_02292380(Obj02290DCC *o)
{
    Ent02290DCC *p = o->w4c;
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218EA0C, p);
        o->w4c = 0;
    }
    o->w50 = 0;
    o->h44 = 0;
    o->h46 = 0;
    o->h48 = 0;
}

/* 0x022923D0 */
void func_ov06_022923D0(Obj02290DCC *o, s32 mode)
{
    s32 d, q;
    Ent02290DCC *p;
    void *work;
    s32 n;
    if (o->w50 == 0) {
        return;
    }
    n = 50;
    if (ilog2(n) <= 0) {
        d = 4;
    } else {
        d = (ilog2(n) + 1) * 4 * 2;
    }
    work = sub_0204a05c(d);
    p = o->w4c;
    q = o->w50;
    switch (mode) {
    case 0:
        sub_020194ec(p, q, 0x18, func_ov06_02292BF0, work);
        break;
    case 1:
        sub_020194ec(p, q, 0x18, func_ov06_02292CB8, work);
        break;
    case 2:
        sub_020194ec(p, q, 0x18, func_ov06_02292D4C, work);
        break;
    }
}

/* 0x0229249C */
/* Draws one page (6 rows) of the list: name, value and an optional third text per row, with the row icons. */
void func_ov06_0229249C(Obj02290DCC *o)
{
    Box8 name = g_02297e94;
    Box8 value = g_02297e90;
    Box8 note = g_02297e8c;
    u16 buf[8];
    s32 i;
    u16 tile = 0;
    s32 top;
    u16 *str;

    sub_0204ff5c(o->f37, o->f36, g_02297ea8, 5, 5);
    if (o->w4c == 0) {
        return;
    }
    top = o->h46;
    for (i = 0; i < 6 && top + i < o->w50; i++) {
        if (o->w4c[top + i].f0 == 0) {
            break;
        }
        sub_02051a04(o->f37, name.x, name.y, name.w, name.h, o->w4c[top + i].w8, tile, 8, 3, 2, o->w4c[top + i].h14);
        tile += name.w * name.h;

        str = sub_0203da18(o->w4c[top + i].fc, buf, 0);
        str[0] = 0x26;
        str[1] = 0xffff;
        sub_02051a04(o->f37, value.x, value.y, value.w, value.h, buf, tile, 8, 3, 2, o->w4c[top + i].h14 | 0xa);
        tile += value.w * value.h;

        sub_02007528(buf, 0, sizeof(buf));
        buf[0] = 0;
        buf[1] = 0xffff;
        if (o->w4c[top + i].w10 != 0) {
            str = sub_020cd308(o->w4c[top + i].w10);
            sub_020cfc44(o->w3c, i + 8, 1, 1);
            sub_020cfe24(o->w3c, i + 8, 0x18, 0);
        } else {
            str = buf;
            sub_020cfc44(o->w3c, i + 8, 0, 1);
            sub_020cfe24(o->w3c, i + 8, 0x18, 0);
        }
        if (str != 0) {
            sub_02051a04(o->f37, note.x, note.y, note.w, note.h, str, tile, 8, 3, 2, o->w4c[top + i].h14 | 8);
        }
        tile += note.w * note.h;

        name.y += name.h;
        value.y += value.h;
        note.y += note.h;
    }
    for (; i < 6; i++) {
        sub_020cfe24(o->w3c, i + 8, 999, 0);
    }
}

/* 0x02292818 */
s32 func_ov06_02292818(Obj02290DCC *o, u32 flags)
{
    Box8 box = g_02297e84;
    Words4 text = g_02297e98;
    u16 sum;
    s32 i;
    sum = 0;
    sub_0204ffe4(o->b39, o->f38, g_02297ea0, 0, 0);
    for (i = 0; i < 4; i++) {
        s32 fl;
        if (flags & (1 << i)) {
            fl = 0x40;
        } else {
            fl = 0x80;
        }
        sub_020517e8(o->b39, box.x, box.y, box.w, box.h, sub_0203deb4(text.w[i]), sum, 0xb, 3, 2, fl);
        box.y += box.h;
        sum = box.w * box.h + sum;
    }
    {
        s32 r = 0;
        if (flags & 1) {
            r = 1;
            if (flags & 2) {
                r = 2;
                if (flags & 4) {
                    r = 3;
                    if (flags & 8) {
                        r = 0;
                    }
                }
            }
        }
        return r;
    }
}

/* 0x0229298C */
/* off = first tile of the next text in the window: each text takes width * height tiles (7 * 2, then 2 * 2: the fourth
 * and fifth argument of 020517E8, which stores them as width and height of the text, the seventh as its first tile). The ROM keeps it as a variable (+0x140 add r0, r6, #14, narrowed to u16; +0x1ec add
 * r1, r6, #4): "off += n" on the u16 gives that, "off = off + n" is folded to a constant. The attribute aligned(4) in src's
 * version is not needed. */
s32 func_ov06_0229298C(Obj02290DCC *o)
{
    u16 *buf;
    u16 off;
    u16 color;
    u32 a;
    u32 b;
    s32 m;
    u16 *p;

    buf = sub_0204a05c(0x20);
    off = 0;
    if (o->w30 == 0) {
        return 0;
    }
    a = sub_020cda84(o->w30, g_021357C8.items);
    b = sub_020cda6c(o->w30);
    if (o->w4c[o->h44].w10 == 0) {
        m = 1;
    } else if (o->w4c[o->h44].w10 == o->w30) {
        m = 2;
    } else {
        m = 0;
    }
    if (m == 1) {
        a += sub_020ce964(o->w4c[o->h44].f4);
    } else if (m == 2) {
        a -= sub_020ce964(o->w4c[o->h44].f4);
    }
    sub_0204ffe4(o->b3a, o->f38, g_02297eb0, 1, 2);
    sub_020517e8(o->b3a, 2, 2, 7, 2, sub_0203deb4(0x150), off, 0xb, 3, 2, 0x80);
    off += 7 * 2;
    p = sub_0203d86c(a, 2, buf, 0);
    *p = 0xffff;
    color = 0x80;
    if (m == 1) {
        if (a > b) {
            color = 0x20;
        }
    } else if (m == 2) {
        if (a < b) {
            color = 0x400;
        }
    }
    sub_020517e8(o->b3a, 0xa, 2, 2, 2, buf, off, 0xb, 3, 2, color | 2);
    *buf = 0xb;
    p = sub_0203d86c(b, 2, buf + 1, 0);
    *p = 0xffff;
    off += 2 * 2;
    sub_020517e8(o->b3a, 0xc, 2, 3, 2, buf, off, 0xb, 3, 2, 0x82);
    if (m == 1) {
        return (a > b) ? 2 : 1;
    }
    return 0;
}

/* 0x02292BF0 */
s32 func_ov06_02292BF0(Ent02290DCC *a, Ent02290DCC *b)
{
    s8 y;
    s8 x;
    s32 r;
    s32 u;
    s32 w;
    x = a->f16;
    y = a->f17;
    if (x == -1 && b->f16 != -1) {
        return 1;
    }
    if (x != -1 && b->f16 == -1) {
        return -1;
    }
    if (y >= 0) {
        if (x == y && b->f16 != y) {
            return -1;
        }
        if (x != y && b->f16 == y) {
            return 1;
        }
    }
    if (x > b->f16) {
        return 1;
    }
    if (x < b->f16) {
        return -1;
    }
    u = b->fc;
    w = a->fc;
    if (w > u) {
        return -1;
    }
    if (w < u) {
        return 1;
    }
    r = sub_020ccf04(a->w8, b->w8);
    if (r == 0) {
        r = 0;
    }
    return r;
}

/* 0x02292CB8 */
s32 func_ov06_02292CB8(Ent02290DCC *a, Ent02290DCC *b)
{
    s32 r;
    s8 c;
    if (a->fc > b->fc) {
        return -1;
    }
    if (a->fc < b->fc) {
        return 1;
    }
    r = sub_020ccf04(a->w8, b->w8);
    if (r != 0) {
        return r;
    }
    c = a->f16;
    if (c == -1 && b->f16 != -1) {
        return 1;
    }
    if (c != -1 && b->f16 == -1) {
        return -1;
    }
    if (c > b->f16) {
        return 1;
    }
    return -(c < b->f16);
}

/* 0x02292D4C */
s32 func_ov06_02292D4C(Ent02290DCC *a, Ent02290DCC *b)
{
    s32 r = sub_020ccf04(a->w8, b->w8);
    s8 p;
    if (r != 0) {
        return r;
    }
    p = a->f16;
    if (p == -1 && b->f16 != -1) {
        return 1;
    }
    if (p != -1 && b->f16 == -1) {
        return -1;
    }
    if (p > b->f16) {
        return 1;
    }
    return -(p < b->f16);
}

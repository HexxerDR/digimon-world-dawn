/* Merged source file: arm9 0x02058908-0x020592D4, 27 functions, with the file's own table.
 * Written from src/arm9/func_<ADDR>.c; functions are in ROM order.
 *   .bss    0x0216CF6C size 0x2C00: 256 entries of 0x2C bytes
 * 0x02058B9C and 0x02058C64 clear y.h.lo twice and never x.h.lo: the ROM does that too. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"
#include "shared/arm9_args.h"

typedef struct {
    s32 c;
    s32 d;
} S02058F78;

/* One entry of the 256 at 0x0216CF6C: a sprite (GUESS) with its pending changes. */
typedef struct {
    u32 flags;       /* 0x00 */
    u32 index;       /* 0x04 */
    u16 h8;          /* 0x08 */
    u8 padA[2];
    s32 id;          /* 0x0C */
    u16 h10;         /* 0x10 */
    u16 h12;         /* 0x12 */
    Split32 x;       /* 0x14 */
    Split32 y;       /* 0x18 */
    S02058F78 speed; /* 0x1C: added to x, y */
    u16 h24;         /* 0x24: frames left */
    u16 h26;         /* 0x26: frames to wait */
    u8 b28;          /* 0x28 */
    u8 b29;          /* 0x29 */
    u16 h2a;         /* 0x2A */
} Obj0216CF6C;

/* .bss */
Obj0216CF6C g_arm9_0216CF6C[0x100];

s32 func_arm9_02058DCC(s32 id);
Obj0216CF6C *func_arm9_02058E64(s32 x);
u8 *func_arm9_0205911C(s32 a);
void func_arm9_02059154(Obj0216CF6C *o);
void func_arm9_0205924C(Obj0216CF6C *p);
void func_arm9_02059270(Obj0216CF6C *o);
void func_arm9_0205929C(Obj0216CF6C *p);
void func_arm9_020592B8(Obj0216CF6C *p);

static inline s32 Used(Obj0216CF6C *p)
{
    s32 r;
    if (p->flags & 1) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

/* 0x02058908 */
void func_arm9_02058908(void)
{
    s32 i;
    s32 done;
    Obj0216CF6C *p;

    p = g_arm9_0216CF6C;
    for (i = 0; i < 0x100; i++) {
        if (p->flags & 1) {
            done = 0;
            if (p->flags & 4) {
                if (p->h26 != 0) {
                    p->h26 = p->h26 - 1;
                } else {
                    p->x.w = p->x.w + p->speed.c;
                    p->y.w = p->y.w + p->speed.d;
                    if (p->flags & 0x200000) {
                        p->h24 = p->h24 - 1;
                        if (p->h24 == 0) {
                            done = 1;
                            p->flags = p->flags & ~0x200000;
                            if (p->flags & 0x400000) {
                                func_arm9_02058DCC(p->id);
                                p->flags = p->flags & ~0x400000;
                            }
                        }
                    }
                    p->flags = p->flags | 0x100000;
                }
            }
            if (p->flags & 0x20000) {
                p->flags = p->flags & ~0x20000;
                func_arm9_02059154(p);
            }
            if (p->flags & 0x10000) {
                p->flags = p->flags & ~0x10000 | 0x20000;
            } else {
                if (p->flags & 0x100000) {
                    if (p->flags & 0x80000000) {
                        sub_0207c3c8(p->id - 0x80, p->x.h.hi, p->y.h.hi);
                    } else {
                        sub_0207c37c(p->id, p->x.h.hi, p->y.h.hi);
                    }
                    p->flags = p->flags & ~0x100000;
                }
                if (p->flags & 0x1000000) {
                    func_arm9_0205924C(p);
                    p->flags = p->flags & ~0x1000000;
                }
                if (p->flags & 0x2000000) {
                    func_arm9_02059270(p);
                    p->flags = p->flags & ~0x2000000;
                }
                if (p->flags & 0x4000000) {
                    func_arm9_0205929C(p);
                    p->flags = p->flags & ~0x4000000;
                }
                if (p->flags & 0x8000000) {
                    func_arm9_020592B8(p);
                    p->flags = p->flags & ~0x8000000;
                }
                if (p->flags & 0x40000) {
                    if (p->flags & 0x80000000) {
                        sub_0207c2bc(p->id - 0x80, 0x10);
                    } else {
                        sub_0207c284(p->id, 0x10);
                    }
                    p->flags = p->flags & ~0x40000 | 2;
                }
                if (p->flags & 0x80000) {
                    if (p->flags & 0x80000000) {
                        sub_0207c1e8(p->id - 0x80, 0x10);
                    } else {
                        sub_0207c1b4(p->id, 0x10);
                    }
                    p->flags = p->flags & ~0x80000;
                    p->flags = p->flags & ~2;
                }
            }
            if (done == 1) {
                p->flags = p->flags & ~4;
            }
        }
        p++;
    }
}

/* 0x02058B74 */
void func_arm9_02058B74(void)
{
    s32 i;
    Obj0216CF6C *p = g_arm9_0216CF6C;

    for (i = 0; i < 0x100; i++) {
        p->flags = 0;
        p->index = i;
        p++;
    }
}

/* 0x02058B9C */
s32 func_arm9_02058B9C(u16 a, s16 b, s16 c, u16 d, u16 e, s32 id)
{
    s32 i;
    Obj0216CF6C *p;

    if (id != 0xff && id != 0xfe) {
        if (func_arm9_02058E64(id) != 0) {
            return id;
        }
    }
    p = g_arm9_0216CF6C;
    for (i = 0; i < 0x100; i++) {
        if (Used(p) == 0) {
            p->flags = 0; p->flags |= 1;
            p->h8 = a;
            p->x.h.hi = b;
            p->y.h.lo = 0;
            p->y.h.hi = c;
            p->y.h.lo = 0;
            p->h10 = d;
            p->h12 = e;
            p->b28 = 0;
            p->b29 = 0;
            p->h2a = 0;
            p->id = id;
            p->flags |= 0x90000;
            return i;
        }
        p++;
    }
    return -1;
}

/* 0x02058C64 */
s32 func_arm9_02058C64(u16 a, s16 b, s16 c, u16 d, u16 e, s32 id)
{
    s32 i;
    Obj0216CF6C *p;
    u32 ok;

    p = g_arm9_0216CF6C;
    for (i = 0; i < 0x100; i++) {
        ok = (p->flags & 1) != 0;
        if (ok == 0) {
            p->flags = 0;
            p->flags |= 1;
            p->h8 = a;
            p->x.h.hi = b;
            p->y.h.lo = 0;
            p->y.h.hi = c;
            p->y.h.lo = 0;
            p->h10 = d;
            p->h12 = e;
            p->b28 = 0;
            p->b29 = 0;
            p->h2a = 0;
            p->id = id;
            if (id < 0x80 || id == 0xff) {
                if (p->id != 0xff) {
                    sub_0207a6a4(p->h8, p->x.h.hi, p->y.h.hi, p->h10, p->h12, p->id);
                } else {
                    p->id = sub_0207a944(p->h8, p->x.h.hi, p->y.h.hi, p->h10, p->h12);
                }
            } else {
                if (p->id != 0xfe) {
                    sub_0207a7f0(p->h8, p->x.h.hi, p->y.h.hi, p->h10, p->h12, p->id - 0x80);
                } else {
                    p->id = sub_0207aaa8(p->h8, p->x.h.hi, p->y.h.hi, p->h10, p->h12) + 0x80;
                }
                p->flags |= 0x80000000;
            }
            p->flags |= 0x80000;
            return p->id;
        }
        p++;
    }
    return -1;
}

/* 0x02058DCC */
s32 func_arm9_02058DCC(s32 id)
{
    Obj0216CF6C *p;
    p = func_arm9_02058E64(id);
    if (p != 0) {
        if ((p->flags & 0x80000000) != 0) {
            sub_0207ad14(p->id - 0x80);
            p->flags &= ~1;
            return 1;
        }
        sub_0207ac54(p->id);
        p->flags &= ~1;
        return 1;
    }
    return 0;
}

/* 0x02058E28 */
s32 func_arm9_02058E28(s32 id)
{
    Obj0216CF6C *p;
    p = func_arm9_02058E64(id);
    if (p != 0) {
        if ((p->flags & 0x10000) != 0 || (p->flags & 0x20000) != 0) {
            return 0;
        }
        return 1;
    }
    return 0;
}

/* 0x02058E64 */
Obj0216CF6C *func_arm9_02058E64(s32 x)
{
    s32 i;
    Obj0216CF6C *p;
    p = g_arm9_0216CF6C;
    for (i = 0; i < 0x100; i++) {
        if (p->flags & 1) {
            if (p->id == x) {
                return p;
            }
        }
        p++;
    }
    return 0;
}

/* 0x02058EA4 */
Obj0216CF6C *func_arm9_02058EA4(s32 i) {
    return &g_arm9_0216CF6C[i];
}

/* 0x02058EB8 */
void func_arm9_02058EB8(s32 id) {
    Obj0216CF6C *p = func_arm9_02058E64(id);
    if (p != 0) {
        u32 v = p->flags;
        v = v | 0x40000;
        p->flags = v;
        if ((v & 0x80000) != 0) {
            v = v & ~0x80000;
            p->flags = v;
        }
    }
}

/* 0x02058EE4 */
void func_arm9_02058EE4(s32 idx) {
    Obj0216CF6C *p = &g_arm9_0216CF6C[idx];
    u32 v = p->flags;
    v = v | 0x40000;
    p->flags = v;
    if ((v & 0x80000) != 0) {
        v = v & ~0x80000;
        p->flags = v;
    }
}

/* 0x02058F10 */
void func_arm9_02058F10(s32 id) {
    Obj0216CF6C *p = func_arm9_02058E64(id);
    if (p != 0) {
        u32 v = p->flags;
        v = v | 0x80000;
        p->flags = v;
        if ((v & 0x40000) != 0) {
            v = v & ~0x40000;
            p->flags = v;
        }
    }
}

/* 0x02058F3C */
void func_arm9_02058F3C(s32 x, s16 a, s16 b)
{
    Obj0216CF6C *p;
    p = func_arm9_02058E64(x);
    if (p == 0) {
        return;
    }
    p->x.h.hi = a;
    p->x.h.lo = 0;
    p->y.h.hi = b;
    p->y.h.lo = 0;
    p->flags = p->flags | 0x100000;
}

/* 0x02058F78 */
void func_arm9_02058F78(s32 a, s32 b, Split32 x, Split32 y, u16 e, u16 f)
{
    Obj0216CF6C *p = func_arm9_02058E64(b);
    if (p != 0) {
        p->speed.c = x.w;
        p->speed.d = y.w;
        p->h24 = e;
        p->h26 = f;
        p->flags |= 4;
        if (e < 0xffff)
            p->flags |= 0x200000;
        if (a == 1)
            p->flags |= 0x400000;
    }
}

/* 0x02058FFC */
void func_arm9_02058FFC(s32 param_1, u16 param_2, u16 param_3)
{
    Obj0216CF6C *puVar1;

    puVar1 = func_arm9_02058E64(param_1);
    puVar1->h10 = param_2;
    puVar1->h12 = param_3;
    puVar1->flags = puVar1->flags | 0x1000000;
}

/* 0x02059024 */
void func_arm9_02059024(s32 param_1, u8 param_2)
{
    Obj0216CF6C *puVar1;

    puVar1 = func_arm9_02058E64(param_1);
    if (puVar1 == NULL) {
        return;
    }
    puVar1->b28 = param_2;
    puVar1->flags = puVar1->flags | 0x2000000;
}

/* 0x0205904C */
void func_arm9_0205904C(s32 param_1, u8 param_2)
{
    Obj0216CF6C *p = &g_arm9_0216CF6C[param_1];

    p->b28 = param_2;
    p->flags = p->flags | 0x2000000;
}

/* 0x02059074 */
void func_arm9_02059074(s32 a, u8 b) {
    Obj0216CF6C *p = func_arm9_02058E64(a);
    p->b29 = b;
    p->flags |= 0x4000000;
}

/* 0x02059094 */
void func_arm9_02059094(s32 param_1, u8 param_2)
{
    Obj0216CF6C *p = &g_arm9_0216CF6C[param_1];

    p->b29 = param_2;
    p->flags = p->flags | 0x4000000;
}

/* 0x020590BC */
u16 func_arm9_020590BC(s32 id)
{
    Obj0216CF6C *p = func_arm9_02058E64(id);
    return p->h2a;
}

/* 0x020590CC */
void func_arm9_020590CC(s32 param_1, u16 param_2)
{
    Obj0216CF6C *puVar1;

    puVar1 = func_arm9_02058E64(param_1);
    if (puVar1 == NULL) {
        return;
    }
    puVar1->h2a = param_2;
    puVar1->flags = puVar1->flags | 0x8000000;
}

/* 0x020590F4 */
void func_arm9_020590F4(s32 param_1, u16 param_2)
{
    Obj0216CF6C *p = &g_arm9_0216CF6C[param_1];

    p->h2a = param_2;
    p->flags = p->flags | 0x8000000;
}

/* 0x0205911C */
u8 *func_arm9_0205911C(s32 a)
{
    Obj0216CF6C *p;
    s32 v;
    p = func_arm9_02058E64(a);
    if (p == 0) {
        return 0;
    }
    v = p->id;
    if (a < 0x80) {
        return sub_0207c2f4(v);
    }
    return sub_0207c338(v - 0x80);
}

/* 0x02059154 */
void func_arm9_02059154(Obj0216CF6C *o)
{
    s32 v = o->id;

    if (v < 0x80 || v == 0xff) {
        if (v != 0xff) {
            sub_0207a6a4(o->h8, o->x.h.hi, o->y.h.hi, o->h10, o->h12, v);
        } else {
            o->id = sub_0207a944(o->h8, o->x.h.hi, o->y.h.hi, o->h10, o->h12);
        }
        sub_0207c1b4(o->id, 0x10);
    } else {
        if (v != 0xfe) {
            sub_0207a7f0(o->h8, o->x.h.hi, o->y.h.hi, o->h10, o->h12, v - 0x80);
        } else {
            o->id = sub_0207aaa8(o->h8, o->x.h.hi, o->y.h.hi, o->h10, o->h12) + 0x80;
        }
        o->flags |= 0x80000000;
        sub_0207c1e8(o->id - 0x80, 0x10);
    }
    o->flags &= ~2;
}

/* 0x0205924C */
void func_arm9_0205924C(Obj0216CF6C *p) {
    u8 *q = func_arm9_0205911C(p->id);
    q[0x28] = (u8)p->h10;
    q[0x29] = (u8)p->h12;
}

/* 0x02059270 */
void func_arm9_02059270(Obj0216CF6C *o) {
    if (o->id < 0x80) {
        sub_0207d260(o->id, o->b28);
        return;
    }
    sub_0207d298(o->id - 0x80, o->b28);
}

/* 0x0205929C */
void func_arm9_0205929C(Obj0216CF6C *p0)
{
    u8 *r = func_arm9_0205911C(p0->id);
    r[0x1D] = p0->b29;
}

/* 0x020592B8 */
void func_arm9_020592B8(Obj0216CF6C *p0)
{
    u8 *r = func_arm9_0205911C(p0->id);
    r[0x30] = p0->h2a;
}

/* Merged source file: arm9 0x0205ECC8-0x0205FAF0, 32 functions. No own data.
 * The bag of the save data: items (by id range), the 99 slots of 02139854, the 57 stacks of 02139CF8 and the 131 ids of
 * 02139EC0. */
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
    u8 pad0[2];
    u8 b2;
    u8 b3;
} B_0205F8FC;
typedef struct {
    u8 pad0[0x1a];
    u8 b1a;
    u8 pad1b[0x5b];
    s16 h76;
} C_0205F8FC;
/* a slot of 02139854 as the compare function reads it: the kind with sign */
typedef struct {
    s32 w0;
    s16 h4;
    s16 h6;
    s32 w8;
} S0205FA10;

s32 func_arm9_0205EFFC(void);
s32 func_arm9_0205F034(void);
s32 func_arm9_0205F06C(s32 x);
ItemSlot *func_arm9_0205F0AC(u16 v);
ItemSlot *func_arm9_0205F190(s32 a, s32 b);
ItemSlot *func_arm9_0205F234(s32 key);
s32 func_arm9_0205F294(void);
s32 func_arm9_0205F2CC(u32 a);
BagStack *func_arm9_0205F300(u16 id, s16 n);
s32 func_arm9_0205F4BC(void);
s32 func_arm9_0205F4F4(u32 a);
u16 *func_arm9_0205F528(u16 v);
s32 func_arm9_0205F56C(u32 a);
u32 func_arm9_0205F8FC(s32 a, s32 key);
void func_arm9_0205F960(s32 a);
s32 func_arm9_0205F974(s32 a, ItemSlot *tbl);
s32 func_arm9_0205FA10(S0205FA10 *a, S0205FA10 *b);

static inline s32 ilog2_0205F974(s32 x)
{
    s32 r;
    asm { clz x, x }
    r = 31 - x;
    return r;
}

/* 0x0205ECC8 */
s32 func_arm9_0205ECC8(u16 id, s16 n)
{
    s16 c;
    s32 r;

    c = n;
    if (n == 0) {
        return 0;
    }
    if (n < 0) {
        c *= -1;
    }
    if (id < 0x56) {
        return (s16)(sub_020cde3c(id) == 0);
    }
    if (id >= 0x56 && id < 0x8f) {
        for (; c > 0; c = c - 1) {
            if (n > 0) {
                r = (s32)func_arm9_0205F300(id, 1);
            } else if (n < 0) {
                r = (s32)func_arm9_0205F300(id, -1);
            }
            if (r == 0) {
                return c;
            }
        }
    } else if (id >= 0x8f && id < 0x121) {
        for (; c > 0; c = c - 1) {
            if (n > 0 && func_arm9_0205F0AC(id) == 0) {
                return c;
            }
        }
    } else if (id >= 0x121 && id < 0x1a4) {
        if (n > 0 && func_arm9_0205F528(id) == 0) {
            return 0;
        }
        if (n < 0) {
            func_arm9_0205F56C(id);
            return 0;
        }
    }
    return 0;
}

/* 0x0205EE2C */
u8 func_arm9_0205EE2C(u32 id, s32 n)
{
    s32 r;
    s32 v;
    BagStack *tab;

    if (n <= 0) {
        return 0;
    }
    if (id < 0x56) {
        return 1;
    }
    if (id >= 0x56 && id < 0x8f) {
        tab = g_021357C8.stacks;
        r = func_arm9_0205F2CC(id);
        if (r == -1) {
            if (n > 0) {
                r = func_arm9_0205F294();
                if (r == -1) {
                    return 0;
                }
                v = (s16)(n + tab[r].count);
                if (v > 99 || v < 0) {
                    return 0;
                }
                return 1;
            }
            return 0;
        }
    } else if (id >= 0x8f && id < 0x121) {
            r = func_arm9_0205F034();
            if (r == 0) {
                return 0;
            }
            if (n < 0) {
                return 0;
            }
            return r >= n;
    } else if (id >= 0x121 && id < 0x1a4) {
            r = func_arm9_0205F4F4(id);
            if (r != -1) {
                return 0;
            }
            r = func_arm9_0205F4BC();
            return r != -1;
    }
    return 0;
}

/* 0x0205EF5C */
u8 func_arm9_0205EF5C(u16 id)
{
    if (id < 0x56) {
        return 1;
    }
    if (id >= 0x56 && id < 0x8f) {
        return func_arm9_0205F2CC(id) != -1;
    }
    if (id >= 0x8f && id < 0x121) {
        return func_arm9_0205F06C(id) != 0;
    }
    if (id >= 0x121 && id < 0x1a4) {
        return func_arm9_0205F4F4(id) != -1;
    }
    return 0;
}

/* 0x0205EFFC */
s32 func_arm9_0205EFFC(void)
{
    s32 i;
    ItemSlot *p;
    i = 0;
    p = g_021357C8.bag;
    do {
        if (p->kind == 0xffff) {
            return i;
        }
        i++;
        p++;
    } while (i < 0x63);
    return -1;
}

/* 0x0205F034 */
s32 func_arm9_0205F034(void)
{
    s32 i;
    s32 n;
    ItemSlot *p;
    i = 0;
    n = 0;
    p = g_021357C8.bag;
    do {
        i++;
        if (p->kind == 0xffff) {
            n++;
        }
        p++;
    } while (i < 0x63);
    return n;
}

/* 0x0205F06C */
s32 func_arm9_0205F06C(s32 x)
{
    s32 i;
    ItemSlot *p;
    i = 0;
    p = g_021357C8.bag;
    for (i = 0; i < 0x63; i++) {
        if (p->id != 0) {
            if (x == p->kind) {
                return 1;
            }
        }
        p++;
    }
    return 0;
}

/* 0x0205F0AC */
ItemSlot *func_arm9_0205F0AC(u16 v)
{
    ItemSlot *t = g_021357C8.bag;
    s32 i = func_arm9_0205EFFC();
    if (i == -1) {
        return 0;
    }
    t[i].id = sub_0202e9d0();
    t[i].kind = v;
    t[i].owner = 0;
    func_arm9_0205F960(0);
    return &t[i];
}

/* 0x0205F0FC */
s32 func_arm9_0205F0FC(s32 key)
{
    s32 i;
    ItemSlot *t;
    ItemSlot *p;
    ItemSlot *e;
    i = 0;
    t = g_021357C8.bag;
    p = t;
    do {
        if (key == p->id) {
            break;
        }
        i++;
        p++;
    } while (i < 0x63);
    if (i == 0x63) {
        return 0;
    }
    if (i < 0x62) {
        e = &t[i];
        do {
            e->id = e[1].id;
            i++;
            e->kind = e[1].kind;
            e->owner = e[1].owner;
            e++;
        } while (i < 0x62);
    }
    t[0x62].id = 0;
    t[0x62].kind = 0xffff;
    t[0x62].owner = 0;
    return 1;
}

/* 0x0205F190 */
ItemSlot *func_arm9_0205F190(s32 a, s32 b)
{
    s32 c;
    s32 i;
    s32 n;
    ItemSlot *t = g_021357C8.bag;
    ItemSlot *p;
    if (a == 0 || a == (c = -1)) return 0;
    n = 0;
    i = n;
    p = t;
    do {
        if (p->id != 0 && p->id != c && a == p->owner) {
            if (n == b) return &t[i];
            n++;
        }
        i++;
        p++;
    } while (i < 99);
    return 0;
}

/* 0x0205F204 */
ItemSlot *func_arm9_0205F204(s32 p, s32 slot)
{
    s32 r;
    ItemSlot *q;
    if (p == 0 || p == (r = -1)) {
        return 0;
    }
    q = func_arm9_0205F190(p, slot);
    if (q == 0) {
        return 0;
    }
    q->owner = 0;
    return q;
}

/* 0x0205F234 */
ItemSlot *func_arm9_0205F234(s32 key)
{
    s32 inv;
    s32 i;
    ItemSlot *base = g_021357C8.bag;
    ItemSlot *p;
    if (key == 0 || key == (inv = -1)) {
        return 0;
    }
    p = base;
    i = 0;
    do {
        if (p->id != 0 && p->id != inv && key == p->id) {
            return &base[i];
        }
        i++;
        p++;
    } while (i < 0x63);
    return 0;
}

/* 0x0205F294 */
s32 func_arm9_0205F294(void)
{
    s32 i;
    BagStack *b = g_021357C8.stacks;
    i = 0;
    do {
        if (b[i].id == 0xffff) {
            return i;
        }
        i++;
    } while (i < 0x39);
    return -1;
}

/* 0x0205F2CC */
s32 func_arm9_0205F2CC(u32 a)
{
    s32 i;
    BagStack *b;
    b = g_021357C8.stacks;
    i = 0;
    do {
        if (a == b[i].id) {
            return i;
        }
        i++;
    } while (i < 0x39);
    return -1;
}

/* 0x0205F300 */
BagStack *func_arm9_0205F300(u16 id, s16 n)
{
    s32 j;
    BagStack *tab;
    BagStack *e;
    BagStack *m;
    BagStack *e2;
    u8 tmp[8];
    s32 idx;

    if (id < 0x56 || id >= 0x8f) {
        return 0;
    }
    tab = g_021357C8.stacks;
    idx = func_arm9_0205F2CC(id);
    if (idx == -1) {
        if (n > 0) {
            idx = func_arm9_0205F294();
            if (idx == -1) {
                return 0;
            }
            tab[idx].unk0 = sub_0202e9d0();
            e = &tab[idx];
            j = idx;
            e->id = id;
            if (idx > 0) {
                do {
                    if (tab[j].id < tab[j - 1].id) {
                        idx = j - 1;
                        sub_020075bc(e, tmp, 8);
                        m = &tab[idx];
                        sub_020075bc(m, e, 8);
                        sub_020075bc(tmp, m, 8);
                    }
                    j--;
                    e--;
                } while (j > 0);
            }
        } else {
            return 0;
        }
    }
    tab[idx].count += n;
    e2 = &tab[idx];
    if (e2->count <= 0) {
        tab[idx].unk0 = 0;
        e2->id = 0xffff;
        e2->count = 0;
        for (; idx < 0x38; idx++) {
            tab[idx].unk0 = tab[idx + 1].unk0;
            tab[idx].id = tab[idx + 1].id;
            tab[idx].count = tab[idx + 1].count;
        }
        return 0;
    }
    if (e2->count >= 0x63) {
        e2->count = 0x63;
    }
    return (BagStack *)((u8 *)tab + idx * 8);
}

/* 0x0205F498 */
BagStack *func_arm9_0205F498(u16 a)
{
    BagStack *base = g_021357C8.stacks;
    s32 i = func_arm9_0205F2CC(a);
    if (i == -1) {
        return 0;
    }
    return &base[i];
}

/* 0x0205F4BC */
s32 func_arm9_0205F4BC(void)
{
    s32 i;
    u16 *b = g_021357C8.unk46F8;
    i = 0;
    do {
        if (b[i] == 0xffff) {
            return i;
        }
        i++;
    } while (i < 0x83);
    return -1;
}

/* 0x0205F4F4 */
s32 func_arm9_0205F4F4(u32 a)
{
    s32 i;
    u16 *b;
    b = g_021357C8.unk46F8;
    i = 0;
    do {
        if (a == b[i]) {
            return i;
        }
        i++;
    } while (i < 0x83);
    return -1;
}

/* 0x0205F528 */
u16 *func_arm9_0205F528(u16 v)
{
    u16 *base = g_021357C8.unk46F8;
    s32 i = func_arm9_0205F4F4(v);

    if (i != -1) {
        return base + i;
    }
    i = func_arm9_0205F4BC();
    if (i == -1) {
        return 0;
    }
    base[i] = v;
    return base + i;
}

/* 0x0205F56C */
s32 func_arm9_0205F56C(u32 a)
{
    u16 *b;
    s32 i;
    b = g_021357C8.unk46F8;
    i = func_arm9_0205F4F4(a);
    if (i != -1) {
        b[i] = 0xffff;
        return 1;
    }
    return 0;
}

/* 0x0205F5A0 */
s16 func_arm9_0205F5A0(void)
{
    s32 i = 0, n = 0; BagStack *t = g_021357C8.stacks;
    for (; i < 0x39; i++) { if (t[i].id != 0xffff && t[i].unk0 != 0) n++; }
    return n;
}

/* 0x0205F5E8 */
s16 func_arm9_0205F5E8(void)
{
    s32 i;
    s32 n;
    ItemSlot *p;
    i = 0;
    n = 0;
    p = g_021357C8.bag;
    for (; i < 0x63; i++) {
        u16 v = p->kind;
        if (v != 0xffff && v >= 0x8f && v <= 0x120) {
            n++;
        }
        p++;
    }
    return n;
}

/* 0x0205F638 */
s16 func_arm9_0205F638(void)
{
    s32 i;
    s32 n;
    u16 *b;
    i = 0;
    b = g_021357C8.unk46F8;
    n = 0;
    for (; i < 0x83; i++) {
        if (b[i] != 0xffff) {
            n++;
        }
    }
    return (s16)n;
}

/* 0x0205F678 */
s16 func_arm9_0205F678(s16 *out, BagStack *t)
{
    s32 i;
    s32 n;
    sub_0201a154(out, -1, 0x72);
    i = 0;
    n = i;
    for (; i < 0x39; i++) {
        if (t[i].id != 0xffff && t[i].unk0 != 0) {
            out[n] = t[i].id - 0x56;
            n++;
        }
    }
    return n;
}

/* 0x0205F6E0 */
s16 func_arm9_0205F6E0(u16 *out, ItemSlot *t)
{
    s32 i;
    s32 n;
    sub_0201a154(out, -1, 0xc6);
    i = 0;
    n = i;
    for (; i < 0x63; i++) {
        if (t->kind != 0xffff && t->id != 0) {
            out[n] = t->kind - 0x8f;
            n++;
        }
        t++;
    }
    return n;
}

/* 0x0205F748 */
s16 func_arm9_0205F748(ItemSlot **out, ItemSlot *t)
{
    s32 i;
    s32 n;
    sub_0201a154(out, 0, 0x18c);
    i = 0;
    n = i;
    for (; i < 99; i++) {
        if (t->kind != 0xffff && t->id != 0) {
            out[n] = t;
            n++;
        }
        t++;
    }
    return n;
}

/* 0x0205F7A4 */
s16 func_arm9_0205F7A4(s16 *dst, u16 *src)
{
    s32 i;
    s32 n;
    sub_0201a154(dst, -1, 0x106);
    i = 0;
    n = 0;
    do {
        u16 v = src[i];
        if (v != 0xffff) {
            dst[n] = v - 0x121;
            n++;
        }
        i++;
    } while (i < 0x83);
    return n;
}

/* 0x0205F804 */
u16 func_arm9_0205F804(s32 id, u8 slot)
{
    ItemSlot *p = func_arm9_0205F190(id, slot);
    if (p != 0) {
        return p->kind;
    }
    return 0xFFFF;
}

/* 0x0205F820 */
s32 func_arm9_0205F820(s32 a, s32 b, s32 c)
{
    s32 i;
    ItemSlot *e;
    ItemSlot *q;
    ItemSlot *t;
    ItemSlot *p;
    s32 m = -1;
    s32 cc = c;

    if (a == 0 || a == m) {
        return 0;
    }
    if (b == 0 || b == m) {
        return 0;
    }
    if (func_arm9_0205F8FC(a, b) == 0) {
        return 0;
    }
    t = g_021357C8.bag;
    p = t;
    for (i = 0; i < 99; i++) {
        if (b == p->id) {
            e = &t[i];
            break;
        }
        p++;
    }
    q = func_arm9_0205F190(a, cc);
    if (q == 0) {
        if (e->owner == 0 || e->owner == -1 || e->owner == a) {
            e->owner = a;
            return 1;
        }
    } else {
        if (e->owner == 0 || e->owner == m) {
            q->owner = 0;
            e->owner = a;
            return 1;
        }
    }
    return 0;
}

/* 0x0205F8FC */
u32 func_arm9_0205F8FC(s32 a, s32 key)
{
    C_0205F8FC *c = sub_02032ae4(a);
    ItemSlot *e;
    B_0205F8FC *w;
    if (c == 0) {
        return 0;
    }
    e = func_arm9_0205F234(key);
    if (e == 0) {
        return 0;
    }
    w = sub_02032ccc(e->kind);
    if (c->h76 >= w->b2) {
        u32 v = w->b3;
        if (v == 10 || c->b1a == v) {
            return 1;
        }
    }
    return 0;
}

/* 0x0205F960 */
void func_arm9_0205F960(s32 a)
{
    func_arm9_0205F974(a, g_021357C8.bag);
}

/* 0x0205F974 */
s32 func_arm9_0205F974(s32 a, ItemSlot *tbl)
{
    s32 sz;
    s16 *p;
    s32 v = 0x63;
    s16 i;
    if (ilog2_0205F974(v) <= 0) {
        sz = 4;
    } else {
        sz = (ilog2_0205F974(v) + 1) * 4 * 2;
    }
    p = sub_0204a05c(sz);
    /* the ROM compares a with 0 here and uses nothing of the result */
    sub_020194ec(tbl, 0x63, 0xc, func_arm9_0205FA10, (a == 0 ? p : p));
    i = 0;
    while (i < 0x63) {
        if (tbl[i].id == 0) {
            return i;
        }
        i++;
    }
    return i;
}

/* 0x0205FA10 */
s32 func_arm9_0205FA10(S0205FA10 *a, S0205FA10 *b)
{
    s32 x;
    s32 y;
    s32 r;
    u16 *s;
    u16 *t;

    if (a->w0 == 0 && b->w0 == 0) {
        return 0;
    }
    if (a->w0 == 0 && b->w0 != 0) {
        return 1;
    }
    if (a->w0 != 0 && b->w0 == 0) {
        return -1;
    }
    x = sub_0206ea90(a->h4);
    y = sub_0206ea90(b->h4);
    if (x > y) {
        return 1;
    }
    if (x < y) {
        return -1;
    }
    s = sub_0203d528(a->h4);
    t = sub_0203d528(b->h4);
    r = sub_020ccf04(s, t);
    if (r != 0) {
        return r;
    }
    if (a->w8 == 0 && b->w8 != 0) {
        return 1;
    }
    if (a->w8 != 0 && b->w8 == 0) {
        return -1;
    }
    return 0;
}

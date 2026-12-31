/* arm9_020e5f94: 14 functions 0x020E5F94-0x020E6DA8. The name-choosing screen: a task with nine moving entries. */
#include "types.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_lib.h"
#include "shared/globals.h"
#include "shared/heap.h"
#include "shared/structs_e.h"
#include "shared/structs_h.h"

typedef struct {
    s32 text;
    u8 kind;
    u8 width;
    u8 height;
    u8 selectable;
    u16 *name;
} MenuItem020E5F94; /* 0xc */

/* One of the nine entries on the screen. */
typedef struct {
    s32 w0;
    s32 w4; /* sprite, -1 = none */
    s16 h8; /* x */
    s16 ha; /* y */
    s32 wc; /* screen */
    s32 w10; /* item */
    s16 h14;
    u8 pad16[2];
    s32 w18;
    s32 w1c;
} Ent020E5F94; /* 0x20 */

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    u8 pad14[8];
    s32 w1c; /* state */
    s32 w20; /* next item */
    s32 w24; /* number of items */
    MenuItem020E5F94 *p28;
    Ent020E5F94 *p2c;
    u8 b30; /* window */
    u8 pad31;
    s16 h32; /* scroll x */
    s16 h34; /* scroll y */
    u8 pad36[2];
    s32 w38; /* page */
    s32 w3c;
    u8 b40; /* window of the name */
} Menu020E5F94;

typedef struct {
    u8 pad0[4];
    s16 h4;
    s16 h6;
} Size020E5F94;

/* What 020D1180 returns. */
typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
    u8 pad8[2];
    s16 ha;
    u8 padc[2];
    s16 he;
    u8 pad10[0x68];
    s16 h78;
    u16 h7a;
    u8 pad7c[0x18];
    Size020E5F94 *w94;
} Sprite020E5F94;

typedef struct {
    s16 x;
    s16 y;
} Touch020E5F94;

/* One page of the screen. */
typedef struct {
    u16 h0; /* text, 0xffff = end */
    u16 h2; /* font */
    u16 h4; /* flags of 02051724 */
    u16 h6; /* bit 0: stop at the left edge, bit 1: wait */
} Page020E5F94;

void *func_arm9_020E5F94(void);
void func_arm9_020E5FB8(void);
void func_arm9_020E6044(void);
s32 func_arm9_020E6064(void);
s32 func_arm9_020E6080(void);
void func_arm9_020E609C(Menu020E5F94 *o);
void func_arm9_020E62F8(void);
void func_arm9_020E63E4(void);
void func_arm9_020E676C(Menu020E5F94 *o, s32 idx);
s32 func_arm9_020E69A0(s32 a, s32 b, Touch020E5F94 pt);
void func_arm9_020E6A4C(s32 a, s32 b, s16 *out);
void func_arm9_020E6AB8(Menu020E5F94 *o);
s32 func_arm9_020E6B50(MenuItem020E5F94 *items);
void func_arm9_020E6CB4(Menu020E5F94 *o, s32 n, s32 k);

/* aligned(4): taken from the matched 0x020E63E4 (there on the extern). ROM: its three loops are entered at their test
   (b at fn+0x94, +0x1cc, +0x300), and 0x020E6AB8 reads o->w38 again for each argument of 02051724. */
Page020E5F94 g_arm9_0212FA28[43] __attribute__((aligned(4))) = {
    { 0x0000, 0x80, 2, 0 }, { 0x0002, 0x80, 2, 0 }, { 0x0003, 0x80, 2, 0 }, { 0x0004, 0x80, 2, 0 },
    { 0x0005, 0x80, 2, 0 }, { 0x0006, 0x80, 2, 0 }, { 0x0007, 0x80, 2, 0 }, { 0x0008, 0x80, 2, 0 },
    { 0x0009, 0x80, 2, 0 }, { 0x000a, 0x80, 2, 0 }, { 0x000b, 0x80, 2, 0 }, { 0x000c, 0x80, 2, 0 },
    { 0x000d, 0x80, 2, 0 }, { 0x000e, 0x80, 2, 0 }, { 0x000f, 0x80, 2, 0 }, { 0x0010, 0x80, 2, 0 },
    { 0x0011, 0x80, 2, 0 }, { 0x0012, 0x80, 2, 0 }, { 0x0013, 0x80, 2, 0 }, { 0x0014, 0x80, 2, 0 },
    { 0x0015, 0x80, 2, 0 }, { 0x0016, 0x80, 2, 0 }, { 0x0017, 0x80, 2, 0 }, { 0x0018, 0x80, 2, 0 },
    { 0x0019, 0x80, 2, 0 }, { 0x001a, 0x80, 2, 0 }, { 0x001b, 0x80, 2, 0 }, { 0x001c, 0x80, 2, 0 },
    { 0x001f, 0x80, 2, 0 }, { 0x0020, 0x80, 2, 0 }, { 0x0021, 0x80, 2, 0 }, { 0x0022, 0x80, 2, 0 },
    { 0x0023, 0x80, 2, 0 }, { 0x0024, 0x80, 2, 0 }, { 0x0025, 0x80, 2, 0 }, { 0x0026, 0x80, 2, 0 },
    { 0x0027, 0x80, 2, 0 }, { 0x0028, 0x80, 2, 0 }, { 0x0029, 0x80, 2, 0 }, { 0x002a, 0x80, 2, 0 },
    { 0x002b, 0x80, 2, 0 }, { 0x002c, 0x84, 6, 3 }, { 0xffff, 0x80, 2, 0 },
};

u32 g_arm9_021FA8D0; /* task of the screen */

/* 0x020E5F94 */
void *func_arm9_020E5F94(void)
{
    u32 v = g_arm9_021FA8D0;
    if (v != 0) {
        return sub_02082478(v);
    }
    return 0;
}

/* 0x020E5FB8 */
void func_arm9_020E5FB8(void)
{
    Menu020E5F94 *o = sub_02082320(func_arm9_020E63E4, 0x110);
    o->f10 = func_arm9_020E62F8;
    o->p28 = 0;
    o->p2c = 0;
    o->b30 = 0xff;
    o->h32 = 0;
    o->h34 = 0;
    o->w38 = 0;
    o->w3c = 0;
    o->b40 = 0xff;
    if (sub_020cc8c4() == 1) {
        g_arm9_0212FA28[0].h0 = 1;
    } else {
        g_arm9_0212FA28[0].h0 = 0;
    }
    func_arm9_020E609C(o);
    g_arm9_021FA8D0 = sub_020824b8(o);
}

/* 0x020E6044 */
void func_arm9_020E6044(void)
{
    if (g_arm9_021FA8D0 != 0) {
        sub_020823e8(g_arm9_021FA8D0);
    }
}

/* 0x020E6064 */
s32 func_arm9_020E6064(void)
{
    return g_arm9_021FA8D0 == 0;
}

/* 0x020E6080 */
s32 func_arm9_020E6080(void)
{
    Menu020E5F94 *p = func_arm9_020E5F94();
    return p->w1c == 0x28;
}

/* 0x020E609C */
void func_arm9_020E609C(Menu020E5F94 *o)
{
    WindowDesc a;
    WindowDesc b;
    MenuItem020E5F94 *r;
    Ent020E5F94 *q;
    Ent020E5F94 *e;
    s32 i;

    o->w1c = 0;
    o->w20 = 0;
    o->w24 = 0;
    r = HeapAlloc(0x1ec, 4);
    o->p28 = r;
    o->w20 = 1;
    o->w24 = func_arm9_020E6B50(o->p28);
    q = HeapAlloc(0x120, 4);
    o->p2c = q;
    for (i = 0; i < 9; i++) {
        e = &o->p2c[i];
        e->w0 = 0;
        e->w4 = -1;
        e->h8 = 0xc0;
        e->ha = 0x80;
        e->wc = 1;
        e->w10 = -1;
        e->h14 = i;
        e->w18 = i * 0x3c;
    }
    sub_0203d354(0x11);
    sub_0204edbc(2, -1, 0xf);
    sub_0204edbc(1, -1, 0xe);
    sub_0204edbc(0, -1, 0xd);
    sub_0204edbc(6, -1, 0xc);
    a.unk0 = 4;
    a.unk4 = 0;
    a.unk8 = 0;
    a.unkC = 0;
    a.unk10 = 0;
    a.unk14 = 0;
    a.unk20 = 0;
    a.unk22 = 0;
    a.unk2C = 0;
    a.unk18 = 0x20;
    a.unk1C = 0xc;
    a.unk24 = 0x180;
    a.unk26 = 0xffff;
    a.unk28 = 0xffff;
    o->b30 = sub_0204f510(&a);
    o->w38 = 0;
    func_arm9_020E6AB8(o);
    b.unk0 = 0x2002;
    b.unk4 = 0;
    b.unk8 = 0;
    b.unkC = 0;
    b.unk10 = 0;
    b.unk14 = 0;
    b.unk20 = 0;
    b.unk22 = 0;
    b.unk2C = 0;
    b.unk18 = 0xc;
    b.unk1C = 2;
    b.unk24 = 0xffff;
    b.unk26 = 0x18;
    b.unk28 = 0xffff;
    o->b40 = sub_0204f510(&b);
    func_arm9_020E6CB4(o, -1, -1);
}

/* 0x020E62F8 */
void func_arm9_020E62F8(void)
{
    s32 i;
    Menu020E5F94 *o = sub_0208245c();
    Ent020E5F94 *e;

    for (i = 0; i < 9; i++) {
        e = &o->p2c[i];
        if (e->w4 != -1) {
            sub_020d113c(e->wc, e->w4);
            e->w4 = -1;
        }
    }
    sub_0204f99c(o->b30);
    sub_0204f99c(o->b40);
    if (o->p2c != 0) {
        HeapFree(o->p2c);
        o->p2c = 0;
    }
    if (o->p28 != 0) {
        HeapFree(o->p28);
        o->p28 = 0;
    }
    sub_0204f208(2);
    sub_0204f208(1);
    sub_0204f208(0);
    sub_0204f208(6);
    sub_0203d3dc();
    g_arm9_021FA8D0 = 0;
}

/* 0x020E63E4 */
void func_arm9_020E63E4(void)
{
    s32 i;
    Menu020E5F94 *o;
    Ent020E5F94 *e;
    Touch020E5F94 s;
    Sprite020E5F94 *t;
    s16 y;

    o = sub_0208245c();
    s.x = sub_0208118c();
    s.y = sub_0208119c();
    switch (o->w1c) {
    case 0:
        y = 0xa0;
        for (i = 0; i < 9; i++) {
            e = o->p2c + i;
            e->h8 = (i << 5) + 0x100;
            e->ha = y;
            if (i == 0) {
                e->w10 = 0;
            } else {
                e->w10 = o->w20;
                o->w20 = o->w20 + 1;
                if (o->w20 >= o->w24) {
                    o->w20 = 1;
                }
            }
            e->w4 = sub_020d1108(e->wc, o->p28[e->w10].text, e->h8, e->ha, i);
            sub_020d1254(e->wc, e->w4);
            sub_020d1274(e->wc, e->w4);
            sub_020d11c4(e->wc, e->w4, 2);
            t = sub_020d1180(e->wc, e->w4);
            t->h7a = o->p28[e->w10].kind;
            t->h78 = 0;
            e->w1c = 0;
            e->w0 = 0;
        }
        o->h32 = o->p2c->h8;
        o->h34 = 0x10;
        sub_0204b62c(0, o->h32 * -1, o->h34 * -1);
        o->w1c = 10;
        return;
    case 10:
        for (i = 0; i < 9; i++) {
            func_arm9_020E676C(o, i);
        }
        o->h32 = o->p2c->h8;
        o->h34 = 0xc;
        if (o->h32 < -0x100) {
            o->h32 = -0x100;
        }
        if ((g_arm9_0212FA28[o->w38].h6 & 1) != 0) {
            if (o->h32 < 0) {
                o->h32 = 0;
                if (o->w3c == 0) {
                    sub_0204bfa4(0x1b);
                    o->w3c = 1;
                }
            }
        }
        sub_0204b62c(0, o->h32 * -1, o->h34 * -1);
        if (o->p2c[8].h8 < -0x20) {
            if ((g_arm9_0212FA28[o->w38].h6 & 2) != 0) {
                o->w1c = 0xf;
            } else {
                o->w1c = 0x14;
            }
        }
        return;
    case 0xf:
        if (sub_0208113c() == 0) {
            if (sub_02080aac() == 0) {
                return;
            }
        }
        o->w1c = 0x14;
        return;
    case 0x14:
        for (i = 0; i < 9; i++) {
            e = o->p2c + i;
            sub_020d113c(e->wc, e->w4);
            e->w4 = -1;
        }
        o->w1c = 0x1e;
        return;
    case 0x1e:
        o->w38 = o->w38 + 1;
        if (g_arm9_0212FA28[o->w38].h0 == 0xffff) {
            o->w1c = 0x28;
            return;
        }
        func_arm9_020E6AB8(o);
        o->w1c = 0;
        return;
    case 0x28:
        break;
    }
}

/* 0x020E676C */
void func_arm9_020E676C(Menu020E5F94 *o, s32 idx)
{
    Ent020E5F94 *b;
    Ent020E5F94 *e;
    Sprite020E5F94 *t;
    Touch020E5F94 s;

    b = o->p2c;
    e = b + idx;
    s.x = sub_0208118c();
    s.y = sub_0208119c();
    switch (b[idx].w0) {
    case 0:
        t = sub_020d1180(e->wc, e->w4);
        if (sub_0208113c() != 0) {
            t->h7a = o->p28[e->w10].width;
            t->h78 = 0;
            e->w0 = 1;
            return;
        }
        e->h8 = e->h8 - 1;
        t->h2 = e->h8;
        t->h6 = e->ha;
        t->ha = e->h8;
        t->he = e->ha;
        return;
    case 1:
        t = sub_020d1180(e->wc, e->w4);
        if (sub_0208113c() == 0) {
            t->h7a = o->p28[e->w10].kind;
            t->h78 = 0;
            e->w0 = 0;
            func_arm9_020E6CB4(o, -1, -1);
            return;
        }
        if (func_arm9_020E69A0(e->wc, e->w4, s) != 1) {
            return;
        }
        t->h7a = o->p28[e->w10].height;
        t->h78 = 0;
        e->w0 = 2;
        func_arm9_020E6CB4(o, e->w10, idx);
        return;
    case 2:
        t = sub_020d1180(e->wc, e->w4);
        if (sub_0208113c() == 0) {
            t->h7a = o->p28[e->w10].kind;
            t->h78 = 0;
            e->w0 = 0;
            func_arm9_020E6CB4(o, -1, -1);
            return;
        }
        if (func_arm9_020E69A0(e->wc, e->w4, s) != 0) {
            return;
        }
        t->h7a = o->p28[e->w10].width;
        t->h78 = 0;
        e->w0 = 1;
        func_arm9_020E6CB4(o, -1, -1);
        return;
    }
}

/* 0x020E69A0 */
s32 func_arm9_020E69A0(s32 a, s32 b, Touch020E5F94 pt)
{
    Sprite020E5F94 *o = sub_020d1180(a, b);
    s16 l;
    s16 t;
    s16 w;
    s32 h;

    if (o == 0) {
        l = 0x78;
        t = 0x58;
        w = 0x10;
        h = 0x10;
    } else {
        w = o->w94->h4 * 2;
        h = o->w94->h6;
        if (h < 1) {
            h = 0x40;
        }
        l = o->h2 - w / 2;
        t = o->h6 - h;
    }
    if (pt.x >= l && pt.y >= t && pt.x < l + w && pt.y < t + h) {
        return 1;
    }
    return 0;
}

/* 0x020E6A4C */
void func_arm9_020E6A4C(s32 a, s32 b, s16 *out)
{
    Sprite020E5F94 *o = sub_020d1180(a, b);
    s16 x;
    s16 y;
    if (o == 0) {
        x = 0;
        y = 0;
    } else {
        s32 w = (o->w94->h4 << 17) >> 16;
        s32 h = o->w94->h6;
        if (h < 1) h = 0x40;
        x = o->h2 - w / 2;
        y = o->h6 - h;
    }
    if (out != 0) {
        out[0] = x;
        out[1] = y;
    }
}

/* 0x020E6AB8 */
void func_arm9_020E6AB8(Menu020E5F94 *o)
{
    u16 *r;
    sub_0204fe74(o->b30, -1, -1, -1, -1, 0xffff);
    r = sub_0203d40c(g_arm9_0212FA28[o->w38].h0);
    sub_02051724(o->b30, 0, 0, 0x20, 0xc, r, 0, g_arm9_0212FA28[o->w38].h4, g_arm9_0212FA28[o->w38].h2);
    sub_0204ff40(o->b30);
}

/* 0x020E6B50 */
s32 func_arm9_020E6B50(MenuItem020E5F94 *items)
{
    s32 i;
    s32 count = 0;
    MenuItem020E5F94 *item;

    items[count].text = sub_020307b4(1);
    items[count].kind = 0xd;
    items[count].width = 0x10;
    items[count].height = 0x1a;
    items[count].selectable = 0;
    items[count].name = (u16 *)g_021357C8.name;
    count++;
    if (g_021357C8.digimon[0].id == 0) {
        for (i = 0; i < 0x29; i++) {
            item = &items[count++];
            item->text = sub_02030698(i + 0x61);
            item->kind = 0xf;
            item->width = 0x10;
            item->height = 0x11;
            item->selectable = 1;
            item->name = sub_0203d720(i + 0x61);
            if (count >= 0x29) {
                break;
            }
        }
        return count;
    }
    for (i = 0; i < 0x28; i++) {
        if (g_021357C8.digimon[i].id != 0) {
            item = &items[count++];
            item->text = sub_02030698(g_021357C8.digimon[i].species);
            item->kind = 0xf;
            item->width = 0x10;
            item->height = 0x11;
            if (sub_02030c20(&g_021357C8.digimon[i]) & 0x10) {
                item->kind = 0;
                item->width = 0;
                item->height = 0;
            }
            item->selectable = 1;
            item->name = sub_020304ec(&g_021357C8.digimon[i]);
            if (count >= 0x29) {
                break;
            }
        }
    }
    return count;
}

/* 0x020E6CB4 */
void func_arm9_020E6CB4(Menu020E5F94 *o, s32 n, s32 k)
{
    Ent020E5F94 *e;
    s16 pos[2];

    sub_0204fda8(o->b40, -1, -1, -1, -1, 0xffff);
    sub_0204ff40(o->b40);
    if (n < 0) {
        return;
    }
    e = o->p2c + k;
    func_arm9_020E6A4C(e->wc, e->w4, pos);
    pos[1] = 0x5c;
    pos[0] -= 0x28;
    sub_0204b62c(2, -pos[0], pos[1]);
    sub_02051940(o->b40, 0, 0, 0xc, 2, o->p28[n].name, 0, o->p28[n].selectable == 0 ? 2 : 1, 0x84);
}

/* arm9 0x02039204-0x0203BFA8, 30 functions (merge of src\arm9\func_<ADDR>.c). flags: -ipa file. All 30 match, with all
 * own data (lw). */
#include "types.h"
#include "nitro_hwreg.h"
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
#include "shared/ov00.h"
#include "shared/ov07.h"
#include "shared/globals.h"
#include "shared/heap.h"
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

/* one text window of 0x28 bytes, as handed to 02051330 */
typedef struct Text28 {
    u32 w0;
    u16 h4;
    u16 h6;
    u16 h8;
    u16 hA;
    u16 hC;
    s16 hE;
    u16 h10;
    s16 h12;
    s16 h14;
    u16 h16;
    u16 h18;
    u8 pad1A[2];
    void *w1C;
    u16 *w20;
    u8 pad24[4];
} Text28;
typedef struct {
    u8 pad0[0xc];
    void *raw;
} Pal02039FC8;
typedef struct {
    u8 pad0[0x10];
    u32 size;
    void *data;
} Chars02039FC8;
typedef struct {
    u8 pad0[0xc];
    u16 data[1];
} Screen02039FC8;
/* DWDS struct BgGraphics */
typedef struct {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    Pal02039FC8 *palette;
    Chars02039FC8 *chars;
    Screen02039FC8 *screen;
} Gfx02039FC8;
/* the screen's work area, 0xf4 bytes (0203922C) */
typedef struct Menu {
    Gfx02039FC8 gfx[2];
    s32 spr[6];  /* 0x30 */
    s32 w48;
    s32 h4c;
    s32 h50;
    Text28 text[4]; /* 0x54 */
} Menu;
/* the task's record */
typedef struct Ctx {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[8];
    Menu *menu; /* 0x1c */
    u8 *p20;    /* 0xe bytes, s16 at +8 */
    u16 state;  /* 0x24 */
    u16 h26;
    u8 b28;
    u8 pad29[3];
    s32 w2c;
    s32 w30;
    s32 w34;
} Ctx;
typedef struct P3AC78 {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x34];
    s32 w3c;
    s32 w40;
    s16 h44;
    s16 h46;
} P3AC78;
typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 pad7;
    s32 w8;
    s32 wC;
    s32 w10;
} Sub3AC78;
typedef struct Ent3AC78 {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    P3AC78 *p8;
    s32 wC;
    u16 h10;
    u8 pad12[2];
    s32 w14;
    u16 h18;
    u8 pad1A[2];
    s32 w1C;
    u16 h20;
    u16 h22;
    u16 h24;
    s16 h26;
    s16 h28;
    u16 h2A;
    u16 h2C;
    u8 pad2E[2];
    Text28 a30;
    Text28 a58;
    Text28 a80;
    Text28 aA8;
    Sub3AC78 sD0;
    u8 padE4[0x174 - 0xE4];
    Sub3AC78 s174;
    u8 pad188[0x218 - 0x188];
} Ent3AC78;
typedef struct P0203BAF0 {
    u8 pad0[8];
    u16 name[(0x3c - 8) / 2]; /* 0x08 text; real length unknown */
    s32 w3c;
    s32 w40;
    u8 pad44[0x76 - 0x44];
    s16 h76;
} P0203BAF0;
typedef struct Slot0203D91C {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    P0203BAF0 *w8;
    s32 wc;
    u16 h10;
    u16 h12;
    u16 h14;
    s16 h16;
    s16 h18;
    u16 h1a;
    u16 h1c;
    u8 pad1e[2];
    Text28 t20;
    Text28 t48;
    u8 b70;
    s8 b71;
    s16 h72;
    u8 b74;
    u8 b75;
    u8 b76;
    u8 pad77;
    s32 w78;
    s32 w7c;
    s32 w80;
    u8 pad84[0x114 - 0x84];
} Slot0203D91C;
typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
} T0203BAF0;
typedef struct {
    u8 pad0[0xe];
    s16 h0E;
    s16 h10;
} Pal0203BAF0;
/* argument of 0203AC78 */
typedef struct BigEntA {
    u8 kind;
    u8 p1;
    s16 f02;
    s16 f04;
    void *f08;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
    u16 f14;
    s16 f16;
    s16 f18;
    u16 f1a;
} BigEntA;
/* argument of 0203B7F0 */
typedef struct BigEntB {
    u8 kind;
    u8 p1;
    s16 f02;
    s16 f04;
    P0203BAF0 *f08;
    u16 f0c;
    u16 f0e;
    u16 f10;
    s16 f12;
    s16 f14;
    u16 f16;
} BigEntB;
typedef struct {
    u16 f0;
    u16 pad2;
    s32 f4;
    s32 f8;
    s8 fc;
    u8 padd[3];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u16 pad2a;
    s32 f2c;
} Cfg;
/* DWDS struct VramCopy */
typedef struct {
    u16 flags;
    void *src;
    void *dest;
    s16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 size;
} VCopy02039FC8;
/* DWDS struct ScreenCopy */
typedef struct {
    u8 bg;
    s16 unk2;
    s16 unk4;
    s16 x;
    s16 y;
    s16 srcX;
    s16 srcY;
    s16 width;
    s16 height;
    u16 *src;
    s16 srcWidth;
    s16 srcHeight;
} SCopy02039FC8;
typedef struct {
    u8 b0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    s32 w14;
    s16 h18;
    s16 h1a;
} Cfg0203BE18;

void func_arm9_02039204(void);
s32 func_arm9_02039210(void);
void func_arm9_0203922C(void);
void func_arm9_020393A4(void);
void func_arm9_02039408(Ctx *o);
void func_arm9_02039588(Ctx *o);
void func_arm9_020396C0(void);
void func_arm9_02039DBC(Ctx *p);
void func_arm9_02039E70(Ctx *obj);
void func_arm9_02039FC8(Ctx *o);
/* the parameter of the next three is unused; the callers load it (ROM) */
void func_arm9_0203A280(Ctx *o);
void func_arm9_0203A328(Ctx *o);
void func_arm9_0203A380(Ctx *o);
void func_arm9_0203A3B0(Ctx *o);
void func_arm9_0203A4E8(Ctx *p);
void func_arm9_0203A5CC(s32 a, s32 unused, u8 *b);
void func_arm9_0203A6B8(Ctx *ctx);
void func_arm9_0203AABC(void);
void func_arm9_0203AB24(s8 a, s8 b);
void func_arm9_0203AB58(void);
s32 func_arm9_0203AB88(s32 idx, s32 a, s32 b, s32 c);
void func_arm9_0203AC78(s32 idx, BigEntA *in);
void func_arm9_0203B054(s16 idx);
void func_arm9_0203B170(s16 idx);
void func_arm9_0203B1D0(void);
void func_arm9_0203B7F0(s32 idx, BigEntB *in);
void func_arm9_0203B9EC(s16 idx);
void func_arm9_0203BAB0(s16 idx);
void func_arm9_0203BAF0(void);
void func_arm9_0203BE18(Ctx *o, s16 x, s16 y, s16 b, u16 p5, u16 p6);

/* own data */
extern const s16 g_arm9_02101E50[8];
/* Five variables, reached from the start of the .bss (-ipa file). Not one struct: with one, 0203922C has two literals swapped.
 * Equal sizes: the first one defined stands behind the other. */
s8 g_arm9_0213D915; /* window that 0203AB88 takes for an odd a, -1 = none */
s8 g_arm9_0213D914; /* the same for an even a */
Ctx *g_arm9_0213D918;
Slot0203D91C g_arm9_0213D91C[3];
Ent3AC78 g_arm9_0213DC58[3];

/* 0x02039204 */
void func_arm9_02039204(void)
{
    func_arm9_0203922C();
}

/* 0x02039210 */
s32 func_arm9_02039210(void)
{
    return g_arm9_0213D918 != 0;
}

/* 0x0203922C */
void func_arm9_0203922C(void)
{
    Ctx *o;
    Menu *menu;
    u8 *m;

    sub_0202a610(4);
    sub_0202eb88(9);
    o = sub_02082320(func_arm9_020396C0, 0x11d);
    o->w10 = 0;
    g_arm9_0213D918 = o;
    menu = HeapAlloc(0xf4, 4);
    o->menu = menu;
    sub_0201a154(menu, 0, 0xf4);
    m = HeapAlloc(0xe, 4);
    o->p20 = m;
    m[0] = 0;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = 0;
    m[5] = 0;
    m[6] = 0;
    m[7] = 0;
    m[8] = 0;
    m[9] = 0;
    m[10] = 0;
    m[11] = 0;
    m[12] = 0;
    m[13] = 0;
    o->state = 0;
    o->h26 = 0;
    o->b28 = 0xff;
    sub_0204e848(2, 1);
    sub_0204e82c(2, 1);
    func_arm9_0203AB24(0, 2);
    func_arm9_02039DBC(o);
    func_arm9_0203A328(o);
    sub_02067828();
}

/* 0x020393A4 */
void func_arm9_020393A4(void)
{
    Ctx *o;
    sub_0202eb88(9);
    o = g_arm9_0213D918;
    o->state = 0;
    o->h26 = 0;
    o->b28 = 0xff;
    sub_0204e848(2, 1);
    sub_0204e82c(2, 1);
    func_arm9_0203AB24(0, 2);
    func_arm9_02039DBC(o);
    func_arm9_0203A328(o);
}

/* 0x02039408 */
void func_arm9_02039408(Ctx *o)
{
    Menu *t;
    void *v;

    func_arm9_0203AABC();
    func_arm9_0203AB58();
    if (o->b28 != 0xff) {
        sub_0204f99c(o->b28);
        o->b28 = 0xff;
    }
    sub_0207ac0c();
    sub_0207ac30();
    if (o->w2c != -1) {
        sub_0202b404(o->w2c);
        o->w2c = -1;
    }
    func_arm9_02039E70(o);
    func_arm9_0203A380(o);
    t = o->menu;
    if (t->text[0].h12 != 0 && t->text[0].h14 != 0) {
        sub_02051bc4(&t->text[0]);
        sub_0201a154(&o->menu->text[0], 0, 0x28);
    }
    t = o->menu;
    if (t->text[1].h12 != 0 && t->text[1].h14 != 0) {
        sub_02051bc4(&t->text[1]);
        sub_0201a154(&o->menu->text[1], 0, 0x28);
    }
    t = o->menu;
    if (t->text[2].h12 != 0 && t->text[2].h14 != 0) {
        sub_02051bc4(&t->text[2]);
        sub_0201a154(&o->menu->text[2], 0, 0x28);
    }
    t = o->menu;
    if (t->text[3].h12 != 0 && t->text[3].h14 != 0) {
        sub_02051bc4(&t->text[3]);
        sub_0201a154(&o->menu->text[3], 0, 0x28);
    }
    func_arm9_0203A280(o);
    v = o->menu;
    HeapFree(v);
    v = o->p20;
    HeapFree(v);
    sub_02067c30();
}

/* 0x02039588 */
void func_arm9_02039588(Ctx *o)
{
    Menu *t;

    func_arm9_0203AABC();
    func_arm9_0203AB58();
    if (o->b28 != 0xff) {
        sub_0204f99c(o->b28);
        o->b28 = 0xff;
    }
    sub_0207ac0c();
    sub_0207ac30();
    if (o->w2c != -1) {
        sub_0202b404(o->w2c);
        o->w2c = -1;
    }
    func_arm9_02039E70(o);
    func_arm9_0203A380(o);
    t = o->menu;
    if (t->text[0].h12 != 0 && t->text[0].h14 != 0) {
        sub_02051bc4(&t->text[0]);
        sub_0201a154(&o->menu->text[0], 0, 0x28);
    }
    t = o->menu;
    if (t->text[1].h12 != 0 && t->text[1].h14 != 0) {
        sub_02051bc4(&t->text[1]);
        sub_0201a154(&o->menu->text[1], 0, 0x28);
    }
    t = o->menu;
    if (t->text[2].h12 != 0 && t->text[2].h14 != 0) {
        sub_02051bc4(&t->text[2]);
        sub_0201a154(&o->menu->text[2], 0, 0x28);
    }
    t = o->menu;
    if (t->text[3].h12 != 0 && t->text[3].h14 != 0) {
        sub_02051bc4(&t->text[3]);
        sub_0201a154(&o->menu->text[3], 0, 0x28);
    }
    func_arm9_0203A280(o);
}

/* 0x020396C0 */
void func_arm9_020396C0(void) {
    Ctx *p = sub_0208245c();

    switch (p->state) {
    case 0:
        sub_0202a610(1);
        sub_0202a610(0x13);
        sub_0202a610(4);
        if (sub_020cd124() != 0) {
            sub_0202ea00(0x53);
        }
        sub_0204becc(0x1c);
        func_arm9_02039FC8(p);
        p->b28 = func_arm9_0203AB88(0, 1, 0, 0);
        func_arm9_0203A6B8(p);
        p->menu->h4c = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0);
        sub_0207c034(p->menu->h4c, 1, -1);
        p->menu->h50 = sub_0207a944(0x17c, 0xa4, 0xb0, 0xe, 0);
        func_arm9_0203A3B0(p);
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cca4(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cd00(0, 0x100, 0, 0, 4);
        sub_0204cd00(0x900, 0x100, 0, 0, 4);
        sub_0204cd00(0xa00, 0x7fd, 0, 0, 4);
        p->state++;
        break;
    case 1:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        p->w30 = sub_0204d1b0(2, 0xe, 6, 1, 10000);
        p->w34 = sub_0204d180(2, 0xe, 6, 1, 10000);
        p->state++;
        break;
    case 2:
        func_arm9_0203A4E8(p);
        sub_02067588(&p->state, 0x2332, 2, 0x3f2, 1);
        p->state = 10;
        break;
    case 10:
        break;
    case 0x3f2:
        func_arm9_02039588(p);
        sub_0204bfa4(1);
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        p->state++;
        break;
    case 0x3f3:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        p->state++;
        break;
    case 0x3f4:
        p->state = 0x14;
        return;
    case 0x2332:
        sub_0204bfa4(3);
        p->state = 0x384;
        return;
    case 0x14:
        switch (*(s16 *)(p->p20 + 8)) {
        case 0:
            func_ov07_02293848();
            break;
        case 1:
            func_ov07_02283EDC();
            break;
        case 2:
            func_ov00_021FDEFC(10);
            break;
        case 3:
            sub_0202a610(0xe);
            func_ov16_022A50E4();
            break;
        case 4:
            func_ov07_022920EC();
            break;
        case 5:
            sub_02075c2c();
            break;
        }
        p->state++;
        return;
    case 0x15:
        switch (*(s16 *)(p->p20 + 8)) {
        case 0:
            if (func_ov07_02293828() == 1) {
                p->state++;
            }
            break;
        case 1:
            if (func_ov07_02283EBC() == 1) {
                p->state++;
            }
            break;
        case 2:
            if (func_ov00_021FE644() == 0) {
                sub_0202a610(1);
                p->state++;
            }
            break;
        case 3:
            if (func_ov16_022A5EA0() != 0) {
                p->state++;
            }
            break;
        case 4:
            if (func_ov07_022920CC() == 1) {
                p->state++;
            }
            break;
        case 5:
            if (sub_02075ec0() == 1) {
                p->state++;
            }
            break;
        }
        return;
    case 0x16:
        if (sub_0202eafc(0xbc1) != 0) {
            p->state = 0x386;
        } else {
            p->state = 0x1e;
        }
        return;
    case 0x1e:
        func_arm9_020393A4();
        break;
    case 0x384:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        p->state++;
        break;
    case 0x385:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        p->state++;
        break;
    case 0x386:
        func_arm9_02039408(p);
        p->state++;
        return;
    case 0x387:
        sub_020823d8(p);
        g_arm9_0213D918 = 0;
        return;
    }
    func_arm9_0203B1D0();
    func_arm9_0203BAF0();
}

/* 0x02039DBC */
void func_arm9_02039DBC(Ctx *p)
{
    char *const *t = sub_0205adf0(0x59);

    p->menu->gfx[0].paletteFile = sub_02081f10(&p->menu->gfx[0].palette, t[0]);
    p->menu->gfx[0].charFile = sub_02081e68(&p->menu->gfx[0].chars, t[1]);
    p->menu->gfx[0].screenFile = sub_02081fb8(&p->menu->gfx[0].screen, t[2]);
    t = sub_0205adf0(0x60);
    p->menu->gfx[1].paletteFile = sub_02081f10(&p->menu->gfx[1].palette, t[0]);
    p->menu->gfx[1].charFile = sub_02081e68(&p->menu->gfx[1].chars, t[1]);
    p->menu->gfx[1].screenFile = sub_02081fb8(&p->menu->gfx[1].screen, t[2]);
}

/* 0x02039E70 */
void func_arm9_02039E70(Ctx *obj)
{
    void *p;

    sub_0204d444(obj->w30);
    sub_0204d430(obj->w34);
    p = obj->menu->gfx[0].paletteFile;
    if (p != 0) {
        HeapFree(p);
        obj->menu->gfx[0].paletteFile = 0;
    }
    p = obj->menu->gfx[0].charFile;
    if (p != 0) {
        HeapFree(p);
        obj->menu->gfx[0].charFile = 0;
    }
    p = obj->menu->gfx[0].screenFile;
    if (p != 0) {
        HeapFree(p);
        obj->menu->gfx[0].screenFile = 0;
    }
    p = obj->menu->gfx[1].paletteFile;
    if (p != 0) {
        HeapFree(p);
        obj->menu->gfx[1].paletteFile = 0;
    }
    p = obj->menu->gfx[1].charFile;
    if (p != 0) {
        HeapFree(p);
        obj->menu->gfx[1].charFile = 0;
    }
    p = obj->menu->gfx[1].screenFile;
    if (p != 0) {
        HeapFree(p);
        obj->menu->gfx[1].screenFile = 0;
    }
}

/* 0x02039FC8 */
void func_arm9_02039FC8(Ctx *o)
{
    VCopy02039FC8 d = {0};
    SCopy02039FC8 x = {0};
    Chars02039FC8 *chars;
    Pal02039FC8 *pal;
    Screen02039FC8 *scr;
    u32 palSize;

    chars = o->menu->gfx[0].chars;
    d.src = chars->data;
    d.dest = sub_020024e0();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->menu->gfx[0].palette;
    palSize = sub_0207e2e4(o->menu->gfx[0].paletteFile, pal);
    sub_0204cbb4(0, (u16)(palSize >> 1), pal->raw);
    scr = o->menu->gfx[0].screen;
    x.bg = 0;
    x.unk2 = 0;
    x.unk4 = 0;
    x.x = 0;
    x.y = 0;
    x.srcX = 0;
    x.srcY = 0;
    x.width = 0x20;
    x.height = 0x20;
    x.src = scr->data;
    x.srcWidth = 0x20;
    x.srcHeight = 0x20;
    sub_0204a3d0(&x);

    chars = o->menu->gfx[0].chars;
    d.src = chars->data;
    d.dest = sub_02002500();
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->menu->gfx[0].palette;
    palSize = sub_0207e2e4(o->menu->gfx[0].paletteFile, pal);
    sub_0204cba0(0, (u16)(palSize >> 1), pal->raw);
    scr = o->menu->gfx[0].screen;
    x.bg = 0;
    x.unk2 = 0;
    x.unk4 = 0;
    x.x = 0;
    x.y = 0;
    x.srcX = 0;
    x.srcY = 0;
    x.width = 0x20;
    x.height = 0x20;
    x.src = scr->data;
    x.srcWidth = 0x20;
    x.srcHeight = 0x20;
    sub_0204a3a4(&x);

    chars = o->menu->gfx[1].chars;
    d.src = chars->data;
    d.dest = (u8 *)sub_02002434() + 0x7000;
    d.size = chars->size;
    sub_02049f5c(&d);
    pal = o->menu->gfx[1].palette;
    palSize = sub_0207e2e4(o->menu->gfx[1].paletteFile, pal);
    sub_0204cba0(0x50, (u16)(palSize >> 1), pal->raw);
    scr = o->menu->gfx[1].screen;
    x.bg = 2;
    x.unk2 = 0x380;
    x.unk4 = 5;
    x.x = 0;
    x.y = 0;
    x.srcX = 0;
    x.srcY = 0;
    x.width = 0x20;
    x.height = 0x20;
    x.src = scr->data;
    x.srcWidth = 0x20;
    x.srcHeight = 0x20;
    sub_0204a3a4(&x);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
}

/* 0x0203A280 */
void func_arm9_0203A280(Ctx *o) {
    sub_020074a4(0, (void *)0x6000000, 0x80000);
    sub_020074a4(0, (void *)0x6400000, 0x40000);
    sub_020074a4(0, (void *)0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    reg_G2_BLDCNT = 0;
    sub_020074a4(0, (void *)0x6200000, 0x20000);
    sub_020074a4(0, (void *)0x6600000, 0x20000);
    sub_020074a4(0, (void *)0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    reg_G2S_DB_BLDCNT = 0;
}

/* 0x0203A328 */
void func_arm9_0203A328(Ctx *o)
{
    sub_0204ef08(1, 2, 0xf);
    sub_0204ef08(2, 3, 0xf);
    sub_0204ef08(4, 4, 0xf);
    sub_0204ef08(5, 5, 0xf);
    sub_0204edbc(2, 6, 0xf);
}

/* 0x0203A380 */
void func_arm9_0203A380(Ctx *o) {
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f25c(4);
    sub_0204f25c(5);
    sub_0204f208(2);
}

/* 0x0203A3B0 */
void func_arm9_0203A3B0(Ctx *o)
{
    o->menu->spr[0] = sub_0207a944(0x1dd, 0x30, 0x28, 0, 0);
    o->menu->spr[1] = sub_0207a944(0x1df, 0x80, 0x28, 0, 0);
    o->menu->spr[2] = sub_0207a944(0x1e1, 0xd0, 0x28, 0, 0);
    if (sub_0202eafc(0x53) != 0) {
        o->menu->spr[3] = sub_0207a944(0x1de, 0x30, 0x60, 0, 0);
    } else {
        o->menu->spr[3] = sub_0207a944(0x1de, -0xd0, 0x60, 0, 0);
    }
    o->menu->spr[4] = sub_0207a944(0x1e2, 0x80, 0x60, 0, 0);
    o->menu->spr[5] = sub_0207a944(0x1e0, 0xd0, 0x60, 0, 0);
    o->menu->w48 = sub_0207a944(0x1e3, 0, 0x78, 1, 0);
    sub_0207d260(o->menu->w48, 2);
}

/* 0x0203A4E8 */
void func_arm9_0203A4E8(Ctx *p)
{
    s32 i;
    s32 z;
    s32 e;
    s32 k;

    p->w2c = sub_0202a7c4(6, *(s16 *)(p->p20 + 8), func_arm9_0203A5CC);
    i = 0;
    z = 0;
    e = 8;
    k = 0x53;
    do {
        if (sub_0202eafc(k) == 0 && i == 3) {
            sub_0202ba14(p->menu->spr[i], e, p->w2c);
        } else {
            sub_0202ba14(p->menu->spr[i], z, p->w2c);
        }
        i++;
    } while (i < 6);
    sub_0207c034(p->menu->spr[*(s16 *)(p->p20 + 8)], 1, -1);
    func_arm9_0203BE18(p, 6, 0x10, 2, 1, 4);
}

/* 0x0203A5CC */
void func_arm9_0203A5CC(s32 a, s32 unused, u8 *b)
{
    Ctx *p = g_arm9_0213D918;
    s32 r = sub_020824b8(b);
    s32 chg;
    s32 i;

    if (a != -1 && a != *(s16 *)(p->p20 + 8)) {
        *(s16 *)(p->p20 + 8) = a;
        chg = 1;
    } else {
        chg = 0;
    }
    if (chg == 1) {
        for (i = 0; i < 6; i++) {
            sub_0207c034(p->menu->spr[i], 0, -1);
        }
        sub_0207c034(p->menu->spr[*(s16 *)(p->p20 + 8)], 1, -1);
        func_arm9_0203BE18(p, 6, 0x10, 2, 1, 4);
    } else {
        if (sub_0202b828(r) == 0) return;
        sub_020677e0();
        p->state = 0x3f2;
    }
}

/* 0x0203A6B8 */
void func_arm9_0203A6B8(Ctx *ctx)
{
    BigEntA a;
    BigEntB b;
    void *p;
    void *t;
    Menu *h;
    u16 *q;
    Text28 *s;

    a.kind = ctx->b28;
    a.f12 = 0xe;
    a.f16 = 2;
    a.f1a = 1;
    a.f14 = 2;
    p = sub_02032ae4(sub_02032eac(0));
    if (p != 0) {
        a.f08 = p;
        a.f02 = 1;
        a.f04 = 3;
        a.f0c = 0;
        a.f0e = 1;
        a.f10 = 2;
        a.f18 = 0;
        func_arm9_0203AC78(0, &a);
    }

    p = sub_02032ae4(sub_02032eac(1));
    if (p != 0) {
        a.f08 = p;
        a.f02 = 1;
        a.f04 = 8;
        a.f0c = 3;
        a.f0e = 4;
        a.f10 = 5;
        a.f18 = 0x29;
        func_arm9_0203AC78(1, &a);
    }

    p = sub_02032ae4(sub_02032eac(2));
    if (p != 0) {
        a.f08 = p;
        a.f02 = 1;
        a.f04 = 0xd;
        a.f0c = 6;
        a.f0e = 7;
        a.f10 = 8;
        a.f18 = 0x52;
        func_arm9_0203AC78(2, &a);
    }

    b.kind = ctx->b28;
    b.f0e = 0xe;
    b.f12 = 2;
    b.f16 = 1;
    b.f10 = 2;
    p = sub_02032ae4(sub_02032efc(0));
    if (p != 0) {
        b.f08 = p;
        b.f02 = 0x15;
        b.f04 = 6;
        b.f0c = 0;
        b.f14 = 0x7b;
        func_arm9_0203B7F0(0, &b);
    }

    p = sub_02032ae4(sub_02032efc(1));
    if (p != 0) {
        b.f08 = p;
        b.f02 = 0x15;
        b.f04 = 9;
        b.f0c = 3;
        b.f14 = 0x92;
        func_arm9_0203B7F0(1, &b);
    }

    p = sub_02032ae4(sub_02032efc(2));
    if (p != 0) {
        b.f08 = p;
        b.f02 = 0x15;
        b.f04 = 0xc;
        b.f0c = 6;
        b.f14 = 0xa9;
        func_arm9_0203B7F0(2, &b);
    }

    sub_020529ac();
    sub_0204fe74(ctx->b28, 4, 0x13, 7, 2, 0);

    if (ctx->menu->text[1].h12 != 0 && ctx->menu->text[1].h14 != 0) {
        sub_02051bc4(&ctx->menu->text[1]);
        sub_0201a154(&ctx->menu->text[1], 0, 0x28);
    }

    t = sub_0204a05c(0x10);
    sub_0203d86c(g_021357C8.money, 7, t, 0);

    h = ctx->menu;
    h->text[1].h4 = 2;
    h->text[1].hA = 0xc1;
    h->text[1].hC = 2;
    h->text[1].h12 = 7;
    h->text[1].h14 = 2;
    h->text[1].w1C = sub_0204a05c(0x1c0);
    h->text[1].w20 = sub_0204a05c(0x1c);
    h->text[1].w0 = 0xb;
    sub_02051330(&h->text[1]);
    sub_02052a0c(&h->text[1], t, 0, 0x270f);
    sub_020525b0(&h->text[1], 4, 0x13, ctx->b28);

    sub_0204fe74(ctx->b28, 0x16, 0x15, 9, 2, 0);

    if (ctx->menu->text[3].h12 != 0 && ctx->menu->text[3].h14 != 0) {
        sub_02051bc4(&ctx->menu->text[3]);
        sub_0201a154(&ctx->menu->text[3], 0, 0x28);
    }

    q = sub_0203441c(g_021357C8.map.unk0);

    s = &ctx->menu->text[3];
    s->h4 = 2;
    s->hA = 0xe1;
    s->hC = 2;
    s->h12 = 9;
    s->h14 = 2;
    s->w1C = sub_0204a05c((s->h12 * s->h14) << 5);
    s->w20 = sub_0204a05c((s->h12 * s->h14) << 1);
    s->w0 = 1;
    sub_02051330(s);
    sub_02052a0c(s, q, 0, 0x270f);
    sub_020525b0(s, 0x16, 0x15, ctx->b28);

    sub_020529c4();
}

/* 0x0203AABC */
void func_arm9_0203AABC(void)
{
    func_arm9_0203B170(0);
    func_arm9_0203B054(0);
    func_arm9_0203B170(1);
    func_arm9_0203B054(1);
    func_arm9_0203B170(2);
    func_arm9_0203B054(2);
    func_arm9_0203BAB0(0);
    func_arm9_0203B9EC(0);
    func_arm9_0203BAB0(1);
    func_arm9_0203B9EC(1);
    func_arm9_0203BAB0(2);
    func_arm9_0203B9EC(2);
}

/* 0x0203AB24 */
void func_arm9_0203AB24(s8 a, s8 b)
{
    char *const *h;
    g_arm9_0213D915 = a;
    h = sub_0205adf0(0x79);
    sub_0204e8b8(h, a, -1, b);
}

/* 0x0203AB58 */
void func_arm9_0203AB58(void) {
    s8 v = g_arm9_0213D915;
    if (v == -1) {
        return;
    }
    sub_0204f4a4(v);
    g_arm9_0213D915 = -1;
}

/* 0x0203AB88 */
s32 func_arm9_0203AB88(s32 idx, s32 a, s32 b, s32 c)
{
    Cfg s;
    s32 m = a & 1;

    if (m != 0) {
        if (g_arm9_0213D915 == -1) return 0xff;
    } else {
        if (g_arm9_0213D914 == -1) return 0xff;
    }
    s.f0 = a;
    s.f4 = b;
    s.f8 = c;
    s.fc = (m != 0) ? (u8)g_arm9_0213D915 : (u8)g_arm9_0213D914; /* ROM: ldrb */
    s.f10 = g_arm9_02101E50[idx * 4];
    s.f14 = g_arm9_02101E50[idx * 4 + 1];
    s.f18 = g_arm9_02101E50[idx * 4 + 2];
    s.f1c = g_arm9_02101E50[idx * 4 + 3];
    s.f20 = 0;
    s.f22 = 0;
    s.f24 = 0xffff;
    s.f26 = 0xffff;
    s.f28 = 0xffff;
    s.f2c = 0;
    return sub_0204f510(&s);
}

/* 0x0203AC78 */
void func_arm9_0203AC78(s32 idx, BigEntA *in)
{
    Ent3AC78 *o = &g_arm9_0213DC58[idx];
    s16 *p;
    Sub3AC78 *q;

    if ((o->b1 & 1) != 0) {
        return;
    }
    o->b0 = in->kind;
    o->b1 = 3;
    o->h2 = in->f02;
    o->h4 = in->f04;
    o->p8 = in->f08;
    o->h10 = in->f0c;
    o->h20 = in->f10;
    o->h18 = in->f0e;
    o->h22 = in->f12;
    o->h24 = in->f14;
    o->h26 = in->f16;
    o->h28 = in->f18;
    o->h2A = in->f1a;
    o->h2C = 0x29;
    sub_0201a154(&o->a30, 0, 0x28);
    sub_0201a154(&o->a58, 0, 0x28);
    sub_0201a154(&o->a80, 0, 0x28);
    sub_0201a154(&o->aA8, 0, 0x28);
    p = sub_0204fbdc(o->b0);
    if ((o->h2A & 1) != 0) {
        o->wC = sub_0207aaa8(0x1ed, (p[7] + (o->h2 + 4)) << 3, (p[8] + (o->h4 - 1)) << 3, o->h10, 0);
        sub_0207d298(o->wC, o->h24);
        sub_0207c250(o->wC, 0x10);
        o->w1C = sub_02033448(0, (p[7] + (o->h2 + 0xd)) << 3, (p[8] + (o->h4 + 2)) << 3, o->h20, 0xffff);
        sub_0207d298(o->w1C, o->h24);
        sub_0207c250(o->w1C, 0x10);
        o->w14 = sub_0207aaa8(sub_020306ec(o->p8->w4), (p[7] + o->h2) << 3, (p[8] + o->h4) << 3, o->h18, 0);
        sub_0207d298(o->w1C, o->h24);
        sub_0207c250(o->w1C, 0x10);
    } else {
        o->wC = sub_0207a944(0x1ed, (p[7] + (o->h2 + 4)) << 3, (p[8] + (o->h4 - 1)) << 3, o->h10, 0);
        sub_0207d260(o->wC, o->h24);
        sub_0207c21c(o->wC, 0x10);
        o->w1C = sub_020333c4(0, (p[7] + (o->h2 + 0xd)) << 3, (p[8] + (o->h4 + 2)) << 3, o->h20, 0xffff);
        sub_0207d260(o->w1C, o->h24);
        sub_0207c21c(o->w1C, 0x10);
        o->w14 = sub_0207aaa8(sub_020306ec(o->p8->w4), (p[7] + o->h2) << 3, (p[8] + o->h4) << 3, o->h18, 0);
        sub_0207d298(o->w1C, o->h24);
        sub_0207c250(o->w1C, 0x10);
    }
    o->sD0.b0 = 0;
    o->sD0.b1 = o->h26;
    o->sD0.h2 = o->h28 + 0x1b;
    o->sD0.b4 = o->h22;
    o->sD0.b5 = 0;
    o->sD0.b6 = 4;
    o->sD0.w8 = (o->p8 != 0) ? o->p8->w3c : 0;
    o->sD0.wC = 0;
    o->sD0.w10 = (o->p8 != 0) ? o->p8->w40 : 0;
    if ((o->h2A & 1) != 0) {
        sub_02052f98(&o->sD0);
    } else {
        sub_02052ec8(&o->sD0);
    }
    o->s174.b0 = 1;
    q = &o->s174;
    q->b1 = o->h26;
    q->h2 = o->h28 + 0x26;
    q->b4 = o->h22;
    q->b5 = 0;
    q->b6 = 4;
    q->w8 = (o->p8 != 0) ? o->p8->h44 : 0;
    q->wC = 0;
    q->w10 = (o->p8 != 0) ? o->p8->h46 : 0;
    if ((o->h2A & 1) != 0) {
        sub_02052f98(q);
    } else {
        sub_02052ec8(q);
    }
}

/* 0x0203B054 */
void func_arm9_0203B054(s16 idx)
{
    Ent3AC78 *p = &g_arm9_0213DC58[idx];

    if ((p->b1 & 1) == 0) {
        return;
    }
    sub_0204fe74(p->b0, p->h2, p->h4, 0xd, 4, 0);
    sub_0204ff40(p->b0);
    if (p->a30.h12 != 0 && p->a30.h14 != 0) {
        sub_02051bc4(&p->a30);
        sub_0201a154(&p->a30, 0, 0x28);
    }
    if (p->a58.h12 != 0 && p->a58.h14 != 0) {
        sub_02051bc4(&p->a58);
        sub_0201a154(&p->a58, 0, 0x28);
    }
    if (p->a80.h12 != 0 && p->a80.h14 != 0) {
        sub_02051bc4(&p->a80);
        sub_0201a154(&p->a80, 0, 0x28);
    }
    if (p->aA8.h12 != 0 && p->aA8.h14 != 0) {
        sub_02051bc4(&p->aA8);
        sub_0201a154(&p->aA8, 0, 0x28);
    }
    sub_0201a154(p, 0, 0x218);
}

/* 0x0203B170 */
void func_arm9_0203B170(s16 idx)
{
    Ent3AC78 *e = &g_arm9_0213DC58[idx];
    if ((e->b1 & 1) == 0) {
        return;
    }
    if ((e->h2A & 1) != 0) {
        sub_0207ad14(e->wC);
        sub_0207ad14(e->w1C);
        sub_0207ad14(e->w14);
        return;
    }
    sub_0207ac54(e->wC);
    sub_0207ac54(e->w1C);
    sub_0207ac54(e->w14);
}

#define B8(p, o) (*(u8 *)((p) + (o)))
#define S16(p, o) (*(s16 *)((p) + (o)))
#define U16(p, o) (*(u16 *)((p) + (o)))
#define S32(p, o) (*(s32 *)((p) + (o)))
#define U32(p, o) (*(u32 *)((p) + (o)))
/* 0x0203B1D0 */
void func_arm9_0203B1D0(void)
{
    s32 i;
    u8 *sl;
    u8 *sb;
    u8 *q;

    sb = &g_arm9_0213DC58[0].b0;
    for (i = 0; i < 3; i++) {
        if (B8(sb, 1) & 1) {
            if (S32(sb, 8) == 0) {
                if (U16(sb, 0x2a) & 1) {
                    sub_0207c250(S32(sb, 0xc), 0x10);
                    sub_0207c250(S32(sb, 0x1c), 0x10);
                    sub_0207c250(S32(sb, 0x14), 0x10);
                } else {
                    sub_0207c21c(S32(sb, 0xc), 0x10);
                    sub_0207c21c(S32(sb, 0x1c), 0x10);
                    sub_0207c21c(S32(sb, 0x14), 0x10);
                }
            } else {
                if (U16(sb, 0x2a) & 1) {
                    sub_0207c2bc(S32(sb, 0xc), 0x10);
                    sub_0207c2bc(S32(sb, 0x1c), 0x10);
                    sub_0207c2bc(S32(sb, 0x14), 0x10);
                } else {
                    sub_0207c284(S32(sb, 0xc), 0x10);
                    sub_0207c284(S32(sb, 0x1c), 0x10);
                    sub_0207c284(S32(sb, 0x14), 0x10);
                }
            }

            sl = sub_0204fbdc(B8(sb, 0));

            if (U16(sb, 0x2a) & 1) {
                q = sub_0207c338(S32(sb, 0xc));
            } else {
                q = sub_0207c2f4(S32(sb, 0xc));
            }
            if (q != 0) {
                U16(q, 2) = (S16(sl, 0xe) + (S16(sb, 2) + 4)) << 3;
                U16(q, 6) = (S16(sl, 0x10) + (S16(sb, 4) - 1)) << 3;
            }

            if (U16(sb, 0x2a) & 1) {
                q = sub_0207c338(S32(sb, 0x1c));
            } else {
                q = sub_0207c2f4(S32(sb, 0x1c));
            }
            if (q != 0) {
                U16(q, 2) = (S16(sl, 0xe) + (S16(sb, 2) + 0xd)) << 3;
                U16(q, 6) = (S16(sl, 0x10) + (S16(sb, 4) + 2)) << 3;
            }

            if (U16(sb, 0x2a) & 1) {
                q = sub_0207c338(S32(sb, 0x14));
            } else {
                q = sub_0207c2f4(S32(sb, 0x14));
            }
            if (q != 0) {
                U16(q, 2) = (S16(sl, 0xe) + S16(sb, 2)) << 3;
                U16(q, 6) = (S16(sl, 0x10) + S16(sb, 4)) << 3;
            }

            if (B8(sb, 1) & 2) {
                B8(sb, 1) = B8(sb, 1) & ~2;
                sub_0204fe74(B8(sb, 0), S16(sb, 2), S16(sb, 4), 0xd, 4, 0);
                if (S32(sb, 8) == 0) {
                    sub_0204ff40(B8(sb, 0));
                    return;
                }

                if (U16(sb, 0x2a) & 1) {
                    sub_020334f8(B8(S32(sb, 8), 0x1a), (u16)S32(sb, 0x1c));
                } else {
                    sub_020334cc(B8(S32(sb, 8), 0x1a), (u16)S32(sb, 0x1c));
                }
                sub_020533b4(sb + 0xd0, S16(sb, 2) + 6, S16(sb, 4) + 2, B8(sb, 0));
                sub_020533b4(sb + 0x174, S16(sb, 2) + 0xd, S16(sb, 4) + 2, B8(sb, 0));

                if (S16(sb, 0x6a) != 0 && S16(sb, 0x6c) != 0) {
                    sub_02051bc4(sb + 0x58);
                    sub_0201a154(sb + 0x58, 0, 0x28);
                }
                sl = sub_0204a05c(6);
                sub_0203d86c((u32)S16(S32(sb, 8), 0x76), 2, (u16 *)sl, 0);
                U16(sb, 0x5c) = S16(sb, 0x26) & 0xff;
                U16(sb, 0x62) = S16(sb, 0x28) + 1;
                U16(sb, 0x64) = 5;
                U16(sb, 0x6a) = 3;
                U16(sb, 0x6c) = 1;
                S32(sb, 0x74) = (s32)sub_0204a05c(0x60);
                S32(sb, 0x78) = (s32)sub_0204a05c(6);
                S32(sb, 0x58) = U16(sb, 0x2a);
                sub_02051330(sb + 0x58);
                sub_02052a0c(sb + 0x58, (u16 *)sl, 0, 0x270f);
                sub_020525b0(sb + 0x58, S16(sb, 2) + 0x10, S16(sb, 4) + 1, B8(sb, 0));

                if (S16(sb, 0x6a) != 0 && S16(sb, 0x6c) != 0) {
                    sub_02051bc4(sb + 0x58);
                    sub_0201a154(sb + 0x58, 0, 0x28);
                }
                sl = (u8 *)S32(sb, 8);
                U16(sb, 0x5c) = S16(sb, 0x26) & 0xff;
                U16(sb, 0x62) = S16(sb, 0x28) + 4;
                U16(sb, 0x64) = 1;
                U16(sb, 0x6a) = 8;
                U16(sb, 0x6c) = 2;
                S32(sb, 0x74) = (s32)sub_0204a05c(0x200);
                S32(sb, 0x78) = (s32)sub_0204a05c(0x20);
                S32(sb, 0x58) = U16(sb, 0x2a);
                sub_02051330(sb + 0x58);
                sub_02052a0c(sb + 0x58, (u16 *)(sl + 8), 0, 0x270f);
                sub_020525b0(sb + 0x58, S16(sb, 2) + 4, S16(sb, 4), B8(sb, 0));

                if (S16(sb, 0x92) != 0 && S16(sb, 0x94) != 0) {
                    sub_02051bc4(sb + 0x80);
                    sub_0201a154(sb + 0x80, 0, 0x28);
                }
                sl = sub_0204a05c(0xe);
                sub_0203d86c(U32(S32(sb, 8), 0x3c), 4, (u16 *)sl, 0);
                U16(sl, 8) = 0xb;
                sub_0203d86c(U32(S32(sb, 8), 0x40), 4, (u16 *)(sl + 0xa), 0);
                U16(sb, 0x84) = S16(sb, 0x26) & 0xff;
                U16(sb, 0x8a) = S16(sb, 0x28) + 0x14;
                U16(sb, 0x8c) = 4;
                U16(sb, 0x92) = 7;
                U16(sb, 0x94) = 1;
                S32(sb, 0x9c) = (s32)sub_0204a05c(0xe0);
                S32(sb, 0xa0) = (s32)sub_0204a05c(0xe);
                S32(sb, 0x80) = U16(sb, 0x2a);
                sub_02051330(sb + 0x80);
                sub_02052a0c(sb + 0x80, (u16 *)sl, 0, 0x270f);
                sub_020525b0(sb + 0x80, S16(sb, 2) + 4, S16(sb, 4) + 3, B8(sb, 0));

                if (S16(sb, 0xba) != 0 && S16(sb, 0xbc) != 0) {
                    sub_02051bc4(sb + 0xa8);
                    sub_0201a154(sb + 0xa8, 0, 0x28);
                }
                sl = sub_0204a05c(0xe);
                sub_0203d86c((u32)S16(S32(sb, 8), 0x44), 4, (u16 *)sl, 0);
                U16(sl, 8) = 0xb;
                sub_0203d86c((u32)S16(S32(sb, 8), 0x46), 4, (u16 *)(sl + 0xa), 0);
                U16(sb, 0xac) = S16(sb, 0x26) & 0xff;
                U16(sb, 0xb2) = S16(sb, 0x28) + 0x1f;
                U16(sb, 0xb4) = 4;
                U16(sb, 0xba) = 7;
                U16(sb, 0xbc) = 1;
                S32(sb, 0xc4) = (s32)sub_0204a05c(0xe0);
                S32(sb, 0xc8) = (s32)sub_0204a05c(0xe);
                S32(sb, 0xa8) = U16(sb, 0x2a);
                sub_02051330(sb + 0xa8);
                sub_02052a0c(sb + 0xa8, (u16 *)sl, 0, 0x270f);
                sub_020525b0(sb + 0xa8, S16(sb, 2) + 0xb, S16(sb, 4) + 3, B8(sb, 0));
            }
        }
        sb += 0x218;
    }
}

/* 0x0203B7F0 */
void func_arm9_0203B7F0(s32 idx, BigEntB *in)
{
    Slot0203D91C *p;
    Pal0203BAF0 *e;
    s32 t0;
    s32 t1;

    p = &g_arm9_0213D91C[idx];
    if ((p->b1 & 1) != 0) {
        return;
    }
    p->b0 = in->kind;
    p->b1 = 3;
    p->h2 = in->f02;
    p->h4 = in->f04;
    p->w8 = in->f08;
    p->h10 = in->f0c;
    p->h12 = in->f0e;
    p->h14 = in->f10;
    p->h16 = in->f12;
    p->h18 = in->f14;
    p->h1a = in->f16;
    p->h1c = 0x29;
    sub_0201a154(&p->t20, 0, 0x28);
    sub_0201a154(&p->t48, 0, 0x28);
    e = sub_0204fbdc(p->b0);
    if ((p->h1a & 1) != 0) {
        p->wc = sub_0207aaa8(0x1ed, (e->h0E + p->h2) * 8, (e->h10 + (p->h4 + 1)) * 8, p->h10, 0);
        sub_0207c078(p->wc, 2, -1);
        sub_0207d298(p->wc, p->h14);
        sub_0207c250(p->wc, 0x10);
    } else {
        p->wc = sub_0207a944(0x1ed, (e->h0E + p->h2) * 8, (e->h10 + (p->h4 + 1)) * 8, p->h10, 0);
        sub_0207c034(p->wc, 2, -1);
        sub_0207d260(p->wc, p->h14);
        sub_0207c21c(p->wc, 0x10);
    }
    p->b70 = 0;
    p->b71 = p->h16;
    p->h72 = p->h18 + 0x14;
    p->b74 = p->h12;
    p->b75 = 0;
    p->b76 = 4;
    t0 = 0;
    if (p->w8 != 0) {
        t0 = p->w8->w3c;
    }
    p->w78 = t0;
    p->w7c = 0;
    t1 = 0;
    if (p->w8 != 0) {
        t1 = p->w8->w40;
    }
    p->w80 = t1;
    if ((p->h1a & 1) != 0) {
        sub_02052f98(&p->b70);
    } else {
        sub_02052ec8(&p->b70);
    }
}

/* 0x0203B9EC */
void func_arm9_0203B9EC(s16 idx)
{
    Slot0203D91C *p = &g_arm9_0213D91C[idx];

    if ((p->b1 & 1) == 0) {
        return;
    }
    sub_0204fe74(p->b0, p->h2, p->h4, 10, 4, 0);
    sub_0204ff40(p->b0);
    if (p->t20.h12 != 0 && p->t20.h14 != 0) {
        sub_02051bc4(&p->t20);
        sub_0201a154(&p->t20, 0, 0x28);
    }
    if (p->t48.h12 != 0 && p->t48.h14 != 0) {
        sub_02051bc4(&p->t48);
        sub_0201a154(&p->t48, 0, 0x28);
    }
    sub_0201a154(p, 0, 0x114);
}

/* 0x0203BAB0 */
void func_arm9_0203BAB0(s16 idx)
{
    Slot0203D91C *p;
    p = &g_arm9_0213D91C[idx];
    if (!(p->b1 & 1)) {
        return;
    }
    if (p->h1a & 1) {
        sub_0207ad14(p->wc);
    } else {
        sub_0207ac54(p->wc);
    }
}

/* 0x0203BAF0 */
void func_arm9_0203BAF0(void)
{
    void *x;
    s32 i;
    Slot0203D91C *e;
    T0203BAF0 *t;
    Pal0203BAF0 *pal;
    u16 *name;

    e = g_arm9_0213D91C;
    for (i = 0; i < 3; i++) {
        if ((e->b1 & 1) != 0) {
            if (e->w8 == 0) {
                if ((e->h1a & 1) != 0) {
                    sub_0207c250(e->wc, 0x10);
                } else {
                    sub_0207c21c(e->wc, 0x10);
                }
            } else {
                if ((e->h1a & 1) != 0) {
                    sub_0207c2bc(e->wc, 0x10);
                } else {
                    sub_0207c284(e->wc, 0x10);
                }
            }
            if (e->b0 == 0xff) {
                if ((e->h1a & 1) != 0) {
                    t = sub_0207c338(e->wc);
                } else {
                    t = sub_0207c2f4(e->wc);
                }
                if (t != 0) {
                    t->h2 = e->h2 << 3;
                    t->h6 = (e->h4 - 1) << 3;
                }
            } else {
                pal = sub_0204fbdc(e->b0);
                if ((e->h1a & 1) != 0) {
                    t = sub_0207c338(e->wc);
                } else {
                    t = sub_0207c2f4(e->wc);
                }
                if (t != 0) {
                    t->h2 = (pal->h0E + e->h2) << 3;
                    t->h6 = (pal->h10 + (e->h4 - 1)) << 3;
                }
            }
            if ((e->b1 & 2) != 0) {
                e->b1 = e->b1 & ~2;
                sub_0204fe74(e->b0, e->h2, e->h4, 10, 4, 0);
                if (e->w8 == 0) {
                    sub_0204ff40(e->b0);
                    return;
                }
                sub_020533b4(&e->b70, e->h2 + 2, e->h4 + 2, e->b0);
                if (e->t48.h12 != 0 && e->t48.h14 != 0) {
                    sub_02051bc4(&e->t48);
                    sub_0201a154(&e->t48, 0, 0x28);
                }
                x = sub_0204a05c(6);
                sub_0203d86c(e->w8->h76, 2, x, 0);
                e->t48.h4 = (u8)e->h16;
                e->t48.hA = e->h18 + 1;
                e->t48.hC = 5;
                e->t48.h12 = 3;
                e->t48.h14 = 1;
                e->t48.w1C = sub_0204a05c(0x60);
                e->t48.w20 = sub_0204a05c(6);
                e->t48.w0 = e->h1a;
                sub_02051330(&e->t48);
                sub_02052a0c(&e->t48, x, 0, 0x270f);
                sub_020525b0(&e->t48, e->h2 + 8, e->h4 + 2, e->b0);
                if (e->t48.h12 != 0 && e->t48.h14 != 0) {
                    sub_02051bc4(&e->t48);
                    sub_0201a154(&e->t48, 0, 0x28);
                }
                name = e->w8->name;
                e->t48.h4 = (u8)e->h16;
                e->t48.hA = e->h18 + 4;
                e->t48.hC = 1;
                e->t48.h12 = 8;
                e->t48.h14 = 2;
                e->t48.w1C = sub_0204a05c(0x200);
                e->t48.w20 = sub_0204a05c(0x20);
                e->t48.w0 = e->h1a;
                sub_02051330(&e->t48);
                sub_02052a0c(&e->t48, name, 0, 0x270f);
                sub_020525b0(&e->t48, e->h2, e->h4, e->b0);
            }
        }
        e++;
    }
}

/* 0x0203BE18 */
void func_arm9_0203BE18(Ctx *o, s16 x, s16 y, s16 b, u16 p5, u16 p6)
{
    u16 tbl[6] = { 0, 1, 2, 3, 4, 5 }; /* .rodata 02101E44 */
    Cfg0203BE18 c;
    Menu *q;
    u16 *v;

    q = o->menu;
    if (q->text[0].h12 != 0 && q->text[0].h14 != 0) {
        sub_02051bc4(&q->text[0]);
        sub_0201a154(&o->menu->text[0], 0, 0x28);
    }
    c.b0 = b;
    c.h2 = 0;
    c.h4 = 0;
    c.h6 = x;
    c.h8 = y;
    c.ha = 0;
    c.hc = 0;
    c.he = 0x14;
    c.h10 = 2;
    c.w14 = 0;
    c.h18 = 0x20;
    c.h1a = 0x20;
    if ((p6 & 1) != 0) {
        sub_0204a3d0(&c);
    } else {
        sub_0204a3a4(&c);
    }
    v = sub_0203df2c(tbl[*(s16 *)(o->p20 + 8)]);
    sub_0203db84(0, (u16 *)g_021357C8.name);
    v = sub_0203c5e8(v);
    q = o->menu;
    q->text[0].h4 = b;
    q->text[0].hA = p5 + 1;
    q->text[0].hC = 2;
    q->text[0].h12 = 0x14;
    q->text[0].h14 = 2;
    *(s32 *)&q->text[0].w1C = -1;
    *(s32 *)&q->text[0].w20 = -1;
    q->text[0].w0 = p6 | 0x84;
    sub_02051330(&q->text[0]);
    sub_02052a0c(&q->text[0], v, 0, 0x270f);
    sub_02052474(x, y, &q->text[0]);
}

/* own data */
const s16 g_arm9_02101E50[8] = { 32, 24, 32, 24, 32, 0, 32, 24 };

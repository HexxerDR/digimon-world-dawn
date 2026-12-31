/* arm9_020e706c: 15 functions 0x020E706C-0x020E7614. A task that shows two values on the lower screen; at the end two
   functions that open and close the windows of the task of arm9_020e7614. UNDECIDABLE: whether the edge is at 020E7518; only that file
   calls the two, but they use no variable, so the data does not show to which file they belong. */
#include "types.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_h.h"
#include "shared/structs_e.h"
#include "shared/structs_h.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void); /* destructor */
    u8 pad14[8];
    s32 w1c;
    s32 w20;
    s32 w24; /* state */
    s32 w28; /* first value, 1 to 10 is shown */
    s32 w2c; /* second value */
    s32 w30; /* sprite set, -1 = none */
    u16 h34; /* key of the background */
    s32 w38; /* 1: the background is loaded */
} Task020E706C;

/* The object of 020E7518 and 020E75A8: Task020E7614 of arm9_020e7614.c, only the members used here. */
typedef struct {
    u8 pad0[0x24];
    s32 w24; /* sprite set */
    u8 pad28[4];
    s32 w2c; /* sprite set */
    u8 pad30[0xc];
    s8 b3c; /* window */
    u8 b3d; /* window */
} Obj020E7518;

void *func_arm9_020E706C(void);
void func_arm9_020E7090(s32 a, s32 b);
void func_arm9_020E7100(void);
s32 func_arm9_020E7120(void);
void func_arm9_020E713C(s32 a);
void func_arm9_020E71E0(void);
void func_arm9_020E723C(s32 a);
void func_arm9_020E72E0(void);
void func_arm9_020E731C(s32 a, s32 b);
void func_arm9_020E73B0(void);
void func_arm9_020E7414(Task020E706C *o);
void func_arm9_020E74B4(void);
void func_arm9_020E750C(void);
void func_arm9_020E7518(Obj020E7518 *o);
void func_arm9_020E75A8(Obj020E7518 *o);

u8 g_arm9_0212FC60[11] = { 1, 0, 2, 4, 6, 8, 10, 12, 14, 16, 18 }; /* frame for a value */

SpriteEntry g_arm9_0212FC6C[2] = {
    { 0x262, 0x80, 0xc8, 0, 0, 0, 0, 0, -1, 0 },
    { 0x262, 0x80, 0xe8, 0, 0, 0, 0, 2, -1, 0 },
};

s16 g_arm9_0212FC8C[54] = {
    1, 0, 5, 0, 200, 1, 0, 5, 1, 232, 1, 0, 2, 1, 1, 5,
    0, 136, 1, 0, 5, 1, 200, 1, 0, 2, 1, 2, 5, 0, 104, 1,
    0, 5, 1, 136, 1, 0, 2, 1, 3, 5, 0, 104, 0, 0, 5, 1,
    136, 0, 0, 2, 15, 0,
}; /* sprite script */

u32 g_arm9_021FA8D8; /* the task */

/* 0x020E706C */
void *func_arm9_020E706C(void)
{
    u32 v = g_arm9_021FA8D8;
    if (v != 0) {
        return sub_02082478(v);
    }
    return 0;
}

/* 0x020E7090 */
void func_arm9_020E7090(s32 a, s32 b)
{
    Task020E706C *o = sub_02082320(func_arm9_020E750C, 0x110);
    o->f10 = func_arm9_020E74B4;
    o->w24 = 0;
    o->w1c = a;
    o->w20 = b;
    o->w28 = 0;
    o->w2c = 0;
    o->w30 = -1;
    o->h34 = 0;
    o->w38 = 0;
    func_arm9_020E7414(o);
    g_arm9_021FA8D8 = sub_020824b8(o);
}

/* 0x020E7100 */
void func_arm9_020E7100(void)
{
    if (g_arm9_021FA8D8 != 0) {
        sub_020823e8(g_arm9_021FA8D8);
    }
}

/* 0x020E7120 */
s32 func_arm9_020E7120(void)
{
    return g_arm9_021FA8D8 == 0;
}

/* 0x020E713C */
void func_arm9_020E713C(s32 a)
{
    Task020E706C *o = func_arm9_020E706C();

    if (o == 0) {
        return;
    }
    o->w28 = a;
    switch (o->w24) {
    case 0:
        sub_020cf7c0(o->w30, 1);
        o->w24 = 1;
        break;
    case 1:
    case 2:
        break;
    }
    if (o->w28 > 0 && o->w28 < 0xb) {
        sub_020cfc44(o->w30, 0, g_arm9_0212FC60[o->w28], -1);
    }
    if (o->w2c > 0 && o->w2c < 0xb) {
        sub_020cfc44(o->w30, 1, g_arm9_0212FC60[o->w2c], -1);
    }
}

/* 0x020E71E0 */
void func_arm9_020E71E0(void)
{
    Task020E706C *p = func_arm9_020E706C();
    s32 s;
    if (p == 0 || (s = p->w24) == 0) return;
    switch (s) {
    case 1:
        sub_020cf7c0(p->w30, 0);
        p->w24 = 0;
        break;
    case 2:
        sub_020cf7c0(p->w30, 0);
        p->w24 = 0;
        break;
    }
}

/* 0x020E723C */
void func_arm9_020E723C(s32 a)
{
    Task020E706C *o = func_arm9_020E706C();

    if (o == 0) {
        return;
    }
    o->w2c = a;
    switch (o->w24) {
    case 0:
    case 1:
        sub_020cf7c0(o->w30, 2);
        o->w24 = 2;
        break;
    case 2:
        break;
    }
    if (o->w28 > 0 && o->w28 < 0xb) {
        sub_020cfc44(o->w30, 0, g_arm9_0212FC60[o->w28], -1);
    }
    if (o->w2c > 0 && o->w2c < 0xb) {
        sub_020cfc44(o->w30, 1, g_arm9_0212FC60[o->w2c], -1);
    }
}

/* 0x020E72E0 */
void func_arm9_020E72E0(void)
{
    Task020E706C *p = func_arm9_020E706C();
    s32 st;

    if (p == NULL) {
        return;
    }
    st = p->w24;
    if (st == 0) {
        return;
    }
    if (st == 1) {
        return;
    }
    if (st != 2) {
        return;
    }
    sub_020cf7c0(p->w30, 1);
    p->w24 = 1;
}

/* 0x020E731C */
void func_arm9_020E731C(s32 a, s32 b)
{
    Task020E706C *o = func_arm9_020E706C();
    if (o == 0) {
        return;
    }
    o->w28 = a;
    o->w2c = b;
    sub_020cf7c0(o->w30, 3);
    o->w24 = 2;
    if (o->w28 > 0 && o->w28 < 0xb) {
        sub_020cfc44(o->w30, 0, g_arm9_0212FC60[o->w28], -1);
    }
    if (o->w2c > 0 && o->w2c < 0xb) {
        sub_020cfc44(o->w30, 1, g_arm9_0212FC60[o->w2c], -1);
    }
}

/* 0x020E73B0 */
void func_arm9_020E73B0(void)
{
    Task020E706C *o = func_arm9_020E706C();
    if (o == 0) return;
    if (o->w38 != 1) return;
    sub_0204b934(0, o->h34);
    sub_0204a8e0(0, 0, 0, 0x20, 0x18, 0);
    o->w38 = 0;
}

/* 0x020E7414 */
void func_arm9_020E7414(Task020E706C *o)
{
    u8 buf[0x18];

    o->w24 = 0;
    sub_0204a3fc(0x71, buf);
    o->h34 = sub_0204b184(buf, 0, 0xffff, o->w1c + 2, 0, 0, 0x20, 0x18, 0, 0);
    o->w38 = 1;
    o->w30 = sub_020cf314(g_arm9_0212FC6C, 2, o->w20, 0);
    sub_020cf668(o->w30, g_arm9_0212FC8C);
}

/* 0x020E74B4 */
void func_arm9_020E74B4(void)
{
    Task020E706C *o = sub_0208245c();
    if (o->w38 == 1) {
        sub_0204b934(0, o->h34);
        o->w38 = 0;
    }
    if (o->w30 >= 0) {
        sub_020cf6bc(o->w30);
        o->w30 = -1;
    }
    g_arm9_021FA8D8 = 0;
}

/* 0x020E750C */
void func_arm9_020E750C(void)
{
    sub_0208245c();
}

/* 0x020E7518 */
void func_arm9_020E7518(Obj020E7518 *o)
{
    WindowDesc c;
    o->b3c = sub_0204e95c(100, -1, 7);
    c.unk0 = 1;
    c.unk4 = 0;
    c.unk8 = -1;
    c.unkC = o->b3c;
    c.unk10 = 0;
    c.unk14 = 7;
    c.unk18 = 0x20;
    c.unk1C = 5;
    c.unk20 = 0;
    c.unk22 = 0;
    c.unk24 = 0x3c;
    c.unk26 = 0xffff;
    c.unk28 = 0xffff;
    c.unk2C = 0;
    o->b3d = sub_0204f510(&c);
}

/* 0x020E75A8 */
void func_arm9_020E75A8(Obj020E7518 *o)
{
    if (o->b3d != 0xff) {
        sub_0204f99c(o->b3d);
        o->b3d = 0xff;
    }
    if (o->b3c >= 0) {
        sub_0204f384(o->b3c);
        o->b3c = -1;
    }
    if (o->w24 >= 0) {
        sub_020cf6bc(o->w24);
        o->w24 = -1;
    }
    if (o->w2c >= 0) {
        sub_020cf6bc(o->w2c);
        o->w2c = -1;
    }
}

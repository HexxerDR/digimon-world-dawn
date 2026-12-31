/* arm9_020e6da8: 8 functions 0x020E6DA8-0x020E706C. A screen with a fixed set of sprites; a task. */
#include "types.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_h.h"
#include "shared/structs_h.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void); /* destructor */
    u8 pad14[8];
    s32 w1c; /* state */
    s32 w20; /* 1: leave */
    u16 h24; /* key of BG 2 */
    u16 h26; /* key of BG 3 */
    s32 w28; /* sprite set, -1 = none */
} Task020E6DA8;

void *func_arm9_020E6DA8(void);
void func_arm9_020E6DCC(void);
s32 func_arm9_020E6E14(void);
void func_arm9_020E6E50(void);
s32 func_arm9_020E6E68(void);
void func_arm9_020E6E84(Task020E6DA8 *o);
void func_arm9_020E6F90(void);
void func_arm9_020E6FE4(void);

SpriteEntry g_arm9_0212FB80[14] = {
    { 0x1c6, 0x80, 0x60, 0, 0, 0, 0, 0, -1, 0 },
    { 0x1c8, 0x80, 0x60, 3, 0, 0, 0, 0, -1, 0 },
    { 0x1c3, 0x80, 0x60, 5, 0, 0, 3, 0, -1, 0 },
    { 0x1c4, 0x18, 0x70, 8, 0, 0, 3, 0, -1, 0 },
    { 0x1c4, 0x50, 0x20, 8, 0, 0, 3, 1, -1, 0 },
    { 0x1c4, 0, 0x3c, 8, 0, 0, 3, 1, -1, 0 },
    { 0x1c4, 0x38, 0x54, 8, 0, 0, 3, 2, -1, 0 },
    { 0x1c5, 0xf0, 0x38, 9, 0, 0, 3, 0, -1, 0 },
    { 0x1c5, 0xc0, 0x60, 9, 0, 0, 3, 1, -1, 0 },
    { 0x1c5, 0xf8, 0x70, 9, 0, 0, 3, 2, -1, 0 },
    { 0x1c5, 0xe8, 0x98, 9, 0, 0, 3, 3, -1, 0 },
    { 0x1c5, 0x98, 0xb0, 9, 0, 0, 3, 4, -1, 0 },
    { 0x1c5, 0xe0, 0x40, 9, 0, 0, 3, 4, -1, 0 },
    { 0x1c5, 0xc8, 0x90, 9, 0, 0, 3, 5, -1, 0 },
};

u32 g_arm9_021FA8D4; /* task of the screen */

/* 0x020E6DA8 */
void *func_arm9_020E6DA8(void)
{
    u32 v = g_arm9_021FA8D4;
    if (v != 0) {
        return sub_02082478(v);
    }
    return 0;
}

/* 0x020E6DCC */
void func_arm9_020E6DCC(void)
{
    Task020E6DA8 *p = sub_02082320(func_arm9_020E6FE4, 0x110);
    p->f10 = func_arm9_020E6F90;
    p->w20 = 0;
    func_arm9_020E6E84(p);
    g_arm9_021FA8D4 = sub_020824b8(p);
}

/* 0x020E6E14 */
s32 func_arm9_020E6E14(void)
{
    Task020E6DA8 *p = func_arm9_020E6DA8();

    if (p == NULL) {
        return 0;
    }
    if (p->w20 == 1) {
        return 0;
    }
    if (sub_020ccba0(1) != 1) {
        return 1;
    }
    return 0;
}

/* 0x020E6E50 */
void func_arm9_020E6E50(void)
{
    Task020E6DA8 *p = func_arm9_020E6DA8();
    if (p != NULL) {
        p->w20 = 1;
    }
}

/* 0x020E6E68 */
s32 func_arm9_020E6E68(void)
{
    return g_arm9_021FA8D4 == 0;
}

/* 0x020E6E84 */
void func_arm9_020E6E84(Task020E6DA8 *o)
{
    u8 b[24];
    u8 a[24];
    s32 n;

    o->w1c = 0;
    sub_0202de40();
    sub_0202eb88(0x11);
    sub_0204a3fc(0x110, a);
    o->h24 = sub_0204b184(a, 2, 0xffff, 0, 0, 0, 0x20, 0x18, 0, 0);
    sub_0204a3fc(0x111, b);
    o->h26 = sub_0204b184(b, 3, 0xffff, 6, 0, 0, 0x20, 6, 0, 0);
    o->w28 = -1;
    o->w28 = sub_020cf314(g_arm9_0212FB80, 0xe, 0, 0);
    n = sub_020cf91c(o->w28, 0);
    if (n >= 0) {
        sub_0207d47c(n);
    }
    sub_020cc960(1, 0, 4);
    sub_0202e268(0, 0x32);
}

/* 0x020E6F90 */
void func_arm9_020E6F90(void)
{
    Task020E6DA8 *o = sub_0208245c();
    if (o->w28 >= 0) {
        sub_020cf6bc(o->w28);
        o->w28 = -1;
    }
    sub_0204b934(3, o->h26);
    sub_0204b934(2, o->h24);
    sub_0202de40();
    g_arm9_021FA8D4 = 0;
}

/* 0x020E6FE4 */
void func_arm9_020E6FE4(void)
{
    Task020E6DA8 *o = sub_0208245c();
    switch (o->w1c) {
    case 0:
        if (sub_020ccba0(1) != 1) {
            o->w1c = 10;
        }
        break;
    case 10:
        if (o->w20 == 0) {
            return;
        }
        sub_020cca80(1, 0, 4);
        o->w1c = 20;
        break;
    case 20:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020823d8(sub_0208245c());
        break;
    }
}

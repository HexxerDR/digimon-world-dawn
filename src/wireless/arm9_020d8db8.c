/* arm9 0x020D8DB8-0x020D90A0, 7 functions: the small window with a number, on one of the screens.
 * A file of its own because of the .data order (0x40 bytes of arm9_020d760c before 2 and 6). */
#include "types.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_lib.h"

typedef struct {
    u8 unk0[0x10];
    void (*destroy)(void); /* 0x10 */
    u8 unk14[8];
    u32 flags;             /* 0x1c: 1 = screen, 4 and 8 pick the frame */
    s32 kind;              /* 0x20: row of the place table */
    s32 number;            /* 0x24 */
    s32 unk28;
    s32 unk2C;
    s32 sprite;            /* 0x30: -1 = none */
} Work020D8DB8;

Work020D8DB8 *func_arm9_020D8DB8(void);
void func_arm9_020D8DDC(s32 a, s32 b, s32 c);
void func_arm9_020D8E5C(void);
void func_arm9_020D8E94(void);
void func_arm9_020D8ECC(void);
void func_arm9_020D8F24(Work020D8DB8 *o);
void func_arm9_020D9050(void);

/* [0] which frame the last window had, [1] id of the task */
s32 g_arm9_021F8188[2];

/* place of the window on each screen: x, y */
s16 g_arm9_0212ED10[2][2] = {
    { 240, 176 },
    { 240, 0 },
};

/* 0x020D8DB8 */
Work020D8DB8 *func_arm9_020D8DB8(void)
{
    s32 v = g_arm9_021F8188[1];
    if (v != 0) {
        return sub_02082478(v);
    }
    return 0;
}

/* 0x020D8DDC */
void func_arm9_020D8DDC(s32 a, s32 b, s32 c)
{
    Work020D8DB8 *o = sub_02082320(func_arm9_020D9050, 0x102);
    o->destroy = 0;
    if (b >= 1) {
        b = 1;
    } else if (b <= 0) {
        b = 0;
    }
    o->flags = a;
    o->kind = b;
    o->number = c;
    o->sprite = -1;
    o->unk28 = 0;
    func_arm9_020D8F24(o);
    g_arm9_021F8188[1] = sub_020824b8(o);
}

/* 0x020D8E5C */
void func_arm9_020D8E5C(void)
{
    Work020D8DB8 *p = func_arm9_020D8DB8();

    if (p == NULL) {
        return;
    }
    if (p->sprite < 0) {
        return;
    }
    sub_020d1030((p->flags & 1) == 0, p->sprite, 0x10);
}

/* 0x020D8E94 */
void func_arm9_020D8E94(void)
{
    Work020D8DB8 *p = func_arm9_020D8DB8();

    if (p == NULL) {
        return;
    }
    if (p->sprite < 0) {
        return;
    }
    sub_020d0fe8((p->flags & 1) == 0, p->sprite, 0x10);
}

/* 0x020D8ECC */
void func_arm9_020D8ECC(void)
{
    Work020D8DB8 *o = func_arm9_020D8DB8();
    if (o == 0) {
        return;
    }
    if (o->sprite >= 0) {
        sub_020d0f7c((o->flags & 1) == 0, o->sprite);
        o->sprite = -1;
    }
    sub_020823e8(g_arm9_021F8188[1]);
    g_arm9_021F8188[1] = 0;
}

/* 0x020D8F24 */
void func_arm9_020D8F24(Work020D8DB8 *o)
{
    u32 fl = o->flags;
    s32 v = o->number;
    u16 hi = v / 16;
    u16 lo = v % 16;
    u16 sel;

    if ((fl & 8) != 0) {
        if (g_arm9_021F8188[0] == 0) {
            sel = 0x211;
        } else {
            sel = 0x215;
        }
    } else {
        if ((fl & 4) != 0) {
            sel = 0x211;
        } else {
            sel = 0x215;
        }
    }
    if (sel == 0x211) {
        g_arm9_021F8188[0] = 0;
    } else {
        g_arm9_021F8188[0] = 1;
    }
    o->sprite = sub_020d0f38((o->flags & 1) == 0, sel, g_arm9_0212ED10[o->kind][0], g_arm9_0212ED10[o->kind][1], hi, lo);
    sub_020d10a0((o->flags & 1) == 0, o->sprite, 0);
    sub_020d10c4((o->flags & 1) == 0, o->sprite, 0);
    sub_020d0f9c((o->flags & 1) == 0, o->sprite, 0, -1);
}

/* 0x020D9050 */
void func_arm9_020D9050(void)
{
    Work020D8DB8 *o = sub_0208245c();
    s32 v = sub_020dc0a0();
    if (v >= 3) {
        v = 3;
    } else if (v <= 0) {
        v = 0;
    }
    sub_020d0f9c((o->flags & 1) == 0, o->sprite, v, -1);
}

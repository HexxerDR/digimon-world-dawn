/* arm9_020e8b70: 6 functions 0x020E8B70-0x020E8F24. A task that trains the Digimon on the farms and then runs three screens of
 * overlay 14 one after the other. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_h.h"
#include "shared/globals.h"
#include "shared/heap.h"
#include "shared/ov14.h"

typedef struct {
    u8 pad0[0x10];
    void (*f10)(void); /* destructor */
    u8 pad14[8];
    s32 w1c;
    s32 state;
    s32 w24; /* 1: with the three screens */
    DigimonData *digimon; /* 0x28: copy of the 0x28 records from before the training, 0 = none */
} Task020E8B70;

void func_arm9_020E8B70(s32 a);
s32 func_arm9_020E8BCC(void);
void func_arm9_020E8BE8(Task020E8B70 *o);
void func_arm9_020E8C70(void);
void func_arm9_020E8CD4(void);
void func_arm9_020E8EBC(void);

u32 g_arm9_021FA8E0; /* the task */

/* 0x020E8B70 */
void func_arm9_020E8B70(s32 a)
{
    Task020E8B70 *p = sub_02082320(func_arm9_020E8CD4, 0x110);
    p->f10 = func_arm9_020E8C70;
    p->w1c = -1;
    p->state = 0;
    p->w24 = a;
    p->digimon = 0;
    func_arm9_020E8BE8(p);
    g_arm9_021FA8E0 = sub_020824b8(p);
}

/* 0x020E8BCC */
s32 func_arm9_020E8BCC(void)
{
    return g_arm9_021FA8E0 == 0;
}

/* 0x020E8BE8 */
void func_arm9_020E8BE8(Task020E8B70 *o)
{
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_0204b464();
    sub_0202ea00(0xc4b);
    o->state = 0;
}

/* 0x020E8C70 */
void func_arm9_020E8C70(void)
{
    Task020E8B70 *o = sub_0208245c();
    if (o->digimon != 0) {
        HeapFree(o->digimon);
        o->digimon = 0;
    }
    sub_0202de40();
    sub_0202de5c();
    sub_0202ea98(0xc4b);
    g_arm9_021FA8E0 = 0;
}

/* 0x020E8CD4 */
void func_arm9_020E8CD4(void)
{
    Task020E8B70 *o = sub_0208245c();
    s32 r;

    switch (o->state) {
    case 0:
        if (o->w24 == 1) {
            o->digimon = HeapAlloc(0x28 * sizeof(DigimonData), 4);
        } else {
            o->digimon = 0;
        }
        sub_020ce5bc(o->digimon);
        if (o->w24 == 0) {
            o->state = 4000;
            return;
        }
        sub_0202a610(0xc);
        sub_0202a610(3);
        o->state = 1000;
        return;
    case 1000:
        func_ov14_022A4CA0(o->digimon);
        o->state = 1010;
        return;
    case 1010:
        r = func_ov14_022A4D28();
        if (r < 0) {
            return;
        }
        if (r == 0) {
            o->state = 1000;
            return;
        }
        o->state = 2000;
        return;
    case 2000:
        func_ov14_022A527C();
        o->state = 2010;
        return;
    case 2010:
        r = func_ov14_022A52D4();
        if (r < 0) {
            return;
        }
        if (r == 0) {
            o->state = 1000;
            return;
        }
        o->state = 3000;
        return;
    case 3000:
        func_ov14_022A67EC();
        o->state = 3010;
        return;
    case 3010:
        r = func_ov14_022A6844();
        if (r < 0) {
            return;
        }
        if (r == 0) {
            o->state = 2000;
            return;
        }
        o->state = 4000;
        return;
    case 4000:
        func_arm9_020E8EBC();
        sub_02033994(1);
        sub_020823d8(sub_0208245c());
        return;
    }
}

/* 0x020E8EBC */
void func_arm9_020E8EBC(void)
{
    s32 i;
    sub_0202ea98(0xbbc);
    sub_0202ea98(0xbb8);
    for (i = 0; i < 3; i++) {
        sub_0202ea98(i + 0xbc2);
        sub_0202ea98(i + 0xbc6);
        sub_0202ea98(i + 0xbca);
    }
    sub_02034438();
    g_021357C8.unk250 = 0;
}

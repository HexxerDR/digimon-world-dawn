/* arm9 0x020E5CBC-0x020E5F94: task around the screen of 020E5F94. */
#include "types.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_game_i.h"
#include "shared/arm9_lib.h"

/* task object (0x110 bytes) */
typedef struct {
    u8 pad0[0x10];
    void (*end)(void);
    u8 pad14[8];
    s32 state;
    s32 sprite;
} Task020E5D88;

void func_arm9_020E5CBC(void);
s32 func_arm9_020E5D04(void);
void func_arm9_020E5D20(void);
void func_arm9_020E5D40(void);
void func_arm9_020E5D88(void);

u32 g_arm9_021FA8CC; /* id of the task */

/* 0x020E5CBC */
void func_arm9_020E5CBC(void)
{
    Task020E5D88 *o = sub_02082320((void *)func_arm9_020E5D88, 0x110);
    o->end = func_arm9_020E5D40;
    func_arm9_020E5D20();
    o->sprite = -1;
    g_arm9_021FA8CC = sub_020824b8(o);
}

/* 0x020E5D04 */
s32 func_arm9_020E5D04(void)
{
    return g_arm9_021FA8CC == 0;
}

/* 0x020E5D20 */
void func_arm9_020E5D20(void)
{
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0x13);
    sub_020603a0();
    sub_020603f0();
}

/* 0x020E5D40 */
void func_arm9_020E5D40(void)
{
    Task020E5D88 *p = sub_0208245c();
    sub_020604e8();
    sub_02060524();
    if (p->sprite >= 0) {
        sub_0207ad14(p->sprite);
        p->sprite = -1;
    }
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021FA8CC = 0;
}

/* 0x020E5D88 */
void func_arm9_020E5D88(void)
{
    Task020E5D88 *o = sub_0208245c();
    s32 v;

    switch (o->state) {
    case 0:
        sub_0204becc(0x1e);
        sub_020d2ee8(7, 0, 0);
        sub_020e5fb8();
        v = sub_0207aaa8(0x653, 0x80, 0xa8, 0, 0);
        o->sprite = v;
        sub_0207d260(v, 0);
        sub_0207d320(o->sprite, 0);
        sub_0207c034(o->sprite, 0, -1);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 10;
        break;
    case 10:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        o->state = 20;
    case 20:
        if (sub_020e6080() == 0) return;
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 30;
        break;
    case 30:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        sub_020e6044();
        sub_020d2f58();
        if (o->sprite >= 0) {
            sub_0207ad14(o->sprite);
            o->sprite = -1;
        }
        sub_0204bf00();
        o->state = 40;
        break;
    case 40:
        if (sub_020e6064() == 0) return;
        if (sub_020d2f78() == 0) return;
        if (sub_0204bf88() != -1) return;
        sub_020823d8(sub_0208245c());
        break;
    case 50:
        break;
    }
}

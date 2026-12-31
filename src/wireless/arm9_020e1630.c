/* arm9_020e1630, 5 functions 0x020E1630-0x020E1998: the task that runs the exchange of profiles and then ov12 (the
 * description is a GUESS). Merged from src\arm9\func_<ADDR>.c. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_h.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_h.h"
#include "shared/globals.h"
#include "shared/structs_h.h"
#include "shared/arm9_args.h"
#include "shared/overlays_h.h"

/* Object of the task 020E16C4 */
typedef struct LinkTask {
    u8 task[0x10];
    void (*unk10)(void); /* 020E16A0 */
    u8 unk14[8];
    s32 state; /* 0x1c */
    s32 wait; /* 0x20 */
} LinkTask;

void func_arm9_020E168C(LinkTask *p);
void func_arm9_020E16A0(void);
void func_arm9_020E16C4(void);

u32 g_arm9_021FA89C;

/* 0x020E1630 */
void func_arm9_020E1630(void)
{
    LinkTask *p = sub_02082320(func_arm9_020E16C4, 0x110);
    p->unk10 = func_arm9_020E16A0;
    func_arm9_020E168C(p);
    g_arm9_021FA89C = sub_020824b8(p);
}

/* 0x020E1670 */
s32 func_arm9_020E1670(void)
{
    return g_arm9_021FA89C == 0;
}

/* 0x020E168C */
void func_arm9_020E168C(LinkTask *p)
{
    p->state = 100;
    p->wait = 300;
}

/* 0x020E16A0 */
void func_arm9_020E16A0(void)
{
    sub_0208245c();
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021FA89C = 0;
}

/* 0x020E16C4 */
void func_arm9_020E16C4(void)
{
    LinkTask *o;
    s32 i;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        sub_0202de40();
        sub_0202de5c();
        sub_0202eb88(0xb);
        {
            volatile u16 *reg = (volatile u16 *)REG_POWCNT_ADDR;
            *reg = *reg | 0x8000;
        }
        for (i = 0; i < 4; i++) {
            sub_0204b62c(i, 0, 0);
            sub_0204b64c(i, 0, 0);
        }
        sub_0204e82c(0, 1);
        sub_0204e848(0, 1);
        sub_020d3a8c(1, 0, 2);
        sub_020d3aa4(0);
        sub_0204ef08(2, -1, 0xf);
        o->state = 1;
        break;
    case 1:
        sub_020d2ee8(0, 0, 0);
        sub_020d8ddc(8, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 2;
        break;
    case 2:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        sub_020d3ad4(0x41, -1);
        o->state = 3;
        break;
    case 3:
        if (sub_020d99ec() != 0) {
            sub_020d9a2c();
            o->wait = 0;
        }
        if (o->wait > 0) {
            o->wait--;
            return;
        }
        sub_020d3b34();
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 4;
        break;
    case 4:
        if (sub_020ccba0(0) == 1) return;
        if (sub_020ccba0(1) == 1) return;
        sub_020d2f58();
        sub_020d8ecc();
        sub_0204f25c(2);
        sub_0202de40();
        sub_0202de5c();
        if (sub_020d99ec() == 0) {
            o->state = 100;
            return;
        }
        sub_020d9a2c();
        o->state = 400;
        break;
    case 100:
        sub_0204becc(0x1c);
        sub_020e0e30(2);
        o->state = 101;
        break;
    case 101:
        if (sub_020e0e80() == 0) return;
        if (sub_020d9a54() == 1) {
            o->state = 400;
        } else {
            o->state = 200;
        }
        break;
    case 200:
        sub_0204becc(0x1c);
        func_ov12_022A4CA0();
        o->state = 300;
        break;
    case 300:
        if (func_ov12_022A5998() != 0) {
            o->state = 400;
        }
        break;
    case 400:
        sub_020823d8(sub_0208245c());
        break;
    }
}

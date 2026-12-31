/* arm9_020e1998, 11 functions 0x020E1998-0x020E2078: three tasks around ov12, the trade between two players (the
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

/* Object of the tasks 020E1A2C, 020E1E04 and 020E1FF4 (0x110 bytes) */
typedef struct LinkTask {
    u8 task[0x10];
    void (*unk10)(void); /* 020E1A08 */
    u8 unk14[8];
    s32 state; /* 0x1c */
    s32 wait; /* 0x20 */
} LinkTask;

void func_arm9_020E19F4(LinkTask *p);
void func_arm9_020E1A08(void);
void func_arm9_020E1A2C(void);
void func_arm9_020E1E04(void);
void func_arm9_020E1FF4(void);

/* ids of the tasks: [0] 020E1E04, [1] 020E1A2C, [2] 020E1FF4 */
u32 g_arm9_021FA8A0[3];

/* 0x020E1998 */
void func_arm9_020E1998(void)
{
    LinkTask *p = sub_02082320(func_arm9_020E1A2C, 0x110);
    p->unk10 = func_arm9_020E1A08;
    func_arm9_020E19F4(p);
    g_arm9_021FA8A0[1] = sub_020824b8(p);
}

/* 0x020E19D8 */
s32 func_arm9_020E19D8(void)
{
    return g_arm9_021FA8A0[1] == 0;
}

/* 0x020E19F4 */
void func_arm9_020E19F4(LinkTask *p)
{
    p->state = 100;
    p->wait = 300;
}

/* 0x020E1A08 */
void func_arm9_020E1A08(void)
{
    sub_0208245c();
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021FA8A0[1] = 0;
}

/* 0x020E1A2C */
void func_arm9_020E1A2C(void)
{
    LinkTask *o;
    s32 i;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        sub_0204becc(0x1c);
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
        sub_020e0e30(4);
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
        func_ov12_022A51B4(1);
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

/* 0x020E1D0C */
void func_arm9_020E1D0C(void)
{
    LinkTask *p;
    s32 i;

    if (sub_020340e0() == 2) {
        return;
    }
    p = sub_02082320(func_arm9_020E1E04, 0x110);
    g_arm9_021FA8A0[0] = sub_020824b8(p);
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    reg_GX_POWCNT |= 0x8000;
    for (i = 0; i < 4; i++) {
        sub_0204b62c(i, 0, 0);
        sub_0204b64c(i, 0, 0);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_020d3a8c(1, 0, 2);
    sub_020d3aa4(0);
    sub_0204ef08(2, -1, 0xf);
    p->state = 0;
}

/* 0x020E1DE8 */
s32 func_arm9_020E1DE8(void)
{
    return g_arm9_021FA8A0[0] == 0;
}

/* 0x020E1E04 */
void func_arm9_020E1E04(void)
{
    LinkTask *o;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        o->state = 10;
        return;
    case 10:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020d3ab4(0x45, -1);
        o->state = 20;
        return;
    case 20:
        if (sub_020d3ae4(0) == -1) {
            return;
        }
        sub_020d3b34();
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 30;
        return;
    case 30:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020d2f58();
        o->state = 40;
        return;
    case 40:
        if (sub_020d2f78() == 0) {
            return;
        }
        sub_0204f25c(2);
        sub_0202de40();
        sub_0202de5c();
        sub_020d9a2c();
        sub_020823e8(g_arm9_021FA8A0[0]);
        g_arm9_021FA8A0[0] = 0;
        return;
    }
}

/* 0x020E1F80 */
void func_arm9_020E1F80(void)
{
    LinkTask *p;
    if (sub_020d9c24() == 0) return;
    if (((WirelessPair *)sub_020d9c24())->unk0 == 0) return;
    p = sub_02082320(func_arm9_020E1FF4, 0x110);
    g_arm9_021FA8A0[2] = sub_020824b8(p);
    sub_0202de40();
    sub_0202de5c();
    p->state = 0;
}

/* 0x020E1FD8 */
s32 func_arm9_020E1FD8(void)
{
    return g_arm9_021FA8A0[2] == 0;
}

/* 0x020E1FF4 */
void func_arm9_020E1FF4(void)
{
    LinkTask *o = sub_0208245c();

    switch (o->state) {
    case 0:
        sub_0204becc(0x20);
        func_ov12_022A51B4(2);
        o->state = 10;
        break;
    case 10:
        if (func_ov12_022A5998() != 0) {
            o->state = 20;
        }
        break;
    case 20:
        sub_0202de40();
        sub_0202de5c();
        sub_020823e8(g_arm9_021FA8A0[2]);
        g_arm9_021FA8A0[2] = 0;
        break;
    }
}

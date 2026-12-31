/* arm9 0x020E3814-0x020E3F18: three small tasks around the wireless scenes.
 * Split from 0x020E3F18 on by the data order: the .bss of this file (0xc) stands before two words of the next one. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_game_i.h"
#include "shared/globals.h"

/* task object of 020E38A8 (0x110 bytes) */
typedef struct {
    u8 pad0[0x10];
    void (*end)(void);
    u8 pad14[8];
    s32 state;
    s32 wait;
} Task020E38A8;
/* task objects of 020E3CCC and 020E3EA0: only the step is used */
typedef struct {
    u8 pad0[0x1c];
    s32 state;
} Task020E3CCC;

void func_arm9_020E3814(void);
s32 func_arm9_020E3854(void);
void func_arm9_020E3BC8(void);
s32 func_arm9_020E3CB0(void);
void func_arm9_020E3E48(void);
s32 func_arm9_020E3E84(void);
void func_arm9_020E3870(Task020E38A8 *p);
void func_arm9_020E3884(void);
void func_arm9_020E38A8(void);
void func_arm9_020E3CCC(void);
void func_arm9_020E3EA0(void);

u32 g_arm9_021FA8B8[3]; /* ids of the three tasks */

/* 0x020E3814 */
void func_arm9_020E3814(void)
{
    Task020E38A8 *p = sub_02082320((void *)func_arm9_020E38A8, 0x110);
    p->end = func_arm9_020E3884;
    func_arm9_020E3870(p);
    g_arm9_021FA8B8[1] = sub_020824b8(p);
}

/* 0x020E3854 */
s32 func_arm9_020E3854(void)
{
    return g_arm9_021FA8B8[1] == 0;
}

/* 0x020E3870 */
void func_arm9_020E3870(Task020E38A8 *p)
{
    p->state = 100;
    p->wait = 300;
}

/* 0x020E3884 */
void func_arm9_020E3884(void)
{
    sub_0208245c();
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021FA8B8[1] = 0;
}

/* 0x020E38A8 */
void func_arm9_020E38A8(void)
{
    Task020E38A8 *o;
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
        sub_020e0e30(1);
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
        sub_020e3f80(sub_0202eafc(0xc48) != 1);
        o->state = 300;
        break;
    case 300:
        if (sub_020e3fd0() == 0) return;
        {
            u16 *p = g_021357C8.unk5248;
            p[4] = p[4] + 1;
            if (p[4] > 0x3e7) {
                p[4] = 0x3e7;
            }
        }
        o->state = 400;
        break;
    case 400:
        sub_020823d8(sub_0208245c());
        break;
    }
}

/* 0x020E3BC8 */
void func_arm9_020E3BC8(void)
{
    Task020E3CCC *o;
    s32 i;

    BOOL ok = (sub_020cdcc4() == 0);
    if (!ok) return;
    o = sub_02082320((void *)func_arm9_020E3CCC, 0x110);
    g_arm9_021FA8B8[0] = sub_020824b8(o);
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
    o->state = 0;
}

/* 0x020E3CB0 */
s32 func_arm9_020E3CB0(void)
{
    return g_arm9_021FA8B8[0] == 0;
}

/* 0x020E3CCC */
void func_arm9_020E3CCC(void)
{
    Task020E3CCC *o;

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
        sub_020d3ab4(0x48, -1);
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
        sub_020823e8(g_arm9_021FA8B8[0]);
        g_arm9_021FA8B8[0] = 0;
        return;
    }
}

/* 0x020E3E48 */
void func_arm9_020E3E48(void)
{
    Task020E3CCC *o = sub_02082320((void *)func_arm9_020E3EA0, 0x110);
    g_arm9_021FA8B8[2] = sub_020824b8(o);
    sub_0202de40();
    sub_0202de5c();
    o->state = 0;
}

/* 0x020E3E84 */
s32 func_arm9_020E3E84(void)
{
    return g_arm9_021FA8B8[2] == 0;
}

/* 0x020E3EA0 */
void func_arm9_020E3EA0(void)
{
    Task020E3CCC *o = sub_0208245c();
    switch (o->state) {
    case 0:
        sub_020e2814();
        o->state = 10;
        break;
    case 10:
        if (sub_020e28a4() != 0) {
            o->state = 20;
        }
        break;
    case 20:
        sub_0202de40();
        sub_0202de5c();
        sub_020823e8(g_arm9_021FA8B8[2]);
        g_arm9_021FA8B8[2] = 0;
        break;
    }
}

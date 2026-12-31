/* arm9_020d9d24, 10 functions 0x020D9D24-0x020DA278: the task that loads overlays for a scene and the tasks of those
 * scenes (the description is a GUESS). Merged from src\arm9\func_<ADDR>.c. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_h.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_h.h"
#include "shared/globals.h"
#include "shared/structs_h.h"
#include "shared/heap.h"
#include "shared/overlays.h"
#include "shared/overlays_h.h"
#include "shared/ov00.h"

/* Object of the task 020D9D34 */
typedef struct LoadTask {
    u8 task[0x1c];
    s32 step; /* 0x1c */
    s32 wait; /* 0x20 */
} LoadTask;

/* Object of the tasks 020D9FEC, 020DA0A0, 020DA154 and 020DA208 (0x118 bytes): ov09 works on it */
typedef struct SceneTask {
    u8 task[0x78];
    u16 unk78;
    u16 step; /* 0x7a */
    u8 unk7C[0x18];
    u16 mode; /* 0x94 */
} SceneTask;

void func_arm9_020D9D34(void);
void func_arm9_020D9FA8(void);
void func_arm9_020D9FEC(void);
void func_arm9_020DA05C(void);
void func_arm9_020DA0A0(void);
void func_arm9_020DA110(void);
void func_arm9_020DA154(void);
void func_arm9_020DA1C4(void);
void func_arm9_020DA208(void);

/* [0]: which scene, [1]: 1 = its task has started it, 2 = loading is over */
u8 g_arm9_021F81D0[2];

/* 0x020D9D24 */
void func_arm9_020D9D24(u8 v)
{
    g_arm9_021F81D0[0] = v;
}

/* 0x020D9D34 */
void func_arm9_020D9D34(void)
{
    LoadTask *o;

    o = sub_0208245c();
    if (o->wait > 0) {
        o->wait = o->wait - 1;
        return;
    }
    switch (o->step) {
    case 0:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x800, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x800, 0, 0, 4);
        g_arm9_021F81D0[1] = 0;
        o->wait = 0x20;
        o->step = o->step + 1;
        return;
    case 1:
        func_022036C8();
        sub_020664ac();
        o->step = o->step + 1;
        return;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02060524();
        func_ov00_021FEE9C();
        func_02200C94();
        o->step = o->step + 1;
        return;
    case 3:
        sub_0202a610(7);
        if (g_arm9_021F81D0[0] < 2) {
            func_arm9_020D9FA8();
        } else if (g_arm9_021F81D0[0] < 10) {
            func_arm9_020DA05C();
        } else if (g_arm9_021F81D0[0] < 0x12) {
            func_arm9_020DA1C4();
        } else if (g_arm9_021F81D0[0] <= 0x1a) {
            func_arm9_020DA110();
        }
        o->step = o->step + 1;
        return;
    case 4:
        if (g_arm9_021F81D0[1] != 1) {
            return;
        }
        sub_0202a610(1);
        sub_0202a610(3);
        sub_0202de40();
        sub_0202de5c();
        func_ov00_022036F4();
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        o->step = o->step + 1;
        return;
    case 5:
        if (sub_0204cf44() != 0) {
            return;
        }
        func_ov00_022034D0();
        sub_020823d8(o);
        g_arm9_021F81D0[1] = 2;
        g_arm9_021F81D0[0] = 0;
        sub_0203e8ec(-0x7fee, 1);
        break;
    }
}

/* 0x020D9FA8 */
void func_arm9_020D9FA8(void)
{
    SceneTask *o = sub_02082320(func_arm9_020D9FEC, 0x118);
    o->unk78 = 0;
    o->step = 0;
    o->mode = g_arm9_021F81D0[0];
    sub_0202de40();
    sub_0202de5c();
    sub_0204c19c();
    sub_0204c1b4();
}

/* 0x020D9FEC */
void func_arm9_020D9FEC(void)
{
    SceneTask *o = sub_0208245c();
    switch (o->step) {
    case 0:
        func_ov09_02283DE0(o);
        o->step = 1;
        break;
    case 1:
        if (func_ov09_02283FD4(o) != 0) o->step = 2;
        break;
    case 2:
        func_ov09_02283F84(o);
        o->step = 3;
        g_arm9_021F81D0[1] = 1;
        break;
    case 3:
        break;
    }
}

/* 0x020DA05C */
void func_arm9_020DA05C(void)
{
    SceneTask *o = sub_02082320(func_arm9_020DA0A0, 0x118);
    o->unk78 = 0;
    o->step = 0;
    o->mode = g_arm9_021F81D0[0];
    sub_0202de40();
    sub_0202de5c();
    sub_0204c19c();
    sub_0204c1b4();
}

/* 0x020DA0A0 */
void func_arm9_020DA0A0(void)
{
    SceneTask *o = sub_0208245c();
    switch (o->step) {
    case 0:
        func_ov09_02285630(o);
        o->step = 1;
        break;
    case 1:
        if (func_ov09_02285888(o) != 0) o->step = 2;
        break;
    case 2:
        func_ov09_02285838(o);
        o->step = 3;
        g_arm9_021F81D0[1] = 1;
        break;
    case 3:
        break;
    }
}

/* 0x020DA110 */
void func_arm9_020DA110(void)
{
    SceneTask *o = sub_02082320(func_arm9_020DA154, 0x118);
    o->unk78 = 0;
    o->step = 0;
    o->mode = g_arm9_021F81D0[0];
    sub_0202de40();
    sub_0202de5c();
    sub_0204c19c();
    sub_0204c1b4();
}

/* 0x020DA154 */
void func_arm9_020DA154(void)
{
    SceneTask *o = sub_0208245c();
    switch (o->step) {
    case 0:
        func_ov09_022864A4(o);
        o->step = 1;
        break;
    case 1:
        if (func_ov09_022866FC(o) != 0) o->step = 2;
        break;
    case 2:
        func_ov09_022866AC(o);
        o->step = 3;
        g_arm9_021F81D0[1] = 1;
        break;
    case 3:
        break;
    }
}

/* 0x020DA1C4 */
void func_arm9_020DA1C4(void)
{
    SceneTask *o = sub_02082320(func_arm9_020DA208, 0x118);
    o->unk78 = 0;
    o->step = 0;
    o->mode = g_arm9_021F81D0[0];
    sub_0202de40();
    sub_0202de5c();
    sub_0204c19c();
    sub_0204c1b4();
}

/* 0x020DA208 */
void func_arm9_020DA208(void)
{
    SceneTask *o = sub_0208245c();
    switch (o->step) {
    case 0:
        func_ov09_02287B08(o);
        o->step = 1;
        break;
    case 1:
        if (func_ov09_02287D6C(o) != 0) o->step = 2;
        break;
    case 2:
        func_ov09_02287D18(o);
        o->step = 3;
        g_arm9_021F81D0[1] = 1;
        break;
    case 3:
        break;
    }
}

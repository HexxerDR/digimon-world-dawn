/* arm9 0x020D43F4-0x020D49C8, 5 functions: removing an entry of the friend list, one task.
 * Built from src\arm9\func_<ADDR>.c; functions are in ROM order. */
#include "types.h"
#include "nitro_hwreg.h"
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
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/arm9_lib_h.h"
#include "shared/globals.h"
#include "shared/heap.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/globals_h.h"
#include "shared/overlays.h"
#include "shared/overlays_h.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"
#include "shared/structs_h.h"

/* work area of the task 020D4534 */
typedef struct {
    u8 unk0[0x10];
    void (*destroy)(void); /* 0x10 */
    u8 unk14[8];
    s32 state; /* 0x1c */
    s32 index; /* 0x20 */
    s32 result; /* 0x24 */
} Work020D43F4;

void func_arm9_020D43F4(void);
s32 func_arm9_020D443C(void);
void func_arm9_020D4458(Work020D43F4 *o);
void func_arm9_020D4500(void);
void func_arm9_020D4534(void);

/* .bss: id of the task */
u32 g_arm9_021F815C;

/* 0x020D43F4 */
void func_arm9_020D43F4(void)
{
    Work020D43F4 *p = sub_02082320(func_arm9_020D4534, 0x110);
    p->destroy = func_arm9_020D4500;
    p->state = 0;
    func_arm9_020D4458(p);
    g_arm9_021F815C = sub_020824b8(p);
}

/* 0x020D443C */
s32 func_arm9_020D443C(void)
{
    return g_arm9_021F815C == 0;
}

/* 0x020D4458 */
void func_arm9_020D4458(Work020D43F4 *o)
{
    s32 i;
    s16 a;
    s16 b;

    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(11);
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    i = 0;
    a = 0;
    b = 0;
    for (; i < 4; i++) {
        sub_0204b62c(i, a, a);
        sub_0204b64c(i, b, b);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_0204ef08(2, -1, 0xf);
    sub_0204ef08(4, -1, 0xf);
    o->state = 0;
}

/* 0x020D4500 */
void func_arm9_020D4500(void)
{
    sub_0208245c();
    sub_0204f25c(2);
    sub_0204f25c(4);
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021F815C = 0;
}

/* 0x020D4534 */
void func_arm9_020D4534(void)
{
    Work020D43F4 *obj;
    s32 st;
    s32 r;
    s32 r5;
    u16 *p;

    obj = sub_0208245c();
    st = obj->state;

    switch (st) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        sub_0204becc(0x1c);
        obj->state = 1;
    case 1:
        r = sub_020dca74(g_021357C8.unk20);
        if (r == 0) {
            obj->state = 0xc8;
            return;
        }
        obj->state = 0x64;
        return;

    case 0x64:
        sub_020d49ec();
        sub_020d4ad0(1);
        obj->state = 0x65;
        return;

    case 0x65:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020d4ad0(2);
        obj->state = 0x66;
        return;

    case 0x66:
        r = sub_020d4ac0();
        if (r == 0) {
            return;
        }
        if (r == 2) {
            sub_020d4ad0(1);
            sub_020cca80(1, 0, 4);
            sub_020cca80(0, 0, 4);
            obj->state = 0x67;
            return;
        }
        obj->index = sub_020d4a80();
        if (obj->index < 0) {
            return;
        }
        sub_020d4ad0(1);
        obj->state = 0x12c;
        return;

    case 0x67:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_020d4a44();
        obj->state = 0x68;
        return;

    case 0x68:
        if (sub_020d4a64() != 0) {
            obj->state = 0x190;
        }
        return;

    case 0x12c:
        sub_0203db84(0, sub_020d4a90());
        p = sub_0203df14(3);
        sub_0202c1ec(p, 1, 6, 5, 0x4000);
        obj->state = 0x12d;
        return;

    case 0x12d:
        r5 = sub_0202cbc4();
        if (sub_0202cbf8() == 0) {
            if (sub_02080abc() & 2) {
                r5 = 1;
            }
        }
        if (r5 == -1) {
            return;
        }
        sub_0202cb34();
        if (r5 == 1) {
            obj->state = 0x65;
            return;
        }
        sub_020d4a44();
        obj->state = 0x12e;
        return;

    case 0x12e:
        if (sub_020d4a64() == 0) {
            return;
        }
        sub_020dcde4(g_021357C8.unk20, obj->index);
        p = sub_0203df14(4);
        sub_0202c1ec(p, 1, 6, 5, 2);
        obj->state = 0x12f;
        return;

    case 0x12f:
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        obj->state = 0x130;
        return;

    case 0x130:
        sub_020dc9b0(g_021357C8.unk20);
        sub_020d3598(1, 5, 6, 0);
        obj->state = 0x131;
        return;

    case 0x131:
        obj->result = sub_020d3618();
        if (obj->result != -1) {
            obj->state = 1;
        }
        return;

    case 0xc8:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        p = sub_0203df14(2);
        sub_0202c1ec(p, 0, 6, 5, 2);
        obj->state = 0xc9;
        return;

    case 0xc9:
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        obj->state = 0x190;
        return;

    case 0x190:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        sub_0204bf00();
        sub_020d2f58();
        obj->state = 0x191;
        return;

    case 0x191:
        if (sub_020d2f78() == 0) {
            return;
        }
        if (sub_0204bf88() != 0xffffffff) {
            return;
        }
        sub_020823e8(g_arm9_021F815C);
        return;

    default:
        return;
    }
}

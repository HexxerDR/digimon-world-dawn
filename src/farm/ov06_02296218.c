/* Overlay 6, file 02296218, made from src\ov06\func_<ADDR>.c: 6 functions 0x02296218-0x02296514.
 * .bss 0x02298B64 (4). */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/ov06.h"
#include "shared/ov14.h"
#include "shared/arm9_args.h"

/* Own data: .bss 0x02298B64, the task id */
s32 g_02298b64;

/* The task object of 022962E8 */
typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 state; s32 a; s32 b; } Obj0229623C;

/* Own functions (the others stand in the shared headers) */
Obj0229623C *func_ov06_02296218(void);
void func_ov06_022962B0(Obj0229623C *p);
void func_ov06_022962CC(void);

/* 0x02296218 */
Obj0229623C *func_ov06_02296218(void)
{
    if (g_02298b64 == 0) {
        return 0;
    }
    return sub_02082478(g_02298b64);
}

/* 0x0229623C */
void func_ov06_0229623C(void)
{
    Obj0229623C *o = sub_02082320(func_ov06_022962E8, 0x110);
    o->f10 = func_ov06_022962CC;
    o->state = 0;
    o->a = 0;
    o->b = sub_020cd124();
    func_ov06_022962B0(o);
    g_02298b64 = sub_020824b8(o);
}

/* 0x02296294 */
s32 func_ov06_02296294(void)
{
    return g_02298b64 == 0;
}

/* 0x022962B0 */
void func_ov06_022962B0(Obj0229623C *p)
{
    p->state = 0;
    sub_0204e848(0, 1);
}

/* 0x022962CC */
void func_ov06_022962CC(void)
{
    sub_0208245c();
    g_02298b64 = 0;
}

/* 0x022962E8 */
void func_ov06_022962E8(void *a)
{
    Obj0229623C *p;
    s32 state;
    s32 flag;
    s32 r;

    p = func_ov06_02296218();
    state = p->state;
    flag = 0;
    switch (state) {
    case 0:
        func_ov06_0228BBE0(0x1a, 3);
        func_ov06_0228BC7C(sub_020cd158(p->a), g_021357C8.digimon, g_021357C8.items);
        p->state = 5;
        return;
    case 5:
        func_ov06_0228A2D4(1, 1, 0);
        func_ov06_0228A3CC(flag, sub_020cd158(p->a), g_021357C8.digimon, g_021357C8.items);
        p->state = 10;
        return;
    case 10:
        r = func_ov06_0228BD68();
        if (r == 1) {
            if (p->b > 1) {
                p->a = (p->a + p->b - 1) % p->b;
            }
            sub_0204bfa4(0);
            flag = 1;
            func_ov06_0228BC7C(sub_020cd158(p->a), g_021357C8.digimon, g_021357C8.items);
            func_ov06_0228BCC0(p->a + 1, p->b);
        } else if (r == 2) {
            if (p->b > 1) {
                p->a = (p->a + p->b + 1) % p->b;
            }
            sub_0204bfa4(0);
            func_ov06_0228BC7C(sub_020cd158(p->a), g_021357C8.digimon, g_021357C8.items);
            func_ov06_0228BCC0(p->a + 1, p->b);
            flag = 1;
        } else if (r == 3) {
            sub_0204bfa4(3);
            p->state = 0x14;
        }
        if (sub_020cccd4(3) != 0 && flag == 0) {
            return;
        }
        flag = func_ov06_0228BCDC();
        func_ov06_0228A3CC(flag, sub_020cd158(p->a), g_021357C8.digimon, g_021357C8.items);
        return;
    case 20:
        func_ov06_0228A3A0(1, flag);
        p->state = 0x1e;
        return;
    case 30:
        func_ov06_0228BCEC();
        p->state = 0x28;
        return;
    case 40:
        r = func_ov06_0228A384();
        if (r == 0) {
            return;
        }
        if (func_ov06_0228BD4C() == 0) {
            return;
        }
        sub_020823d8(sub_0208245c());
        return;
    }
}

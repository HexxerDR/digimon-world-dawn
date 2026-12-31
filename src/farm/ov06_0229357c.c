/* From src\ov06\func_<ADDR>.c: ov06_0229357c, 7 functions 0x0229357C-0x02293838.
 * Bodies are unchanged. Blocks "CLASH n" are switched off: solve them by hand, see the report. */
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

/* Own data: .bss 0x02298B54, the task id */
s32 g_02298b54;

/* The task object of 0229369C */
typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; s32 f30[8]; void *f50; } Obj022935A0;
typedef struct { s32 f0; u8 pad4[0x6e]; s16 f72; } S022937F8;

/* Own functions (the others stand in ov06.h) */
Obj022935A0 *func_ov06_0229357C(void);
void func_ov06_02293638(Obj022935A0 *p);
void func_ov06_02293678(void);
void func_ov06_0229369C(void);

/* 0x0229357C */
Obj022935A0 *func_ov06_0229357C(void)
{
    if (g_02298b54 != 0) {
        return sub_02082478(g_02298b54);
    }
    return 0;
}

/* 0x022935A0 */
void func_ov06_022935A0(void *a)
{
    s32 i;
    Obj022935A0 *o = sub_02082320(func_ov06_0229369C, 0x110);
    o->f10 = func_ov06_02293678;
    o->f28 = -1;
    o->f2c = 0;
    for (i = 0; i < 8; i++) {
        o->f30[i] = -1;
    }
    o->f50 = a;
    o->f20 = 0;
    o->f24 = -1;
    func_ov06_02293638(o);
    g_02298b54 = sub_020824b8(o);
}

/* 0x0229361C */
s32 func_ov06_0229361C(void)
{
    return g_02298b54 == 0;
}

/* 0x02293638 */
void func_ov06_02293638(Obj022935A0 *p)
{
    s32 i;
    sub_0204ef08(0, -1, 0xe);
    for (i = 0; i < 8; i++) {
        p->f30[i] = i;
    }
    p->f2c = 0;
    p->f1c = 0;
}

/* 0x02293678 */
void func_ov06_02293678(void)
{
    sub_0208245c();
    sub_0204f25c(0);
    g_02298b54 = 0;
}

/* 0x0229369C */
void func_ov06_0229369C(void)
{
    Obj022935A0 *o = func_ov06_0229357C();
    switch (o->f1c) {
    case 0:
        func_ov06_022950D8();
        o->f1c = 1;
        return;
    case 1:
        o->f2c = sub_020d2dd8(o->f50, o->f30);
        func_ov06_02295684(o->f28, o->f30, o->f2c);
        o->f1c = 2;
        return;
    case 2:
        o->f28 = func_ov06_02295760();
        if (sub_020cccd4(7) == 1) {
            o->f20 = 10;
        } else if (o->f20 > 0) {
            o->f20 = o->f20 - 1;
        }
        if (o->f20 == 0 && o->f28 != o->f24) {
            func_ov06_02295174(o->f28);
            o->f24 = o->f28;
        }
        if (func_ov06_02295744() == 0) {
            return;
        }
        o->f28 = func_ov06_02295760();
        if (o->f28 < 0) {
            o->f1c = 5;
            return;
        }
        o->f1c = 3;
    case 3:
        func_ov06_0229385C(o->f50, o->f28);
        o->f1c = 4;
        return;
    case 4:
        if (func_ov06_02293908() != 1) {
            return;
        }
        func_ov06_0228CB04();
        o->f1c = 1;
        return;
    case 5:
        func_ov06_02295138();
        o->f1c = 6;
        return;
    case 6:
        if (func_ov06_02295158() == 0) {
            return;
        }
        sub_020823e8(g_02298b54);
        return;
    }
}

/* 0x022937F8 */
void func_ov06_022937F8(void *o)
{
    S022937F8 *p = o;
    p->f72 = p->f72 + 1;
    if (p->f72 >= 5) {
        p->f72 = 5;
    }
    sub_0202e5d4(p->f0, 0x800);
    sub_0202e5f0(p->f0, 0xc000);
}

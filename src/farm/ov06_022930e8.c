/* Overlay 6, file 022930E8, made from src\ov06\func_<ADDR>.c: 9 functions 0x022930E8-0x0229357C.
 * .bss 0x02298B50 (4). */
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

/* Own data: .bss 0x02298B50, the task id */
s32 g_02298b50;

/* The task object of 02293278 */
typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; } Obj0229310C;

/* Own functions (the others stand in ov06.h) */
Obj0229310C *func_ov06_022930E8(void);
void func_ov06_022931BC(Obj0229310C *o);
void func_ov06_02293278(void);

/* 0x022930E8 */
Obj0229310C *func_ov06_022930E8(void)
{
    if (g_02298b50 != 0) {
        return sub_02082478(g_02298b50);
    }
    return 0;
}

/* 0x0229310C */
void func_ov06_0229310C(s32 a)
{
    Obj0229310C *o = sub_02082320(func_ov06_02293278, 0x111);
    o->f10 = func_ov06_02293238;
    o->f20 = a;
    o->f1c = 0;
    func_ov06_022931BC(o);
    g_02298b50 = sub_020824b8(o);
}

/* 0x02293160 */
s32 func_ov06_02293160(void)
{
    return func_ov06_022930E8()->f28;
}

/* 0x02293170 */
void func_ov06_02293170(void)
{
    if (g_02298b50 == 0) {
        return;
    }
    sub_020823e8(g_02298b50);
}

/* 0x02293190 */
s32 func_ov06_02293190(void)
{
    return g_02298b50 == 0;
}

/* 0x022931AC */
s32 func_ov06_022931AC(void)
{
    return func_ov06_022930E8()->f20;
}

/* 0x022931BC */
void func_ov06_022931BC(Obj0229310C *o)
{
    o->f24 = 0;
    o->f28 = 0;
    sub_020d28ec(1, 2, 0x6b, 1);
    sub_020d28ec(1, 0, 0x6f, 2);
    sub_020603a0();
    sub_020cbd84(8);
    o->f1c = 6;
    sub_020cca80(0, 0, 0x20);
    sub_020cca80(1, 0, 0x20);
    sub_0204becc(0x1c);
}

/* 0x02293238 */
void func_ov06_02293238(void)
{
    sub_0208245c();
    sub_020cbdb0();
    sub_020cbdc8();
    sub_020604e8();
    sub_020d2a70(1, 2);
    sub_020d2a70(1, 0);
    g_02298b50 = 0;
}

/* 0x02293278 */
void func_ov06_02293278(void)
{
    Obj0229310C *o = func_ov06_022930E8();
    s32 r;
    o->f28 = 0;
    sub_020cbdc8();
    switch (o->f24) {
    case 0:
        o->f1c--;
        if (o->f1c > 0) {
            return;
        }
        o->f1c = 0;
        func_ov06_0228FAAC(o->f20);
        func_ov06_0228FB2C(0x64);
        sub_020cc960(0, 0, 4);
        sub_020cc960(1, 0, 4);
        o->f24 = 10;
        return;
    case 10:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (sub_020ccba0(0) == 1) {
            return;
        }
        func_ov06_0228FB2C(0x65);
        r = func_ov06_0228FB1C();
        if (r == 1) {
            o->f20 = func_ov06_0228FB98();
            func_ov06_0228FB2C(0x64);
            if (o->f20 == 0 && sub_020cd124() == 0) {
                sub_0204bfa4(4);
                o->f24 = 0x64;
                return;
            }
            o->f2c = 1;
            o->f24 = 900;
            return;
        }
        if (r == 2) {
            func_ov06_0228FB2C(0x64);
            o->f24 = 200;
        }
        return;
    case 100:
        sub_0204e848(0, 1);
        sub_0202c1ec(sub_0203d714(D_0210D5D0, 0xdd), 1, 3, 3, 2);
        o->f24 = 0x6e;
        return;
    case 0x6e:
        if (sub_0202cbc4() != -1) {
            sub_0202cb34();
            func_ov06_0228FB2C(0x65);
            o->f24 = 10;
        }
        return;
    case 200:
        sub_0204e848(0, 1);
        sub_0202c1ec(sub_0203d714(D_0210D5D0, 0xd2), 1, 3, 3, 0);
        o->f24 = 0xd2;
        return;
    case 0xd2:
        r = sub_0202cbc4();
        if (sub_0202cbf8() == 0 && (sub_02080abc() & 2) != 0) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r != -1) {
            sub_0202cb34();
            if (r == 0) {
                o->f2c = 0;
                o->f24 = 900;
                return;
            }
            func_ov06_0228FB2C(0x65);
            o->f24 = 10;
        }
        return;
    case 900:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->f24 = 0x38e;
        return;
    case 0x38e:
        if (sub_020ccba0(1) == 1) {
            return;
        }
        if (sub_020ccba0(0) != 1) {
            func_ov06_0228FAFC();
            o->f28 = (o->f2c != 0) ? 1 : 2;
            o->f24 = 0x3e7;
        }
        return;
    }
}

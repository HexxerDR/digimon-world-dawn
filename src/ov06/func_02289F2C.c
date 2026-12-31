#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s32 f20; s32 state; s32 f28; s32 f2c; s32 f30; } O02289F2C;
extern O02289F2C *func_ov06_02289E10(void);
extern void func_ov06_02288CFC(s32, s32);
extern void func_ov06_0228A2D4(s32, s32, s32);
extern u32 sub_02080aac(void);
extern s32 sub_0208113c(void);
extern s32 func_ov06_02288DDC(void);
extern s32 func_ov06_02288DCC(void);
extern void func_ov06_02288D90(void);
extern s32 func_ov06_02288DB0(void);
extern void func_ov06_0228A3A0(s32, s32);
extern s32 func_ov06_0228A384(void);
extern void func_ov06_0228A3CC(s32, void *, s32, s32);
extern void sub_020cd560(void *, s32);
extern void sub_020cd4e4(void *, s32);
extern void sub_020823e8(s32);
extern void sub_020cca80(s32, s32, s32);
extern s32 sub_020ccba0(s32);
extern void func_ov06_0228CEBC(void);
extern void func_ov06_0228CE1C(void);
extern void func_ov06_0228C860(void);
extern s32 func_ov06_0228C88C(void);
extern s32 sub_020cd588(s32);
extern void func_ov06_0228C7E8(s32, s32, s32);
extern void func_ov06_0228CE64(s32, void *);
extern void func_ov06_0228CDA8(s32, void *, s32);
extern void sub_0204bfa4(u8);
extern void sub_020cc960(s32, s32, s32);
extern void func_ov06_0228CB04(void);
extern u8 g_02298a68[];
extern s32 g_02298a64;
extern u8 g_021393dc[];
extern u8 g_02135a50[];

void func_ov06_02289F2C(void)
{
    O02289F2C *o = func_ov06_02289E10();
    switch (o->state) {
    case 0:
        func_ov06_02288CFC(o->f1c, o->f20);
        o->state = 5;
        return;
    case 5:
        if (o->f20 == 0) {
            func_ov06_0228A2D4(9, 0, 0);
        } else {
            func_ov06_0228A2D4(5, 0, 0);
        }
        o->state = 10;
        return;
    case 10: {
        s32 n;
        s32 r;
        if ((sub_02080aac() & 0xF0) == 0 && sub_0208113c() == 0) {
            if (o->f2c > 0) {
                o->f2c--;
            }
        } else {
            o->f2c = 10;
        }
        if (o->f2c == 0 && (n = func_ov06_02288DDC(), n != o->f28)) {
            if (o->f20 == 0) {
                sub_020cd560(g_02298a68, n);
                func_ov06_0228A3CC(2, g_02298a68, 0, 0);
            } else {
                sub_020cd4e4(g_02298a68, n);
                func_ov06_0228A3CC(3, g_02298a68, 0, 0);
            }
            o->f28 = n;
        }
        r = func_ov06_02288DCC();
        if (r == 2) {
            o->state = 100;
            return;
        }
        if (r != 1) {
            return;
        }
        o->f30 = func_ov06_02288DDC();
        func_ov06_02288D90();
        o->state = 0x78;
        return;
    }
    case 100:
        func_ov06_0228A3A0(1, 0);
        func_ov06_02288D90();
        o->state = 0x6E;
        return;
    case 0x6E:
        if (func_ov06_0228A384() == 0) {
            return;
        }
        if (func_ov06_02288DB0() == 0) {
            return;
        }
        sub_020823e8(g_02298a64);
        return;
    case 0x78:
        if (func_ov06_02288DB0() == 0) {
            return;
        }
        if (o->f20 == 0) {
            o->state = 300;
            return;
        }
        o->state = 200;
        return;
    case 200:
        o->state = 400;
        return;
    case 300:
        sub_020cca80(0, 0, 4);
        o->state = 0x136;
        return;
    case 0x136:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        func_ov06_0228CEBC();
        func_ov06_0228CE1C();
        func_ov06_0228C860();
        o->state = 0x140;
        return;
    case 0x140:
        if (func_ov06_0228C88C() == 0) {
            return;
        }
        sub_020cd560((void *)o->f1c, o->f30);
        o->state = 0x14A;
        return;
    case 0x14A:
        func_ov06_0228C7E8(sub_020cd588(o->f1c), 1, 0);
        func_ov06_0228CE64(o->f1c + 0x30, g_021393dc);
        func_ov06_0228CDA8(o->f1c + 0x50, g_02135a50, 1);
        sub_0204bfa4(0x8B);
        o->state = 0x154;
    case 0x154:
        sub_020cc960(0, 0, 4);
        func_ov06_0228CB04();
        o->state = 0x15E;
        return;
    case 0x15E:
        if (sub_020ccba0(0) != 1) {
            o->state = 400;
        }
        return;
    case 400:
        func_ov06_02288CFC(o->f1c, o->f20);
        o->state = 10;
        return;
    }
}

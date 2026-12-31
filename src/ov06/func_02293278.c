#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; } S02293278;
extern S02293278 *sub_022930e8(void);
extern void sub_020cbdc8(void);
extern void sub_0228faac(s32);
extern void sub_0228fb2c(s32);
extern void sub_020cc960(s32, s32, s32);
extern s32 sub_020ccba0(s32);
extern s32 sub_0228fb1c(void);
extern s32 sub_0228fb98(void);
extern s32 sub_020cd124(void);
extern void sub_0204bfa4(u8);
extern void sub_0204e848(s32, s32);
extern s32 sub_0203d714(void *, s32);
extern void sub_0202c1ec(s32, s32, s16, s8, s8);
extern s32 sub_0202cbc4(void);
extern void sub_0202cb34(void);
extern s32 sub_0202cbf8(void);
extern s32 sub_02080abc(void);
extern void sub_020cca80(s32, s32, s32);
extern void sub_0228fafc(void);
extern u8 g_0210d5d0[];

void func_ov06_02293278(void)
{
    S02293278 *o = sub_022930e8();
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
        sub_0228faac(o->f20);
        sub_0228fb2c(0x64);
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
        sub_0228fb2c(0x65);
        r = sub_0228fb1c();
        if (r == 1) {
            o->f20 = sub_0228fb98();
            sub_0228fb2c(0x64);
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
            sub_0228fb2c(0x64);
            o->f24 = 200;
        }
        return;
    case 100:
        sub_0204e848(0, 1);
        sub_0202c1ec(sub_0203d714(g_0210d5d0, 0xdd), 1, 3, 3, 2);
        o->f24 = 0x6e;
        return;
    case 0x6e:
        if (sub_0202cbc4() != -1) {
            sub_0202cb34();
            sub_0228fb2c(0x65);
            o->f24 = 10;
        }
        return;
    case 200:
        sub_0204e848(0, 1);
        sub_0202c1ec(sub_0203d714(g_0210d5d0, 0xd2), 1, 3, 3, 0);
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
            sub_0228fb2c(0x65);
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
            sub_0228fafc();
            o->f28 = (o->f2c != 0) ? 1 : 2;
            o->f24 = 0x3e7;
        }
        return;
    }
}

#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s32 f20; s32 f24; s32 f28; u8 pad2c[4]; s32 f30; s32 f34; } S0228EA5C;
extern S0228EA5C *sub_0228e80c(void);
extern s32 sub_020ccba0(s32);
extern void sub_020cf88c(s32, s32, s32);
extern void sub_020cf7c0(s32, s32);
extern void sub_0228f030(S0228EA5C *);
extern s32 sub_0228ecb4(S0228EA5C *);
extern s32 sub_020cf9a8(s32, s32, s32);
extern void sub_0228e774(s32);
extern s32 sub_0228ee4c(S0228EA5C *);
extern s32 sub_02080abc(void);
extern void sub_0204bfa4(u8);
extern void sub_0228e748(s32);
extern void sub_0228f104(void);
extern s32 sub_0203d714(void *, s32);
extern void sub_0202c1ec(s32, s32, s16, s8, s8);
extern s32 sub_0202cbc4(void);
extern s32 sub_0202cbf8(void);
extern void sub_0202cb34(void);
extern void sub_020cf6bc(void);
extern void sub_020823e8(s32);
extern u8 g_0210d5d0[];
extern s32 g_02298b38;

void func_ov06_0228EA5C(void)
{
    S0228EA5C *o = sub_0228e80c();
    s32 r;
    o->f34 = 0;
    switch (o->f1c) {
    case 0:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        sub_020cf88c(o->f20, 0, o->f24);
        sub_020cf88c(o->f20, 1, o->f28);
        sub_020cf7c0(o->f20, o->f24);
        o->f30 = -1;
        sub_0228f030(o);
        o->f1c = 10;
        return;
    case 10:
        r = sub_0228ecb4(o);
        if (r != 0 || o->f30 < 0) {
            if (sub_020cf9a8(o->f20, 3, 8) == 1) {
                sub_0228e774(o->f24);
                o->f30 = o->f24;
                sub_020cf88c(o->f20, 0, o->f24);
                sub_020cf88c(o->f20, 1, o->f28);
                sub_020cf7c0(o->f20, 10);
            }
        } else {
            r = sub_0228ee4c(o);
        }
        if (r != 0) {
            return;
        }
        if (sub_02080abc() & 1) {
            o->f34 = 1;
        }
        if (o->f34 == 0) {
            return;
        }
        sub_0204bfa4(1);
        sub_0228e748(o->f24);
        sub_020cf7c0(o->f20, 4);
        o->f1c = 30;
        return;
    case 30:
        sub_0228f104();
        if (o->f24 == 0 && o->f28 == 1) {
            sub_0202c1ec(sub_0203d714(g_0210d5d0, 0xd2), 1, 10, 6, 0);
            o->f1c = 35;
            return;
        }
        o->f1c = 100;
        return;
    case 35:
        r = sub_0202cbc4();
        if (sub_0202cbf8() == 0 && (sub_02080abc() & 2)) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            o->f1c = 100;
            return;
        }
        sub_020cf7c0(o->f20, 5);
        o->f1c = 0;
        return;
    case 100:
        if (o->f20 >= 0) {
            sub_020cf6bc();
        }
        sub_020823e8(g_02298b38);
        return;
    }
}

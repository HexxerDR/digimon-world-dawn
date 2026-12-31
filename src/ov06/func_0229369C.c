#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; u8 f30[0x20]; s32 f50; } S0229369C;
extern s32 g_02298b54;
extern S0229369C *sub_0229357c(void);
extern void sub_022950d8(void);
extern s32 sub_020d2dd8(s32, void *);
extern void sub_02295684(s32, void *, s32);
extern s32 sub_02295760(void);
extern s32 sub_020cccd4(s32);
extern void sub_02295174(s32);
extern s32 sub_02295744(void);
extern void sub_0229385c(s32, s32);
extern s32 sub_02293908(void);
extern void sub_0228cb04(void);
extern void sub_02295138(void);
extern s32 sub_02295158(void);
extern void sub_020823e8(s32);

void func_ov06_0229369C(void)
{
    S0229369C *o = sub_0229357c();
    switch (o->f1c) {
    case 0:
        sub_022950d8();
        o->f1c = 1;
        return;
    case 1:
        o->f2c = sub_020d2dd8(o->f50, o->f30);
        sub_02295684(o->f28, o->f30, o->f2c);
        o->f1c = 2;
        return;
    case 2:
        o->f28 = sub_02295760();
        if (sub_020cccd4(7) == 1) {
            o->f20 = 10;
        } else if (o->f20 > 0) {
            o->f20 = o->f20 - 1;
        }
        if (o->f20 == 0 && o->f28 != o->f24) {
            sub_02295174(o->f28);
            o->f24 = o->f28;
        }
        if (sub_02295744() == 0) {
            return;
        }
        o->f28 = sub_02295760();
        if (o->f28 < 0) {
            o->f1c = 5;
            return;
        }
        o->f1c = 3;
    case 3:
        sub_0229385c(o->f50, o->f28);
        o->f1c = 4;
        return;
    case 4:
        if (sub_02293908() != 1) {
            return;
        }
        sub_0228cb04();
        o->f1c = 1;
        return;
    case 5:
        sub_02295138();
        o->f1c = 6;
        return;
    case 6:
        if (sub_02295158() == 0) {
            return;
        }
        sub_020823e8(g_02298b54);
        return;
    }
}

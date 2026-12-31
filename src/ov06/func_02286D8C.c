#include "types.h"
#include "ov06_s.h"

typedef struct { s32 f0; u8 pad4[0x74]; } E02286D8C;
typedef struct { u8 pad0[0x3a34]; E02286D8C a[4]; } G02286D8C;
typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; s32 f24; s32 f28; } Obj02286D8C;
extern G02286D8C g_021357c8;
extern void sub_0202de40(void);
extern void sub_0202eb88(s32);
extern void sub_0204b62c(s32, s16, s16);
extern void sub_0204e82c(s32, s32);
extern s32 sub_02287334(s32);
extern void sub_0204edbc(s32, s32, s8);
extern s32 sub_020cd5f4(void *);
extern void func_ov06_02286E70(void);

void func_ov06_02286D8C(Obj02286D8C *o, s32 arg)
{
    s32 i;
    o->f1c = 0;
    sub_0202de40();
    sub_0202eb88(1);
    for (i = 0; i < 4; i++) {
        sub_0204b62c(i, 0, 0);
    }
    sub_0204e82c(0, 1);
    o->f20 = sub_02287334(arg);
    o->f24 = 0;
    o->f10 = func_ov06_02286E70;
    sub_0204edbc(2, -1, 0xf);
    sub_0204edbc(1, -1, 0xe);
    o->f28 = 0;
    for (i = 0; i < 4; i++) {
        if (g_021357c8.a[i].f0 != 0) {
            o->f28 = o->f28 + sub_020cd5f4(&g_021357c8.a[i]);
        }
    }
}

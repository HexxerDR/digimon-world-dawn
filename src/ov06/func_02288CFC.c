#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[0xc]; s32 f20; s32 f24; s32 f28; s32 f2c; u8 f30; u8 f31; u8 pad32[2]; s32 f34; s8 f38; u8 f39; u8 pad3a[2]; s32 f3c; u8 pad40[8]; s32 f48; s32 f4c; } Obj02288CFC;
extern u8 g_02289014[];
extern void sub_02288f6c(void);
extern void *g_02298a60;
extern Obj02288CFC *sub_02082320(void *, s32);
extern void sub_0204e864(u8 *, u8 *);
extern void sub_02288e18(Obj02288CFC *);
extern void *sub_020824b8(Obj02288CFC *);

void func_ov06_02288CFC(s32 a, s32 b)
{
    Obj02288CFC *o = sub_02082320(g_02289014, 0x110);
    o->f10 = sub_02288f6c;
    o->f2c = a;
    o->f20 = 0;
    o->f24 = 1;
    sub_0204e864(&o->f30, &o->f31);
    o->f28 = 0;
    o->f38 = -1;
    o->f39 = 0xFF;
    o->f48 = 0;
    o->f4c = 0;
    o->f3c = -1;
    o->f34 = b;
    sub_02288e18(o);
    g_02298a60 = sub_020824b8(o);
}

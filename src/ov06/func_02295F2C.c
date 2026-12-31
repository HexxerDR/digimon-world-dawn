#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; } Obj02295F2C;
extern u8 g_02296118[];
extern u8 g_022960e8[];
extern Obj02295F2C *sub_02082320(void *, s32);
extern void sub_02295fc8(Obj02295F2C *);
extern void *sub_020824b8(Obj02295F2C *);

void func_ov06_02295F2C(s32 a, s32 b)
{
    Obj02295F2C *o = sub_02082320(g_02296118, 0x120);
    o->f10 = g_022960e8;
    o->f1c = 0;
    o->f20 = a;
    o->f24 = b;
    o->f2c = -1;
    o->f28 = 0;
    sub_02295fc8(o);
    sub_020824b8(o);
}

#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; } Obj02289E34;
extern u8 g_02289f2c[];
extern void sub_02289f10(void);
extern void *g_02298a64;
extern Obj02289E34 *sub_02082320(void *, s32);
extern void sub_02289eb4(Obj02289E34 *);
extern void *sub_020824b8(Obj02289E34 *);

void func_ov06_02289E34(s32 a, s32 b)
{
    Obj02289E34 *o = sub_02082320(g_02289f2c, 0x110);
    o->f10 = sub_02289f10;
    o->f1c = a;
    o->f20 = b;
    o->f24 = 0;
    o->f28 = -1;
    o->f2c = 0;
    sub_02289eb4(o);
    g_02298a64 = sub_020824b8(o);
}

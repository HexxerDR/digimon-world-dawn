#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s8 f20; u8 f21; u8 pad22[2]; s32 f24; s32 f28; } Obj022950D8;
extern u8 g_022955c8[];
extern u8 g_022954fc[];
extern void *g_02298b5c;
extern Obj022950D8 *sub_02082320(void *, s32);
extern void sub_02295430(Obj022950D8 *);
extern void *sub_020824b8(Obj022950D8 *);

void func_ov06_022950D8(void)
{
    Obj022950D8 *o = sub_02082320(g_022955c8, 0x110);
    o->f10 = g_022954fc;
    o->f1c = 0;
    o->f20 = -1;
    o->f21 = 0xff;
    o->f24 = -1;
    o->f28 = -1;
    sub_02295430(o);
    g_02298b5c = sub_020824b8(o);
}

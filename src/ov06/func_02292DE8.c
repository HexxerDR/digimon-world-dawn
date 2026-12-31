#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[0xc]; s32 f20; s32 f24; } Obj02292DE8;
extern u8 g_02292e84[];
extern u8 g_02292e68[];
extern void *g_02298b4c;
extern Obj02292DE8 *sub_02082320(void *, s32);
extern void sub_02292e54(Obj02292DE8 *);
extern void *sub_020824b8(Obj02292DE8 *);

void func_ov06_02292DE8(s32 a)
{
    Obj02292DE8 *o = sub_02082320(g_02292e84, 0x110);
    o->f10 = g_02292e68;
    o->f20 = a;
    o->f24 = -1;
    sub_02292e54(o);
    g_02298b4c = sub_020824b8(o);
}

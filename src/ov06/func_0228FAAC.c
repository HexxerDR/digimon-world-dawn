#include "types.h"
#include "ov06_s.h"

typedef struct { void *vt; u8 pad4[0xc]; void *f10; } Obj0228FAAC;
extern u8 g_0228fde8[];
extern u8 g_0228fd34[];
extern void *g_02298b40;
extern Obj0228FAAC *sub_02082320(void *, s32);
extern void sub_0228fc2c(Obj0228FAAC *, s32);
extern void *sub_020824b8(Obj0228FAAC *);

void func_ov06_0228FAAC(s32 a)
{
    Obj0228FAAC *o = sub_02082320(g_0228fde8, 0x110);
    o->f10 = g_0228fd34;
    o->vt = g_0228fde8;
    sub_0228fc2c(o, a);
    g_02298b40 = sub_020824b8(o);
}

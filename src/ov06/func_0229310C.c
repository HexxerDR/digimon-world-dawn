#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; } Obj0229310C;
extern u8 g_02293278[];
extern u8 g_02293238[];
extern void *g_02298b50;
extern Obj0229310C *sub_02082320(void *, s32);
extern void sub_022931bc(Obj0229310C *);
extern void *sub_020824b8(Obj0229310C *);

void func_ov06_0229310C(s32 a)
{
    Obj0229310C *o = sub_02082320(g_02293278, 0x111);
    o->f10 = g_02293238;
    o->f20 = a;
    o->f1c = 0;
    sub_022931bc(o);
    g_02298b50 = sub_020824b8(o);
}

#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; s32 f24; } Obj0229623C;
extern u8 g_022962e8[];
extern u8 g_022962cc[];
extern void *g_02298b64;
extern Obj0229623C *sub_02082320(void *, s32);
extern s32 sub_020cd124(void);
extern void sub_022962b0(Obj0229623C *);
extern void *sub_020824b8(Obj0229623C *);

void func_ov06_0229623C(void)
{
    Obj0229623C *o = sub_02082320(g_022962e8, 0x110);
    o->f10 = g_022962cc;
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = sub_020cd124();
    sub_022962b0(o);
    g_02298b64 = sub_020824b8(o);
}

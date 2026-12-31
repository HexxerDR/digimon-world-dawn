#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; s32 f24; u8 pad28[4]; s32 f2c; u8 f30; u8 f31; u8 pad32[0x1a]; s32 f4c; s32 f50; s32 f54; s32 f58; s32 f5c; s32 f60; s32 f64; } Obj02290058;
extern u8 g_022902c0[];
extern void sub_0229021c(void);
extern void *g_02298b44;
extern Obj02290058 *sub_02082320(void *, s32);
extern void sub_0204e864(u8 *, u8 *);
extern void sub_02290158(Obj02290058 *);
extern void *sub_020824b8(Obj02290058 *);

void func_ov06_02290058(s32 a, s32 b, s32 c, s32 d)
{
    Obj02290058 *o = sub_02082320(g_022902c0, 0x110);
    o->f10 = sub_0229021c;
    o->f2c = a;
    o->f1c = b;
    o->f20 = c;
    o->f24 = d;
    o->f4c = -1;
    sub_0204e864(&o->f30, &o->f31);
    o->f50 = -1;
    o->f58 = -1;
    o->f54 = -1;
    o->f60 = -1;
    o->f5c = -1;
    o->f64 = -1;
    sub_02290158(o);
    g_02298b44 = sub_020824b8(o);
}

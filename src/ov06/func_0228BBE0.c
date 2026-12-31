#include "types.h"
#include "ov06_s.h"

typedef struct { void *f0; u8 pad4[0xc]; void *f10; u8 pad14[0x10]; u32 f24; u8 f28; u8 f29; u8 f2a; u8 pad2b; s32 f2c; s32 f30; u8 pad34[0x24]; s32 f58; s32 f5c; s32 f60; s32 f64; } Obj0228BBE0;
extern u8 g_0228bff8[];
extern void sub_0228bfa8(void);
extern s32 g_02298ae4;
extern Obj0228BBE0 *sub_02082320(void *, s32);
extern void sub_0204e864(u8 *, u8 *);
extern void sub_0204e880(u8 *, u8 *);
extern void sub_0228bf60(Obj0228BBE0 *);
extern s32 sub_020824b8(Obj0228BBE0 *);

void func_ov06_0228BBE0(u32 a, u8 b)
{
    Obj0228BBE0 *o = sub_02082320(g_0228bff8, 0x110);
    o->f10 = sub_0228bfa8;
    o->f0 = g_0228bff8;
    o->f24 = a;
    o->f28 = b;
    if ((o->f24 & 1) != 0) {
        sub_0204e864(&o->f29, &o->f2a);
    } else {
        sub_0204e880(&o->f29, &o->f2a);
    }
    o->f58 = 0;
    o->f5c = 0;
    o->f60 = 0;
    o->f64 = -1;
    o->f2c = 0;
    o->f30 = 0;
    sub_0228bf60(o);
    g_02298ae4 = sub_020824b8(o);
}

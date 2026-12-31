#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; u8 f24; u8 f25; u8 pad26[2]; s32 f28; s32 f2c; s32 f30; s32 f34; s32 f38; u8 pad3c[0x1c]; s8 f58; u8 f59; u8 f5a; u8 f5b; s32 f5c; s32 f60; } Obj0228A2D4;
extern u8 g_0228a89c[];
extern void sub_0228a774(void);
extern void *g_02298ae0;
extern Obj0228A2D4 *sub_02082320(void *, s32);
extern void sub_0204e864(u8 *, u8 *);
extern void sub_0204e880(u8 *, u8 *);
extern void sub_0228a43c(Obj0228A2D4 *);
extern void *sub_020824b8(Obj0228A2D4 *);

void func_ov06_0228A2D4(s32 a, s32 b, s32 c)
{
    Obj0228A2D4 *o = sub_02082320(g_0228a89c, 0x110);
    o->f10 = sub_0228a774;
    o->f1c = a;
    o->f20 = b;
    if ((o->f1c & 1) != 0) {
        sub_0204e864(&o->f24, &o->f25);
    } else {
        sub_0204e880(&o->f24, &o->f25);
    }
    o->f58 = -1;
    o->f59 = 0xFF;
    o->f5a = 0xFF;
    o->f5b = 0xFF;
    o->f28 = 0;
    o->f2c = 0;
    o->f34 = 0;
    o->f38 = 0;
    o->f30 = -1;
    o->f5c = -1;
    o->f60 = c;
    sub_0228a43c(o);
    g_02298ae0 = sub_020824b8(o);
}

#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; s32 f30; u8 pad34[4]; u8 f38; } Obj02288574;
extern u8 g_02288650[];
extern void sub_02288610(void);
extern void *g_02298a5c;
extern Obj02288574 *sub_02082320(void *, s32);
extern s32 sub_020ceb00(s32);
extern void sub_022885f4(Obj02288574 *);
extern void *sub_020824b8(Obj02288574 *);

void func_ov06_02288574(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    Obj02288574 *o = sub_02082320(g_02288650, 0x110);
    o->f10 = sub_02288610;
    o->f1c = b;
    o->f20 = sub_020ceb00(b);
    o->f24 = c;
    o->f28 = d;
    o->f2c = e;
    o->f30 = a;
    o->f38 = 0xFF;
    sub_022885f4(o);
    g_02298a5c = sub_020824b8(o);
}

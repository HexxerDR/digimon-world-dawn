#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s16 f20; u8 pad22[2]; s32 f24; s32 f28; s16 f2c; s16 f2e; u8 pad30[0x1a]; s16 f4a; } Obj022845C8;
extern u8 g_02284628[];
extern void *g_02298a20;
extern Obj022845C8 *sub_02082320(void *, s32);
extern void *sub_020824b8(Obj022845C8 *);

void func_ov06_022845C8(s16 a, s32 b, s32 c, s16 d)
{
    Obj022845C8 *o = sub_02082320(g_02284628, 0x113);
    g_02298a20 = sub_020824b8(o);
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = c;
    o->f28 = b;
    o->f2c = d;
    o->f2e = a;
    o->f4a = 0;
}

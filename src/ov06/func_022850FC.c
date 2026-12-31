#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s16 f20; u8 pad22[2]; s32 *f24; s32 *f28; u8 pad2c; u8 f2d; u8 pad2e[2]; s16 f30; } Obj022850FC;
extern u8 g_02285504[];
extern s32 g_02134bd8;
extern s32 sub_020537c8(s32);
extern void sub_02285fd4(s32);
extern Obj022850FC *sub_02082320(void *, s32);
extern s32 sub_020824b8(Obj022850FC *);
extern void sub_020537a0(s32);

void func_ov06_022850FC(s32 *p, u8 b, s16 c)
{
    Obj022850FC *o;
    if (sub_020537c8(10) != 0) {
        sub_02285fd4(*p);
        return;
    }
    o = sub_02082320(g_02285504, 0x110);
    g_02134bd8 = sub_020824b8(o);
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = p;
    o->f28 = p;
    o->f2d = b;
    o->f30 = c;
    sub_020537a0(10);
}

#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s16 f20; u8 pad22[2]; s32 f24; s32 f28; u8 f2c; u8 f2d; s16 f2e; u8 pad30[4]; s32 f34; } Obj022861D4;
extern u8 g_0228625c[];
extern s32 g_02134bdc;
extern s32 sub_020537c8(s32);
extern void sub_02286834(s32);
extern Obj022861D4 *sub_02082320(void *, s32);
extern s32 sub_020824b8(Obj022861D4 *);
extern void sub_020537a0(s32);

void func_ov06_022861D4(s32 a, u8 b, u8 c, s16 d, s32 e)
{
    Obj022861D4 *o;
    if (sub_020537c8(7) != 0) {
        sub_02286834(a);
        return;
    }
    o = sub_02082320(g_0228625c, 0x110);
    g_02134bdc = sub_020824b8(o);
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = a;
    o->f28 = 0;
    o->f2c = b;
    o->f2d = c;
    o->f2e = d;
    o->f34 = e;
    sub_020537a0(7);
}

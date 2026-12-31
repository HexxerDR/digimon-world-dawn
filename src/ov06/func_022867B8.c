#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x30]; s8 f30; s8 f31; s8 f32; } Obj022867B8;
extern s32 g_02134bdc;
extern Obj022867B8 *sub_02082478(s32);
extern void sub_02069fc8(s32);
extern void sub_02069dc8(s32);
extern void sub_02067c30(void);
extern void sub_0202e550(s8 *);
extern void sub_0204f384(s8);
extern void sub_020823e8(s32);
extern void sub_0203d3dc(void);
extern void sub_020537b4(s32);

void func_ov06_022867B8(void)
{
    Obj022867B8 *o = sub_02082478(g_02134bdc);
    sub_02069fc8(0);
    sub_02069dc8(0);
    sub_02069fc8(1);
    sub_02069dc8(1);
    sub_02067c30();
    sub_0202e550(&o->f30);
    sub_0202e550(&o->f31);
    sub_0204f384(o->f32);
    sub_020823e8(g_02134bdc);
    g_02134bdc = 0;
    sub_0203d3dc();
    sub_020537b4(7);
}

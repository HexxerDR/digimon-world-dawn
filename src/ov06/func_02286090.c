#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x2c]; s8 f2c; u8 pad2d; s8 f2e; u8 pad2f[5]; s32 f34; s8 f38; s8 f39; } Obj02286090;
extern s32 g_02134bdc;
extern s32 sub_020537c8(s32);
extern Obj02286090 *sub_02082478(s32);
extern void sub_02285f8c(void *);
extern void sub_02069fc8(s32);
extern void sub_02069dc8(s32);
extern void sub_02068e00(s32);
extern void sub_02068ce0(s32);
extern void sub_0202e550(s8 *);
extern void sub_02067c30(void);
extern void sub_0204f384(s8);
extern void sub_020823e8(s32);
extern void sub_0203d3dc(void);
extern void sub_020537b4(s32);

void func_ov06_02286090(void)
{
    Obj02286090 *o;
    if (sub_020537c8(0) == 0) {
        return;
    }
    o = sub_02082478(g_02134bdc);
    sub_02285f8c(sub_02082478(o->f34));
    if (o->f39 != 0) {
        sub_02069fc8(0);
        sub_02069dc8(0);
    }
    if (o->f38 != 0) {
        sub_02068e00(0);
        sub_02068ce0(0);
    }
    sub_0202e550(&o->f2e);
    sub_02067c30();
    sub_0204f384(o->f2c);
    sub_020823e8(g_02134bdc);
    g_02134bdc = 0;
    sub_0203d3dc();
    sub_020537b4(0);
}

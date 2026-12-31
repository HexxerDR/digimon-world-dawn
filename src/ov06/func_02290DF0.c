#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[0xc]; s32 f20; s32 f24; u8 pad28[4]; s32 f2c; s32 f30; u8 f34; u8 f35; s8 f36; u8 f37; s8 f38; u8 f39; u8 f3a; u8 pad3b; s32 f3c; s32 f40; u8 pad44[8]; s32 f4c; s32 f50; } Obj02290DF0;
extern u8 g_02291294[];
extern void sub_022911a4(void);
extern void *g_02298b48;
extern Obj02290DF0 *sub_02082320(void *, s32);
extern void sub_0204e864(u8 *, u8 *);
extern void sub_02290f6c(Obj02290DF0 *);
extern void *sub_020824b8(Obj02290DF0 *);

void func_ov06_02290DF0(s32 a, s32 b)
{
    Obj02290DF0 *o = sub_02082320(g_02291294, 0x110);
    o->f10 = sub_022911a4;
    o->f30 = a;
    o->f20 = 0;
    o->f24 = 1;
    sub_0204e864(&o->f34, &o->f35);
    o->f2c = 0;
    o->f36 = -1;
    o->f37 = 0xFF;
    o->f38 = -1;
    o->f39 = 0xFF;
    o->f3a = 0xFF;
    o->f4c = 0;
    o->f50 = 0;
    o->f3c = -1;
    o->f40 = b;
    if (b >= 2) {
        o->f40 = 2;
    } else if (b <= 0) {
        o->f40 = 0;
    }
    sub_02290f6c(o);
    g_02298b48 = sub_020824b8(o);
}

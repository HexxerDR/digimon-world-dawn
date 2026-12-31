#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[0xc]; s32 f20; s32 f24; s32 f28; s32 f2c; s32 a30[8]; s32 f50; } Obj022935A0;
extern u8 g_0229369c[];
extern void sub_02293678(void);
extern void *g_02298b54;
extern Obj022935A0 *sub_02082320(void *, s32);
extern void sub_02293638(Obj022935A0 *);
extern void *sub_020824b8(Obj022935A0 *);

void func_ov06_022935A0(s32 a)
{
    s32 i;
    Obj022935A0 *o = sub_02082320(g_0229369c, 0x110);
    o->f10 = sub_02293678;
    o->f28 = -1;
    o->f2c = 0;
    for (i = 0; i < 8; i++) {
        o->a30[i] = -1;
    }
    o->f50 = a;
    o->f20 = 0;
    o->f24 = -1;
    sub_02293638(o);
    g_02298b54 = sub_020824b8(o);
}

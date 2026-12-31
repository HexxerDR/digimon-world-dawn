#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x24]; s32 f24; s32 f28; u8 pad2c[8]; s32 f34; } Obj02285FE4;
extern s32 g_02134bdc;
extern s32 sub_020537c8(s32);
extern Obj02285FE4 *sub_02082478(s32);
extern void sub_02285fc4(s32);

void func_ov06_02285FE4(s32 a)
{
    Obj02285FE4 *o;
    if (sub_020537c8(0) == 0) {
        return;
    }
    o = sub_02082478(g_02134bdc);
    o->f24 = 0;
    o = sub_02082478(o->f34);
    o->f28 = 0;
    sub_02285fc4(a);
}

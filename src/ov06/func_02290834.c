#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x50]; s32 f50; s32 f54; s32 f58; s32 f5c; s32 f60; } Obj02290834;
extern void sub_02061ca8(s32);
extern void sub_0207ac54(s32);

void func_ov06_02290834(Obj02290834 *o)
{
    if (o->f50 == -1) {
        return;
    }
    if (o->f54 != -1) {
        sub_02061ca8(o->f54);
        o->f54 = -1;
    }
    if (o->f58 != -1) {
        sub_02061ca8(o->f58);
        o->f58 = -1;
    }
    if (o->f5c != -1) {
        sub_0207ac54(o->f5c);
        o->f5c = -1;
    }
    if (o->f60 != -1) {
        sub_0207ac54(o->f60);
        o->f60 = -1;
    }
    o->f50 = -1;
}

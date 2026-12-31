#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s32 f20; u32 flags; s8 pad28; s8 a; s8 b; u8 pad2b[0x54 - 0x2b]; s32 f54; } Obj0228BF60;
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);
extern void sub_0228bda8(Obj0228BF60 *);

void func_ov06_0228BF60(Obj0228BF60 *o)
{
    if (o->flags & 1) {
        sub_0204e82c(o->a, o->b);
    } else {
        sub_0204e848(o->a, o->b);
    }
    o->f1c = 0;
    o->f20 = 1;
    o->f54 = 0;
    sub_0228bda8(o);
}

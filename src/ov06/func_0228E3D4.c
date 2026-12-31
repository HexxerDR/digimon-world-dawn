#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x24]; u32 flags; u8 pad28[0x20]; s32 f48; s32 f4c; s32 a50[8]; s32 f70; u8 pad74[4]; s32 f78; s32 f7c; } Obj0228E3D4;
extern void sub_020d113c(s32, s32);
extern void sub_020d0f7c(s32, s32);

void func_ov06_0228E3D4(Obj0228E3D4 *o)
{
    s32 i;
    if (o->f48 == 0) {
        return;
    }
    for (i = 0; i < o->f70; i++) {
        sub_020d113c((o->flags & 1) == 0, o->a50[i]);
        o->a50[i] = -1;
    }
    o->f48 = 0;
    o->f4c = 0;
    sub_020d0f7c((o->flags & 1) == 0, o->f78);
    o->f78 = -1;
    sub_020d0f7c((o->flags & 1) == 0, o->f7c);
    o->f7c = -1;
}

#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x20]; s32 f20; u32 flags; u8 pad28[0x5c]; s32 f84; } Obj0228DBF0;
extern s32 sub_020d0f38(s32, u16, s32, s32, u16, s32);
extern void sub_020d10c4(s32, s32, s32);
extern void sub_020d10a0(s32, s32, s32);
extern void sub_020d0f9c(s32, s32, s16, s16);

void func_ov06_0228DBF0(Obj0228DBF0 *o)
{
    o->f84 = sub_020d0f38((o->flags & 1) == 0, 0xEB, 9999, 9999, o->f20 + 1, 0);
    sub_020d10c4((o->flags & 1) == 0, o->f84, 0x3F);
    sub_020d10a0((o->flags & 1) == 0, o->f84, 3);
    sub_020d0f9c((o->flags & 1) == 0, o->f84, 0, -1);
}

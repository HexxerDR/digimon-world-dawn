#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x24]; u32 flags; u8 pad28[0x8]; u8 f30; u8 f31; u8 pad32[0xe]; s32 f40; } Obj0228CAA0;
extern s32 g_02298ae8;
extern Obj0228CAA0 *sub_02082478(s32);
extern void sub_020d0f7c(s32, s32);

BOOL func_ov06_0228CAA0(void)
{
    Obj0228CAA0 *o;
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    if (o->f40 < 0) {
        return 0;
    }
    sub_020d0f7c((o->flags & 1) == 0, o->f40);
    o->f40 = -1;
    o->f31 = 0;
    o->f30 = 0;
    return 1;
}

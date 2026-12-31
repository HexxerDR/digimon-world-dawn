#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x24]; u32 flags; u8 pad28[8]; u8 f30; u8 f31; u8 pad32[0xa]; s16 f3c; s16 f3e; } Obj0228CB8C;
extern s32 g_02298ae8;
extern Obj0228CB8C *sub_02082478(s32);
extern s32 sub_020d1294(s32);
extern void sub_020d12b0(s32);
extern void sub_020d12cc(s32, s16 *, s16 *, s32, s32);

BOOL func_ov06_0228CB8C(void)
{
    Obj0228CB8C *o;
    BOOL r = 1;
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    if (o->f30 != 2) {
        r = 0;
    }
    if (sub_020d1294((o->flags & 1) == 0) != 0) {
        sub_020d12b0((o->flags & 1) == 0);
    }
    sub_020d12cc((o->flags & 1) == 0, &o->f3c, &o->f3e, 0, 0);
    o->f30 = 0;
    o->f31 = 0;
    return r;
}

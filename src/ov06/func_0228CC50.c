#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x24]; u32 flags; u8 pad28[0x18]; s32 f40; u8 pad44[0xc]; s32 a50[8]; u8 pad70[0x14]; s32 f84; u8 pad88[0x4c]; s32 fd4; } Obj0228CC50;
typedef struct { u8 pad0[0x78]; s16 f78; s16 f7a; } Obj0228CC50b;
extern s32 g_02298ae8;
extern Obj0228CC50 *sub_02082478(s32);
extern void sub_020d0fe8(s32, s32, s32);
extern Obj0228CC50b *sub_020d1180(s32, s32);

s32 func_ov06_0228CC50(s32 n)
{
    Obj0228CC50 *o;
    Obj0228CC50b *p;
    if (g_02298ae8 == 0) {
        return 0;
    }
    o = sub_02082478(g_02298ae8);
    if (o->f40 >= 0) {
        sub_020d0fe8((o->flags & 1) == 0, o->f40, 0x10);
    }
    if (o->f84 >= 0) {
        sub_020d0fe8((o->flags & 1) == 0, o->f84, 0x10);
    }
    o->fd4 = o->a50[n];
    p = sub_020d1180((o->flags & 1) == 0, o->fd4);
    p->f78 = 0;
    p->f7a = 0x10;
    return o->fd4;
}

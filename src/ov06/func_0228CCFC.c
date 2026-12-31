#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x24]; u32 flags; u8 pad28[0x18]; s32 f40; u8 pad44[0x40]; s32 f84; u8 pad88[0x4c]; s32 fd4; } Obj0228CCFC;
typedef struct { u8 pad0[0x78]; s16 f78; s16 f7a; } Obj0228CCFCb;
extern s32 g_02298ae8;
extern Obj0228CCFC *sub_02082478(s32);
extern void sub_020d1030(s32, s32, s32);
extern Obj0228CCFCb *sub_02062370(s32);
extern Obj0228CCFCb *sub_02062338(s32);

void func_ov06_0228CCFC(void)
{
    Obj0228CCFC *o;
    Obj0228CCFCb *p;
    if (g_02298ae8 == 0) {
        return;
    }
    o = sub_02082478(g_02298ae8);
    if (o->fd4 == -1) {
        return;
    }
    if (o->f40 >= 0) {
        sub_020d1030((o->flags & 1) == 0, o->f40, 0x10);
    }
    if (o->f84 >= 0) {
        sub_020d1030((o->flags & 1) == 0, o->f84, 0x10);
    }
    if ((o->flags & 1) != 0) {
        p = sub_02062370(o->fd4);
    } else {
        p = sub_02062338(o->fd4);
    }
    p->f78 = 0;
    p->f7a = 0;
    o->fd4 = -1;
}

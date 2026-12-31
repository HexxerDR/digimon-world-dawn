#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x24]; u32 flags; u8 pad28; u8 f29; u8 f2a; u8 pad2b[9]; u8 f34[0x18]; s32 f4c; } Obj0228BEB4;
extern void sub_020cf6bc(void);
extern void sub_0207f990(void *);
extern void sub_0204a8e0(u8, s32, s32, s32, s32, s32);
extern void sub_0204a984(u8, s32, s32, s32, s32, s32);

void func_ov06_0228BEB4(Obj0228BEB4 *o)
{
    if (o->f4c < 0) {
        return;
    }
    sub_020cf6bc();
    o->f4c = -1;
    sub_0207f990(o->f34);
    if ((o->flags & 1) != 0) {
        sub_0204a8e0(o->f29, 0, 0, 0x20, 0x18, 0);
        sub_0204a8e0(o->f2a, 0, 0, 0x20, 0x18, 0);
    } else {
        sub_0204a984(o->f29, 0, 0, 0x20, 0x18, 0);
        sub_0204a984(o->f2a, 0, 0, 0x20, 0x18, 0);
    }
}

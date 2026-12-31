#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x20]; s32 f20; u8 pad24[8]; u8 f2c[0x18]; s32 f44; } Obj02286D28;
extern void sub_0207f990(void *);
extern void sub_0204a8e0(u8, s32, s32, s32, s32, s32);
extern void sub_0207ac54(void);

void func_ov06_02286D28(Obj02286D28 *o)
{
    if (o->f20 < 0) {
        return;
    }
    sub_0207f990(o->f2c);
    sub_0204a8e0(1, 0, 0, 0x20, 0x18, 0);
    if (o->f44 < 0) {
        return;
    }
    sub_0207ac54();
    o->f44 = -1;
}

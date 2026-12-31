#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x30]; u8 f30; u8 f31; u8 pad32[2]; u8 f34[0x18]; s32 f4c; u8 pad50[0x14]; s32 f64; } Obj0229021C;
extern void *g_02298b44;
extern Obj0229021C *sub_0208245c(void);
extern void sub_0207ac54(void);
extern void sub_02290834(Obj0229021C *);
extern void sub_0207f990(void *);
extern void sub_0204a8e0(u8, s32, s32, s32, s32, s32);
extern void sub_020604e8(void);

void func_ov06_0229021C(void)
{
    Obj0229021C *o = sub_0208245c();
    if (o->f64 >= 0) {
        sub_0207ac54();
        o->f64 = -1;
    }
    sub_02290834(o);
    if (o->f4c >= 0) {
        sub_0207ac54();
        o->f4c = -1;
    }
    sub_0207f990(o->f34);
    sub_0204a8e0(o->f30, 0, 0, 0x20, 0x18, 0);
    sub_0204a8e0(o->f31, 0, 0, 0x20, 0x18, 0);
    sub_020604e8();
    g_02298b44 = 0;
}

#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x28]; s32 f28; } Obj022955D4;
extern void sub_02295638(Obj022955D4 *);
extern s32 sub_0207a944(u16, s16, s16, u16, u16);
extern void sub_0207d260(s32, u16);
extern void sub_0207d320(s32, u16);

void func_ov06_022955D4(Obj022955D4 *o, s32 id)
{
    if (o->f28 != -1) {
        sub_02295638(o);
    }
    if (id < 0) {
        return;
    }
    o->f28 = sub_0207a944(id, 0xa8, 0x30, 4, 0);
    sub_0207d260(o->f28, 1);
    sub_0207d320(o->f28, 0);
}

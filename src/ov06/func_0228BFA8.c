#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x24]; u32 flags; u8 pad28[0x3c]; s32 f64; } Obj0228BFA8;
extern s32 g_02298ae4;
extern Obj0228BFA8 *sub_0208245c(void);
extern void sub_020d0f7c(s32, s32);
extern void sub_0228beb4(Obj0228BFA8 *);

void func_ov06_0228BFA8(void)
{
    Obj0228BFA8 *o = sub_0208245c();
    if (o->f64 >= 0) {
        sub_020d0f7c((o->flags & 1) != 0, o->f64);
        o->f64 = -1;
    }
    sub_0228beb4(o);
    g_02298ae4 = 0;
}

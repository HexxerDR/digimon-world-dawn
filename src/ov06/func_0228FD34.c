#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x2c]; s8 f2c; u8 f2d; u8 pad2e[2]; s32 f30; } Obj0228FD34;
extern void *g_02298b40;
extern Obj0228FD34 *sub_0208245c(void);
extern void sub_020cf6bc(void);
extern void sub_0204f99c(u8);
extern void sub_0204f4a4(void);
extern void sub_0204e880(u8 *, u8 *);
extern void sub_0204a984(u8, s32, s32, s32, s32, s32);

void func_ov06_0228FD34(void)
{
    u8 a;
    u8 b;
    Obj0228FD34 *o = sub_0208245c();
    if (o->f30 >= 0) {
        sub_020cf6bc();
        o->f30 = -1;
    }
    if (o->f2d != 0xFF) {
        sub_0204f99c(o->f2d);
        o->f2d = 0xFF;
    }
    if (o->f2c >= 0) {
        sub_0204f4a4();
        o->f2c = -1;
    }
    sub_0204e880(&a, &b);
    sub_0204a984(a, 0, 0, 0x20, 0x18, 0);
    sub_0204a984(b, 0, 0, 0x20, 0x18, 0);
    g_02298b40 = 0;
}

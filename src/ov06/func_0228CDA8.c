#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x30]; u8 mode; u8 pad31[0x17]; s32 f48; s32 f4c; } Obj0228CDA8;
extern s32 g_02298ae8;
extern Obj0228CDA8 *sub_02082478(s32);
extern void sub_0228cb8c(void);
extern void sub_0228e3d4(Obj0228CDA8 *);
extern void sub_0228dda0(Obj0228CDA8 *, s32);
extern void sub_0228cb04(void);

void func_ov06_0228CDA8(s32 a, s32 b, s32 c)
{
    Obj0228CDA8 *o;
    u8 m;
    if (g_02298ae8 == 0) {
        return;
    }
    o = sub_02082478(g_02298ae8);
    m = o->mode;
    if (m == 2) {
        sub_0228cb8c();
    }
    if (o->f48 != 0) {
        sub_0228e3d4(o);
    }
    o->f48 = b;
    o->f4c = a;
    sub_0228dda0(o, c);
    if (m != 2) {
        return;
    }
    sub_0228cb04();
}

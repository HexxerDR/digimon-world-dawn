#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x24]; s32 f24; u8 pad28[5]; u8 f2d; } Obj0228FBA8;
typedef struct { s32 a; s32 b; } P2;
extern P2 g_02297e64;
extern u8 g_0210d5d0[];
extern s32 sub_0203d714(void *, s32);
extern void sub_02051a04(u8, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_ov06_0228FBA8(Obj0228FBA8 *o)
{
    P2 t;
    s32 h;
    t = g_02297e64;
    h = sub_0203d714(g_0210d5d0, ((s32 *)&t)[o->f24]);
    sub_02051a04(o->f2d, 2, 2, 0x1c, 2, h, 0, 1, 3, 2, 4);
}

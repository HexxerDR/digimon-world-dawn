#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; u8 pad20[8]; s32 f28; } Obj0228F200;
extern void sub_0204edbc(s32, s32, s8);
extern void sub_0204ef08(s32, s32, s32);
extern s32 sub_0207aaa8(u16, s16, s16, u16, u16);
extern void sub_0207d358(s32, u16);
extern void sub_02060440(s32);
extern void sub_0228c8a8(s32, s32, s32);
extern void sub_02285174(s32, s32, s32);

void func_ov06_0228F200(Obj0228F200 *o)
{
    sub_0204edbc(4, -1, 0x1f);
    sub_0204edbc(5, -1, 0xf);
    sub_0204edbc(1, -1, 0xf);
    sub_0204edbc(2, -1, 0xf);
    sub_0204ef08(2, -1, 8);
    sub_0204ef08(1, -1, 9);
    o->f1c = 0;
    o->f28 = sub_0207aaa8(0x16e, 0x10, 0xc0, 10, 0);
    sub_0207d358(o->f28, 3);
    sub_02060440(0x100);
    sub_0228c8a8(-1, -1, -1);
    sub_02285174(0, 0xd, 0);
}

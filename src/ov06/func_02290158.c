#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s32 f20; u8 pad24[4]; s32 f28; u8 pad2c[5]; s8 f31; u8 pad32[2]; u8 f34[0x30]; s32 f64; } Obj02290158;
extern void sub_02060440(s32);
extern void sub_0207f1d0(void *, s32, u16, u16, s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_022902cc(Obj02290158 *);
extern s32 sub_0207a944(u16, s16, s16, u16, u16);
extern void sub_0207d260(s32, u16);
extern void sub_0207d47c(s32);
extern void sub_0202e268(s32, s32);

void func_ov06_02290158(Obj02290158 *o)
{
    o->f28 = 0;
    sub_02060440(0x100);
    sub_0207f1d0(o->f34, 0x97, o->f31, o->f1c, 0, 0, 0x20, 0, 0x20, 0x18, 0x40, 0x30);
    sub_022902cc(o);
    o->f64 = sub_0207a944(0x1e4, 0x80, 0x60, o->f20 + 2, 0);
    sub_0207d260(o->f64, 1);
    sub_0207d47c(o->f64);
    sub_0202e268(0, 0x1e);
}

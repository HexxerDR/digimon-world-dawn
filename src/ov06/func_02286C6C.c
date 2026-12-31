#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x20]; s32 f20; u8 pad24[4]; s32 f28; u8 pad2c[0x18]; s32 f44; } Obj02286C6C;
extern void sub_0207f158(void *, s32, s32, s32);
extern void sub_0202e268(s32, s32);
extern s32 sub_0207a944(u16, s16, s16, u16, u16);
extern void sub_0207d260(s32, u16);
extern void sub_0207d320(s32, u16);
extern s32 sub_0202eafc(s16);
extern void sub_0207c034(s32, s32, s16);
extern void sub_0207c1b4(s32, s32);
extern void sub_0207c284(s32, s32);

void func_ov06_02286C6C(Obj02286C6C *o)
{
    if (o->f20 < 0) {
        return;
    }
    sub_0207f158((u8 *)o + 0x2c, 0x93, 1, 0xB);
    sub_0202e268(2, 0x23);
    o->f44 = sub_0207a944(0xDF, 0xFF, 0xC, 0, 0);
    sub_0207d260(o->f44, 1);
    sub_0207d320(o->f44, 0);
    sub_0207c034(o->f44, sub_0202eafc(0xBBC) != 0, -1);
    if (o->f28 <= 0) {
        sub_0207c1b4(o->f44, 0x10);
    } else {
        sub_0207c284(o->f44, 0x10);
    }
}

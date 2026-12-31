#include "types.h"

extern s32 sub_0203bfac(s16);
extern void sub_02051a04(u8, s32, s16, s32, s16, s32, s32, s32, s32, s32, u16);

void func_arm9_02056E8C(u8 *o)
{
    s32 r = sub_0203bfac(o[0x21] + 0x34);
    sub_02051a04(o[0x25], 1, 0, 0x10, 2, r, 0, o[0x22], 4, 0, 0);
}

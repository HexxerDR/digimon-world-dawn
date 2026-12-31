#include "types.h"

s32 sub_020c9de0(s32, u8 *);
extern u8 g_arm9_020C9FAC[];

void func_arm9_020C850C(u8 *self, s32 a)
{
    s32 r;

    r = sub_020c9de0(a, self);
    *(u16 *)(self + 8) = r - 1;
    *(u16 *)(self + 0xa) = (*(u16 *)(self + 8) != 0) ? 2 : 3;
    *(u32 *)(self + 4) = (u32)g_arm9_020C9FAC;
}

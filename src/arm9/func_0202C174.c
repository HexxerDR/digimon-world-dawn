#include "types.h"
#include "arm9_j.h"

extern void sub_0202c1a8(s32, s32, s32, s32, s32, u16);

void func_arm9_0202C174(s32 a, s32 b, s32 c, u32 d)
{
    sub_0202c1a8(a, 0, 0, b, c, (u16)(d | 0x100));
}

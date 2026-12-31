#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214C600[];
extern void sub_0204d1e0(s32, s32, s8, s32, s16, u8 *);

void func_arm9_0204D180(s32 a, s32 b, s32 c, s32 d, s16 e)
{
    sub_0204d1e0(a, b, (s8)c, d, e, g_arm9_0214C600);
}

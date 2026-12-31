#include "types.h"
#include "arm9_j.h"
extern u8 data_0214c600[];

extern void sub_0204d500(s32, s32, s8, s32, s16, u8 *);

void func_arm9_0204D4A0(s32 a, s32 b, s32 c, s32 d, s16 e)
{
    sub_0204d500(a, b, (s8)c, d, e, (u8 *)data_0214c600);
}

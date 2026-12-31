#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_021699E8[];
extern void sub_0204e9e4(s32, s32, s32, s32, u8);

void func_arm9_0204EC2C(s32 a, s8 b, s32 c, s8 d)
{
    u16 *p;
    p = (u16 *)sub_0204F4FC(b);
    sub_0204e9e4(a, b, c, d, g_arm9_021699E8[2]);
    *p |= 8;
}

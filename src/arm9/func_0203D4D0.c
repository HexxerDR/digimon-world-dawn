#include "types.h"
#include "arm9_ca.h"

extern void sub_0203D390(s32);
extern s16 *sub_0204a05c(u32);
extern u32 func_arm9_0203D40C(s32);
extern void func_arm9_0203D840(u32, s32);

s16 *func_arm9_0203D4D0(s32 a, s32 b, s32 c)
{
    s16 *r;
    sub_0203D390(a + b / c);
    r = sub_0204a05c(0x200);
    func_arm9_0203D840(func_arm9_0203D40C(b % c), (s32)r);
    return r;
}

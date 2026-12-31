#include "types.h"
#include "arm9_ca.h"

extern s16 *sub_0204a05c(u32);
extern void func_arm9_0203D840(u32, s32);
extern u32 func_arm9_0203D40C(s32);

s16 *func_arm9_0203D440(s32 n)
{
    s16 *p;
    sub_0203D390(n / 100 + 0x22);
    p = sub_0204a05c(0x200);
    func_arm9_0203D840(func_arm9_0203D40C(n % 100), (s32)p);
    return p;
}

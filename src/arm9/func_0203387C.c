#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_02032AE4(s32);
extern void func_020CEF34(s32, u8 *, s16, s32, s32, s32);

s32 func_arm9_0203387C(s32 a, s32 b)
{
    u8 *p = func_arm9_02032AE4(a);
    func_020CEF34(5, p, -b, -1, 0, 0);
    return *(s16 *)(p + 0x70);
}

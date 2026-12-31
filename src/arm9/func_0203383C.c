#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02032AE4(void);
void func_020CEF34(s32, s32, s32, s32, s32, s32);

s16 func_arm9_0203383C(s32 unused, s32 b)
{
    u8 *p;
    p = func_arm9_02032AE4();
    func_020CEF34(5, (s32)p, b, -1, 0, 0);
    return *(s16 *)(p + 0x70);
}

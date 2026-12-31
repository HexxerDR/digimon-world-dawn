#include "types.h"
#include "arm9_ca.h"

void func_arm9_02043CB0(u8 *p)
{
    s32 a = func_arm9_02049800((s32)p);
    s32 b = func_arm9_02049800((s32)p);
    s32 c = func_arm9_02049800((s32)p);
    u8 *o = func_arm9_0203E7B4((p + b)[5]);
    if (o == 0) return;
    *(s16 *)(p + a * 2 + 0x5c) = *(s16 *)(o + c * 2 + 0x5c);
}

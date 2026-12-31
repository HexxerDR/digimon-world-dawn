#include "types.h"
#include "arm9_ca.h"

void func_arm9_02043D00(u8 *o)
{
    s32 a = func_arm9_02049800((s32)o);
    s32 b = func_arm9_02049800((s32)o);
    s32 c = func_arm9_02049800((s32)o);
    u8 *p = func_arm9_0203E7B4((o + a)[5]);
    if (p == 0) return;
    ((s16 *)(p + 0x5c))[b] += c;
}

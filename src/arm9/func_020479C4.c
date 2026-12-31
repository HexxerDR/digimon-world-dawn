#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(s32 a);
u8 *sub_02082320(void *, s32);
void func_arm9_0203EC50(s32);
extern u8 g_arm9_02047A04[];

void func_arm9_020479C4(s32 a)
{
    s32 b;
    u8 *p;
    b = func_arm9_02049800(a);
    p = sub_02082320(g_arm9_02047A04, 0x107);
    *(s32 *)(p + 0x1c) = 0;
    *(s32 *)(p + 0x20) = 0;
    *(s16 *)(p + 0x68) = (s16)b;
    func_arm9_0203EC50(a);
}

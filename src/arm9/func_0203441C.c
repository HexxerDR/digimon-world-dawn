#include "types.h"
#include "arm9_j.h"

extern u8 g_02100F4C[];
void func_arm9_0203DE9C(s32);

void func_arm9_0203441C(s32 p0)
{
    func_arm9_0203DE9C(g_02100F4C[p0 - 0xec]);
}

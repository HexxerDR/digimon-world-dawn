#include "types.h"
#include "arm9_j.h"

void sub_0203e950(u8);
void func_arm9_0203EC50(s32);

void func_arm9_02049054(u8 *p0)
{
    sub_0203e950(*(u16 *)(p0 + 2) & 0xFF);
    func_arm9_0203EC50((s32)p0);
}

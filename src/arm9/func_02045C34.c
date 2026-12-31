#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(u8 *p);
void sub_020d9d24(u8);
void sub_0203e8ec(s32, s16);
void func_arm9_0203EC50(s32);

void func_arm9_02045C34(u8 *p)
{
    s32 v;
    v = func_arm9_02049800(p);
    sub_020d9d24((u8)v);
    sub_0203e8ec(0xffff8012, 0x13);
    sub_0203e8ec(0xffff8020, 2);
    func_arm9_0203EC50((s32)p);
}

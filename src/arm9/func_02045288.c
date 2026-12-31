#include "types.h"
#include "arm9_j.h"

void sub_0203e8ec(s32, s16);
void sub_0203e950(u8);
void func_arm9_0203EC50(s32);

void func_arm9_02045288(u8 *p)
{
    sub_0203e8ec(0xffff8012, 0x13);
    sub_0203e8ec(0xffff8020, 0xd);
    sub_0203e950(*(u16 *)(p + 2) & 0xff);
    func_arm9_0203EC50((s32)p);
}

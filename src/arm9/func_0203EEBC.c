#include "types.h"
#include "arm9_j.h"

void func_arm9_0202BD68(s32 a, u8 *b);

void func_arm9_0203EEBC(u8 *param_1)
{
    func_arm9_0202BD68(*(u16 *)*(u8 **)(param_1 + 0x18), param_1 + 0x6c);
    *(u8 **)(param_1 + 0x18) = *(u8 **)(param_1 + 0x18) + 2;
}

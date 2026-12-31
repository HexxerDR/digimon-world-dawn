#include "types.h"
#include "ov07_i.h"

void func_0207AC54(s32);
void func_0207765C(s32);

void func_ov07_022A1170(u8 *p)
{
    func_0207AC54(*(s32 *)(p + 0x24));
    func_0207765C(*(s32 *)(p + 0x28));
    *(s32 *)(p + 0x28) = -1;
}

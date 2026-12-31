#include "types.h"
#include "ov07_i.h"

void func_0206F680(s32, s32);

void func_ov07_02296C3C(u8 *p)
{
    s32 *sub = *(s32 **)(p + 0x24);
    func_0206F680(0, sub[0x1c4 / 4]);
}

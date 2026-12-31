#include "types.h"
#include "ov07_i.h"

void func_020324DC(s32, s32, s32);

void func_ov07_0228D398(u8 *p, s32 b)
{
    func_020324DC(*(s32 *)(p + 0x2c), *(s32 *)(p + 0x38), b);
}

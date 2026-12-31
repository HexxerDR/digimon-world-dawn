#include "types.h"
#include "ov07_i.h"

void func_02032A5C(s32, s32, s32);

void func_ov07_0228D440(u8 *p, s32 b)
{
    func_02032A5C(*(s32 *)(p + 0x2c), *(s32 *)(p + 0x38), b);
}

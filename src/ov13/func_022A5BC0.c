#include "types.h"
#include "ov13_m.h"

void sub_0204fe74(u8, s32, s32, s32, s32, s32);
void sub_0204f384(s8);
void sub_0204f99c(u8);

void func_ov13_022A5BC0(u8 *param_1)
{
    u16 *f = (u16 *)(param_1 + 0xa2);
    if (*f & 0x20) {
        *f &= ~0x20;
        sub_0204fe74(param_1[0x97], -1, -1, -1, -1, 0xffff);
        sub_0204f384((s8)param_1[0x9d]);
        sub_0204f99c(param_1[0x97]);
    }
}

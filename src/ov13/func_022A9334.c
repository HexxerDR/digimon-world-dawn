#include "types.h"
#include "ov13_m.h"

void sub_0204fe74(u8, s32, s32, s32, s32, s32);
void sub_0204f384(s8);
void sub_0204f99c(u8);

void func_ov13_022A9334(u8 *param_1, s32 param_2)
{
    u16 *f = (u16 *)(param_1 + 0xa2);
    s32 idx;
    u8 *base;
    if (param_2 == 0) {
        if (!(*f & 1)) {
            return;
        }
        *f &= ~1;
        idx = 0;
    } else {
        if (!(*f & 2)) {
            return;
        }
        *f &= ~2;
        idx = 1;
    }
    base = param_1 + 0x92;
    sub_0204fe74(base[idx], -1, -1, -1, -1, 0xffff);
    sub_0204f384((s8)(param_1 + idx)[0x98]);
    sub_0204f99c(base[idx]);
}

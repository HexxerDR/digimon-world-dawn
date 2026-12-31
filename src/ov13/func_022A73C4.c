#include "types.h"
#include "ov13_m.h"

void sub_020cc7e0(u16, s32);
void sub_0204fe74(u8, s32, s32, s32, s32, s32);
void sub_0204f384(s8);
void sub_0204f99c(u8);

void func_ov13_022A73C4(u8 *param_1, s32 param_2)
{
    u16 *f = (u16 *)(param_1 + 0xa2);
    u32 i;
    s32 idx;
    if (param_2 == 0) {
        if (!(*f & 4)) {
            return;
        }
        idx = 2;
        *f &= ~4;
        sub_0204fe74(param_1[0x94], -1, -1, -1, -1, 0xffff);
        i = 0;
        do {
            sub_020cc7e0((u16)(i + 0x19), 0);
            i++;
        } while (i < 5);
    } else {
        if (!(*f & 8)) {
            return;
        }
        idx = 3;
        *f &= ~8;
        sub_0204fe74(param_1[0x95], -1, -1, -1, -1, 0xffff);
        i = 0;
        do {
            sub_020cc7e0((u16)(i + 0x1e), 0);
            i++;
        } while (i < 6);
        sub_020cc7e0(0x24, 0);
        sub_020cc7e0(0x25, 0);
    }
    sub_0204f384((s8)(param_1 + idx)[0x98]);
    sub_0204f99c((param_1 + idx)[0x92]);
}

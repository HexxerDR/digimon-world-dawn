#include "types.h"
#include "ov13_m.h"

void sub_020cc7e0(u16, s32);
void sub_0204fe74(u8, s32, s32, s32, s32, s32);
void sub_0204f384(s8);
void sub_0204f99c(u8);

void func_ov13_022A5C1C(u8 *param_1, s32 param_2)
{
    u16 *f = (u16 *)(param_1 + 0xa2);
    u32 i;
    s32 idx;
    if (param_2 == 0) {
        if (!(*f & 1)) {
            return;
        }
        idx = 0;
        *f &= ~1;
        sub_0204fe74(param_1[0x92], -1, -1, -1, -1, 0xffff);
        sub_020cc7e0(0, 0);
        sub_020cc7e0(2, 0);
        sub_020cc7e0(4, 0);
        sub_020cc7e0(6, 0);
        i = 0;
        do {
            sub_020cc7e0((u16)(i + 8), 0);
            i++;
        } while (i < 8);
        sub_020cc7e0(0x18, 0);
    } else {
        if (!(*f & 2)) {
            return;
        }
        idx = 1;
        *f &= ~2;
        sub_0204fe74(param_1[0x93], -1, -1, -1, -1, 0xffff);
        sub_020cc7e0(1, 0);
        sub_020cc7e0(3, 0);
        sub_020cc7e0(5, 0);
        sub_020cc7e0(7, 0);
        i = 0;
        do {
            sub_020cc7e0((u16)(i + 0x10), 0);
            i++;
        } while (i < 8);
        sub_020cc7e0(0x19, 0);
    }
    sub_0204f384((s8)(param_1 + idx)[0x98]);
    sub_0204f99c((param_1 + idx)[0x92]);
}

#include "types.h"
#include "ov13_m.h"

void sub_020cc7e0(u16, s32);
void sub_0204fe74(u8, s32, s32, s32, s32, s32);
void sub_0204f384(s8);
void sub_0204f99c(u8);

void func_ov13_022A93C0(u8 *param_1, s32 param_2)
{
    u16 *f = (u16 *)(param_1 + 0xa2);
    u32 i;
    s32 idx;
    u8 *base;
    if (param_2 == 0) {
        if (!(*f & 4)) {
            return;
        }
        i = 0;
        *f &= ~4;
        idx = 2;
        do {
            sub_020cc7e0((u16)(i + 7), 0);
            i++;
        } while (i < 5);
    } else {
        if (!(*f & 8)) {
            return;
        }
        i = 0;
        *f &= ~8;
        idx = 3;
        do {
            sub_020cc7e0((u16)(i + 0xc), 0);
            i++;
        } while (i < 6);
        sub_020cc7e0(6, 0);
        sub_020cc7e0(0x12, 0);
    }
    base = param_1 + 0x92;
    sub_0204fe74(base[idx], -1, -1, -1, -1, 0xffff);
    sub_0204f384((s8)(param_1 + idx)[0x98]);
    sub_0204f99c(base[idx]);
}

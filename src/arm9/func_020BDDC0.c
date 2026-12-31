#include "types.h"

/* ov04_021FC404: append one byte to a buffer (len at +8, capacity at +4), asserting when full. */
extern u8 data_0212CCAC[];
extern u8 data_0212CC34[];

void sub_02019ad4(void *, void *, s32, s32);

void func_arm9_020BDDC0(u8 *buf, u8 val)
{
    u32 len;

    if (*(s32 *)(buf + 8) >= *(s32 *)(buf + 4)) {
        sub_02019ad4(data_0212CCAC, data_0212CC34, 0, 0x23);
    }
    len = *(u32 *)(buf + 8);
    *(u32 *)(buf + 8) = len + 1;
    *(u8 *)(*(u8 **)buf + len) = val;
}

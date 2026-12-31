#include "types.h"

/* ov04_021FC390: append a big-endian u16 to a buffer (len at +8, capacity at +4), asserting when full. */
extern u8 data_0212CC34[];
extern u8 data_0212CC88[];

void sub_02019ad4(void *, void *, s32, s32);

void func_arm9_020BDD4C(u8 *buf, s16 val)
{
    u32 len;

    if (*(s32 *)(buf + 8) + 2 > *(s32 *)(buf + 4)) {
        sub_02019ad4(data_0212CC88, data_0212CC34, 0, 0x2e);
    }
    len = *(u32 *)(buf + 8);
    *(u32 *)(buf + 8) = len + 1;
    *(u8 *)(*(u8 **)buf + len) = val >> 8;
    len = *(u32 *)(buf + 8);
    *(u32 *)(buf + 8) = len + 1;
    *(u8 *)(*(u8 **)buf + len) = val;
}

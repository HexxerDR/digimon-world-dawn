#include "types.h"

/* ov04_021FD3F8: null-check assert, then store a value at +0x40. */
extern u8 data_0212CD04[];
extern u8 data_0212CD10[];

void sub_02019ad4(void *, void *, s32, s32);

void func_arm9_020BEDB4(u8 *p, u32 val)
{
    if (p == 0) {
        sub_02019ad4(data_0212CD04, data_0212CD10, 0, 0x19c);
    }
    *(u32 *)(p + 0x40) = val;
}

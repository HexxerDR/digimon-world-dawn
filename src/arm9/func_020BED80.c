#include "types.h"

/* ov04_021FD3C4: null-check assert, then return a pointer field at +0x40. */
extern u8 data_0212CD04[];
extern u8 data_0212CD10[];

void sub_02019ad4(void *, void *, s32, s32);

u32 func_arm9_020BED80(u8 *p)
{
    if (p == 0) {
        sub_02019ad4(data_0212CD04, data_0212CD10, 0, 0x1a3);
    }
    return *(u32 *)(p + 0x40);
}

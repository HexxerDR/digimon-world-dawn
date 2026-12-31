#include "types.h"
#include "ov01_w.h"

extern u8 DAT_0220A788[];

void func_ov01_021FBD20(u32 idx)
{
    if (idx < 0x10) {
        u32 v = *(u32 *)(DAT_0220A788 + idx * 0xF0 + 8);
        if (v & 1) {
            *(u32 *)(DAT_0220A788 + idx * 0xF0 + 8) = v | 0x10000000;
        }
    }
}

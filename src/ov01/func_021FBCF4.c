#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02209888[];

void func_ov01_021FBCF4(u32 idx)
{
    if (idx < 0x10) {
        u32 v = *(u32 *)(DAT_02209888 + idx * 0xF0 + 8);
        if (v & 1) {
            *(u32 *)(DAT_02209888 + idx * 0xF0 + 8) = v | 0x10000000;
        }
    }
}

#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02227BF4[];

s32 sub_0207d864(s32);
void sub_0207d83c(s32);

void func_ov01_021FEFCC(void)
{
    if (sub_0207d864(8) != 0) {
        return;
    }
    sub_0207d83c(8);
    *(u32 *)(DAT_02227BF4 + 0x1C) = 0xFFFFFFFF;
    *(u32 *)(DAT_02227BF4 + 0x18) = 0;
    *(u32 *)(DAT_02227BF4 + 0x10) = 0;
    *(u32 *)(DAT_02227BF4 + 0xC) = 0;
    *(u16 *)(DAT_02227BF4 + 6) = 0;
    *(u16 *)(DAT_02227BF4 + 4) = 0;
    *(u16 *)(DAT_02227BF4 + 8) = 0;
    *(u16 *)(DAT_02227BF4 + 2) = 0;
    *(u16 *)(DAT_02227BF4 + 0) = 0;
}

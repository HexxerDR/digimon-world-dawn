#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02227BF4[];

void func_ov01_021FF020(void);
void func_ov01_021FF1A0(void);
u8 *sub_02082320(u32, u32);
u32 sub_020824b8(void);

void func_ov01_021FF118(u32 a, u16 b)
{
    u8 *p;
    u32 v;
    if (*(u32 *)(DAT_02227BF4 + 0x18) != 0) {
        return;
    }
    p = sub_02082320((u32)func_ov01_021FF1A0, 0x123);
    v = sub_020824b8();
    *(u32 *)(DAT_02227BF4 + 0x1C) = v;
    *(u8 **)(DAT_02227BF4 + 0x18) = p;
    *(u32 *)(p + 0x1C) = a;
    *(u16 *)(p + 0x20) = b;
    *(u16 *)(p + 0x22) = 0;
    *(u16 *)(p + 0x24) = 0;
    *(u32 *)(p + 0x10) = (u32)func_ov01_021FF020;
}

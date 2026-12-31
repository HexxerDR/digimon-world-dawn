#include "types.h"
#include "ov01_w.h"
extern void func_ov01_021FFF2C(void);

extern u8 DAT_02227C14[];

void func_ov01_021FFF20(void);
void sub_021ffbb4(void);
u8 *sub_02082320(u32, u32);

void func_ov01_021FFC28(void)
{
    u8 *p;
    sub_021ffbb4();
    p = sub_02082320((u32)func_ov01_021FFF2C, 0x123);
    *(u8 **)(DAT_02227C14 + 4) = p;
    *(u32 *)(p + 0x10) = (u32)func_ov01_021FFF20;
}

#include "types.h"
#include "ov01_w.h"
extern void func_ov01_021FBE10(void);

extern u8 DAT_02207540[];

void func_ov01_021FBD8C(void);
void sub_021fa900(void);
void sub_021ffc28(void);
u8 *sub_02082320(u32, u32);

void func_ov01_021FABA0(void)
{
    u8 *p;
    sub_021fa900();
    p = sub_02082320((u32)func_ov01_021FBE10, 0x123);
    *(u8 **)(DAT_02207540 + 8) = p;
    *(u32 *)(p + 0x10) = (u32)func_ov01_021FBD8C;
    sub_021ffc28();
}

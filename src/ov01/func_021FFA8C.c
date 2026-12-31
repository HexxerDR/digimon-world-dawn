#include "types.h"
#include "ov01_w.h"
extern void func_ov001_021ffb80(void);
extern void func_ov01_021FFAF8(void);

extern u8 DAT_02227BF4[];

u8 *sub_02082320(u32, u32);

void func_ov01_021FFA8C(u16 a, u16 b, s32 c)
{
    u8 *p;
    s32 t;
    if (*(u32 *)(DAT_02227BF4 + 0xC) != 0) {
        return;
    }
    p = sub_02082320((u32)func_ov01_021FFAF8, 0x123);
    *(u8 **)(DAT_02227BF4 + 0xC) = p;
    *(s16 *)(p + 0x1C) = c;
    *(u16 *)(p + 0x20) = a;
    *(u16 *)(p + 0x22) = b;
    t = (c < 0) ? -1 : 1;
    *(s16 *)(p + 0x1E) = t;
    *(u32 *)(p + 0x10) = (u32)func_ov001_021ffb80;
}

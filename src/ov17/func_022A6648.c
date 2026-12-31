#include "types.h"
#include "ov17_e.h"

s32 sub_02082320(void *, s32);
s32 sub_020824b8(void);
s32 sub_0202ea98(s32);
s32 sub_020537a0(s32);
extern u8 D_022A6694[];
extern s32 D_022A7E00[];

void func_ov17_022A6648(void)
{
    s32 r = sub_02082320(D_022A6694, 0x108);
    D_022A7E00[3] = sub_020824b8();
    *(u16 *)(r + 0x1c) = 0;
    *(u16 *)(r + 0x1e) = 0;
    sub_0202ea98(0xc34);
    sub_020537a0(3);
}

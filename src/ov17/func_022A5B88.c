#include "types.h"
#include "ov17_e.h"

s32 sub_02082320(void *, s32);
s32 sub_020824b8(void);
extern u8 D_022A5BC4[];
extern s32 D_022A7E00[];

void func_ov17_022A5B88(void)
{
    s32 z = 0;
    s32 r = sub_02082320(D_022A5BC4, 300);
    *(s32 *)(r + 0x1c) = z;
    *(u16 *)(r + 0x20) = z;
    *(s16 *)(r + 0x3e) = z - 1;
    D_022A7E00[1] = sub_020824b8();
}

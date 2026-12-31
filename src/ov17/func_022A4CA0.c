#include "types.h"
#include "ov17_e.h"

s32 sub_02082320(void *, s32);
s32 sub_020824b8(void);
extern u8 D_022A4CE4[];
extern s32 D_022A7E00[];

void func_ov17_022A4CA0(u8 *p)
{
    s32 z = 0;
    s32 r = sub_02082320(D_022A4CE4, 299);
    *(s32 *)(r + 0x1c) = z;
    *(u16 *)(r + 0x20) = z;
    *(u16 *)(r + 0x22) = *(u16 *)(p + 2);
    D_022A7E00[0] = sub_020824b8();
}

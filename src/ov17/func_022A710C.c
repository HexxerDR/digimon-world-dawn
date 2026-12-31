#include "types.h"
#include "ov17_e.h"

s32 sub_02082320(void *, s32);
s32 sub_020824b8(void);
extern u8 D_022A7170[];
extern s32 D_022A7E00[];

void func_ov17_022A710C(s16 a, s16 b, s16 c)
{
    s32 z = 0;
    s32 r;
    if (D_022A7E00[2] != 0) {
        return;
    }
    r = sub_02082320(D_022A7170, 300);
    *(s32 *)(r + 0x1c) = z;
    *(u16 *)(r + 0x20) = z;
    *(s32 *)(r + 0x3c) = z - 1;
    *(s16 *)(r + 0x4c) = a;
    *(s16 *)(r + 0x4e) = b;
    *(s16 *)(r + 0x50) = c;
    D_022A7E00[2] = sub_020824b8();
}

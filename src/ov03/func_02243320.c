#include "types.h"
#include "ov03_h.h"

extern s32 data_02253B40[];
extern u8 data_022432F0[];
void sub_0224cd08(s32, void *, s32, s32);

void func_ov03_02243320(u8 *a, s32 b, s32 c)
{
    data_02253B40[0] = (s32)(a + b * 32);
    data_02253B40[1] = 0x5000000 + c * 32;
    sub_0224cd08(1, data_022432F0, 0, 0x78);
}

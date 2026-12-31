#include "types.h"
#include "arm9_j.h"

extern u8 data_02045A94[];
extern u8 *sub_02082320(void *, s32);
extern void sub_0203e534(void);

void func_arm9_02045A5C(s32 a)
{
    u8 *r;
    r = sub_02082320(data_02045A94, 0x107);
    *(s32 *)(r + 0x1c) = 0;
    *(s32 *)(r + 0x20) = 0;
    sub_0203e534();
    func_arm9_0203EC50(a);
}

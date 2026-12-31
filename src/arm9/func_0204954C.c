#include "types.h"
#include "arm9_ca.h"

extern void func_arm9_020495D8(void);
extern u8 *func_021FA988(void);

void func_arm9_0204954C(s32 a)
{
    u8 *q;
    u8 *o;
    s32 v;

    *(s16 *)(func_arm9_0203E4F4() + 0x38) = -1;
    o = sub_02082320((char *)func_arm9_020495D8, 0x107);
    *(s32 *)(o + 0x1c) = 0;
    *(s32 *)(o + 0x20) = 0;
    q = func_021FA988();
    if (q == 0 || *(s8 *)(q + 3) == -1 || func_arm9_0202EAFC(*(s16 *)(q + 0x2a)) == 0) {
        *(s16 *)(o + 0x68) = -1;
    } else {
        *(s16 *)(o + 0x68) = *(s8 *)(q + 3);
    }
    v = 0xffff8024;
    sub_0203e8ec(v, v >> 15);
    func_arm9_0203EC50((void *)a);
}

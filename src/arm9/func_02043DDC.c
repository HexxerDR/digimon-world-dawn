#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(u8 *p);
u8 *func_arm9_0203E7B4(u8 v);

void func_arm9_02043DDC(u8 *p)
{
    s32 a;
    s32 b;
    u8 *q;
    a = func_arm9_02049800(p);
    b = func_arm9_02049800(p);
    q = func_arm9_0203E7B4(p[4]);
    if (q == 0) {
        return;
    }
    *(s16 *)(q + b * 2 + 0x5c) = *(s16 *)(p + a * 2 + 0x5c);
}

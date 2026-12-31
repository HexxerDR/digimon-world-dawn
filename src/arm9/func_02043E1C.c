#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(u8 *p);
void func_arm9_0203EC50(s32);

void func_arm9_02043E1C(u8 *p)
{
    s32 a;
    s32 b;
    a = func_arm9_02049800(p);
    b = func_arm9_02049800(p);
    if (b == *(s16 *)(p + a * 2 + 0x5c)) {
        return;
    }
    *(s32 *)(p + 0x18) = *(s32 *)(p + 0x18) - 6;
    func_arm9_0203EC50((s32)p);
}

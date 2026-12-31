#include "types.h"
#include "arm9_j.h"

s32 func_arm9_0202EAFC(s32 a);
s32 func_02203EC4(void);
void func_arm9_0203EC50(s32);

void func_arm9_02040D34(s32 p)
{
    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    if (func_02203EC4() != 0) {
        return;
    }
    *(s32 *)(p + 0x18) = *(s32 *)(p + 0x18) - 2;
    func_arm9_0203EC50(p);
}

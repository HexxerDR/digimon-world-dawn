#include "types.h"
#include "arm9_ca.h"

extern s32 sub_02065538(u16);

void func_arm9_02040E84(u8 *p)
{
    u16 v;
    v = func_arm9_02049800((s32)p);
    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    if (sub_02065538(v) != 0) {
        return;
    }
    *(u8 **)(p + 0x18) = *(u8 **)(p + 0x18) - 4;
    func_arm9_0203EC50(p);
}

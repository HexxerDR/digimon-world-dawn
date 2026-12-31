#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_0203E4F4(void);
extern s32 sub_020e0a18(s32);

void func_arm9_020467AC(u8 *a)
{
    u8 *p = func_arm9_0203E4F4();
    if (sub_020e0a18(*(s32 *)(p + 0x24)) != 0 && sub_020e0a18(*(s32 *)(p + 0x28)) != 0) {
        return;
    }
    *(s32 *)(a + 0x18) = *(s32 *)(a + 0x18) - 2;
    func_arm9_0203EC50(a);
}

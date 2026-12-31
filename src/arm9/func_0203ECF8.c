#include "types.h"
#include "arm9_ca.h"

extern s16 sub_020497b0(u8 *, s16);

void func_arm9_0203ECF8(u8 *p)
{
    if (func_arm9_0202EAFC(sub_020497b0(p, *(s16 *)(*(u8 **)(p + 0x18) + 2))) != 0) {
        *(u16 **)(p + 0x18) = *(u16 **)(p + 0x18) + **(u16 **)(p + 0x18);
        func_arm9_0203EC50(p);
        return;
    }
    *(u8 **)(p + 0x18) = *(u8 **)(p + 0x18) + 4;
}

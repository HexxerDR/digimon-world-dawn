#include "types.h"
#include "arm9_ca.h"

void func_arm9_0203EEE4(u8 *o)
{
    u16 v = *(u16 *)(*(u8 **)(o + 0x18) + 2);
    u16 r = func_arm9_0202EAFC(v & 0x7fff);
    if (r == (u16)(v >> 15)) {
        *(u8 **)(o + 0x18) = *(u8 **)(o + 0x18) + 4;
    } else {
        u16 *q = *(u16 **)(o + 0x18);
        *(u16 **)(o + 0x18) = q + *q;
    }
}

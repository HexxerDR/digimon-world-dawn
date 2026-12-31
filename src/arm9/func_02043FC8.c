#include "types.h"
#include "arm9_ca.h"

void func_arm9_02043FC8(u8 *o)
{
    s16 i = 0;
    s16 n = *(s16 *)(*(u8 **)(o + 0x18) + 2);
    if (n > 0) {
        do {
            u16 v = ((u16 *)*(u8 **)(o + 0x18) + i)[2];
            if (func_arm9_0202EAFC(v & 0x7fff) == (v << 1) >> 16) {
                break;
            }
            i++;
        } while (i < n);
    }
    {
        u16 *p = *(u16 **)(o + 0x18);
        *(u16 **)(o + 0x18) = i != n ? p + (n + 2) : p + p[0];
    }
}

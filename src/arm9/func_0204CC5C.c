#include "types.h"
#include "arm9_ca.h"

void func_arm9_0204CC5C(s32 a, u8 *p)
{
    if ((a >= 0x100 && a < 0x900) || (a >= 0xa00 && a < 0x1200)) {
        *(u16 *)(p + 0x6c00) |= 2;
    } else {
        *(u16 *)(p + 0x6c00) |= 1;
    }
}

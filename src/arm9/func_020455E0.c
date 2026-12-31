#include "types.h"
#include "arm9_j.h"

void func_arm9_020455E0(u8 *p)
{
    s32 r;
    u16 *q;
    r = func_arm9_0203E908(0xffff801b);
    if (r == 0) {
        q = *(u16 **)(p + 0x18) + 1;
    } else {
        q = *(u16 **)(p + 0x18);
        q = q + *q;
    }
    *(u16 **)(p + 0x18) = q;
}

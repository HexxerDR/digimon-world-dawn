#include "types.h"
#include "arm9_j.h"

u8 *sub_0205911c(u32);

void func_arm9_0205929C(u8 *p0)
{
    u8 *r = sub_0205911c(*(u32 *)(p0 + 0xC));
    r[0x1D] = p0[0x29];
}

#include "types.h"
#include "arm9_j.h"

void func_arm9_02030B7C(u32 p0, u16 p1)
{
    if (p0 == 0) {
        return;
    }
    *(u16 *)(p0 + 0x120) = *(u16 *)(p0 + 0x120) | p1;
}

#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_0203E7B4(void);

void func_arm9_0203EBF8(s32 p0, s32 p1, u16 p2)
{
    u8 *base = func_arm9_0203E7B4();
    *(u16 *)(base + p1 * 2 + 0x5C) = p2;
}

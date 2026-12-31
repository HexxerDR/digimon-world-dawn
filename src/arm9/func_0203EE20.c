#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(void);
u16 Rand(u16);

void func_arm9_0203EE20(u8 *p0)
{
    u16 r = func_arm9_02049800();
    r = Rand(r);
    *(u16 *)(p0 + 0x1C) = r;
}

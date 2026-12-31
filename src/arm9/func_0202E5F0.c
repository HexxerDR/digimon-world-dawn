#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02032AE4(void);

void func_arm9_0202E5F0(s32 p0, u32 p1)
{
    u8 *p = func_arm9_02032AE4();
    *(u32 *)(p + 0x11C) = *(u32 *)(p + 0x11C) & ~p1;
}

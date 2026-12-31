#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02032AE4(void);

void func_arm9_0202E5D4(s32 p0, u32 p1)
{
    u8 *r = (u8 *)func_arm9_02032AE4();
    *(u32 *)(r + 0x11c) = *(u32 *)(r + 0x11c) | p1;
}

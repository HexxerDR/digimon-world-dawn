#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(void);

void func_arm9_0203F014(u8 *p0)
{
    s32 i = func_arm9_02049800();
    u8 *p = p0 + i * 2;
    *(s16 *)(p + 0x5C) = -*(s16 *)(p + 0x5C);
}

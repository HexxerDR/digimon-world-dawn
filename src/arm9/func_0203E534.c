#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_0203E4F4(void);

void func_arm9_0203E534(void)
{
    u8 *p = func_arm9_0203E4F4();
    *(s32 *)(p + 0x1c) = 500;
}

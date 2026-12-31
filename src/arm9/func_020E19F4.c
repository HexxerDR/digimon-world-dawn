#include "types.h"
#include "arm9_ha.h"

void func_arm9_020E19F4(u8 *p)
{
    *(s32 *)(p + 0x1c) = 100;
    *(s32 *)(p + 0x20) = 300;
}

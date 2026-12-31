#include "types.h"
#include "arm9_ha.h"

u8 *func_arm9_020D49C8(void);

s32 func_arm9_020D4AC0(void)
{
    u8 *p;
    p = func_arm9_020D49C8();
    return *(s32 *)(p + 0x20);
}

#include "types.h"
#include "arm9_ha.h"

u32 func_arm9_02082478_u32(void);

s32 func_arm9_020E0A18(void)
{
    u8 *p = (u8 *)func_arm9_02082478_u32();
    return p == 0 || *(s16 *)(p + 0x1c) == 0x2710;
}

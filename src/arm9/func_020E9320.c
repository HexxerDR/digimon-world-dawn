#include "types.h"
#include "arm9_ha.h"

s32 sub_020e8f24(void);

u32 func_arm9_020E9320(void)
{
    u8 *p = (u8 *)sub_020e8f24();
    return *(u32 *)(p + 0x3c);
}

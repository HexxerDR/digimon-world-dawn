#include "types.h"
#include "arm9_ha.h"

u8 *func_arm9_0203E4F4(void);

s32 func_arm9_020CE924(void)
{
    u8 *p;
    p = func_arm9_0203E4F4();
    return *(s16 *)(p + 0x5a);
}

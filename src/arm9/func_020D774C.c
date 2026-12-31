#include "types.h"
#include "arm9_ha.h"

u8 *sub_020d7690(void);

s32 func_arm9_020D774C(void)
{
    u8 *p = sub_020d7690();
    if (p == NULL) {
        return 0;
    }
    return *(s32 *)(p + 0x34);
}

#include "types.h"
#include "arm9_ha.h"

s32 func_arm9_020E9400(void)
{
    u8 *p = (u8 *)sub_020e8f24();
    if (*(s32 *)(p + 0x58) == 0) {
        return 0;
    }
    return *(s32 *)(*(s32 *)(p + 0x54) + *(s16 *)(p + 0x60) * 8);
}

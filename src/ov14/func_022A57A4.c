#include "types.h"
#include "ov14_z.h"

s32 func_ov14_022A57A4(void)
{
    u8 *p = (u8 *)func_ov14_022A5570();
    if (*(s32 *)(p + 0x44) != 0) {
        return *(s32 *)(*(u8 **)(p + 0x40) + *(s16 *)(p + 0x4c) * 0x10 + 4);
    }
    return -1;
}

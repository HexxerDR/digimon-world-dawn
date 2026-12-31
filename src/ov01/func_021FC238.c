#include "types.h"
#include "ov01_w.h"

extern u8 DAT_0220A790[];

u8 func_ov01_021FC238(s32 idx)
{
    if (idx == 0x10) {
        return 1;
    }
    return (*(u32 *)(DAT_0220A790 + idx * 0xF0) & 1) == 0;
}

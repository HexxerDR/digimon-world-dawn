#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02209890[];

u8 func_ov01_021FC204(s32 idx)
{
    if (idx == 0x10) {
        return 1;
    }
    return (*(u32 *)(DAT_02209890 + idx * 0xF0) & 1) == 0;
}

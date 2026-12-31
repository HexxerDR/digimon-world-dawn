#include "types.h"
#include "ov03_h.h"
extern u8 data_ov003_02253b88[];

void func_ov03_02248DB8(s32 v)
{
    u8 *p = *(u8 **)data_ov003_02253b88;
    if ((u32)(*(s32 *)(p + 0x40) - 9) > 1) {
        *(s32 *)(p + 0x54) = v;
    }
}

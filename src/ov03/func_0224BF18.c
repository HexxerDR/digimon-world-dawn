#include "types.h"
#include "ov03_h.h"
extern u8 data_ov003_02253bb4[];

s32 func_ov03_0224BF18(u32 mask)
{
    u8 *p = *(u8 **)data_ov003_02253bb4;
    u32 v = *(u16 *)(p + 0x32);
    return mask == (mask & v);
}

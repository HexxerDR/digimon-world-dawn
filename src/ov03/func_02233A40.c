#include "types.h"
#include "ov03_h.h"

extern u32 data_02253A58;

s32 func_ov03_02233A40(u32 mask)
{
    return ((data_02253A58 >> 4) & mask) != 0;
}

#include "types.h"
#include "ov03_h.h"

extern s32 data_02253A58;

u32 func_ov03_02233A60(void)
{
    return (u32)(data_02253A58 << 28) >> 28;
}

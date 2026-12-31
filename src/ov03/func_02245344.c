#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B5C;

s32 func_ov03_02245344(void)
{
    return *(s32 *)(data_02253B5C + 0x14) != 0;
}

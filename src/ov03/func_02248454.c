#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B88;

s32 func_ov03_02248454(void)
{
    return *(s32 *)(data_02253B88 + 0x40);
}

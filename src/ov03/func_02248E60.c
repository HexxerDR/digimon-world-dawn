#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B88;

void func_ov03_02248E60(u8 *p)
{
    data_02253B88 = p;
    *(s32 *)(p + 0x40) = 0;
    *(s32 *)(data_02253B88 + 0x13a8) = 0;
    *(s32 *)(data_02253B88 + 0x13ac) = 0;
    *(s32 *)(data_02253B88 + 0x13b0) = 0;
}

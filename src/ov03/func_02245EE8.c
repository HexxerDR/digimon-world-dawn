#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B60;

void func_ov03_02245EE8(s32 v)
{
    u8 *p = data_02253B60 + 0x1000;
    *(s32 *)(p + 0x370) = v;
}

#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253C0C;

void func_ov03_0224CBE4(s32 idx, u8 val)
{
    u8 *base = data_02253C0C;
    u8 *p = base + idx * 0x40;
    p[0x38] = val;
}

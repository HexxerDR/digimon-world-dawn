#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253A74;

void func_ov03_02234488(s32 v)
{
    *(s32 *)(data_02253A74 + 0x1E298) = v;
}

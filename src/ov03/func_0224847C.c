#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B88;

void func_ov03_0224847C(s32 v)
{
    *(s32 *)(data_02253B88 + 8) = v;
}

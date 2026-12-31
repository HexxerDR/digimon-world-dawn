#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B50;

u8 func_ov03_02244850(s32 i)
{
    u8 *p = data_02253B50 + (i << 8);
    return p[0xE7];
}

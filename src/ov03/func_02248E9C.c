#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B8C;

u16 func_ov03_02248E9C(void)
{
    u8 *p = data_02253B8C + 0x100;
    return *(u16 *)(p + 0x44);
}

#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B88;

u16 func_ov03_02248468(void)
{
    return *(u16 *)(data_02253B88 + 0x52);
}

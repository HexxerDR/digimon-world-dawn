#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B60;
extern u8 data_02245E3C[];
s32 sub_02011710(void *, void *);

s32 func_ov03_02245FF8(void)
{
    return sub_02011710(data_02245E3C, data_02253B60 + 0x1374) == 2;
}

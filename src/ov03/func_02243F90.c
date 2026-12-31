#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B4C;
extern u8 data_02243DFC[];
s32 sub_02011710(void *, void *);

s32 func_ov03_02243F90(void)
{
    return sub_02011710(data_02243DFC, data_02253B4C + 0x1648) == 2;
}

#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_022344BC[];

void func_ov03_02234910(void)
{
    sub_0224adec(2, 1, 2, 0x14);
    sub_0224adec(2, 0, 2, 0x14);
    sub_02233b00(&data_022344BC[0x3c8]);
}

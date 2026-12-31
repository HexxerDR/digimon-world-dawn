#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_022344BC[];

void func_ov03_02234840(void)
{
    sub_0224adec(3, 1, 0x3f, 0x14);
    sub_0224adec(3, 0, 0x3f, 0x14);
    sub_02233b00(&data_022344BC[0x300]);
}

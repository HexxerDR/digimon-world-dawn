#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_02237030[];

void func_ov03_02237298(void)
{
    sub_0224adec(3, 1, 1, 8);
    sub_0224adec(3, 0, 0x15, 8);
    sub_02233b00(&data_02237030[0x1f4]);
}

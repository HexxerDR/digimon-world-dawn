#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_02241CDC[];
extern void sub_0224b9dc(s32, s32);
extern void sub_02233aec(s32, s32);

void func_ov03_02242280(void)
{
    if (sub_0224aecc(0)) {
        return;
    }
    sub_0224b9dc(0, 0x14);
    sub_02233aec(0, 1);
    sub_02233b00(&data_02241CDC[0x230]);
}

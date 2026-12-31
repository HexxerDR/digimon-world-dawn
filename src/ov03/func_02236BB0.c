#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_02236A38[];
extern void sub_0222f86c(void);

void func_ov03_02236BB0(void)
{
    if (sub_0224aecc(1)) {
        return;
    }
    sub_0222f86c();
    sub_0224adec(3, 0, 0x15, 8);
    sub_02233b00(&data_02236A38[0x118]);
}

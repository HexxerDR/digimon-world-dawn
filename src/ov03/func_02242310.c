#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_02242280[];
extern void sub_0224230c(void);
extern void sub_02242308(void);

void func_ov03_02242310(void)
{
    sub_0224230c();
    sub_02242308();
    if (sub_022469e0()) {
        return;
    }
    sub_02244d90(6);
    sub_022469f4();
    sub_02244d90(6);
    sub_02233b00(&data_02242280[0x48]);
}

#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_02253AFC;
extern u8 data_0223F558[];
extern void sub_0223f600(void);

void func_ov03_0223F69C(void)
{
    data_02253AFC = 0;
    sub_0223f600();
    sub_0222fff0();
    sub_0222fbb4(0x2a);
    sub_0222f1d8(2);
    sub_02233b00(&data_0223F558[0x6c]);
}

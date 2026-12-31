#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_02253B00;
extern u8 data_0223F850[];
extern void sub_0223f88c(void);

void func_ov03_0223F928(void)
{
    data_02253B00 = 0;
    sub_0223f88c();
    sub_0222fff0();
    sub_0222fbb4(0x26);
    sub_02244d90(0x10);
    sub_02233b00(data_0223F850);
}

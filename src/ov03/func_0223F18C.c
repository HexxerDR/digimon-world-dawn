#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_02253AF8;
extern u8 data_0223F048[];
extern void sub_0223f0f0(void);

void func_ov03_0223F18C(void)
{
    data_02253AF8 = 0;
    sub_0223f0f0();
    sub_0222fff0();
    sub_0222fbb4(0x25);
    sub_0222f1d8(1);
    sub_02233b00(&data_0223F048[0x6c]);
}

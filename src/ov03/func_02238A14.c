#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_02253AC8;
extern u8 data_02238924[];
extern void sub_02238990(void);

void func_ov03_02238A14(void)
{
    data_02253AC8 = 0;
    sub_02238990();
    sub_0222fff0();
    sub_0222fbb4(0x23);
    sub_02244d90(0x10);
    sub_02233b00(&data_02238924[0x30]);
}

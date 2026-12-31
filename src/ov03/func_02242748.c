#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_02253B30;
extern u8 data_02242640[];
extern void sub_022426ac(void);

void func_ov03_02242748(void)
{
    data_02253B30 = 0;
    sub_022426ac();
    sub_02230010(8);
    sub_0222fbb4(0x29);
    sub_02244d90(0x10);
    sub_02233b00(&data_02242640[0x30]);
}

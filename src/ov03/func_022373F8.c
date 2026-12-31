#include "types.h"
#include "ov03_h.h"

extern u8 data_02253AA4;
extern u8 data_02237338[];
void sub_02237374(void);
void sub_0222fbb4(s32);
void sub_02233b00(void *);

void func_ov03_022373F8(void)
{
    data_02253AA4 = 0;
    sub_02237374();
    sub_0222fbb4(0x21);
    sub_02233b00(data_02237338);
}

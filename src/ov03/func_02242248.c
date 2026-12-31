#include "types.h"
#include "ov03_h.h"

extern u8 data_02253B2C;
extern u8 data_02242188[];
void sub_022421c4(void);
void sub_0222fbb4(s32);
void sub_02233b00(void *);

void func_ov03_02242248(void)
{
    data_02253B2C = 0;
    sub_022421c4();
    sub_0222fbb4(0x2d);
    sub_02233b00(data_02242188);
}

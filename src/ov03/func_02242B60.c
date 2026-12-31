#include "types.h"
#include "ov03_hb.h"

extern u8 data_02253B34;
extern u8 data_02242A40[];
extern void sub_02242a9c(void);
extern void sub_02230010(s32);
extern void sub_0222f9dc(s32, s32, s32);
extern void sub_0222fc68(s32);
extern void sub_0222fbb4(s32);
extern void sub_02233b00(void *);

void func_ov03_02242B60(void)
{
    data_02253B34 = 0;
    sub_02242a9c();
    sub_02230010(8);
    sub_0222f9dc(0x38, -1, 0);
    sub_0222fc68(1);
    sub_0222fbb4(0x27);
    sub_02233b00(data_02242A40);
}

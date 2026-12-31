#include "types.h"
#include "ov03_hb.h"

extern u8 data_02253B20;
extern u8 data_022415E8[];
extern s32 sub_0222f858(void);
extern void sub_02244d90(s32);
extern void sub_022412c0(void);
extern void sub_02233b00(void *);

void func_ov03_02241610(void)
{
    switch (sub_0222f858()) {
    case 0:
        sub_02244d90(7);
        break;
    case 1:
        sub_02244d90(6);
        sub_022412c0();
        data_02253B20 = 1;
        break;
    default:
        return;
    }
    sub_02233b00(data_022415E8);
}

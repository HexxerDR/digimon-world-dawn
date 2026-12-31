#include "types.h"
#include "ov03_hb.h"

extern u8 data_02253AA0;
extern u8 data_02236F48[];
extern s32 sub_0222f858(void);
extern void sub_02244d90(s32);
extern void sub_02233b00(void *);

void func_ov03_02236F70(void)
{
    switch (sub_0222f858()) {
    case 0:
        sub_02244d90(7);
        break;
    case 1:
        sub_02244d90(6);
        data_02253AA0 = 1;
        break;
    default:
        return;
    }
    sub_02233b00(data_02236F48);
}

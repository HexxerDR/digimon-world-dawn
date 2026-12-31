#include "types.h"
#include "ov03_hb.h"

extern s32 sub_0222f858(void);
extern void sub_02244d90(s32);
extern void sub_02233b00(void *);
extern u8 data_02253AAC;
extern u8 data_02237568[];

void func_ov03_02237590(void)
{
    switch (sub_0222f858()) {
    case 1:
        data_02253AAC = 1;
        sub_02244d90(6);
        break;
    case 0:
        data_02253AAC = 0;
        sub_02244d90(7);
        break;
    default:
        return;
    }
    sub_02233b00(data_02237568);
}

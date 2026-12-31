#include "types.h"
#include "ov03_hb.h"

extern u8 data_02234840[];
extern u8 data_02234D30[];
extern s32 sub_0222f858(void);
extern void sub_02244d90(s32);
extern void sub_02233b00(void *);
extern void sub_02234b40(void);

void func_ov03_02234D58(void)
{
    switch (sub_0222f858()) {
    case 0:
        sub_02244d90(7);
        sub_02233b00(data_02234840);
        break;
    case 1:
        sub_02244d90(6);
        sub_02234b40();
        sub_02233b00(data_02234D30);
        break;
    }
}

#include "types.h"

extern s32 sub_0222f858(void);
extern void sub_02244d90(s32);
extern void sub_02233b00(void *);
extern void sub_02246a40(s32, s32, s32, s32, s32);
extern void sub_0222f7c8(void);
extern u8 data_0223534C[];
extern u8 data_022351A8[];

void func_ov03_02235374(void)
{
    s32 r;

    r = sub_0222f858();
    switch (r)
    {
    case 0:
        sub_02244d90(7);
        sub_02233b00(data_0223534C);
        return;
    case 1:
        sub_02244d90(6);
        sub_02246a40(0x18, 0, 1, -1, 0);
        sub_0222f7c8();
        sub_02233b00(data_022351A8);
        return;
    default:
        return;
    }
}

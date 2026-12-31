#include "types.h"
#include "ov03_hb.h"

extern void sub_022386b8(void);
extern void sub_0222fff0(void);
extern void sub_0222f9dc(s32, s32, s32);
extern void sub_0222fc68(s32);
extern void sub_0222fbb4(s32);
extern void sub_0222f1d8(s32);
extern void sub_0223391c(void);
extern void sub_02244d90(s32);
extern void sub_02233b00(void *);
extern u16 data_02253AC0;
extern u8 data_0223865C[];

void func_ov03_0223877C(void)
{
    data_02253AC0 = 0;
    sub_022386b8();
    sub_0222fff0();
    sub_0222f9dc(0x36, -1, 0);
    sub_0222fc68(2);
    sub_0222fbb4(0x22);
    sub_0222f1d8(0);
    sub_0223391c();
    sub_02244d90(0xb);
    sub_02233b00(data_0223865C);
}

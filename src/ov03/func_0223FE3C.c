#include "types.h"
#include "ov03_hb.h"

extern void sub_0223fd78(void);
extern void sub_0222fff0(void);
extern void sub_0222f9dc(s32, s32, s32);
extern void sub_0222fc68(s32);
extern void sub_0222fbb4(s32);
extern void sub_0222f1d8(s32);
extern void sub_02244d90(s32);
extern void sub_02233b00(void *);
extern u8 data_02253B04;
extern u8 data_0223FD1C[];

void func_ov03_0223FE3C(void)
{
    data_02253B04 = 0;
    sub_0223fd78();
    sub_0222fff0();
    sub_0222f9dc(0x37, -1, 0);
    sub_0222fc68(2);
    sub_0222fbb4(0x24);
    sub_0222f1d8(0);
    sub_02244d90(0xb);
    sub_02233b00(data_0223FD1C);
}

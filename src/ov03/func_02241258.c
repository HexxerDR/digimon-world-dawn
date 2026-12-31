#include "types.h"
#include "ov03_hb.h"

extern u8 *sub_0224bb24(s32, s32);
extern void sub_02241140(void);
extern void sub_02230010(s32);
extern void sub_0222f9dc(s32, s32, s32);
extern void sub_0222fc68(s32);
extern void sub_02241024(void);
extern void sub_022409a0(void);
extern void sub_02233b00(void *);
extern u8 *data_02253B14;
extern u8 data_02240FC8[];

void func_ov03_02241258(void)
{
    u8 *p = sub_0224bb24(0x20, 4);
    data_02253B14 = p;
    p[0x1d] = 0;
    sub_02241140();
    sub_02230010(1);
    sub_0222f9dc(0x2f, -1, 0);
    sub_0222fc68(0);
    sub_02241024();
    sub_022409a0();
    sub_02233b00(data_02240FC8);
}

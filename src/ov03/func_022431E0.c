#include "types.h"
extern void cbUsb(void);
extern void func_ov03_022430E0(void);

extern u8 data_02253B38;
extern void sub_0224311c(void);
extern void sub_02230010(s32);
extern void sub_0222fc68(s32);
extern void sub_02006d84(void *);
extern void sub_02007444(s32, void *, s32);
extern void sub_0200745c(void *, void *, s32);
extern void sub_0222faec(void *, s32);
extern void sub_0222f1d8(s32);
extern void sub_02246038(void *);
extern void sub_02244d90(s32);
extern void sub_02233b00(void *);

void func_ov03_022431E0(void)
{
    u8 buf[0x6c];
    u16 v;

    data_02253B38 = 0;
    sub_0224311c();
    sub_02230010(8);
    sub_0222fc68(2);
    sub_02006d84(buf + 0x16);
    sub_02007444(0, buf, 0x16);
    v = *(u16 *)(buf + 0x2e);
    sub_0200745c(buf + 0x1a, buf, v << 1);
    sub_0222faec(buf, 0x28);
    sub_0222f1d8(0);
    sub_02246038((void *)cbUsb);
    sub_02244d90(0xb);
    sub_02233b00((void *)func_ov03_022430E0);
}

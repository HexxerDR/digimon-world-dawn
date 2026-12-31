#include "types.h"
extern void enableTouchScroll(void);
extern void func_ov03_02237B10(void);

extern u8 *sub_02234460(void);
extern s32 sub_0224b334(s32, s32);
extern void sub_02237b4c(void);
extern void sub_02007444(s32, void *, s32);
extern void sub_0200745c(void *, void *, s32);
extern void sub_0224b034(s32, s32, s32, s32, s32, s32, s32, s32);
extern void sub_0224af54(s32);
extern void sub_02234488(void *);
extern void sub_02233b00(void *);
extern u16 data_0224FCD4[];
extern u8 data_02253AB4;
extern u8 data_02253AB0;

void func_ov03_02237BE8(void)
{
    u8 *r5;
    s32 r4;
    u8 buf[0x1c];
    s32 a;

    r5 = sub_02234460();
    r4 = sub_0224b334(0, 0);
    data_02253AB4 = 0;
    data_02253AB0 = 0;
    sub_02237b4c();
    sub_02007444(0, buf, 0x16);
    sub_0200745c(r5 + 2, buf, (s32)r5[1] << 1);
    a = (s32)data_0224FCD4[3] - (s32)data_0224FCD4[1];
    sub_0224b034(r4, data_0224FCD4[0], data_0224FCD4[1], (s32)data_0224FCD4[2] - (s32)data_0224FCD4[0], a, 2, 0x480, (s32)buf);
    sub_0224af54(r4);
    sub_02234488((void *)enableTouchScroll);
    sub_02233b00((void *)func_ov03_02237B10);
}

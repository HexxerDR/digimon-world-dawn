#include "types.h"

extern u8 *sub_02244440(void);
extern s32 sub_02093df0(void);
extern void *sub_020a8dcc(void);
extern void sub_020075bc(void *, void *, s32);
extern void sub_0222f198(void);
extern void sub_0224b1a0(s32);
extern void sub_0224b9dc(s32, s32);
extern void sub_02233aec(s32, s32);
extern void sub_02233b00(void *);
extern u8 data_02253B28[];
extern u8 data_0223C314[];
extern u8 data_02242248[];

void func_ov03_02241BD4(void)
{
    u8 *p;

    p = sub_02244440();
    if (sub_02093df0() == 0) {
        return;
    }
    sub_020075bc(sub_020a8dcc(), p + 0xf0, 0xe);
    sub_020075bc(sub_020a8dcc(), p + 0x1f0, 0xe);
    sub_0222f198();
    sub_0224b1a0(0);
    sub_0224b9dc(0, 0x15);
    if (data_02253B28[0] == 0) {
        sub_02233aec(0, 1);
        sub_02233b00(data_0223C314);
    } else {
        sub_02233aec(0, 1);
        sub_02233b00(data_02242248);
    }
}

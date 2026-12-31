#include "types.h"

extern s32 sub_0224aecc(s32);
extern s32 sub_0222f7f8(void);
extern s32 sub_02243ee0(void);
extern void sub_0222f198(void);
extern void sub_0224b1a0(s32);
extern void sub_0222f998(void);
extern void sub_0224b9dc(s32, s32);
extern void sub_022440b4(void);
extern u8 *sub_02244ca8(void);
extern void sub_02244768(s32);
extern void sub_02233aec(s32, s32);
extern void sub_02233b00(void *);
extern void sub_02233ab0(s32, s32);
extern u8 data_02253B08;
extern u8 data_02241A08[];
extern u8 data_0223A11C[];

void func_ov03_0223FF24(void)
{

    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (sub_0224aecc(0) != 0) {
        return;
    }
    if (sub_0222f7f8() == 0) {
        return;
    }
    do {
    } while (sub_02243ee0() == 0);
    sub_0222f198();
    sub_0224b1a0(0);
    sub_0222f998();
    sub_0224b9dc(1, 1);
    sub_0224b9dc(0, 0x15);
    if (data_02253B08 != 1) {
        sub_022440b4();
        sub_02244768(sub_02244ca8()[0xf4]);
        sub_02233aec(2, 1);
        sub_02233b00(data_02241A08);
    } else {
        sub_02233aec(0, 1);
        sub_02233ab0(0, 0);
        sub_02233b00(data_0223A11C);
    }
}

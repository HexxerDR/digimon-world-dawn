#include "types.h"

extern u8 data_02253B08;
extern u16 data_02253B0C;
extern u8 data_022402C4[];
extern void sub_02240320(void);
extern void sub_0222f9dc(s32, s32, s32);
extern void sub_0222fff0(void);
extern void sub_0222fc68(s32);
extern void sub_0222fbb4(s32);
extern void sub_0222f1d8(s32);
extern void sub_022440f0(void);
extern void sub_02243fd0(void);
extern void sub_02244d90(s32);
extern void sub_02233b00(void *);

void func_ov03_022403E4(void)
{
    data_02253B0C = 0;
    data_02253B08 = 0;
    sub_02240320();
    sub_0222f9dc(0x33, -1, 0);
    sub_0222fff0();
    sub_0222fc68(2);
    sub_0222fbb4(0x33);
    sub_0222f1d8(0);
    sub_022440f0();
    sub_02243fd0();
    sub_02244d90(0xa);
    sub_02233b00(data_022402C4);
}

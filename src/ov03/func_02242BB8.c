#include "types.h"
#include "ov03_hb.h"

extern s32 sub_022469c4(void);
extern void sub_02233b00(void *);
extern void sub_02244d90(s32);
extern void sub_0222f7e0(void);
extern void sub_02245ee8(void *);
extern u8 data_02253B38;
extern u8 data_02242F88[];
extern u8 data_02242CFC[];
extern u8 data_02243058[];

void func_ov03_02242BB8(void)
{
    if (sub_022469c4() != 0) {
        return;
    }
    if (data_02253B38 == 1) {
        sub_02233b00(data_02242F88);
        return;
    }
    sub_02244d90(0xb);
    sub_0222f7e0();
    data_02253B38 = 0;
    sub_02245ee8(data_02242CFC);
    sub_02233b00(data_02243058);
}

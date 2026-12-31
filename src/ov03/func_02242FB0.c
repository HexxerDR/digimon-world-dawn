#include "types.h"
#include "ov03_hb.h"

extern u8 data_02253B38;
extern u8 data_02242F88[];
extern s32 sub_0222f858(void);
extern void sub_02244d2c(void);
extern void sub_02244d90(s32);
extern void sub_02233b00(void *);

void func_ov03_02242FB0(void)
{
    if (data_02253B38 != 0) {
        return;
    }
    if (sub_0222f858() != 0) {
        return;
    }
    data_02253B38 = 2;
    sub_02244d2c();
    sub_02244d90(7);
    sub_02233b00(data_02242F88);
}

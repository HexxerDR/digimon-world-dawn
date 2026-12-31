#include "types.h"
#include "ov03_hb.h"

extern u8 data_02253AB8;
extern u8 data_02237EC8[];
extern void sub_02244d2c(void);
extern void sub_02244d90(s32);
extern void sub_02234488(s32);
extern void sub_02233b00(void *);

void func_ov03_02237CB8(s32 a)
{
    sub_02244d2c();
    if (a == 0) {
        data_02253AB8 = 1;
        sub_02244d90(0x10);
    } else {
        data_02253AB8 = 2;
        sub_02244d90(0x12);
    }
    sub_02234488(0);
    sub_02233b00(data_02237EC8);
}

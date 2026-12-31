#include "types.h"
#include "ov03_hb.h"

extern u8 data_02253ACC;
extern u16 data_0224FD44[];
extern u16 data_0224FD46[];
extern u16 data_0224FD48[];
extern void sub_0222fe8c(s32, s32, s32, s32);

void func_ov03_02238D8C(void)
{
    u32 i = data_02253ACC;
    s32 m = (i < 4) ? 2 : 3;
    sub_0222fe8c(m, data_0224FD44[i * 4], data_0224FD48[i * 4], data_0224FD46[i * 4]);
}

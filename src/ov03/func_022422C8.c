#include "types.h"
#include "ov03_h.h"

extern u8 data_02242280[];
s32 sub_022469c4(void);
void sub_0224adec(s32, s32, s32, s32);
void sub_02233b00(void *);

void func_ov03_022422C8(void)
{
    if (sub_022469c4() != 0) {
        return;
    }
    sub_0224adec(3, 0, 0x14, 8);
    sub_02233b00(data_02242280);
}

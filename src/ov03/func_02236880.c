#include "types.h"
#include "ov03_h.h"

extern u8 data_022367A8[];
void sub_022367e4(void);
void sub_0222fbb4(s32);
void sub_0222f1d8(s32);
void sub_02230224(s32);
void sub_02244d90(s32);
void sub_02233b00(void *);

void func_ov03_02236880(void)
{
    sub_022367e4();
    sub_0222fbb4(0x1e);
    sub_0222f1d8(0);
    sub_02230224(1);
    sub_02244d90(0xb);
    sub_02233b00(data_022367A8);
}

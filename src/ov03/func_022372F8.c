#include "types.h"
#include "ov03_h.h"

extern u8 data_022372E0[];
s32 sub_0224aecc(s32);
s32 sub_022344a0(void);
void sub_02233b00(void *);

void func_ov03_022372F8(void)
{
    if (sub_0224aecc(0) != 0) {
        return;
    }
    if (sub_022344a0() == 0) {
        return;
    }
    sub_02233b00(data_022372E0);
}

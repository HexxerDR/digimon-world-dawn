#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_02237A98[];
extern void sub_02246a40(s32, s32, s32, s32, s32);

void func_ov03_02237AC8(void)
{
    if (sub_0224aecc(0)) {
        return;
    }
    sub_02246a40(0x1d, 4, 0, -1, 0);
    sub_02233b00(data_02237A98);
}

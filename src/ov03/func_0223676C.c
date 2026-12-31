#include "types.h"
#include "ov03_h.h"

extern u8 data_022365E0[];
extern u8 data_02236754[];
s32 sub_0224aecc(s32);
void sub_02234488(void *);
void sub_02233b00(void *);

void func_ov03_0223676C(void)
{
    if (sub_0224aecc(0) != 0) {
        return;
    }
    sub_02234488(data_022365E0);
    sub_02233b00(data_02236754);
}

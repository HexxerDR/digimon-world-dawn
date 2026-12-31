#include "types.h"
#include "ov03_h.h"

extern u8 data_02237030[];
s32 sub_0224aecc(s32);
void sub_0222fc30(s32);
void sub_02233b00(void *);

void func_ov03_02237064(void)
{
    if (sub_0224aecc(0) != 0) {
        return;
    }
    sub_0222fc30(3);
    sub_02233b00(data_02237030);
}

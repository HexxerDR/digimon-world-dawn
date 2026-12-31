#include "types.h"
#include "ov03_h.h"

extern s32 data_02253BA4;
void sub_0224b1cc(s32);

void func_ov03_0224B1A0(s32 idx)
{
    sub_0224b1cc(data_02253BA4 + 0x718 + idx * 0x38);
}

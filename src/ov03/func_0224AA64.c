#include "types.h"
#include "ov03_h.h"

extern s32 data_02253B98[];
void sub_02249ee0(s32);

void func_ov03_0224AA64(s32 idx)
{
    sub_02249ee0(data_02253B98[idx]);
    data_02253B98[idx] = 0;
}

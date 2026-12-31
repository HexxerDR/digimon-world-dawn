#include "types.h"
#include "ov03_h.h"

extern s32 data_02253B98[];
s32 sub_02249f1c(s32, void *, s32);

void func_ov03_0224AA8C(s32 idx, s32 src)
{
    u8 buf[8];
    data_02253B98[idx] = sub_02249f1c(src, buf, 4);
}

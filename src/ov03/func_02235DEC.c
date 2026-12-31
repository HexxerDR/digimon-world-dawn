#include "types.h"
#include "ov03_h.h"

extern u8 data_02253A8C;
extern s32 data_02253A94;
extern u8 data_0224FC6C[];
void sub_02243320(s32, s32, s32);

void func_ov03_02235DEC(void)
{
    s32 v = data_0224FC6C[data_02253A8C];
    sub_02243320(data_02253A94, v, v);
}

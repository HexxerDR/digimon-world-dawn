#include "types.h"
#include "ov03_hb.h"

extern u8 data_02253A80;
extern s32 data_02253A84;
extern void sub_02243320(s32, s32, s32);

void func_ov03_02234B40(void)
{
    u8 t[2] = {1, 2};
    sub_02243320(data_02253A84, t[data_02253A80], t[data_02253A80]);
}

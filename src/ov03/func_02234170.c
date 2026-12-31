#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern s32 data_02253A70;
extern s32 sub_0224ab98(s32, s32, s32);

void func_ov03_02234170(void)
{
    s32 t = (s32)sub_0224bb48(0x64, 4);
    data_02253A70 = t;
    ((s32 *)data_02253A70)[0x18] = sub_0224ab98(8, t, 0xc);
}

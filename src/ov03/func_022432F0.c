#include "types.h"
#include "ov03_h.h"

extern s32 data_02253B40[];
void sub_0200745c(s32, s32, s32);
void sub_0224cc54(s32, s32);

void func_ov03_022432F0(s32 a)
{
    sub_0200745c(data_02253B40[0], data_02253B40[1], 0x20);
    sub_0224cc54(1, a);
}

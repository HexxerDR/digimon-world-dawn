#include "types.h"
#include "ov03_h.h"

extern s32 data_02253BA8;
void sub_02007528_a(s32, s32, s32);
s32 sub_020c6db8(s32, s32, s32);
void sub_02006fdc(void);

void func_ov03_0224BBC0(s32 a)
{
    s32 r;
    sub_02007528_a(a, 0, 0x40000);
    r = sub_020c6db8(a, 0x40000, 0);
    data_02253BA8 = r;
    if (r == 0) {
        sub_02006fdc();
    }
}

#include "types.h"
#include "ov03_hb.h"

extern s32 sub_020039bc(s32);
extern s32 sub_020c6d68(s32, s32, s32);
extern void sub_02006fdc(void);
extern void sub_02003a04(s32);
extern s32 data_02253BA8;

s32 func_ov03_0224BB48(s32 a, s32 b)
{
    s32 s = sub_020039bc(1);
    b = sub_020c6d68(data_02253BA8, a, b);
    if (b == 0) sub_02006fdc();
    sub_02003a04(s);
    return b;
}

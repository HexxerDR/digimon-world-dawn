#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern s32 data_02253BA8;
extern void sub_020c6d28(s32, s32);

void func_ov03_0224BA8C(s32 a)
{
    s32 s = sub_020039bc(1);
    if (a == 0) {
        return;
    }
    sub_020c6d28(data_02253BA8, a);
    sub_02003a04(s);
}

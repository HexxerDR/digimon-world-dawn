#include "types.h"
#include "ov03_hb.h"

extern s32 data_02253BA8;
extern s32 sub_020039bc(s32);
extern void sub_020c6d28(s32, s32);
extern void sub_02003a04(s32);

void func_ov03_0224BAD4(s32 *p)
{
    s32 r = sub_020039bc(1);
    if (*p == 0) {
        return;
    }
    sub_020c6d28(data_02253BA8, *p);
    sub_02003a04(r);
    *p = 0;
}

#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(void);
s32 sub_020588e8(void);
void sub_0203383c(s32, s32);

void func_arm9_02048EB0(void)
{
    s32 r = func_arm9_02049800();
    s32 r2 = sub_020588e8();
    sub_0203383c(r2, r);
}

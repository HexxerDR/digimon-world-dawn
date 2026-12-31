#include "types.h"
#include "arm9_j.h"

extern s32 func_arm9_02049800(s32);
extern void sub_022035f0(void);
extern void sub_020427b0(s32, s32);

void func_arm9_02042880(s32 p)
{
    s32 a = func_arm9_02049800(p);
    s32 b = func_arm9_02049800(p);
    sub_022035f0();
    sub_020427b0(a, b);
}

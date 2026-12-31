#include "types.h"
#include "arm9_j.h"

extern s32 func_arm9_02049800(s32);
extern void sub_02033b88(s32, s32);
extern void sub_0203315c(s32);

void func_arm9_02048E80(s32 p)
{
    s32 a = func_arm9_02049800(p);
    s32 b = func_arm9_02049800(p);
    sub_02033b88(a, b);
    sub_0203315c(a);
}

#include "types.h"
#include "arm9_cb.h"

extern s32 func_arm9_020DD25C_r(s32);
extern s32 sub_020dd264(s32);
extern void sub_020df810(s32, s32, s32);

void func_arm9_020DF2F4(s32 a, s32 b)
{
    s32 x = func_arm9_020DD25C_r(a);
    s32 y = sub_020dd264(a);
    sub_020df810(x, y, b);
}

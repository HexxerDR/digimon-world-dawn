#include "types.h"
#include "arm9_j.h"

extern s32 func_arm9_02049800(s32);
extern void sub_02066dcc(u16, u16);

void func_arm9_020417D4(s32 p)
{
    u16 a = (u16)func_arm9_02049800(p);
    u16 b = (u16)func_arm9_02049800(p);
    sub_02066dcc(a, b);
}

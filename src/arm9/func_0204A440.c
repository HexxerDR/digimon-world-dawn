#include "types.h"
#include "arm9_j.h"

extern s32 sub_0204a4a0(u8);
extern s32 sub_0204a528(u8);
extern void sub_0204a678(u8 *, s32, s32);

void func_arm9_0204A440(u8 *p)
{
    s32 a = sub_0204a4a0(p[0]);
    s32 b = sub_0204a528(p[0]);
    sub_0204a678(p, a, b);
}

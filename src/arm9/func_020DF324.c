#include "types.h"
#include "arm9_cb.h"

extern void sub_020df804(s32, s32, s32);

void func_arm9_020DF324(s32 a, s32 b, s32 c, s32 d)
{
    sub_020df804(b, c, d);
}

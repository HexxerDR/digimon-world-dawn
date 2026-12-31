#include "types.h"
#include "arm9_ha.h"

void sub_0207c0bc(s32);
void sub_0207c0f8(s32);

void func_arm9_020D0FC8(s32 p, s32 v)
{
    if (p != 0) {
        sub_0207c0bc(v);
        return;
    }
    sub_0207c0f8(v);
}

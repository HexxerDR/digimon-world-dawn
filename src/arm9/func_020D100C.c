#include "types.h"
#include "arm9_ha.h"

void func_arm9_020D100C(s32 a, s32 b, s32 c)
{
    if (a != 0) {
        sub_0207c21c(b, c);
        return;
    }
    sub_0207c250(b, c);
}

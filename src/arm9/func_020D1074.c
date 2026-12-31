#include "types.h"
#include "arm9_ha.h"

void sub_0207c37c(s32 a, s32 b, s32 c);
void sub_0207c3c8(s32 a, s32 b, s32 c);

void func_arm9_020D1074(s32 a, s32 b, s32 c, s32 d)
{
    if (a != 0) {
        sub_0207c37c(b, c, d);
    } else {
        sub_0207c3c8(b, c, d);
    }
}

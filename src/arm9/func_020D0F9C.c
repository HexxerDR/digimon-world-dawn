#include "types.h"
#include "arm9_ha.h"

void sub_0207c034(s32 a, s32 b, s32 c);
void sub_0207c078(s32 a, s32 b, s32 c);

void func_arm9_020D0F9C(s32 a, s32 b, s32 c, s32 d)
{
    if (a != 0) {
        sub_0207c034(b, c, d);
    } else {
        sub_0207c078(b, c, d);
    }
}

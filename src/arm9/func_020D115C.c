#include "types.h"
#include "arm9_ha.h"

void func_arm9_020D115C(s32 a, u16 b, s32 c)
{
    if (a != 0) {
        sub_02061958(b, c);
        return;
    }
    sub_02061a00(b, c);
}

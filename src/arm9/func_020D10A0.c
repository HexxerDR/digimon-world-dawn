#include "types.h"
#include "arm9_ha.h"

void func_arm9_020D10A0(s32 a, s32 b, u16 c)
{
    if (a != 0) {
        sub_0207D260(b, c);
        return;
    }
    sub_0207D298(b, c);
}

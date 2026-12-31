#include "types.h"
#include "arm9_ha.h"

void func_arm9_020D11A0(s32 a, u16 b, u16 c)
{
    if (a != 0) {
        sub_02066f3c(b, c);
        return;
    }
    sub_02066f54(b, c);
}

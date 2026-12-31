#include "types.h"
#include "arm9_ha.h"

void func_arm9_020D1234(s32 a, s32 b)
{
    if (a != 0) {
        sub_020642cc(b);
        return;
    }
    sub_020642e8(b);
}

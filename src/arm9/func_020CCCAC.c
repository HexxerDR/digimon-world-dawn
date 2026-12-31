#include "types.h"
#include "arm9_ha.h"

void sub_0204d430(s32);
void sub_0204d444(s32);

void func_arm9_020CCCAC(s32 a, s32 b)
{
    if (b < 0) {
        return;
    }
    if (a != 0) {
        sub_0204d430(b);
        return;
    }
    sub_0204d444(b);
}

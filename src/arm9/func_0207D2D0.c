#include "types.h"
#include "arm9_j.h"

void sub_0207d260(s32 a, s32 b);

void func_arm9_0207D2D0(s32 param_1)
{
    s32 i;

    for (i = 0; i < 0x83; i++) {
        sub_0207d260(i, param_1);
    }
}

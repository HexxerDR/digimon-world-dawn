#include "types.h"
#include "arm9_ha.h"

void sub_020641b4(s32, s32, s32);
void sub_02064224(s32, s32, s32);

void func_arm9_020D11E8(s32 a, s32 b, s32 c, s32 d)
{
    if (a != 0) {
        sub_020641b4(b, c, d);
    } else {
        sub_02064224(b, c, d);
    }
}

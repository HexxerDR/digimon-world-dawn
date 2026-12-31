#include "types.h"
#include "arm9_ha.h"

void sub_02203818(s32, s32, s32);
void func_022039EC(s32, s32, s32);

void func_arm9_020D131C(s32 a, s32 b, s32 c, s32 d)
{
    if (a != 0) {
        sub_02203818(b, c, d);
    } else {
        func_022039EC(b, c, d);
    }
}

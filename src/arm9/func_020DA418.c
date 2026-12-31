#include "types.h"
#include "arm9_ha.h"

s32 sub_020da450(s32);

void func_arm9_020DA418(u8 *p)
{
    s32 v = *(u16 *)(p + 2);

    if (v != 0) {
        sub_020da2f8(v);
        sub_020da294(9);
        return;
    }
    if (sub_020da450(v) != 0) {
        return;
    }
    sub_020da294(9);
}

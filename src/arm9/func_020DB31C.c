#include "types.h"
#include "arm9_ha.h"

s32 sub_020db350(s32);

void func_arm9_020DB31C(u8 *p)
{
    s32 v = *(u16 *)(p + 2);

    if (v != 0) {
        sub_020da2f8(v);
        sub_020dbc10();
        return;
    }
    if (sub_020db350(v) != 0) {
        return;
    }
    sub_020da294(9);
}
